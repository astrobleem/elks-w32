"""Only creates negative cases of the original prefbase.exe fixture."""
import pathlib
import struct
import sys

src=pathlib.Path("prefbase.exe")
dest, mode=sys.argv[1:]
data=bytearray(src.read_bytes())
pe=struct.unpack_from("<I",data,0x3c)[0]
opt=pe+24
ns=struct.unpack_from("<H",data,pe+6)[0]
osz=struct.unpack_from("<H",data,pe+20)[0]
assert struct.unpack_from("<I",data,opt+28)[0]==0x600000
rva,size=struct.unpack_from("<II",data,opt+96+5*8)
assert size==28
for i in range(ns):
    at=opt+osz+i*40
    name,vs,va,rs,raw=struct.unpack_from("<8sIIII",data,at)
    if name.rstrip(b"\0")==b".reloc":
        assert va==rva and size<=min(vs,rs) and raw+size<=len(data)
        break
else:raise AssertionError("no relocation section")
assert struct.unpack_from("<II",data,raw)==(0x1000,16)
assert struct.unpack_from("<H",data,raw+8)[0]==0x3001
if mode=="type":
    struct.pack_into("<H",data,raw+8,0x1001)
elif mode=="block":
    struct.pack_into("<I",data,raw+4,15)
elif mode=="target":
    # Operand in the unused part of the otherwise valid code page.
    struct.pack_into("<H",data,raw+8,0x3fff)
elif mode=="stripped":
    flags=struct.unpack_from("<H",data,pe+22)[0]
    struct.pack_into("<H",data,pe+22,flags|1)
else:raise ValueError(mode)
pathlib.Path(dest).write_bytes(data)
