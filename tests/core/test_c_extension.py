"""
Tests for what only the C implementations of ``HexBytes`` and ``to_bytes`` have.

Their fallback switches, the garbage-collector bookkeeping of the class, reference
counting and behaviour under threads. Whether their results are right is the
business of ``test_reference_equivalence.py``.
"""
import pytest
import binascii
import copy
import gc
import operator
import os
from pathlib import (
    Path,
)
import pickle
import subprocess
import sys
import sysconfig
import threading
import traceback
from typing import (
    Any,
    Callable,
    List,
)
import weakref

import hexbytes

import faster_hexbytes
from faster_hexbytes import (
    HexBytes,
)
import faster_hexbytes._hexbytes as c_impl
import faster_hexbytes._utils as c_utils
import faster_hexbytes.main

FREE_THREADED = bool(sysconfig.get_config_var("Py_GIL_DISABLED"))
REFERENCE_SUITE = Path(__file__).with_name("test_reference_equivalence.py")


class Sub(HexBytes):
    pass


class SubWithInit(HexBytes):
    def __init__(self, val: Any) -> None:
        pass


class SubWithHex(HexBytes):
    def hex(self, *args: Any) -> str:
        return bytes.hex(self).upper()


class SubWithBrokenHex(HexBytes):
    def hex(self, *args: Any) -> Any:
        return [5]


class SubWithForeignNew(HexBytes):
    def __new__(cls, val: Any) -> Any:
        return bytes(val)


class SubWithDel(HexBytes):
    def __del__(self) -> None:
        pass


class StrSubclass(str):
    pass


class IntSubclass(int):
    pass


class BytearraySubclass(bytearray):
    pass


class Token:
    """
    Something a weak reference can watch (``bytes`` objects cannot be).
    """


def test_the_c_class_is_the_public_class() -> None:
    assert faster_hexbytes.HexBytes is c_impl.HexBytes
    assert faster_hexbytes.main.HexBytes is c_impl.HexBytes
    assert HexBytes.__mro__ == (HexBytes, hexbytes.HexBytes, bytes, object)
    assert HexBytes.__module__ == "faster_hexbytes.main"
    assert HexBytes.__name__ == HexBytes.__qualname__ == "HexBytes"
    assert c_impl._fast_paths_enabled()


def test_the_c_functions_are_the_public_functions() -> None:
    assert faster_hexbytes.main.to_bytes is c_utils.to_bytes
    assert type(c_utils.to_bytes) is type(len)
    assert type(c_utils.hexstr_to_bytes) is type(len)
    assert c_utils.to_bytes.__module__ == "faster_hexbytes._utils"
    assert c_utils._fast_paths_enabled()


def message_of(function: Any, *args: Any, **kwargs: Any) -> str:
    with pytest.raises(TypeError) as raised:
        function(*args, **kwargs)
    return str(raised.value)


def test_to_bytes_call_forms() -> None:
    """
    Pin the accepted call forms, and the wording of the errors for the others.

    The wording is what the mypyc-compiled functions raised.
    """
    for function, name in (
        (c_utils.to_bytes, "val"),
        (c_utils.hexstr_to_bytes, "hexstr"),
    ):
        called = f"{function.__name__}()"
        assert function("0x0a") == b"\n"
        assert function(**{name: "0x0a"}) == b"\n"
        assert message_of(function) == (
            f"{called} missing required argument '{name}' (pos 1)"
        )
        assert message_of(function, other="0x0a") == (
            f"{called} missing required argument '{name}' (pos 1)"
        )
        assert message_of(function, "0x0a", "0x0b") == (
            f"{called} takes at most 1 argument (2 given)"
        )
        assert message_of(function, "0x0a", **{name: "0x0b"}) == (
            f"{called} takes at most 1 argument (2 given)"
        )
        assert message_of(function, **{name: "0x0a", "other": 1}) == (
            f"{called} takes at most 1 keyword argument (2 given)"
        )
    for val, shown in (
        (5, "int"),
        (None, "None"),
        (b"ab", "bytes"),
        ((1, "a"), "tuple[int, str]"),
        (Token(), f"{__name__}.Token"),
    ):
        assert message_of(c_utils.hexstr_to_bytes, val) == (
            f"str object expected; got {shown}"
        )


