"""
Differential tests for the C implementations of ``HexBytes`` and ``to_bytes``.

``ReferenceHexBytes`` is the class body ``faster_hexbytes.main`` had while it was
still written in Python, and ``reference_to_bytes`` / ``reference_hexstr_to_bytes``
are the functions ``faster_hexbytes._utils`` had. Every scenario below runs
against both implementations, and the outcomes (values, result types, instance
attributes, exception types and messages, the functions named in tracebacks) must
be identical.
"""
import pytest
from array import (
    array,
)
import binascii
import copy
import enum
import gc
import os
import pickle
import random
from typing import (
    Any,
    Callable,
    Dict,
    Iterator,
    List,
    Optional,
)

import hexbytes.main as upstream

from faster_hexbytes import (
    HexBytes,
)
import faster_hexbytes._hexbytes as c_impl
import faster_hexbytes._utils as c_utils
from faster_hexbytes._utils import (
    hexstr_to_bytes,
    to_bytes,
)

_bytes_new = bytes.__new__


def reference_to_bytes(val: Any) -> bytes:
    """
    The pure-Python function the C ``to_bytes`` replaced.
    """
    if isinstance(val, bytes):
        return val
    elif isinstance(val, str):
        return reference_hexstr_to_bytes(val)
    elif isinstance(val, bytearray):
        return bytes(val)
    elif isinstance(val, bool):
        return b"\x01" if val else b"\x00"
    elif isinstance(val, int):
        # Note that this int check must come after the bool check, because
        #   isinstance(True, int) is True
        if val < 0:
            raise ValueError(f"Cannot convert negative integer {val} to bytes")
        else:
            return val.to_bytes(max(1, (val.bit_length() + 7) // 8), "big")
    elif isinstance(val, memoryview):
        return bytes(val)
    else:
        raise TypeError(f"Cannot convert {val!r} of type {type(val)} to bytes")


def reference_hexstr_to_bytes(hexstr: str) -> bytes:
    """
    The pure-Python function the C ``hexstr_to_bytes`` replaced.
    """
    if hexstr.startswith("0x") or hexstr.startswith("0X"):
        non_prefixed_hex = hexstr[2:]
    else:
        non_prefixed_hex = hexstr

    if not non_prefixed_hex:
        return b""

    # if the hex string is odd-length, then left-pad it to an even length
    if len(non_prefixed_hex) & 1:
        padded_hex = "0" + non_prefixed_hex
    else:
        padded_hex = non_prefixed_hex

    try:
        ascii_hex = padded_hex.encode("ascii")
    except UnicodeDecodeError:
        raise ValueError(
            f"hex string {padded_hex} may only contain [0-9a-fA-F] characters"
        )
    else:
        return binascii.unhexlify(ascii_hex)


class ReferenceHexBytes(upstream.HexBytes):
    """
    The pure-Python class the C type replaced, kept here as the test oracle.
    """

    def __new__(cls, val: Any) -> Any:
        if type(val) is cls:
            return val
        elif isinstance(val, bytes):
            return _bytes_new(cls, val)
        bytesval = reference_to_bytes(val)
        return _bytes_new(cls, bytesval)

    def __getitem__(self, key: Any) -> Any:
        result = bytes.__getitem__(self, key)
        if isinstance(result, int):
            return result
        cls = type(self)
        if cls is ReferenceHexBytes:
            if isinstance(key, slice):
                return _bytes_new(ReferenceHexBytes, result)
            else:
                return ReferenceHexBytes(result)
        return cls(result)

    def __repr__(self) -> str:
        return f"HexBytes('0x{self.hex()}')"

    def to_0x_hex(self) -> str:
        return f"0x{self.hex()}"

    def __reduce__(self) -> Any:
        return _bytes_new, (type(self), bytes(self))


Family = Dict[str, Any]


def _family(base: Any, tag: str) -> Family:
    """
    Build the class shapes under test on top of ``base``.
    """

    class Plain(base):  # type: ignore[misc]
        pass

    class Child(Plain):
        pass

    class Slotted(base):  # type: ignore[misc]
        __slots__ = ()

    class WithInit(base):  # type: ignore[misc]
        def __init__(self, val: Any) -> None:
            self.calls = getattr(self, "calls", 0) + 1
            self.seen = b"" + val if isinstance(val, bytes) else val

    class WithNew(base):  # type: ignore[misc]
        def __new__(cls, val: Any) -> Any:
            return super().__new__(cls, val)

    class WithHex(base):  # type: ignore[misc]
        def hex(self, *args: Any) -> str:
            return "custom" + bytes.hex(self, *args)

    class WithBytes(base):  # type: ignore[misc]
        def __bytes__(self) -> bytes:
            return b"from __bytes__"

    class WithIndex(base):  # type: ignore[misc]
        def __index__(self) -> int:
            return 3

    class WithGetattribute(base):  # type: ignore[misc]
        def __getattribute__(self, name: str) -> Any:
            if name == "hex":
                return lambda: "intercepted"
            return super().__getattribute__(name)

    class WithGetattr(base):  # type: ignore[misc]
        def __getattr__(self, name: str) -> Any:
            if name.startswith("__"):
                raise AttributeError(name)
            return name

    class WithDel(base):  # type: ignore[misc]
        finalized: List[bytes] = []

        def __del__(self) -> None:
            type(self).finalized.append(b"" + self)

    shapes: Family = {
        "exact": base,
        "Plain": Plain,
        "Child": Child,
        "Slotted": Slotted,
        "WithInit": WithInit,
        "WithNew": WithNew,
        "WithHex": WithHex,
        "WithBytes": WithBytes,
        "WithIndex": WithIndex,
        "WithGetattribute": WithGetattribute,
        "WithGetattr": WithGetattr,
        "WithDel": WithDel,
    }
    for name, cls in shapes.items():
        if cls is not base:
            # module-level names, so that pickle can find the classes
            cls.__name__ = cls.__qualname__ = f"{tag}{name}"
            cls.__module__ = __name__
            globals()[cls.__name__] = cls
    return shapes


C = _family(HexBytes, "C")
R = _family(ReferenceHexBytes, "R")
SHAPES = tuple(C)


class Index:
    """
    An object that is only usable as an index.
    """

    def __init__(self, value: int) -> None:
        self.value = value

    def __index__(self) -> int:
        return self.value


class Color(enum.IntEnum):
    RED = 5


class StrSubclass(str):
    pass


class IntSubclass(int):
    pass


class BytesSubclass(bytes):
    pass


class BytesSubclassWithDunder(bytes):
    def __bytes__(self) -> bytes:
        return b"dunder"


class BytearraySubclass(bytearray):
    pass


# test_c_extension.py runs this module a second time with the shortcuts switched off
FAST_PATHS_EXPECTED = not os.environ.get("FASTER_HEXBYTES_DISABLE_FASTPATH")


@pytest.fixture(autouse=True)
def fast_paths_as_expected() -> Iterator[None]:
    """
    Fail when the C shortcuts are off, or when a test leaves the class patched.

    Without this, a build that silently took the generic route everywhere would
    still pass every comparison in this module.
    """
    assert c_impl._fast_paths_enabled() is FAST_PATHS_EXPECTED
    assert c_utils._fast_paths_enabled() is FAST_PATHS_EXPECTED
    yield
    assert c_impl._fast_paths_enabled() is FAST_PATHS_EXPECTED


def describe(value: Any, family: Family) -> Any:
    """
    Reduce a result to something the two implementations can be compared by.
    """
    if isinstance(value, bytes):
        names = {cls: name for name, cls in family.items()}
        kind = names.get(type(value), type(value).__name__)
        attributes = sorted(
            (name, describe(item, family))
            for name, item in getattr(value, "__dict__", {}).items()
        )
        return kind, b"" + value, attributes
    if isinstance(value, (tuple, list)):
        return type(value).__name__, [describe(item, family) for item in value]
    return value


def outcome(family: Family, fn: Callable[..., Any], *args: Any) -> Any:
    try:
        result = fn(*args)
    except Exception as exc:
        return "raised", type(exc).__name__, str(exc)
    return "returned", describe(result, family)


def compare(scenario: Callable[[Family], Any]) -> Any:
    """
    Run ``scenario`` against both implementations and require equal results.

    Returns what the scenario returned for the C implementation.
    """
    result = scenario(C)
    assert describe(result, C) == describe(scenario(R), R)
    return result


def conversion(val: Any) -> Any:
    """
    Require ``to_bytes(val)`` to match its reference, and return the outcome.

    For text, ``hexstr_to_bytes`` has to give that same outcome too.
    """
    got = outcome(C, to_bytes, val)
    assert got == outcome(R, reference_to_bytes, val), repr(val)
    if isinstance(val, str):
        assert outcome(C, hexstr_to_bytes, val) == got, repr(val)
        assert outcome(R, reference_hexstr_to_bytes, val) == got, repr(val)
    return got


def make(cls: Any, raw: bytes) -> Any:
    """
    Create an instance without going through any ``__new__`` or ``__init__``.
    """
    return bytes.__new__(cls, raw)


def constructor_inputs() -> List[Any]:
    released = memoryview(b"released")
    released.release()
    return [
        # str
        "",
        "0x",
        "0X",
        "0",
        "a",
        "0x0",
        "0xa",
        "ab",
        "0xab",
        "0XAB",
        "abc",
        "0xabc",
        "0x" + "ab" * 32,
        "AB" * 32,
        "0x" + "0" * 63,
        "0x" + "5c" * 1024,
        "0x0x12",
        "x12",
        " 0x12",
        "0x12 ",
        "0x1g",
        "zz",
        "0x" + "ab" * 20 + "zz",
        "0x" + "ab" * 7 + "\xe9" + "ab" * 8,
        "0x\u0661\u0662",
        "0x\uff11\uff12",
        # characters whose two bytes in memory are both ASCII hex digits
        "\u3031\u6162",
        "0x" + "\u3031\u6162" * 16,
        "\x000x12",
        StrSubclass("0x1234"),
        # bytes-like
        b"",
        b"\x00",
        b"abc",
        bytes(range(256)),
        bytearray(b""),
        bytearray(b"\x01\x02"),
        BytearraySubclass(b"\x03\x04"),
        memoryview(b"abc"),
        memoryview(bytearray(b"abcdef"))[::2],
        memoryview(array("H", [1, 2, 3])),
        released,
        BytesSubclass(b"xy"),
        BytesSubclassWithDunder(b"xy"),
        upstream.HexBytes(b"up"),
        # bool and int
        True,
        False,
        0,
        1,
        255,
        256,
        2**63 - 1,
        2**63,
        2**64 - 1,
        2**64,
        2**255,
        2**256 - 1,
        2**256,
        2**511,
        2**512 - 1,
        2**512,
        2**519,
        2**520,
        10**100,
        -1,
        -(2**63),
        -(2**64),
        -(10**30),
        IntSubclass(5),
        Color.RED,
        # not convertible
        1.5,
        None,
        [1, 2],
        (1,),
        {"a": 1},
        object(),
        Index(4),
    ]


def test_to_bytes_matches_reference() -> None:
    for val in constructor_inputs():
        got = conversion(val)
        if got[0] == "returned":
            # the one thing the constructor comparison below cannot see: what
            # comes back is a plain bytes object unless bytes went in
            kind = "bytes" if not isinstance(val, bytes) else type(val).__name__
            assert got[1][0] == kind, repr(val)


def test_to_bytes_returns_bytes_objects_as_they_are() -> None:
    for val in (b"", b"abc", BytesSubclass(b"xy"), BytesSubclassWithDunder(b"xy")):
        assert to_bytes(val) is val
    for shape in SHAPES:
        obj = make(C[shape], b"\x01\x02")
        assert to_bytes(obj) is obj


@pytest.mark.parametrize("shape", SHAPES)
def test_constructor_matches_reference(shape: str) -> None:
    for val in constructor_inputs():
        got = outcome(C, C[shape], val)
        want = outcome(R, R[shape], val)
        assert got == want, f"{shape}({val!r})"


@pytest.mark.parametrize("shape", SHAPES)
def test_constructor_called_through_dunder_new(shape: str) -> None:
    for val in constructor_inputs():
        got = outcome(C, HexBytes.__new__, C[shape], val)
        want = outcome(R, ReferenceHexBytes.__new__, R[shape], val)
        assert got == want, f"__new__({shape}, {val!r})"


@pytest.mark.parametrize("shape", SHAPES)
def test_constructor_from_instances_of_the_family(shape: str) -> None:
    def scenario(family: Family) -> Any:
        cls = family[shape]
        own = make(cls, b"own")
        results = [cls(own) is own]
        for other in SHAPES:
            results.append(outcome(family, cls, make(family[other], b"\x01\x02\x03")))
        return results

    compare(scenario)


LENGTHS = [*range(70), 127, 128, 129, 255, 256, 1000, 4096]


def test_hex_strings_of_every_length() -> None:
    rng = random.Random(0)
    for nbytes in LENGTHS:
        raw = bytes(rng.getrandbits(8) for _ in range(nbytes))
        mixed = "".join(rng.choice((c.lower(), c.upper())) for c in raw.hex())
        for digits in (raw.hex(), raw.hex().upper(), mixed, mixed[1:]):
            for prefix in ("", "0x", "0X"):
                text = prefix + digits
                got = outcome(C, HexBytes, text)
                assert got == outcome(R, ReferenceHexBytes, text), text
                converted = conversion(text)
                if len(digits) % 2 == 0:
                    assert got == ("returned", ("exact", raw, [])), text
                    assert converted == ("returned", ("bytes", raw, [])), text


def test_invalid_character_at_every_position() -> None:
    intruders = ["g", "G", "x", " ", "\n", "\x00", "/", ":", "@", "`", "\x7f", "\x80"]
    intruders += ["\xff", "\u0100", "\u0661", "\uff11", "\u3031", "\U0001f600"]
    for ndigits in (1, 2, 3, 15, 16, 17, 31, 32, 33, 34, 63, 64, 65, 66, 130):
        digits = ("c0ffee" * ndigits)[:ndigits]
        for position in range(ndigits):
            for intruder in intruders:
                for prefix in ("", "0x"):
                    text = digits[:position] + intruder + digits[position + 1 :]
                    text = prefix + text
                    got = outcome(C, HexBytes, text)
                    assert got == outcome(R, ReferenceHexBytes, text), repr(text)
                    assert got[0] == "raised", repr(text)
                    assert conversion(text) == got, repr(text)


def test_every_character_as_a_hex_digit() -> None:
    for code in range(0x250):
        for text in (chr(code) + "a", "a" + chr(code), "0x" + "ab" * 20 + chr(code)):
            got = outcome(C, HexBytes, text)
            assert got == outcome(R, ReferenceHexBytes, text), repr(text)
            conversion(text)


def test_integers_of_every_bit_length() -> None:
    rng = random.Random(0)
    for bits in range(700):
        top = 1 << bits
        for val in (top - 1, top, top + 1, top | rng.getrandbits(bits), -top):
            got = outcome(C, HexBytes, val)
            assert got == outcome(R, ReferenceHexBytes, val), val
            converted = conversion(val)
            if val >= 0:
                size = (val.bit_length() + 7) // 8 or 1
                assert got == ("returned", ("exact", val.to_bytes(size, "big"), []))
                assert converted == (
                    "returned",
                    ("bytes", val.to_bytes(size, "big"), []),
                )
            else:
                assert got[:2] == ("raised", "ValueError")
                assert converted == got


def test_every_slice_of_a_short_value() -> None:
    raw = bytes(range(1, 12))
    bounds = [None, *range(-13, 14)]
    for shape in ("exact", "Plain"):
        obj = make(C[shape], raw)
        for start in bounds:
            for stop in bounds:
                for step in (None, -13, -3, -2, -1, 1, 2, 3, 13):
                    piece = obj[start:stop:step]
                    assert type(piece) is C[shape]
                    assert piece == raw[start:stop:step], (start, stop, step)


def test_rendering_of_every_length() -> None:
    rng = random.Random(0)
    for nbytes in LENGTHS:
        raw = bytes(rng.getrandbits(8) for _ in range(nbytes))
        for shape in ("exact", "Plain"):
            obj = make(C[shape], raw)
            assert obj.to_0x_hex() == "0x" + raw.hex()
            assert repr(obj) == f"HexBytes('0x{raw.hex()}')"
    for value in range(256):
        obj = make(HexBytes, bytes([value]) * 33)
        assert obj.to_0x_hex() == "0x" + ("%02x" % value) * 33


def test_keyword_and_wrong_arity_calls() -> None:
    assert HexBytes(val="0x1234") == b"\x12\x34"
    assert C["Plain"](val=b"ab") == b"ab"
    for args, kwargs in (
        ((), {}),
        ((b"a", b"b"), {}),
        ((b"a",), {"val": b"b"}),
        ((), {"value": b"a"}),
    ):
        with pytest.raises(TypeError):
            HexBytes(*args, **kwargs)
        with pytest.raises(TypeError):
            ReferenceHexBytes(*args, **kwargs)


KEYS: List[Any] = [
    0,
    1,
    -1,
    31,
    39,
    40,
    -40,
    -41,
    10**30,
    -(10**30),
    True,
    Index(2),
    slice(None),
    slice(0, 4),
    slice(4, None),
    slice(-4, None),
    slice(None, None, 2),
    slice(None, None, -1),
    slice(None, None, -3),
    slice(5, 1),
    slice(1, 5, -1),
    slice(10**30, None),
    slice(None, -(10**30)),
    slice(Index(1), Index(9), Index(2)),
    slice(None, None, 0),
    slice("a", None),
    slice(None, 1.5),
    "a",
    None,
    1.0,
    (0, 1),
]


@pytest.mark.parametrize("shape", SHAPES)
def test_indexing_and_slicing_match_reference(shape: str) -> None:
    for raw in (b"", b"a", bytes(range(40))):
        c_obj, r_obj = make(C[shape], raw), make(R[shape], raw)
        for key in KEYS:
            got = outcome(C, c_obj.__getitem__, key)
            want = outcome(R, r_obj.__getitem__, key)
            assert got == want, f"{shape}({raw!r})[{key!r}]"
            got = outcome(C, lambda obj=c_obj, key=key: obj[key])
            assert got == want, f"{shape}({raw!r})[{key!r}] through the slot"


@pytest.mark.parametrize("shape", SHAPES)
def test_rendering_matches_reference(shape: str) -> None:
    def scenario(family: Family) -> Any:
        results = []
        for raw in (b"", b"\x0f\x1a", bytes(range(20)), bytes(range(256)) * 5):
            obj = make(family[shape], raw)
            results += [repr(obj), obj.to_0x_hex(), obj.hex(), f"{obj!r}"]
            results += [family[shape].to_0x_hex(obj), family[shape].__repr__(obj)]
        return results

    compare(scenario)


@pytest.mark.parametrize("shape", SHAPES)
def test_pickle_and_copy_match_reference(shape: str) -> None:
    def scenario(family: Family) -> Any:
        results: List[Any] = []
        for raw in (b"", b"\x0f\x1a", bytes(range(64))):
            obj = make(family[shape], raw)
            function, arguments = obj.__reduce__()
            results.append(
                (
                    function is bytes.__new__,
                    arguments[0] is type(obj),
                    type(arguments[1]).__name__,
                    arguments[1],
                )
            )
            for protocol in range(pickle.HIGHEST_PROTOCOL + 1):
                results.append(pickle.loads(pickle.dumps(obj, protocol)))
            results += [copy.copy(obj), copy.deepcopy(obj)]
        return results

    compare(scenario)


def test_existing_pickles_still_load() -> None:
    # pickle.dumps(HexBytes(b"\x0f\x1a"), protocol) as written by v1.3.9, where the
    # class was still compiled from Python: protocols 2 and 4
    payloads = (
        b"\x80\x02c__builtin__\ngetattr\nq\x00c__builtin__\nbytes\nq\x01X\x07\x00\x00"
        b"\x00__new__q\x02\x86q\x03Rq\x04cfaster_hexbytes.main\nHexBytes\nq\x05c_codec"
        b"s\nencode\nq\x06X\x02\x00\x00\x00\x0f\x1aq\x07X\x06\x00\x00\x00latin1q\x08"
        b"\x86q\tRq\n\x86q\x0bRq\x0c.",
        b"\x80\x04\x95h\x00\x00\x00\x00\x00\x00\x00\x8c\x08builtins\x94\x8c\x07getattr"
        b"\x94\x93\x94\x8c\x08builtins\x94\x8c\x05bytes\x94\x93\x94\x8c\x07__new__\x94"
        b"\x86\x94R\x94\x8c\x14faster_hexbytes.main\x94\x8c\x08HexBytes\x94\x93\x94C"
        b"\x02\x0f\x1a\x94\x86\x94R\x94.",
    )
    for protocol, payload in zip((2, 4), payloads):
        loaded = pickle.loads(payload)
        assert type(loaded) is HexBytes
        assert loaded == b"\x0f\x1a"
        # and what is written today is what that version reads
        assert pickle.dumps(HexBytes(b"\x0f\x1a"), protocol) == payload


@pytest.mark.parametrize("shape", SHAPES)
def test_bytes_behaviour_matches_reference(shape: str) -> None:
    def scenario(family: Family) -> Any:
        raw = bytes(range(33))
        obj = make(family[shape], raw)
        return [
            hash(obj) == hash(raw),
            obj == raw,
            raw == obj,
            obj != raw + b"x",
            len(obj),
            list(obj)[:3],
            obj + b"z",
            b"z" + obj,
            obj * 2,
            obj.upper(),
            obj.join([b"a", b"b"]),
            bytes(obj),
            bytearray(obj),
            obj.startswith(b"\x00\x01"),
            b"\x05" in obj,
            outcome(family, int.from_bytes, obj, "big"),
        ]

    compare(scenario)


def test_instance_attributes_match_reference() -> None:
    def scenario(family: Family) -> Any:
        results: List[Any] = []
        for shape in ("exact", "Plain", "Slotted"):
            obj = make(family[shape], b"\x01\x02")
            obj.tag = "set"
            obj.__dict__["direct"] = 1
            results += [obj, obj.tag, vars(obj) == {"tag": "set", "direct": 1}]
            del obj.tag
            results += [obj, outcome(family, getattr, obj, "tag")[:2]]
            obj.__dict__ = {"swapped": True}
            results += [obj, obj[:1], copy.copy(obj)]
            results.append(outcome(family, setattr, obj, "__dict__", 5)[:2])
        return results

    compare(scenario)


def test_setattr_called_with_the_wrong_arguments() -> None:
    def scenario(family: Family) -> Any:
        results: List[Any] = []
        for shape in ("exact", "Plain"):
            obj = make(family[shape], b"\x01\x02")
            results += [
                outcome(family, obj.__setattr__),
                outcome(family, obj.__setattr__, "tag"),
                outcome(family, obj.__setattr__, "tag", 1, 2),
                outcome(family, obj.__setattr__, 5, 1),
                outcome(family, family[shape].__setattr__, obj, "tag"),
                outcome(family, lambda obj=obj: obj.__setattr__(name="tag"))[:2],
                outcome(family, obj.__setattr__, "tag", 1),
                obj,
            ]
        return results

    compare(scenario)


def test_hex_shadowed_on_the_instance() -> None:
    def scenario(family: Family) -> Any:
        results = []
        for shape in ("exact", "Plain"):
            obj = make(family[shape], b"\x01\x02")
            obj.hex = lambda: "shadowed"
            results += [obj.to_0x_hex(), repr(obj)]
            del obj.hex
            results += [obj.to_0x_hex(), repr(obj)]
        return results

    assert compare(scenario)[0] == "0xshadowed"


def test_class_reassignment() -> None:
    def scenario(family: Family) -> Any:
        obj = make(family["exact"], bytes(range(8)))
        obj.__class__ = family["WithHex"]
        results = [obj, obj.to_0x_hex(), obj[:2], repr(obj[1:3])]
        obj.__class__ = family["exact"]
        results += [obj, obj.to_0x_hex(), obj[:2]]
        return results

    compare(scenario)


def test_class_switched_while_the_slice_is_evaluated() -> None:
    def scenario(family: Family) -> Any:
        obj = make(family["exact"], bytes(range(8)))

        class Switch:
            def __index__(self) -> int:
                obj.__class__ = family["Plain"]
                return 2

        return [obj[Switch() :], obj]

    assert type(compare(scenario)[0]) is C["Plain"]


def test_finalizer_never_sees_a_discarded_object() -> None:
    def scenario(family: Family) -> Any:
        cls = family["WithDel"]
        del cls.finalized[:]
        results = [outcome(family, cls, bad) for bad in ("0xzz", "0x1", -1, 1.5, "g")]
        for good in ("0x12", b"ab", 5, 2**70, bytearray(b"cd")):
            cls(good)
        cls("0xabcdef")[1:]
        gc.collect()
        return results, sorted(cls.finalized)

    compare(scenario)


def test_hex_patched_on_the_class(monkeypatch: pytest.MonkeyPatch) -> None:
    def scenario(family: Family) -> Any:
        objects = [make(family[shape], b"\x01\x02") for shape in ("exact", "Plain")]
        before = [(obj.to_0x_hex(), repr(obj)) for obj in objects]
        with monkeypatch.context() as patch:
            patch.setattr(family["exact"], "hex", lambda self: "patched", raising=False)
            during = [(obj.to_0x_hex(), repr(obj)) for obj in objects]
        after = [(obj.to_0x_hex(), repr(obj)) for obj in objects]
        return before, during, after

    before, during, after = compare(scenario)
    assert during == [("0xpatched", "HexBytes('0xpatched')")] * 2
    assert before == after == [("0x0102", "HexBytes('0x0102')")] * 2


def test_hex_patched_on_the_upstream_class(monkeypatch: pytest.MonkeyPatch) -> None:
    monkeypatch.setattr(upstream.HexBytes, "hex", lambda self: "up", raising=False)

    def scenario(family: Family) -> Any:
        return [make(family[shape], b"\x01").to_0x_hex() for shape in SHAPES]

    assert compare(scenario)[0] == "0xup"


def test_init_patched_on_the_class(monkeypatch: pytest.MonkeyPatch) -> None:
    def scenario(family: Family) -> Any:
        calls: List[Any] = []
        with monkeypatch.context() as patch:
            patch.setattr(
                family["exact"],
                "__init__",
                lambda self, val: calls.append(type(val).__name__),
            )
            exact = family["exact"]("0x010203")
            plain = family["Plain"](b"\x01\x02\x03")
            results = [exact, plain, exact[1:], exact[0], plain[1:], plain[0]]
        results += [family["exact"](b"\x09"), list(calls)]
        return results

    # the slice of an exact instance skips __init__; the slice of a subclass does not
    assert compare(scenario)[-1] == ["str", "bytes", "bytes"]


def test_new_patched_on_the_class(monkeypatch: pytest.MonkeyPatch) -> None:
    def scenario(family: Family) -> Any:
        def replacement(cls: Any, val: Any) -> Any:
            return bytes.__new__(cls, b"patched")

        with monkeypatch.context() as patch:
            patch.setattr(family["exact"], "__new__", staticmethod(replacement))
            exact = make(family["exact"], b"\x01\x02\x03")
            results = [
                family["exact"](b"x"),
                family["Plain"]("0x12"),
                exact[1:],
                make(family["Plain"], b"\x01\x02\x03")[1:],
            ]
        results += [family["exact"](b"x"), family["Plain"]("0x12")]
        return results

    assert compare(scenario)[0] == b"patched"


def test_getattribute_patched_on_the_class(monkeypatch: pytest.MonkeyPatch) -> None:
    def scenario(family: Family) -> Any:
        def intercept(self: Any, name: str) -> Any:
            if name == "hex":
                return lambda: "intercepted"
            return object.__getattribute__(self, name)

        obj = make(family["exact"], b"\x01")
        with monkeypatch.context() as patch:
            patch.setattr(family["exact"], "__getattribute__", intercept)
            during = [obj.to_0x_hex(), repr(obj)]
        return during, [obj.to_0x_hex(), repr(obj)]

    assert compare(scenario)[0][0] == "0xintercepted"


def test_bytes_dunder_patched_on_the_class(monkeypatch: pytest.MonkeyPatch) -> None:
    def scenario(family: Family) -> Any:
        obj = make(family["exact"], b"\x01")
        with monkeypatch.context() as patch:
            patch.setattr(
                family["exact"], "__bytes__", lambda self: b"other", raising=False
            )
            during = [obj.__reduce__()[1][1], copy.copy(obj), family["Plain"](obj)]
        return during, [obj.__reduce__()[1][1], copy.copy(obj), family["Plain"](obj)]

    compare(scenario)


REFERENCE_FUNCTIONS = {
    reference_to_bytes.__code__: "to_bytes",
    reference_hexstr_to_bytes.__code__: "hexstr_to_bytes",
    ReferenceHexBytes.__new__.__code__: "__new__",
    ReferenceHexBytes.__getitem__.__code__: "__getitem__",
    ReferenceHexBytes.__repr__.__code__: "__repr__",
    ReferenceHexBytes.to_0x_hex.__code__: "to_0x_hex",
    ReferenceHexBytes.__reduce__.__code__: "__reduce__",
}
C_SOURCES = ("faster_hexbytes/_utils.c", "faster_hexbytes/_hexbytes.c")


def passed_through(fn: Callable[..., Any], *args: Any) -> Optional[List[str]]:
    """
    The functions under test in the traceback of the error ``fn(*args)`` raises.

    Outermost first, and ``None`` when nothing is raised. A Python function is in
    a traceback by itself; the C functions have to add their own entries.
    """
    try:
        fn(*args)
    except Exception as exc:
        names = []
        tb = exc.__traceback__
        while tb is not None:
            code = tb.tb_frame.f_code
            if code in REFERENCE_FUNCTIONS:
                names.append(REFERENCE_FUNCTIONS[code])
            elif code.co_filename in C_SOURCES:
                names.append(code.co_name)
            tb = tb.tb_next
        return names
    return None


def test_tracebacks_name_the_functions_an_error_passed_through() -> None:
    # pinned, so that two empty lists cannot pass for a match below
    assert passed_through(to_bytes, -1) == ["to_bytes"]
    assert passed_through(to_bytes, 1.5) == ["to_bytes"]
    assert passed_through(to_bytes, "0xzz") == ["to_bytes", "hexstr_to_bytes"]
    assert passed_through(to_bytes, "0x\u0661") == ["to_bytes", "hexstr_to_bytes"]
    assert passed_through(hexstr_to_bytes, "zz") == ["hexstr_to_bytes"]
    assert passed_through(hexstr_to_bytes, 5) == ["hexstr_to_bytes"]
    assert passed_through(HexBytes, "0xzz") == [
        "__new__",
        "to_bytes",
        "hexstr_to_bytes",
    ]
    assert passed_through(HexBytes, -1) == ["__new__", "to_bytes"]
    assert passed_through(HexBytes.__new__, HexBytes, 1.5) == ["__new__", "to_bytes"]
    assert passed_through(make(HexBytes, b"ab").__getitem__, 5) == ["__getitem__"]
    # a call that is turned down before the function body starts names nothing
    assert passed_through(to_bytes) == []
    assert passed_through(HexBytes) == []
    assert passed_through(to_bytes, b"ab") is None

    for val in constructor_inputs():
        want = passed_through(reference_to_bytes, val)
        assert passed_through(to_bytes, val) == want, repr(val)
        if isinstance(val, str):
            assert passed_through(hexstr_to_bytes, val) == passed_through(
                reference_hexstr_to_bytes, val
            ), repr(val)
        for shape in SHAPES:
            want = passed_through(R[shape], val)
            assert passed_through(C[shape], val) == want, (shape, val)
            want = passed_through(ReferenceHexBytes.__new__, R[shape], val)
            got = passed_through(HexBytes.__new__, C[shape], val)
            assert got == want, (shape, val)


@pytest.mark.parametrize("shape", SHAPES)
def test_tracebacks_of_the_methods_match_reference(shape: str) -> None:
    def scenario(family: Family) -> Any:
        results: List[Any] = []
        for raw in (b"", b"a", bytes(range(40))):
            obj = make(family[shape], raw)
            results += [passed_through(obj.__getitem__, key) for key in KEYS]
            results += [
                passed_through(lambda obj=obj, key=key: obj[key]) for key in KEYS
            ]

        class Broken(family[shape]):  # type: ignore[misc]
            def hex(self, *args: Any) -> str:
                raise KeyError("from hex")

            def __bytes__(self) -> bytes:
                raise KeyError("from __bytes__")

            def __init__(self, val: Any) -> None:
                raise KeyError("from __init__")

        broken = make(Broken, b"abc")
        results.append(passed_through(repr, broken))
        results.append(passed_through(broken.to_0x_hex))
        results.append(passed_through(broken.__reduce__))
        results.append(passed_through(broken.__getitem__, slice(1, 2)))
        return results

    results = compare(scenario)
    assert ["__getitem__"] in results
    if shape != "WithGetattribute":
        assert results[-4:-1] == [["__repr__"], ["to_0x_hex"], ["__reduce__"]]


def test_results_must_be_hexbytes() -> None:
    """
    Pin the result checks the mypyc-compiled class performed.

    Plain Python would hand these values back unchecked, so the reference class
    cannot serve as the oracle here.
    """
    message = "faster_hexbytes.main.HexBytes object expected; got bytes"
    with pytest.raises(TypeError, match=message):
        HexBytes.__new__(bytes, b"ab")  # type: ignore[type-var]

    class NewReturnsBytes(HexBytes):
        def __new__(cls, val: Any) -> Any:
            return bytes(val)

    assert type(NewReturnsBytes(b"ab")) is bytes
    with pytest.raises(TypeError, match=message):
        make(NewReturnsBytes, b"abc")[1:]

    class HexReturnsInt(HexBytes):
        def hex(self, *args: Any) -> Any:
            return 5

    shadowed = make(HexBytes, b"ab")
    shadowed.hex = lambda: 5  # type: ignore[method-assign, assignment]
    for obj in (make(HexReturnsInt, b"ab"), shadowed):
        for render in (repr, HexBytes.to_0x_hex):
            with pytest.raises(TypeError, match="str object expected; got int"):
                render(obj)
