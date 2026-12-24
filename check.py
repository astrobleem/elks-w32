"""Developer-only acceptance tests; neither runner needs Python."""
import pathlib
import struct
import subprocess
import tempfile


def run(img, rc, word):
    result = subprocess.run(
        ["./w32", str(img)], capture_output=True, text=True, timeout=5)
    assert result.returncode == rc, result
    assert word in result.stdout + result.stderr, result


src = pathlib.Path("arith.exe").read_bytes()
pe, = struct.unpack_from("<I", src, 60)
optional = pe + 24
nt_size, = struct.unpack_from("<H", src, pe + 20)
sections = optional + nt_size
text_at, = struct.unpack_from("<I", src, sections + 20)
api = src.index(b"ExitProcess\0")
run("arith.exe", 37, "ExitProcess(37)")
run("arith2.exe", 67, "ExitProcess(67)")
with tempfile.TemporaryDirectory() as d:
    p = pathlib.Path(d) / "test.exe"
    for length, reason in [
        (30, "not an MZ image"),
        (pe + 5, "missing PE signature"),
        (optional + 20, "invalid PE header size"),
        (len(src) - 1, "invalid section range"),
    ]:
        p.write_bytes(src[:length])
        run(p, 126, reason)

    def variant(off, value, rc, reason):
        p.write_bytes(src[:off] + value + src[off + len(value):])
        run(p, rc, reason)

    variant(pe + 4, bytes.fromhex("6486"), 126, "only i386 PE32 supported")
    variant(optional, bytes.fromhex("0b02"), 126, "not a PE32")
    variant(optional + 16, struct.pack("<I", 0x2000), 126, "entry point")
    variant(sections + 40 + 12, struct.pack("<I", 0x1000), 126, "overlapping sections")
    variant(api, b"exitProcess", 126, "unsupported import symbol")
    variant(text_at, b"\x90", 127, "instruction outside prototype subset")
    variant(text_at, b"\xeb\xfe", 127, "instruction budget exhausted")
