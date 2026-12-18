from typing import (
    Callable,
    SupportsIndex,
    Union,
    overload,
)

import hexbytes.main as hexbytes
from typing_extensions import (
    Self,
)

BytesLike = Union[bytes, str, bool, bytearray, int, memoryview]

class HexBytes(hexbytes.HexBytes):
    """
    Thin wrapper around the python built-in :class:`bytes` class.

    It has these changes:
        1. Accepts more initializing values: bool, bytearray, bytes, (non-negative) int,
           str, and memoryview
        2. The representation at console (__repr__) is 0x-prefixed
        3. ``to_0x_hex`` returns a 0x-prefixed hex string
    """

    def __new__(cls, val: BytesLike) -> Self: ...
    @overload
    def __getitem__(self, key: SupportsIndex) -> int: ...
    @overload
    def __getitem__(self, key: slice) -> Self: ...
    def __repr__(self) -> str: ...
    def to_0x_hex(self) -> str:
        """
        Convert the bytes to a 0x-prefixed hex string
        """
    def __reduce__(
        self,
    ) -> tuple[Callable[..., bytes], tuple[type[HexBytes], bytes]]: ...

def _fast_paths_enabled() -> bool: ...
