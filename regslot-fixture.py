"""Construct the original register-import fixture metadata variants.

GNU PE ld marks its .idata output read-only regardless of original input
flags. These two original fixtures need a writable, non-executable data
section so that their own simulated IAT mutations reach the revalidation
test instead of merely failing an ordinary guest memory permission check.
"""
from pathlib import Path
import struct
import sys

p = Path(sys.argv[1])
assert p.name in ("regstale.exe", "regswap.exe", "regbound.exe")
b = bytearray(p.read_bytes())
pe, = struct.unpack_from("<I", b, 0x3c)
assert b[:2] == b"MZ" and b[pe:pe+4] == b"PE\0\0"
machine, count = struct.unpack_from("<HH", b, pe+4)
assert machine == 0x14c and 0 < count <= 8
opt, = struct.unpack_from("<H", b, pe+20)
if p.name == "regbound.exe":
    # Just as with a genuine older bound image, directory 12 may be absent;
    # the independently formed descriptors and name thunks remain intact.
    assert opt >= 96+13*8
    iat, extent = struct.unpack_from("<II", b, pe+24+96+12*8)
    assert iat and extent
    struct.pack_into("<II", b, pe+24+96+12*8, 0, 0)
    p.write_bytes(b)
    sys.exit(0)
table = pe+24+opt
assert table + 40*count <= len(b)
matches = []
for i in range(count):
    section = table + 40*i
    if b[section:section+8].rstrip(b"\0") == b".idata":
        flags, = struct.unpack_from("<I", b, section+36)
        assert flags == 0x40000040  # loaded, readable, initialized data, no execute
        matches.append(section+36)
assert len(matches) == 1
struct.pack_into("<I", b, matches[0], 0xc0000040)  # writable data, still no execute
p.write_bytes(b)