def test_invalid_hex_raises_what_unhexlify_raises(
    monkeypatch: pytest.MonkeyPatch,
) -> None:
    """
    The functions decode hex themselves and do not call ``binascii.unhexlify``.

    A character that is not a hex digit still raises that function's error.
    """
    with pytest.raises(binascii.Error) as wanted:
        binascii.unhexlify(b"zz")
    for text in ("zz", "0xzz", "0x" + "ab" * 40 + "g0", StrSubclass("0xzz")):
        for function in (c_utils.to_bytes, c_utils.hexstr_to_bytes, HexBytes):
            with pytest.raises(binascii.Error) as raised:
                function(text)
            assert type(raised.value) is binascii.Error
            assert raised.value.args == wanted.value.args

    assert not hasattr(c_utils, "unhexlify")
    monkeypatch.setattr(binascii, "unhexlify", lambda data: b"replaced")
    for text in ("0x0a0b", StrSubclass("0x0a0b")):
        assert c_utils.to_bytes(text) == b"\n\x0b"
        assert c_utils.hexstr_to_bytes(text) == b"\n\x0b"
        assert HexBytes(text) == b"\n\x0b"


def test_traceback_entries_point_into_the_c_sources() -> None:
    """
    Which functions an error names is compared with the Python reference in
    ``test_reference_equivalence.py``; this is about what an entry holds.
    """
    modules = {
        "faster_hexbytes/_utils.c": "faster_hexbytes._utils",
        "faster_hexbytes/_hexbytes.c": "faster_hexbytes._hexbytes",
    }
    repo = Path(__file__).parents[2]
    calls: List[Any] = [
        (c_utils.to_bytes, -1),
        (c_utils.to_bytes, 1.5),
        (c_utils.to_bytes, "0xzz"),
        (c_utils.to_bytes, "0x\u0661"),
        (c_utils.to_bytes, StrSubclass("0xzz")),
        (c_utils.hexstr_to_bytes, 5),
        (HexBytes, "0xzz"),
        (HexBytes.__new__, Sub, -1),
        (operator.getitem, HexBytes(b"ab"), 5),
        (operator.getitem, Sub(b"ab"), "key"),
        (repr, SubWithBrokenHex(b"ab")),
        (operator.methodcaller("to_0x_hex"), SubWithBrokenHex(b"ab")),
    ]
    for number, (function, *args) in enumerate(calls):
        with pytest.raises(Exception) as raised:
            function(*args)
        seen = 0
        tb = raised.value.__traceback__
        while tb is not None:
            code = tb.tb_frame.f_code
            if code.co_filename in modules:
                seen += 1
                assert tb.tb_frame.f_globals["__name__"] == modules[code.co_filename]
                assert tb.tb_lineno == code.co_firstlineno > 0
                source = repo / code.co_filename
                if source.is_file():
                    # the line is the one in the C source that noticed the error
                    line = source.read_text().splitlines()[tb.tb_lineno - 1]
                    assert (
                        f'("{code.co_name}");' in line or "_FAIL(function);" in line
                    ), (number, tb.tb_lineno, line)
            tb = tb.tb_next
        assert seen, number
        text = "".join(traceback.format_exception(raised.value))
        assert f'File "{code_file(raised.value)}", line ' in text, number


def code_file(exc: BaseException) -> str:
    """
    The file named by the innermost traceback entry of ``exc``.
    """
    tb = exc.__traceback__
    assert tb is not None
    while tb.tb_next is not None:
        tb = tb.tb_next
    return tb.tb_frame.f_code.co_filename


