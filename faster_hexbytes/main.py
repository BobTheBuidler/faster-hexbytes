from typing import (
    Union,
)

# The class is implemented in C: see faster_hexbytes/_hexbytes.c, with its
# signatures in faster_hexbytes/_hexbytes.pyi.
from faster_hexbytes._hexbytes import (
    HexBytes,
)
from faster_hexbytes._utils import (
    to_bytes,
)

BytesLike = Union[bytes, str, bool, bytearray, int, memoryview]

__all__ = ["BytesLike", "HexBytes", "to_bytes"]