# No graphical result is simulated by the host runner. Instead verify it
# accepts the two named imports, maps the arguments, and reports no backend.
run("msgbox.exe", 127, "MessageBoxA: Nano-X backend unavailable")
gui = pathlib.Path("msgbox.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p = pathlib.Path(d) / "gui.exe"
    p.write_bytes(gui.replace(b"MessageBoxA\0", b"MessageBoxW\0"))
    run(p, 126, "unsupported import symbol")
    p.write_bytes(gui.replace(b"USER32.DLL\0", b"OTHER2.DLL\0"))
    run(p, 126, "unsupported import DLL")
    p.write_bytes(gui.replace(b"Hello from a Win32 executable!", b"Hello from a Win32 executabl\x01!"))
    run(p, 127, "unsupported text")
run("window.exe",127,"CreateWindowExA: Nano-X backend unavailable")
window=pathlib.Path("window.exe").read_bytes()
wp,=struct.unpack_from("<I",window,60)
wo=wp+24
no,=struct.unpack_from("<H",window,wp+20)
st=wo+no
count,=struct.unpack_from("<H",window,wp+6)
data=None
for i in range(count):
    h=st+40*i
    if window[h:h+8].rstrip(b"\0")==b".data":
        data,=struct.unpack_from("<I",window,h+20)
assert data is not None
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"win.exe"
    p.write_bytes(window.replace(b"CreateWindowExA\0",b"CreateWindowExW\0"))
    run(p,126,"unsupported import symbol")
    p.write_bytes(window.replace(b"GDI32.DLL\0",b"XDI32.DLL\0"))
    run(p,126,"unsupported import DLL")
    p.write_bytes(window[:data]+struct.pack("<I",1)+window[data+4:])
    run(p,127,"unsupported WNDCLASSA")
    p.write_bytes(window[:data+4]+struct.pack("<I",0)+window[data+8:])
    run(p,127,"invalid window procedure")
print("22 host checks passed (all 17 previous plus five window admission checks)")
run("rally.exe",127,"CreateWindowExA: Nano-X backend unavailable")
rally=pathlib.Path("rally.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"rally.exe"
    for symbol, unknown in [(b"SetTimer\0",b"SetTimex\0"),
                            (b"FillRect\0",b"FillRecx\0"),
                            (b"CreateSolidBrush\0",b"CreateSolidBrusx\0")]:
        assert symbol in rally
        p.write_bytes(rally.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("26 host checks passed (all 22 previous plus four arcade admission checks)")
run("blit.exe",127,"CreateWindowExA: Nano-X backend unavailable")
blit=pathlib.Path("blit.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"blit.exe"
    for symbol, unknown in [(b"BitBlt\0",b"BitBlx\0"),
                            (b"CreateCompatibleDC\0",b"CreateCompatibleDX\0"),
                            (b"SelectObject\0",b"SelectObjecx\0")]:
        assert symbol in blit
        p.write_bytes(blit.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("30 host checks passed (all 26 previous plus four bitmap admission checks)")
run("geom.exe",127,"CreateWindowExA: Nano-X backend unavailable")
geom=pathlib.Path("geom.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"geom.exe"
    for symbol, unknown in [(b"CreatePen\0",b"CreatePex\0"),
                            (b"MoveToEx\0",b"MoveToXX\0"),
                            (b"LineTo\0",b"LineTx\0"),
                            (b"Rectangle\0",b"Rectanglx\0"),
                            (b"Ellipse\0",b"Ellipsx\0")]:
        assert symbol in geom
        p.write_bytes(geom.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("36 host checks passed (all 30 previous plus six geometry admission checks)")
run("text.exe",127,"CreateWindowExA: Nano-X backend unavailable")
txt=pathlib.Path("text.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"text.exe"
    for symbol, unknown in [(b"GetClientRect\0",b"GetClientRecx\0"),
                            (b"SetTextColor\0",b"SetTextColox\0"),
                            (b"SetBkColor\0",b"SetBkColox\0"),
                            (b"SetBkMode\0",b"SetBkModx\0"),
                            (b"ExtTextOutA\0",b"ExtTextOutW\0"),
                            (b"GetTextExtentPoint32A\0",b"GetTextExtentPoint32W\0"),
                            (b"GetTextMetricsA\0",b"GetTextMetricsW\0"),
                            (b"GetDeviceCaps\0",b"GetDeviceCapx\0")]:
        assert symbol in txt
        p.write_bytes(txt.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("45 host checks passed (all 36 previous plus nine text admission checks)")
run("poly.exe",127,"CreateWindowExA: Nano-X backend unavailable")
poly=pathlib.Path("poly.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"poly.exe"
    for symbol,unknown in [(b"Polygon\0",b"Polygox\0"),(b"Polyline\0",b"Polylinx\0")]:
        assert symbol in poly
        p.write_bytes(poly.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("48 host checks passed (all 45 previous plus three polygon admission checks)")
run("rop.exe",127,"CreateWindowExA: Nano-X backend unavailable")
rop=pathlib.Path("rop.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"rop.exe"
    for symbol,unknown in [(b"SetROP2\0",b"SetROPx\0"),(b"PatBlt\0",b"PatBlx\0")]:
        assert symbol in rop
        p.write_bytes(rop.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("51 host checks passed (all 48 previous plus three raster-op admission checks)")

run("dc.exe",127,"GetSystemMetrics: Nano-X backend unavailable")
dc=pathlib.Path("dc.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"dc.exe"
    for symbol,unknown in [(b"GetDC\0",b"GetDX\0"),(b"ReleaseDC\0",b"ReleaseDX\0"),
                           (b"GetSystemMetrics\0",b"GetSystemMetricx\0")]:
        assert symbol in dc
        p.write_bytes(dc.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("55 host checks passed (all 51 previous plus four common-DC admission checks)")
run("events.exe",127,"CreateWindowExA: Nano-X backend unavailable")
events=pathlib.Path("events.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"events.exe"
    for symbol,unknown in [(b"UpdateWindow\0",b"UpdateWindox\0"),
                           (b"TranslateMessage\0",b"TranslateMessagx\0")]:
        assert symbol in events
        p.write_bytes(events.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("58 host checks passed (all 55 previous plus three ordered-event admission checks)")
run("mono.exe",127,"CreateWindowExA: Nano-X backend unavailable")
mono=pathlib.Path("mono.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"mono.exe"
    assert b"CreateBitmap\0" in mono
    p.write_bytes(mono.replace(b"CreateBitmap\0",b"CreateBitmax\0"))
    run(p,126,"unsupported import symbol")
print("60 host checks passed (all 58 previous plus two monochrome admission checks)")
run("state.exe",127,"CreateWindowExA: Nano-X backend unavailable")
state=pathlib.Path("state.exe").read_bytes()
with tempfile.TemporaryDirectory() as d:
    p=pathlib.Path(d)/"state.exe"
    for symbol,unknown in [(b"IsIconic\0",b"IsIconix\0"),(b"SetCursor\0",b"SetCursox\0")]:
        assert symbol in state
        p.write_bytes(state.replace(symbol,unknown))
        run(p,126,"unsupported import symbol")
print("63 host checks passed (all 60 previous plus three window-state admission checks)")
run("close.exe",127,"CreateWindowExA: Nano-X backend unavailable")
print("64 host checks passed (all 63 previous plus system-close admission)")