FIRST_ERRORS_IN_THREADS = """
import threading
import traceback

from faster_hexbytes import HexBytes
from faster_hexbytes._utils import to_bytes

THREADS = 8
start = threading.Barrier(THREADS)
seen = []


def names(function, *args):
    try:
        function(*args)
    except Exception as exc:
        return [
            entry.name
            for entry in traceback.extract_tb(exc.__traceback__)
            if entry.filename.startswith("faster_hexbytes/")
        ]


def work():
    start.wait()
    for _ in range(50):
        seen.append(
            [
                names(to_bytes, -1),
                names(to_bytes, "0xzz"),
                names(HexBytes, 1.5),
                names(HexBytes(b"ab").__getitem__, 5),
            ]
        )


workers = [threading.Thread(target=work) for _ in range(THREADS)]
for worker in workers:
    worker.start()
for worker in workers:
    worker.join()
want = [
    ["to_bytes"],
    ["to_bytes", "hexstr_to_bytes"],
    ["__new__", "to_bytes"],
    ["__getitem__"],
]
assert seen == [want] * (THREADS * 50), [got for got in seen if got != want][:3]
"""


def test_first_errors_raised_in_several_threads_at_once() -> None:
    """
    Each place in the C code that reports an error keeps its traceback entry
    after the first time. Here the first time happens in several threads at once,
    in a fresh interpreter so that no place has reported anything yet.
    """
    completed = subprocess.run(
        [sys.executable, "-c", FIRST_ERRORS_IN_THREADS],
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    assert completed.returncode == 0, completed.stdout


def run_reference_suite(prelude: str = "", **environment: str) -> None:
    """
    Run the comparison against the Python reference again, in a fresh interpreter.
    """
    code = prelude + "import sys, pytest\nsys.exit(pytest.main(sys.argv[1:]))\n"
    completed = subprocess.run(
        [
            sys.executable,
            "-c",
            code,
            str(REFERENCE_SUITE),
            "-q",
            "-p",
            "no:cacheprovider",
        ],
        env={**os.environ, **environment},
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        text=True,
    )
    assert completed.returncode == 0, completed.stdout


def test_reference_suite_passes_with_the_fast_paths_switched_off() -> None:
    run_reference_suite(FASTER_HEXBYTES_DISABLE_FASTPATH="1")


EXHAUST_VERSION_TAGS = """
import sys
from faster_hexbytes import HexBytes

for _ in range(1200):
    HexBytes.scratch = None  # every change to the class retires its version tag
    del HexBytes.scratch
    HexBytes(b"")  # and the next call asks for a new one
try:
    from _testcapi import type_get_version
except ImportError:
    pass
else:
    if sys.version_info >= (3, 13):
        assert type_get_version(HexBytes) == 0, "the class still has a version tag"
"""


def test_reference_suite_passes_once_the_class_is_out_of_version_tags() -> None:
    # CPython 3.13+ stops handing out version tags to a class that has been
    # modified 1000 times; the "class is unmodified" checks then run on every call
    run_reference_suite(EXHAUST_VERSION_TAGS)


def exact_instances() -> List[Any]:
    hb = HexBytes("0x" + "ab" * 32)
    return [
        hb,
        HexBytes(""),
        HexBytes(b"abc"),
        HexBytes(bytearray(b"abc")),
        HexBytes(memoryview(b"abc")),
        HexBytes(True),
        HexBytes(5),
        HexBytes(2**300),
        HexBytes(val=b"abc"),
        HexBytes.__new__(HexBytes, b"abc"),
        bytes.__new__(HexBytes, b"abc"),
        hb[1:5],
        hb[::2],
        hb[:],
        pickle.loads(pickle.dumps(hb)),
        copy.copy(hb),
        copy.deepcopy(hb),
    ]


def test_exact_instances_start_outside_the_garbage_collector() -> None:
    for position, obj in enumerate(exact_instances()):
        assert type(obj) is HexBytes, position
        # free-threaded builds keep them tracked: untracking measured slower there
        assert gc.is_tracked(obj) is FREE_THREADED, position


ORDINARY_USES: List[Callable[[Any], Any]] = [
    repr,
    hash,
    len,
    bytes,
    HexBytes,
    Sub,
    copy.copy,
    pickle.dumps,
    lambda hb: hb.to_0x_hex(),
    lambda hb: hb.hex(),
    lambda hb: hb[0],
    lambda hb: hb[1:],
    lambda hb: hb == b"",
    lambda hb: hb.__class__,
    lambda hb: hb.__reduce__(),
    lambda hb: getattr(hb, "missing", None),
    lambda hb: hasattr(hb, "missing"),
]


def test_ordinary_use_keeps_an_instance_untracked() -> None:
    hb = HexBytes("0x" + "ab" * 32)
    for use in ORDINARY_USES:
        use(hb)
    assert gc.is_tracked(hb) is FREE_THREADED


def test_subclass_instances_are_always_tracked() -> None:
    sub = Sub("0x" + "ab" * 32)
    for obj in (sub, Sub(b"abc"), Sub(5), sub[1:5], sub[:], copy.copy(sub)):
        assert type(obj) is Sub
        assert gc.is_tracked(obj)


def dict_descriptor() -> Any:
    """
    Return the ``__dict__`` descriptor that instances of ``HexBytes`` go through.
    """
    return next(
        vars(cls)["__dict__"] for cls in HexBytes.__mro__ if "__dict__" in vars(cls)
    )


ATTRIBUTE_USES: List[Callable[[Any], Any]] = [
    lambda hb: setattr(hb, "tag", 1),
    lambda hb: hb.__setattr__("tag", 1),
    lambda hb: HexBytes.__setattr__(hb, "tag", 1),
    lambda hb: hb.__dict__,
    lambda hb: vars(hb),
    lambda hb: dir(hb),
    lambda hb: setattr(hb, "__dict__", {}),
    lambda hb: setattr(hb, "__class__", Sub),
    # the same descriptor, reached without going through HexBytes.__setattr__
    lambda hb: object.__setattr__(hb, "__dict__", {}),
    lambda hb: dict_descriptor().__set__(hb, {}),
    lambda hb: dict_descriptor().__get__(hb),
]


@pytest.mark.parametrize("use", ATTRIBUTE_USES)
def test_first_attribute_use_hands_the_instance_to_the_collector(
    use: Callable[[Any], Any]
) -> None:
    hb = HexBytes(b"abc")
    use(hb)
    assert gc.is_tracked(hb)


CYCLES: List[Callable[[Any, Token], Any]] = [
    lambda hb, token: setattr(hb, "cycle", (hb, token)),
    lambda hb, token: hb.__setattr__("cycle", (hb, token)),
    lambda hb, token: hb.__dict__.update(cycle=(hb, token)),
    lambda hb, token: vars(hb).update(cycle=(hb, token)),
    lambda hb, token: setattr(hb, "__dict__", {"cycle": (hb, token)}),
    lambda hb, token: object.__setattr__(hb, "__dict__", {"cycle": (hb, token)}),
    lambda hb, token: dict_descriptor().__set__(hb, {"cycle": (hb, token)}),
]


@pytest.mark.parametrize("tie", CYCLES)
@pytest.mark.parametrize("cls", [HexBytes, Sub])
def test_reference_cycles_through_an_instance_are_collected(
    cls: Any, tie: Callable[[Any, Token], Any]
) -> None:
    hb = cls(b"abc")
    token = Token()
    alive = weakref.ref(token)
    tie(hb, token)
    del hb, token
    gc.collect()
    assert alive() is None


@pytest.mark.skipif(FREE_THREADED, reason="instances are always tracked there")
def test_object_setattr_does_not_reach_the_tracking_hook() -> None:
    """
    Pin the documented gap in the untracking scheme.

    ``object.__setattr__`` writes the attribute without passing through
    ``HexBytes.__setattr__``, so an instance that gets its first attribute that way
    stays untracked, and a reference cycle through it would never be collected.
    See the comment above ``hb_setattr`` in ``_hexbytes.c`` for why this is left
    open.
    """
    hb = HexBytes(b"abc")
    object.__setattr__(hb, "tag", 1)
    assert hb.tag == 1  # type: ignore[attr-defined]
    assert not gc.is_tracked(hb)
    hb.other = 2  # type: ignore[attr-defined]
    assert gc.is_tracked(hb)


def leave_dirty_blocks(length: int) -> None:
    """
    Stock the allocator's free lists with memory that instances just used.

    Objects of a similar size created next are then built on blocks in which no
    byte is zero and the cached hash is set, so that a field the constructor
    forgets to write keeps a stale value and shows.
    """
    used = [HexBytes(b"\xff" * (length + extra)) for extra in range(1, 18)] * 3
    for obj in used:
        hash(obj)


def buffer_with_terminator(obj: bytes) -> bytes:
    """
    Read ``obj`` the way C code does: its bytes and the one after the last.
    """
    ctypes = pytest.importorskip("ctypes")
    data: bytes = ctypes.string_at(id(obj) + bytes.__basicsize__ - 1, len(obj) + 1)
    return data


BUILDERS: List[Callable[[Any, bytes], Any]] = [
    lambda cls, raw: (cls(raw), raw),
    lambda cls, raw: (cls("0x" + raw.hex()), raw),
    lambda cls, raw: (cls("f" + raw.hex()), b"\x0f" + raw),
    lambda cls, raw: (cls(bytearray(raw)), raw),
    lambda cls, raw: (cls(memoryview(raw)), raw),
    lambda cls, raw: (cls(int.from_bytes(b"\x01" + raw, "big")), b"\x01" + raw),
    lambda cls, raw: (cls(hexbytes.HexBytes(raw)), raw),
    lambda cls, raw: (cls(raw + b"tail")[: len(raw)], raw),
    lambda cls, raw: (cls(raw + raw)[::2], (raw + raw)[::2]),
    lambda cls, raw: (bytes.__new__(cls, raw), raw),
    lambda cls, raw: (HexBytes.__new__(cls, raw), raw),
    lambda cls, raw: (copy.copy(cls(raw)), raw),
]


@pytest.mark.parametrize("cls", [HexBytes, Sub, SubWithInit])
def test_new_objects_are_complete_bytes_objects(cls: Any) -> None:
    assert buffer_with_terminator(b"abc") == b"abc\x00"
    for length in range(70):
        for hash_first in (False, True):
            for number, build in enumerate(BUILDERS):
                raw = bytes(range(1, length + 1))
                if hash_first:
                    hash(raw)  # bytes carry their hash; a copy may take it along
                leave_dirty_blocks(length)
                obj, expected = build(cls, raw)
                where = (number, length, hash_first)
                assert type(obj) is cls, where
                assert obj == expected, where
                assert hash(obj) == hash(expected), where
                assert buffer_with_terminator(obj) == expected + b"\x00", where


def blocks_gained(function: Any, *args: Any) -> int:
    """
    Memory blocks that 200 calls of ``function(*args)`` leave allocated.

    The smallest figure of a few rounds: the first calls also pay for caches that
    fill up once, while a leak costs every round the same.
    """

    def attempt() -> None:
        try:
            function(*args)
        except Exception:
            pass

    rounds = []
    while len(rounds) < 4 and (not rounds or rounds[-1] >= 20):
        before = sys.getallocatedblocks()
        for _ in range(200):
            attempt()
        rounds.append(sys.getallocatedblocks() - before)
    return min(rounds)


@pytest.mark.skipif(
    FREE_THREADED, reason="freed memory is handed back with a delay on these builds"
)
def test_repeated_calls_do_not_grow_the_heap() -> None:
    # reference counts of arguments, instances and classes are checked below; this
    # is for what none of them sees: a temporary object that is never released
    raw = b"\x01" * 40
    released = memoryview(raw)
    released.release()
    values: List[Any] = [
        "0x" + "ab" * 40,
        "ab" * 40 + "zz",
        "abc" * 31,
        "0x" + "ab" * 20 + "\u0661",
        raw,
        bytearray(raw),
        memoryview(raw),
        memoryview(bytearray(raw))[::2],
        released,
        True,
        7,
        2**70,
        2**300,
        2**600,
        -1,
        HexBytes(raw),
        Sub(raw),
        hexbytes.HexBytes(raw),
        # types the direct converters leave to the original route
        StrSubclass("0x" + "ab" * 40),
        IntSubclass(2**70),
        BytearraySubclass(raw),
    ]
    classes = (HexBytes, Sub, SubWithInit, SubWithHex, SubWithBrokenHex)
    classes += (SubWithForeignNew, SubWithDel)
    calls: List[Any] = [(lambda val: HexBytes(val=val), raw), (HexBytes,)]
    calls += [(HexBytes, raw, raw), (HexBytes.__new__, HexBytes)]
    calls += [(HexBytes.__new__, bytes, value) for value in values]
    calls += [(c_utils.to_bytes, value) for value in values + [-(2**70), 1.5]]
    calls += [(c_utils.hexstr_to_bytes, value) for value in values]
    calls += [(c_utils.to_bytes,), (lambda val: c_utils.to_bytes(val=val), raw)]
    for cls in classes:
        calls += [(cls, value) for value in values]
        calls += [(HexBytes.__new__, cls, value) for value in values]
        obj = bytes.__new__(cls, raw)
        calls += [(operator.getitem, obj, key) for key in (0, 99, slice(1, 9), "key")]
        calls += [(operator.getitem, obj, slice(None, None, -3))]
        calls += [(use, obj) for use in (repr, copy.copy, pickle.dumps, vars)]
        calls += [(operator.methodcaller("to_0x_hex"), obj)]
        calls += [(operator.methodcaller("__reduce__"), obj)]
        calls += [(setattr, obj, "tag", 1), (delattr, obj, "tag")]
    for number, (function, *args) in enumerate(calls):
        assert blocks_gained(function, *args) < 100, (number, function, args[:1])


def calls_leave_refcount_alone(target: Any, function: Any, *args: Any) -> bool:
    """
    Whether calling ``function(*args)`` repeatedly leaves ``target``'s count as is.
    """

    def attempt() -> None:
        try:
            function(*args)
        except Exception:
            pass

    attempt()  # whatever is created once and kept (caches, a __dict__) happens here
    before = sys.getrefcount(target)
    for _ in range(40):
        attempt()
    return sys.getrefcount(target) == before


def test_arguments_are_not_leaked() -> None:
    hb = HexBytes(b"\x01" * 40)
    arguments = [
        "0x" + "ab" * 40,
        "ab" * 40 + "zz",
        "abc" * 31,
        "0x" + "ab" * 20 + "\u0661",
        b"\x01" * 40,
        bytearray(b"\x01" * 40),
        memoryview(b"\x01" * 40),
        2**62 + 1,
        2**70 + 1,
        2**300 + 1,
        2**600 + 1,
        -(2**20),
        -(2**70),
        1.5,
        hb,
        Sub(b"\x01" * 40),
        hexbytes.HexBytes(b"\x01" * 40),
    ]
    constructors: List[Any] = [
        (HexBytes,),
        (HexBytes.__new__, HexBytes),
        (HexBytes.__new__, bytes),
        (Sub,),
        (Sub.__new__, Sub),
        (SubWithDel,),
        (lambda val: HexBytes(val=val),),
        (c_utils.to_bytes,),
        (c_utils.hexstr_to_bytes,),
        (lambda val: c_utils.to_bytes(val=val),),
    ]
    for argument in arguments:
        for number, (function, *leading) in enumerate(constructors):
            assert calls_leave_refcount_alone(argument, function, *leading, argument), (
                number,
                type(argument),
            )


def test_instances_are_not_leaked() -> None:
    uses: List[Any] = [
        (operator.getitem, 0),
        (operator.getitem, slice(1, 5)),
        (operator.getitem, slice(None, None, -2)),
        (operator.getitem, 100),
        (operator.getitem, "key"),
        (repr,),
        (operator.methodcaller("to_0x_hex"),),
        (operator.methodcaller("__reduce__"),),
        (copy.copy,),
        (pickle.dumps,),
        (HexBytes,),
        (Sub,),
        (setattr, "tag", 1),
        (delattr, "tag"),
        (vars,),
    ]
    for obj in (HexBytes(b"\x01" * 40), Sub(b"\x01" * 40)):
        for number, (function, *rest) in enumerate(uses):
            assert calls_leave_refcount_alone(obj, function, obj, *rest), (
                number,
                type(obj),
            )


@pytest.mark.skipif(
    FREE_THREADED, reason="class reference counts are not exact on these builds"
)
def test_classes_are_not_leaked() -> None:
    # every instance owns a reference to its class: one that is taken and never
    # given back (or given back twice) shows up here
    hb, sub = HexBytes(b"\x01" * 40), Sub(b"\x01" * 40)
    for cls in (HexBytes, Sub):
        calls: List[Any] = [
            (cls, "0x" + "ab" * 40),
            (cls, "0x" + "ab" * 40 + "zz"),
            (cls, "abc"),
            (cls, b"\x01" * 40),
            (cls, bytearray(b"\x01" * 40)),
            (cls, 2**70),
            (cls, 2**600),
            (cls, -1),
            (cls, 1.5),
            (cls, hb),
            (cls, sub),
            (HexBytes.__new__, cls, b"\x01" * 40),
            (bytes.__new__, cls, b"\x01" * 40),
            (operator.getitem, hb, slice(1, 5)),
            (operator.getitem, sub, slice(1, 5)),
            (copy.copy, hb),
            (copy.copy, sub),
        ]
        for number, (function, *args) in enumerate(calls):
            assert calls_leave_refcount_alone(cls, function, *args), (number, cls)


def test_threads_can_share_the_class() -> None:
    raw = bytes(range(64))
    text = "0x" + raw.hex()
    shared = bytearray(raw)  # every worker converts this one object
    threads, rounds = 4, 300
    failures: List[BaseException] = []
    start = threading.Barrier(threads + 1)

    def work(seed: int) -> None:
        try:
            start.wait()
            for number in range(rounds):
                hb = HexBytes(text)
                assert type(hb) is HexBytes and hb == raw
                assert hb[number % 64] == raw[number % 64]
                piece = hb[seed : seed + 9]
                assert type(piece) is HexBytes and piece == raw[seed : seed + 9]
                assert hb.to_0x_hex() == text
                assert repr(hb) == f"HexBytes('{text}')"
                assert HexBytes(number + 2**70) == (number + 2**70).to_bytes(
                    9, "big"
                )
                assert c_utils.to_bytes(text) == raw
                assert c_utils.hexstr_to_bytes(text[2:]) == raw
                assert c_utils.to_bytes(number + 2**70) == HexBytes(number + 2**70)
                assert c_utils.to_bytes(shared) == raw
                assert c_utils.to_bytes(memoryview(shared)) == raw
                with pytest.raises(ValueError):
                    c_utils.to_bytes(text + "zz")
                assert type(Sub(hb)[::2]) is Sub
                hb.owner = seed  # type: ignore[attr-defined]
                assert hb.owner == seed  # type: ignore[attr-defined]
                assert pickle.loads(pickle.dumps(hb)) == raw
        except BaseException as exc:
            failures.append(exc)

    def modify_the_class() -> None:
        try:
            start.wait()
            for _ in range(rounds // 4):
                # unrelated to anything the workers use, but it makes every cached
                # "the class is unmodified" verdict stale
                HexBytes.scratch = None  # type: ignore[attr-defined]
                del HexBytes.scratch  # type: ignore[attr-defined]
                # a write (of the value already there) while the workers read it
                shared[0] = raw[0]
        except BaseException as exc:
            failures.append(exc)

    workers = [threading.Thread(target=work, args=(seed,)) for seed in range(threads)]
    workers.append(threading.Thread(target=modify_the_class))
    for worker in workers:
        worker.start()
    for worker in workers:
        worker.join()
    assert not failures, failures
    assert c_impl._fast_paths_enabled()
    assert c_utils._fast_paths_enabled()
