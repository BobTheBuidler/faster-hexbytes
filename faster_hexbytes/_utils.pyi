from typing import (
    Callable,
    Final,
    Union,
)

unhexlify: Final[Callable[..., bytes]]

def to_bytes(val: Union[bytes, str, bytearray, bool, int, memoryview]) -> bytes:
    """
    Equivalent to: `faster_eth_utils.hexstr_if_str(faster_eth_utils.to_bytes, val)` .

    Convert a hex string, integer, or bool, to a bytes representation.
    Alternatively, pass through bytes or bytearray as a bytes value.
    """

def hexstr_to_bytes(hexstr: str) -> bytes: ...
def _fast_paths_enabled() -> bool: ...
