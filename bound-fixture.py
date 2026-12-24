"""Derived only from the independent oldbind.exe PE32 fixture."""
import pathlib
import struct
import sys

dest, mode=sys.argv[1:]
data=bytearray(pathlib.Path("oldbind.exe").read_bytes())
pe=struct.unpack_from("<I",data,0x3c)[0]; opt=pe+24
ns=struct.unpack_from("<H",data,pe+6)[0]
osz=struct.unpack_from("<H",data,pe+20)[0]
imp,size=struct.unpack_from("<II",data,opt+96+8)
iat,extent=struct.unpack_from("<II",data,opt+96+12*8)
assert imp==0x4000 and extent==44 and iat==0x40a4
sections=[]
for i in range(ns):
    h=opt+osz+i*40
    name,vs,va,rs,raw=struct.unpack_from("<8sIIII",data,h)
    sections.append((va,min(vs,rs),raw))
def fileoff(rva,n):
    for va,size,raw in sections:
        if rva>=va and rva+n<=va+size and raw+rva-va+n<=len(data):
            return raw+rva-va
    raise ValueError("fixture RVA outside initialized data")
descs=[fileoff(imp+i*20,20) for i in range(5)]
assert all(struct.unpack_from("<I",data,d+16)[0] for d in descs)
assert not any(data[fileoff(imp+100,20):fileoff(imp+100,20)+20])
def dword(at,val):
    struct.pack_into("<I",data,at,val)
def get(at):
    return struct.unpack_from("<I",data,at)[0]
if mode!="iat":
    # This is the header format of old PE images without IAT directory 12.
    # Import data itself stays untouched in the positive case.
    struct.pack_into("<II",data,opt+96+12*8,0,0)
if mode=="positive":pass
elif mode=="forwarder":dword(descs[0]+8,0)
elif mode=="ilt":dword(descs[0],0)
elif mode=="symbol":
    name=get(fileoff(get(descs[0]),4))
    at=fileoff(name+2,len(b"GetModuleHandleA\0"))
    assert data[at:at+len(b"GetModuleHandleA\0")]==b"GetModuleHandleA\0"
    data[at+len(b"GetModuleHandle")]=ord("Z")
elif mode=="overlap":dword(descs[3]+16,get(descs[2]+16))
elif mode=="terminator":dword(fileoff(get(descs[4]+16)+4,4),1)
elif mode=="iat":dword(opt+96+12*8+4,extent-4)
elif mode=="ordinal":dword(fileoff(get(descs[0]),4),0x80000001)
else:raise ValueError(mode)
pathlib.Path(dest).write_bytes(data)
