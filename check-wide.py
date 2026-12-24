"""Host-only original PE capacity witness; no external executable input."""
import pathlib
import struct
import subprocess
import tempfile
import sys
wide_runner=sys.argv[1] if len(sys.argv)>1 else "./w32wide"

def run(runner,path,rc,expected):
    r=subprocess.run([runner,str(path)],capture_output=True,text=True,timeout=5)
    assert r.returncode==rc,r
    assert expected in r.stdout+r.stderr,r

image=pathlib.Path("wide.exe").read_bytes()
assert len(image)>300_000 and len(image)<524288
pe,=struct.unpack_from("<I",image,60)
opt=pe+24
size,=struct.unpack_from("<H",image,pe+20)
num,=struct.unpack_from("<H",image,pe+6)
entry,=struct.unpack_from("<I",image,opt+16)
base,=struct.unpack_from("<I",image,opt+28)
sections={}
for i in range(num):
    off=opt+size+i*40
    name=image[off:off+8].rstrip(b"\0").decode("ascii")
    virtual,rva,raw,fileoff=struct.unpack_from("<4I",image,off+8)
    sections[name]=(off,virtual,rva,raw,fileoff)
text=sections[".text"]
data=sections[".data"]
bss=sections[".bss"]
assert entry-text[2]>=65536 and data[1]>=300000 and bss[1]>=90000
assert sections[".idata"][2]>327680 and sum(x[1] for x in sections.values())<524288
run(wide_runner,"arith.exe",37,"ExitProcess(37)")
run(wide_runner,"arith2.exe",67,"ExitProcess(67)")
run(wide_runner,"wide.exe",93,f"{sum(x[1] or x[3] for x in sections.values())} mapped bytes")
run("./w32","wide.exe",126,"file size outside prototype limit")
run(wide_runner,"widebss.exe",126,"section storage limit exceeded")
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"synthetic.exe"
    def variant(off,value,rc,expected):
        p.write_bytes(image[:off]+value+image[off+len(value):])
        run(wide_runner,p,rc,expected)
    p.write_bytes(image+b"\0"*(524289-len(image)))
    run(wide_runner,p,126,"file size outside prototype limit")
    p.write_bytes(image[:-1])
    run(wide_runner,p,126,"invalid section range or permissions")
    # Own synthetic file, defensive admission and guest-memory boundaries.
    flags,=struct.unpack_from("<I",image,data[0]+36)
    variant(data[0]+36,struct.pack("<I",flags|0x20000000),126,"invalid section range or permissions")
    variant(data[0]+12,struct.pack("<I",text[2]),126,"overlapping sections")
    variant(opt+16,struct.pack("<I",data[2]+65536),126,"entry point isn't backed by executable bytes")
    entry_raw=text[4]+entry-text[2]
    assert image[entry_raw]==0xa1
    # The entry's ordinary dword read must not cross its section's end,
    # even though the backing allocation may contain other readable sections.
    variant(entry_raw+1,struct.pack("<I",base+data[2]+data[1]-2),127,"data access outside mapped permissions")
print("11 host-only wide tests passed; actual PE entry/data/BSS/IAT above 64KiB; native profile rejects the same large file")
