/*
 * W32 feasibility slice. PE32 is mapped into byte arrays, never executable
 * host memory. Only the small checked IA-32 subset below can run.
 * Format reference: https://learn.microsoft.com/en-us/windows/win32/debug/pe-format
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef uint8_t U8;
typedef uint16_t U16;
typedef uint32_t U32;

#ifdef W32_ELKS_WIDE
/* Separate wide ELKS experiment. Use only process-owned ordinary
 * far allocations, never interpret PE addresses as selectors or pointers. */
#if defined(W32_HOST_WIDE)
#error cannot mix host and ELKS storage models
#endif
#include <malloc.h>
#ifdef W32_NANOX
#define W32_WIDE_GUI 1
#include <sys/time.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <stdlib.h>
#endif
#define MAX_FILE 524288uL
#define STORE_SIZE 524288uL
#define WIDE_CHUNK 32768uL
#define WIDE_CHUNKS 24u
#elif defined(W32_HOST_WIDE)
/* Host-only feasibility slice. This does not change ELKS's segmented
 * user memory contract or permit native execution of the PE bytes. */
#if defined(W32_NANOX)
#error W32_HOST_WIDE is an ordinary host test, not the ELKS runner
#endif
#include <stdlib.h>
#include <limits.h>
#if UINT_MAX < 0xffffffffu
#error W32_HOST_WIDE needs at least 32-bit unsigned region offsets
#endif
#define MAX_FILE 524288uL
#define STORE_SIZE 524288uL
#else
#define MAX_FILE 131072uL
#define STORE_SIZE 28672u
#endif
#define MAX_SECTIONS 8
#define MAX_IMPORT_DIR 28672u
#define STACK_SIZE 2048u
#define STACK_BASE 0x80000000uL
#define SERVICE_TOKEN 0xffff0000uL
/* Keep the interpreted callback sentinel disjoint from the growing
 * abstract service-token namespace. Neither is a native address. */
#define CALLBACK_RETURN 0xfffff000uL
#define CREATE_BASE 0x90000000uL
#define BUDGET 500000uL
#define MAX_CALLBACKS 4
enum { API_EXIT, API_MESSAGE, API_MODULE, API_REGISTER, API_CREATE,
       API_SHOW, API_GETMESSAGE, API_DISPATCH, API_BEGINPAINT, API_ENDPAINT,
       API_TEXTOUT, API_INVALIDATE, API_DESTROY, API_DEFAULT, API_QUIT,
       API_SETTIMER, API_KILLTIMER, API_BRUSH, API_DELETEOBJECT, API_FILLRECT,
       API_MEMDC, API_BITMAP, API_SELECT, API_DELETEDC, API_BITBLT,
       API_PEN, API_STOCK, API_MOVETO, API_LINETO, API_RECT, API_ELLIPSE,
       API_CLIENTRECT, API_TEXTCOLOR, API_BKCOLOR, API_BKMODE, API_EXTTEXTOUT,
       API_TEXTSIZE, API_TEXTMETRICS, API_DEVCAPS,
       API_POLYGON, API_POLYLINE,
       API_ROP2, API_PATBLT,
       API_SETPIXEL, API_STRLEN, API_STRCMP, API_STRCPY, API_WSPRINTF,
       API_GETDC, API_RELEASEDC, API_SYSMETRICS, API_UPDATEWINDOW, API_TRANSLATE, API_CREATEBITMAP, API_ISICONIC, API_SETCURSOR,
#ifdef W32_WIDE_GUI
       API_COMMANDLINE, API_STARTUPINFO,
       API_LOCALALLOC, API_LOCALLOCK, API_LOCALUNLOCK, API_LOCALREALLOC, API_LOCALFREE, API_LASTERROR,
       API_LOADSTRING, API_LOADCURSOR, API_REGISTEREX, API_LOADACCEL, API_TRANSLATEACCEL,
       API_GETMENU, API_GETSUBMENU, API_ENABLEMENU, API_CHECKMENU,
       API_GETTEXT, API_SETTEXT, API_GETFOCUS, API_SETFOCUS, API_GETID, API_SENDMESSAGE,
       API_GLOBALALLOC, API_GLOBALLOCK, API_GLOBALUNLOCK, API_GLOBALFREE,
       API_DLGSETTEXT, API_DLGGETTEXT, API_DLGSENDMESSAGE,
       API_OLDTEXTSIZE, API_TEXTCHARSET,
       API_POSTMESSAGE, API_PEEKMESSAGE,
       API_SCREENTOCLIENT, API_CHILDFROMPOINT, API_LASTPOPUP, API_MOVEWINDOW, API_ENABLEWINDOW, API_TABTEXT, API_GETWINDOWLONG, API_SETWINDOWLONG, API_SETLASTERROR, API_LOCALTIME, API_LOPEN, API_LREAD, API_LCLOSE, API_LLSEEK,
#endif
       API_CHARNEXT, API_CHARPREV, API_STRCPYN, API_STRCMPI, API_STRCAT,
       API_FILETITLE, API_DATEFORMAT, API_TIMEFORMAT, API_LOCALEINFO,
       API_COUNT };
typedef char api_tokens_disjoint[(4uL*API_COUNT<CALLBACK_RETURN-SERVICE_TOKEN)?1:-1];
static struct api { const char *dll; const char *name; unsigned argc; U32 iat; } apis[API_COUNT] = {
    {"KERNEL32.DLL","ExitProcess",1,0},
#if !defined(W32_ELKS_WIDE) || defined(W32_WIDE_GUI)
    {"USER32.DLL","MessageBoxA",4,0},
    {"KERNEL32.DLL","GetModuleHandleA",1,0},
    {"USER32.DLL","RegisterClassA",1,0},
    {"USER32.DLL","CreateWindowExA",12,0},
    {"USER32.DLL","ShowWindow",2,0},
    {"USER32.DLL","GetMessageA",4,0},
    {"USER32.DLL","DispatchMessageA",1,0},
    {"USER32.DLL","BeginPaint",2,0},
    {"USER32.DLL","EndPaint",2,0},
    {"GDI32.DLL","TextOutA",5,0},
    {"USER32.DLL","InvalidateRect",3,0},
    {"USER32.DLL","DestroyWindow",1,0},
    {"USER32.DLL","DefWindowProcA",4,0},
    {"USER32.DLL","PostQuitMessage",1,0},
    {"USER32.DLL","SetTimer",4,0},
    {"USER32.DLL","KillTimer",2,0},
    {"GDI32.DLL","CreateSolidBrush",1,0},
    {"GDI32.DLL","DeleteObject",1,0},
    {"USER32.DLL","FillRect",3,0},
    {"GDI32.DLL","CreateCompatibleDC",1,0},
    {"GDI32.DLL","CreateCompatibleBitmap",3,0},
    {"GDI32.DLL","SelectObject",2,0},
    {"GDI32.DLL","DeleteDC",1,0},
    {"GDI32.DLL","BitBlt",9,0},
    {"GDI32.DLL","CreatePen",3,0},
    {"GDI32.DLL","GetStockObject",1,0},
    {"GDI32.DLL","MoveToEx",4,0},
    {"GDI32.DLL","LineTo",3,0},
    {"GDI32.DLL","Rectangle",5,0},
    {"GDI32.DLL","Ellipse",5,0},
    {"USER32.DLL","GetClientRect",2,0},
    {"GDI32.DLL","SetTextColor",2,0},
    {"GDI32.DLL","SetBkColor",2,0},
    {"GDI32.DLL","SetBkMode",2,0},
    {"GDI32.DLL","ExtTextOutA",8,0},
    {"GDI32.DLL","GetTextExtentPoint32A",4,0},
    {"GDI32.DLL","GetTextMetricsA",2,0},
    {"GDI32.DLL","GetDeviceCaps",2,0},
    {"GDI32.DLL","Polygon",3,0},
    {"GDI32.DLL","Polyline",3,0},
    {"GDI32.DLL","SetROP2",2,0},
    {"GDI32.DLL","PatBlt",6,0},
    {"GDI32.DLL","SetPixel",4,0},
    {"KERNEL32.DLL","lstrlenA",1,0},
    {"KERNEL32.DLL","lstrcmpA",2,0},
    {"KERNEL32.DLL","lstrcpyA",2,0},
    {"USER32.DLL","wsprintfA",2,0},
    {"USER32.DLL","GetDC",1,0},
    {"USER32.DLL","ReleaseDC",2,0},
    {"USER32.DLL","GetSystemMetrics",1,0},
    {"USER32.DLL","UpdateWindow",1,0},
    {"USER32.DLL","TranslateMessage",1,0},
    {"GDI32.DLL","CreateBitmap",5,0},
    {"USER32.DLL","IsIconic",1,0},
    {"USER32.DLL","SetCursor",1,0}
#ifdef W32_WIDE_GUI
    ,{"KERNEL32.DLL","GetCommandLineA",0,0},
    {"KERNEL32.DLL","GetStartupInfoA",1,0},
    {"KERNEL32.DLL","LocalAlloc",2,0},
    {"KERNEL32.DLL","LocalLock",1,0},
    {"KERNEL32.DLL","LocalUnlock",1,0},
    {"KERNEL32.DLL","LocalReAlloc",3,0},
    {"KERNEL32.DLL","LocalFree",1,0},
    {"KERNEL32.DLL","GetLastError",0,0},
    {"USER32.DLL","LoadStringA",4,0},
    {"USER32.DLL","LoadCursorA",2,0},
    {"USER32.DLL","RegisterClassExA",1,0},
    {"USER32.DLL","LoadAcceleratorsA",2,0},
    {"USER32.DLL","TranslateAcceleratorA",3,0},
    {"USER32.DLL","GetMenu",1,0},
    {"USER32.DLL","GetSubMenu",2,0},
    {"USER32.DLL","EnableMenuItem",3,0},
    {"USER32.DLL","CheckMenuItem",3,0},
    {"USER32.DLL","GetWindowTextA",3,0},
    {"USER32.DLL","SetWindowTextA",2,0},
    {"USER32.DLL","GetFocus",0,0},
    {"USER32.DLL","SetFocus",1,0},
    {"USER32.DLL","GetDlgCtrlID",1,0},
    {"USER32.DLL","SendMessageA",4,0},
    {"KERNEL32.DLL","GlobalAlloc",2,0},
    {"KERNEL32.DLL","GlobalLock",1,0},
    {"KERNEL32.DLL","GlobalUnlock",1,0},
    {"KERNEL32.DLL","GlobalFree",1,0},
    {"USER32.DLL","SetDlgItemTextA",3,0},
    {"USER32.DLL","GetDlgItemTextA",4,0},
    {"USER32.DLL","SendDlgItemMessageA",5,0},
    {"GDI32.DLL","GetTextExtentPointA",4,0},
    {"GDI32.DLL","GetTextCharset",1,0},
    {"USER32.DLL","PostMessageA",4,0},
    {"USER32.DLL","PeekMessageA",5,0},
    {"USER32.DLL","ScreenToClient",2,0},
    {"USER32.DLL","ChildWindowFromPoint",3,0},
    {"USER32.DLL","GetLastActivePopup",1,0},
    {"USER32.DLL","MoveWindow",6,0},
    {"USER32.DLL","EnableWindow",2,0},
    {"USER32.DLL","TabbedTextOutA",8,0},
    {"USER32.DLL","GetWindowLongA",2,0},
    {"USER32.DLL","SetWindowLongA",3,0},
    {"KERNEL32.DLL","SetLastError",1,0},
    {"KERNEL32.DLL","GetLocalTime",1,0},
    {"KERNEL32.DLL","_lopen",2,0},
    {"KERNEL32.DLL","_lread",3,0},
    {"KERNEL32.DLL","_lclose",1,0},
    {"KERNEL32.DLL","_llseek",3,0}
#endif
    ,{"USER32.DLL","CharNextA",1,0},
    {"USER32.DLL","CharPrevA",2,0},
    {"KERNEL32.DLL","lstrcpynA",3,0},
    {"KERNEL32.DLL","lstrcmpiA",2,0},
    {"KERNEL32.DLL","lstrcatA",2,0},
    {"COMDLG32.DLL","GetFileTitleA",3,0},
    {"KERNEL32.DLL","GetDateFormatA",6,0},
    {"KERNEL32.DLL","GetTimeFormatA",6,0},
    {"KERNEL32.DLL","GetLocaleInfoA",4,0}
#endif
};
#define P_EXEC 0x20000000uL
#define P_READ 0x40000000uL
#define P_WRITE 0x80000000uL

struct section {
    U32 rva, size, raw, offs, flags;
#ifdef W32_ELKS_WIDE
    unsigned first_chunk,nchunks;
#elif defined(W32_HOST_WIDE)
    U8 *data;
#else
    unsigned start;
#endif
};
static struct section sections[MAX_SECTIONS];
static unsigned nsec;
#ifdef W32_ELKS_WIDE
static U32 used,wide_total;
static U8 __far *wide_chunks[WIDE_CHUNKS];
static unsigned wide_count,wide_cleanup_ok=1;
static U8 wide_io[512];
#else
static unsigned used;
#ifndef W32_HOST_WIDE
static U8 store[STORE_SIZE];
#endif
#endif
static U8 stack[STACK_SIZE];
static void release_sections(void)
{
#ifdef W32_ELKS_WIDE
    unsigned freed=0,n=wide_count;
    while(wide_count) {
        U8 __far *ptr=wide_chunks[--wide_count];
        wide_chunks[wide_count]=0;
        if(fmemfree(ptr))wide_cleanup_ok=0;else ++freed;
    }
    printf("W32 WIDE FREE: %u/%u allocations, %lu requested bytes\n",freed,n,(unsigned long)wide_total);
#elif defined(W32_HOST_WIDE)
    unsigned i;
    for(i=0;i<MAX_SECTIONS;++i){free(sections[i].data);sections[i].data=0;}
#endif
}
static U32 image, image_size, entry_rva, file_size;
static U32 steps, last_pc, last_op;

static U16 r16(const U8 *p) { return (U16)(p[0] | (U16)p[1] << 8); }
static U32 r32(const U8 *p)
{
    return (U32)p[0] | (U32)p[1] << 8 | (U32)p[2] << 16 | (U32)p[3] << 24;
}
static void w32(U8 *p, U32 x)
{
    unsigned i;
    for (i = 0; i < 4; ++i, x >>= 8) p[i] = (U8)x;
}
static int in_range(U32 at, U32 size, U32 limit)
{
    return at <= limit && size <= limit - at;
}
static int overlaps(U32 a, U32 na, U32 b, U32 nb)
{
    return na && nb && (a <= b ? b - a < na : a - b < nb);
}
static int is_pow2(U32 n) { return n && !(n & (n - 1)); }
static int read_file(FILE *f, U32 at, U8 *out, unsigned n)
{
    return in_range(at, n, file_size) && !fseek(f, (long)at, SEEK_SET) &&
           fread(out, 1, n, f) == n;
}
#ifdef W32_ELKS_WIDE
#ifdef W32_WIDE_GUI
static U8 create_struct[48];
#define COMMAND_BASE 0x90000100uL
static U8 command_line[81];
static unsigned command_length;
static U32 resource_rva,resource_size,reloc_rva,reloc_size;
#include "wide-local-heap.h"
#include "wide-global-heap.h"
#endif
#include "wide-elks-storage.h"
#ifdef W32_WIDE_GUI
#include "wide-resource.h"
#include "wide-accel.h"
#include "wide-menu.h"
#include "wide-reloc.h"
#endif
#else
static U8 *section_bytes(U32 rva, unsigned n, U32 required, int initialized)
{
    unsigned i;
    for (i = 0; i < nsec; ++i) {
        struct section *s = &sections[i];
        U32 rel, limit = s->size;
        if (initialized && s->raw < limit) limit = s->raw;
        if (rva < s->rva || (s->flags & required) != required) continue;
        rel = rva - s->rva;
        if (in_range(rel,n,limit)) {
#ifdef W32_HOST_WIDE
            return s->data?s->data+(unsigned)rel:0;
#else
            return store+s->start+(unsigned)rel;
#endif
        }
    }
    return 0;
}
static U8 create_struct[48];
static U8 *guest_bytes(U32 addr, unsigned n, U32 access)
{
    if (addr >= STACK_BASE && in_range(addr - STACK_BASE, n, STACK_SIZE))
        return stack + (unsigned)(addr - STACK_BASE);
    if (addr >= CREATE_BASE && in_range(addr - CREATE_BASE,n,sizeof create_struct) &&
        access == P_READ) return create_struct + (unsigned)(addr - CREATE_BASE);
    if (addr >= image) return section_bytes(addr - image, n, access, 0);
    return 0;
}
static int name_is(U32 rva, const char *expected, int fold)
{
    unsigned i, n = (unsigned)strlen(expected) + 1;
    const U8 *p = section_bytes(rva, n, P_READ, 1);
    if (!p) return 0;
    for (i = 0; i < n; ++i) {
        U8 c = p[i];
        if (fold && c >= 'a' && c <= 'z') c = (U8)(c - 'a' + 'A');
        if (c != (U8)expected[i]) return 0;
    }
    return 1;
}
static const char *link_import(U32 at, U32 size, U32 iat, U32 iatsize)
{
    const U8 *desc, *lookup;
    U8 *slot, *slots[API_COUNT] = { 0 };
    U32 name, ilt, ft, offset;
    unsigned i,j,k,n=0, bytes = 0;
    if (size < 40 || size > MAX_IMPORT_DIR || iatsize < 8 ||
        iatsize > 64u * 4u || iatsize % 4u)
        return "bad import directory size";
    desc = section_bytes(at, (unsigned)size, P_READ, 1);
    if (!desc || !section_bytes(iat, (unsigned)iatsize, P_READ, 1))
        return "unmapped import directory";
    for (i = 0; i < 4 && 20u * (i + 1u) <= size; ++i, desc += 20) {
        for (j = 0; j < 20 && !desc[j]; ++j) ;
        if (j == 20) break;
        if (i == 3) return "too many import descriptors";
        ilt = r32(desc);
        if (r32(desc + 4) || r32(desc + 8)) return "bound imports not supported";
        ft = r32(desc + 16);
        if (ft < iat || (ft - iat) % 4u)
            return "incompatible import address table";
        for (offset = 0; offset <= API_COUNT * 4u; offset += 4) {
            if (!in_range(ft - iat, offset + 4, iatsize) ||
                !in_range(ilt, offset + 4, image_size))
                return "incompatible import address table";
            lookup = section_bytes(ilt + offset, 4, P_READ, 1);
            slot = section_bytes(ft + offset, 4, P_READ, 1);
            if (!lookup || !slot || overlaps(ilt+offset, 4, iat, iatsize) ||
                overlaps(at, 20u * (i + 2u), ft + offset, 4))
                return "unmapped or overlapping import tables";
            name = r32(lookup);
            if (r32(slot) != name) return "mismatched import tables";
            bytes += 4;
            if (!name) break;
            if (!section_bytes(name, 2, P_READ, 1)) return "bad import name";
            for (k = 0; k < API_COUNT; ++k) {
                if (name_is(r32(desc + 12), apis[k].dll, 1) &&
                    name_is(name+2, apis[k].name, 0)) break;
            }
            if (k == API_COUNT) {
                for (k = 0; k < API_COUNT; ++k)
                    if (name_is(r32(desc + 12), apis[k].dll, 1)) break;
                return k == API_COUNT ? "unsupported import DLL" : "unsupported import symbol";
            }
            if (slots[k] || n == API_COUNT) return "duplicate or excess import";
            for (j = 0; j < API_COUNT; ++j)
                if (slots[j] == slot) return "duplicate import address";
            slots[k] = slot;
            apis[k].iat = image + ft + offset;
            ++n;
        }
        if (offset > API_COUNT * 4u) return "missing thunk terminator";
    }
    if (!slots[API_EXIT] || bytes != iatsize || 20u * (i + 1u) > size ||
        overlaps(at, 20u * (i + 1u), iat, iatsize))
        return "required ExitProcess import or import terminator missing";
    for (k = 0; k < API_COUNT; ++k)
        if (slots[k]) w32(slots[k], SERVICE_TOKEN + 4u*k);
    return 0;
}
#endif
static const char *load_pe(FILE *f)
{
    U8 h[64], coff[24], opt[224], s[40];
    U32 pe, table, headers, align, falign, at = 0, size = 0, iat = 0, iatsize = 0;
    U16 flags, nopt, ndir;
    unsigned i,j;
#ifdef W32_ELKS_WIDE
    U32 mapped,pos;
#else
    unsigned mapped;
#endif
    long end;
    if (fseek(f, 0, SEEK_END) || (end = ftell(f)) < 0 ||
        (unsigned long)end > MAX_FILE) return "file size outside prototype limit";
    file_size = (U32)end;
    if (!read_file(f, 0, h, sizeof h) || r16(h) != 0x5a4d)
        return "not an MZ image";
    pe = r32(h + 60);
    if (pe < sizeof h || !read_file(f, pe, coff, sizeof coff) ||
        r32(coff) != 0x00004550uL) return "missing PE signature";
    if (r16(coff + 4) != 0x014c) return "only i386 PE32 supported";
    nsec = r16(coff + 6);
    nopt = r16(coff + 20);
    flags = r16(coff + 22);
    if ((flags & 0x2102) != 0x0102) return "only i386 executable images, not DLLs";
    if (!nsec || nsec > MAX_SECTIONS || nopt < 96 || nopt > sizeof opt ||
        !read_file(f, pe + sizeof coff, opt, nopt)) return "invalid PE header size";
    if (r16(opt) != 0x010b) return "not a PE32 optional header";
    entry_rva = r32(opt + 16);
    image = r32(opt + 28);
    align = r32(opt + 32);
    falign = r32(opt + 36);
    image_size = r32(opt + 56);
    headers = r32(opt + 60);
    if ((r16(opt + 68) != 3 && r16(opt + 68) != 2) || r32(opt + 88))
        return "only basic Windows console and GUI images supported";
    if (!image || (image & 0xffffuL) || !image_size ||
        !in_range(image, image_size, STACK_BASE) ||
        !is_pow2(align) || align < 4096uL ||
        !is_pow2(falign) || falign < 512u || falign > align ||
        (image_size & (align - 1)) || (headers & (falign - 1)))
        return "unsupported image addressing or alignment";
    if (r32(opt + 92) > 16uL) return "too many data directories";
    ndir = (U16)r32(opt + 92);
    if (nopt < 96u + 8u * ndir) return "truncated data directories";
    for (i = 0; i < ndir; ++i) {
        U32 rva = r32(opt + 96u + 8u * i), n = r32(opt + 100u + 8u * i);
        if (!rva && !n) continue;
        if (!rva || !n || !in_range(rva, n, image_size))
            return "invalid data directory range";
        if (i == 1) { at = rva; size = n; }
#ifdef W32_WIDE_GUI
        else if (i==2) {
            if(n>RESOURCE_LIMIT)return "resource directory size outside prototype limit";
            resource_rva=rva;resource_size=n;
        }
        else if(i==5) {
            if((flags&1u)||n>RELOC_LIMIT)return "inconsistent or oversized PE relocation directory";
            reloc_rva=rva;reloc_size=n;
        }
#endif
        else if (i == 12) { iat = rva; iatsize = n; }
        else return "unsupported data directory (e.g. TLS, relocation, CLR)";
    }
    table = pe + sizeof coff + nopt;
    if (headers > file_size || headers > image_size ||
        !in_range(table, nsec * sizeof s, headers)) return "section table outside headers";
    for (i = 0; i < nsec; ++i) {
        struct section *a = &sections[i];
        if (!read_file(f, table + i * sizeof s, s, sizeof s))
            return "unreadable section header";
        a->size = r32(s + 8);
        a->rva = r32(s + 12);
        a->raw = r32(s + 16);
        a->offs = r32(s + 20);
        a->flags = r32(s + 36);
        if (!a->size) a->size = a->raw;
        if (!a->size || a->rva < headers || (a->rva & (align - 1)) ||
            !in_range(a->rva, a->size, image_size) ||
            (a->flags & (P_EXEC | P_WRITE)) == (P_EXEC | P_WRITE) ||
            (a->raw && (a->offs < headers || (a->offs & (falign - 1)) ||
                (a->raw & (falign - 1)) || !in_range(a->offs, a->raw, file_size))))
            return "invalid section range or permissions";
        for (j = 0; j < i; ++j) {
            struct section *b = &sections[j];
            if (overlaps(a->rva, a->size, b->rva, b->size) ||
                overlaps(a->offs, a->raw, b->offs, b->raw))
                return "overlapping sections";
        }
        if (!in_range(used, a->size, STORE_SIZE)) return "section storage limit exceeded";
#ifdef W32_ELKS_WIDE
        if(!wide_alloc(a))return "far section allocation failed";
        used+=a->size;
        mapped=a->raw<a->size?a->raw:a->size;
        if(mapped&&(fseek(f,(long)a->offs,SEEK_SET)))return "unreadable section data";
        for(pos=0;pos<mapped;) {
            unsigned n=(unsigned)(mapped-pos>sizeof wide_io?sizeof wide_io:mapped-pos);
            if(fread(wide_io,1,n,f)!=n||!wide_exchange(a,pos,wide_io,n,1))
                return "unreadable section data";
            pos+=n;
        }
#else
#ifdef W32_HOST_WIDE
        a->data=(U8 *)calloc((unsigned)a->size,1);
        if(!a->data)return "section allocation failed";
#else
        a->start=used;
#endif
        used += (unsigned)a->size;
        mapped = (unsigned)(a->raw < a->size ? a->raw : a->size);
#ifdef W32_HOST_WIDE
        if(mapped&&!read_file(f,a->offs,a->data,mapped))return "unreadable section data";
#else
        if (mapped && !read_file(f, a->offs, store + a->start, mapped))
            return "unreadable section data";
#endif
#endif
    }
#ifdef W32_ELKS_WIDE
    if(!wide_contains(entry_rva,1,P_EXEC,1))
#else
    if (!section_bytes(entry_rva, 1, P_EXEC, 1))
#endif
        return "entry point isn't backed by executable bytes";
#ifdef W32_WIDE_GUI
    if(resource_size&&(!wide_contains(resource_rva,(unsigned)resource_size,P_READ,1)||
       wide_contains(resource_rva,(unsigned)resource_size,P_WRITE,1)))
        return "resource directory is not initialized read-only data";
    if(!validate_preferred_relocations())return "invalid preferred-base relocation metadata";
#endif
#ifdef W32_WIDE_GUI
    if (!at) return "required ExitProcess import missing";
#else
    if (!at || !iat) return "required ExitProcess import missing";
#endif
#ifdef W32_ELKS_WIDE
    printf("W32 WIDE ALLOC: %u owned allocations, %lu requested bytes\n",wide_count,(unsigned long)wide_total);
#endif
    return link_import(at, size, iat, iatsize);
}
static int fetch(U32 *pc, unsigned n, U32 *data)
{
#ifdef W32_ELKS_WIDE
    U8 p[4];
    if(*pc<image||n>sizeof p||!wide_image_read(*pc-image,p,n,P_EXEC,1))return 0;
#else
    const U8 *p = *pc >= image ? section_bytes(*pc - image, n, P_EXEC, 1) : 0;
    if (!p) return 0;
#endif
    *data = n == 1 ? p[0] : n == 2 ? r16(p) : r32(p);
    *pc += n;
    return 1;
}
static int push(U32 *sp, U32 value)
{
    if (*sp < STACK_BASE + 4 || *sp > STACK_BASE + STACK_SIZE) return 0;
    *sp -= 4;
    w32(stack + (unsigned)(*sp - STACK_BASE), value);
    return 1;
}
#if !defined(W32_ELKS_WIDE) || defined(W32_WIDE_GUI)
/* The boundary accepts bounded single-line printable ASCII, never host pointers.
 * A NULL title means "Error", as specified by MessageBoxA.
 */
#ifdef W32_WIDE_GUI
#define GUI_STORAGE U8 wire[256]
#define GUI_IN(addr,n) ((n)<=sizeof wire&&wide_guest_read((addr),wire,(n))?wire:0)
#define GUI_OUT(addr,n) ((n)<=sizeof wire&&wide_guest_writable((addr),(n))?wire:0)
#define GUI_COMMIT(addr,n) do { if((n)>sizeof wire||!wide_guest_write((addr),wire,(n)))return "invalid GUI output region"; } while(0)
#define CODE_CONTAINS(rva) wide_contains((rva),1,P_EXEC,1)
#else
#define GUI_STORAGE
#define GUI_IN(addr,n) guest_bytes((addr),(n),P_READ)
#define GUI_OUT(addr,n) guest_bytes((addr),(n),P_WRITE)
#define GUI_COMMIT(addr,n) ((void)0)
#define CODE_CONTAINS(rva) section_bytes((rva),1,P_EXEC,1)
#endif
#ifdef W32_WIDE_GUI
/* This profile accepts one image filename and no additional arguments.
   Present only its basename as a quoted ANSI argv[0], not a host pointer
   or host directory. The virtual string is never guest-writable. */
static int setup_command_line(const char *path)
{
    const char *name=path,*p;
    unsigned n=1;
    for(p=path;*p;++p)if(*p=='/'||*p=='\\')name=p+1;
    if(!*name)return 0;
    command_line[0]='"';
    while(*name) {
        unsigned c=(U8)*name++;
        if(c<32||c>126||c=='"'||n>=sizeof command_line-2u)return 0;
        command_line[n++]=(U8)c;
    }
    command_line[n++]='"';command_line[n++]=0;
    command_length=n;return 1;
}
#endif
static int guest_string(U32 addr, char *out, unsigned cap)
{
    unsigned i;
    if (addr < image) return 0;
    for (i = 0; i < cap; ++i) {
#ifdef W32_WIDE_GUI
        U8 c;
        if(!wide_contains(addr-image,i+1u,P_READ,0)||
           !wide_image_read(addr-image+i,&c,1,P_READ,0))return 0;
#else
        U8 *p = section_bytes(addr - image, i + 1u, P_READ, 0);
        U8 c;
        if (!p) return 0;
        c = p[i];
#endif
        if (!c) { out[i] = 0; return 1; }
        if (c < 32 || c > 126) return 0;
        out[i] = (char)c;
    }
    return 0;
}
/* Bounded ANSI utility strings may live in writable sections or on the
 * guest stack. Do not scan beyond any mapped region. */
static int guest_ansi(U32 addr,char *out,unsigned cap)
{
    unsigned i;
    for (i=0;i<cap;++i) {
#ifdef W32_WIDE_GUI
        U8 c;
        if(!wide_guest_contains(addr,i+1u,P_READ)||!wide_guest_read(addr+i,&c,1))return 0;
        out[i]=(char)c;
#else
        U8 *p=guest_bytes(addr,i+1u,P_READ);
        if (!p)return 0;
        out[i]=(char)p[i];
#endif
        if (!out[i])return 1;
    }
    return 0;
}
/* Bounded ASCII-only subset: no system code-page, locale collation or
 * native pointers. Prove every complete guest span before copying. */
#define ASCII_CAP 256u
static int ascii_span(U32 addr,unsigned n,U32 flags)
{
#ifdef W32_WIDE_GUI
    return wide_guest_contains(addr,n,flags);
#else
    return guest_bytes(addr,n,flags)!=0;
#endif
}
static int ascii_read(U32 addr,U8 *out,unsigned n)
{
#ifdef W32_WIDE_GUI
    return wide_guest_read(addr,out,n);
#else
    U8 *p=guest_bytes(addr,n,P_READ);
    if(!p)return 0;
    memcpy(out,p,n);return 1;
#endif
}
static int ascii_write(U32 addr,U8 *buf,unsigned n)
{
    if(!ascii_span(addr,n,P_WRITE))return 0;
#ifdef W32_WIDE_GUI
    return wide_guest_write(addr,buf,n);
#else
    memcpy(guest_bytes(addr,n,P_WRITE),buf,n);return 1;
#endif
}
/* Read at most limit bytes within a single validated guest region. A bounded
 * copy may stop at its prefix limit; full string callers require a NUL. */
static int ascii_scan(U32 addr,U8 *buf,unsigned limit,unsigned *len,unsigned *terminated)
{
    unsigned i;
    if(!limit||limit>ASCII_CAP)return 0;
    *terminated=0;
    for(i=0;i<limit;++i) {
        if(!ascii_span(addr,i+1u,P_READ)||!ascii_read(addr+i,buf+i,1)||buf[i]>127u)return 0;
        if(!buf[i]){*terminated=1;*len=i;return 1;}
    }
    *len=limit;return 1;
}
static int ascii_full(U32 addr,U8 *buf,unsigned *len)
{
    unsigned terminated;
    return ascii_scan(addr,buf,ASCII_CAP,len,&terminated)&&terminated;
}
static unsigned ascii_fold(unsigned ch)
{
    return ch>='A'&&ch<='Z'?ch+('a'-'A'):ch;
}
static const char *ascii_api(unsigned api,U32 *a,U32 *result)
{
    U8 left[ASCII_CAP],right[ASCII_CAP];
    unsigned n=0,m=0,limit,terminated,readn,i,x,y;
    *result=0;
    if(api==API_CHARNEXT||api==API_CHARPREV) {
        if(!ascii_full(a[0],left,&n))return "invalid bounded ASCII navigation string";
        if(api==API_CHARNEXT){*result=a[0]+(n?1u:0u);return 0;}
        if(a[1]<a[0]||a[1]-a[0]>n)return "CharPrevA outside bounded string";
        *result=a[1]==a[0]?a[0]:a[1]-1u;return 0;
    }
    if(api==API_STRCPYN) {
        if(!a[2]||a[2]>ASCII_CAP)return "unsupported lstrcpynA capacity";
        limit=(unsigned)a[2];
        if(!ascii_scan(a[1],left,limit>1u?limit-1u:1u,&n,&terminated))
            return "invalid lstrcpynA ASCII source";
        readn=n+terminated;
        if(n>=limit)n=limit-1u;
        if(!ascii_span(a[0],limit,P_WRITE)||overlaps(a[0],limit,a[1],readn))
            return "invalid lstrcpynA destination or overlap";
        left[n]=0;
        if(!ascii_write(a[0],left,n+1u))return "invalid lstrcpynA destination";
        *result=a[0];return 0;
    }
    if(!ascii_full(a[0],left,&n)||!ascii_full(a[1],right,&m))
        return "invalid bounded ASCII string";
    if(api==API_STRCMPI) {
        for(i=0;;++i) {
            x=ascii_fold(left[i]);y=ascii_fold(right[i]);
            if(x!=y){*result=x<y?0xffffffffuL:1u;return 0;}
            if(!x)return 0;
        }
    }
    if(api==API_STRCAT) {
        if(m>ASCII_CAP-1u-n||!ascii_span(a[0],n+m+1u,P_WRITE)||
           overlaps(a[0],n+m+1u,a[1],m+1u))return "invalid lstrcatA destination or overlap";
        if(!ascii_write(a[0]+n,right,m+1u))return "invalid lstrcatA destination";
        *result=a[0];return 0;
    }
    return "unsupported bounded ASCII API";
}
/* The local display-title convention always includes extensions. This only
 * examines an ASCII string; no filesystem, device/UNC paths, or shell lookup.
 * Keep the Win32 WORD capacity and signed short result semantics. */
static const char *file_title_api(U32 *a,U32 *result)
{
    U8 path[ASCII_CAP];
    unsigned n,base=0,i,c,required,capacity=(unsigned)(a[2]&0xffffuL);
    *result=0xffffffffuL;
    if(!ascii_full(a[0],path,&n))return "invalid bounded GetFileTitleA path";
    if(!n)return 0;
    if(n>=2&&path[1]==':') {
        c=ascii_fold(path[0]);
        if(c<'a'||c>'z')return 0;
        base=2;
    }
    /* A drive-relative name and single rooted separator are permitted.
       Doubled leading separators (UNC or device namespaces) are not. */
    if(base+1u<n&&(path[base]=='/'||path[base]=='\\')&&
       (path[base+1u]=='/'||path[base+1u]=='\\'))return 0;
    for(i=base;i<n;++i) {
        c=path[i];
        if(c=='/'||c=='\\'){base=i+1u;continue;}
        if(c<32u||c>126u||c=='<'||c=='>'||c==':'||c=='"'||
           c=='|'||c=='?'||c=='*')return 0;
    }
    if(base==n||path[n-1u]==' '||path[n-1u]=='.')return 0;
    required=n-base+1u;
    if(capacity<required){*result=required;return 0;}
    if(!ascii_span(a[1],required,P_WRITE)||overlaps(a[1],required,a[0],n+1u)||
       !ascii_write(a[1],path+base,required))
        return "invalid GetFileTitleA destination or overlap";
    *result=0;
    return 0;
}
#include "date-time.h"
static const char *datetime_fail(unsigned error)
{
#ifdef W32_WIDE_GUI
    local_last_error=error;
#else
    (void)error;
#endif
    return 0;
}
static const char *datetime_api(unsigned api,U32 *a,U32 *result)
{
    U8 wire[16],pattern[DATE_PATTERN_CAP],out[DATE_TEXT_CAP];
    struct date_fields f;
    unsigned n=0,terminated,required,flags;
    int is_time=api==API_TIMEFORMAT;
    *result=0;
    /* Only explicit English (US). No inferred user/system locale or clock. */
    if(a[0]!=0x0409u||!a[2]||a[5]>0x7fffffffuL)return datetime_fail(87);
    if(!ascii_span(a[2],16,P_READ)||!ascii_read(a[2],wire,16))
        return "invalid date/time SYSTEMTIME span";
    f.weekday=0;f.year=r16(wire);f.month=r16(wire+2);f.day=r16(wire+6);
    f.hour=r16(wire+8);f.minute=r16(wire+10);f.second=r16(wire+12);f.millis=r16(wire+14);
    if(is_time?!time_validate(&f):!date_validate(&f))return datetime_fail(87);
    if(a[3]) {
        if(a[1])return datetime_fail(1004);
        if(!ascii_scan(a[3],pattern,DATE_PATTERN_CAP,&n,&terminated))
            return "invalid bounded date/time pattern";
        if(!terminated)return datetime_fail(87);
    } else {
        /* Fixed guest convention. A default request for explicit en-US never
           consults an external configuration. LOCALE_NOUSEROVERRIDE may
           accompany the supported default-pattern flags. */
        if(a[1]&~(0x80000000uL|(is_time?15uL:3uL)))return datetime_fail(1004);
        flags=(unsigned)(a[1]&15uL);
        if(!is_time){
            if(flags==3u)return datetime_fail(1004);
            strcpy((char *)pattern,flags==2u?en_us_longdate:en_us_shortdate);
        } else if(!flags) {
            strcpy((char *)pattern,en_us_timeformat);
        } else {
            pattern[0]=(flags&8u)?'H':'h';n=1;
            if(!(flags&1u)){memcpy(pattern+n,":mm",3);n+=3;
                if(!(flags&2u)){memcpy(pattern+n,":ss",3);n+=3;}}
            if(!(flags&4u)){memcpy(pattern+n," tt",3);n+=3;}
            pattern[n]=0;
        }
    }
    required=date_render(is_time,&f,(char *)pattern,(char *)out);
    if(!required)return datetime_fail(87);
    if(!a[5]){*result=required;return 0;}
    if(a[5]<required||!a[4])return datetime_fail(122);
    if(!ascii_span(a[4],required,P_WRITE)||overlaps(a[4],required,a[2],16)||
       (a[3]&&overlaps(a[4],required,a[3],n+1u))||
       !ascii_write(a[4],out,required))return "invalid date/time destination or overlap";
    *result=required;return 0;
}
/* Text-only explicit en-US date/time metadata; no host locale, numeric
   return mode, user overrides, or other locale fields. */
static const char *locale_api(U32 *a,U32 *result)
{
    U8 out[DATE_TEXT_CAP];
    unsigned required;
    *result=0;
    if(a[0]!=0x0409u||a[3]>0x7fffffffuL)return datetime_fail(87);
    if(a[1]&~0x8000ffffuL)return datetime_fail(1004);
    required=date_locale_text((unsigned)(a[1]&0xffffuL),(char *)out);
    if(!required)return datetime_fail(1004);
    if(!a[3]){*result=required;return 0;}
    if(!a[2])return datetime_fail(87);
    if(a[3]<required)return datetime_fail(122);
    if(!ascii_span(a[2],required,P_WRITE)||
       !ascii_write(a[2],out,required))return "invalid locale information destination";
    *result=required;return 0;
}
#ifdef W32_WIDE_GUI
#include "clock-local.h"
/* Real ordinary ELKS clock read; no host-side implementation, setters,
   timezone database, DST inference or guest-defined native address. */
static const char *local_clock_api(U32 address,U32 *result)
{
    struct timeval now;
    struct tm *local;
    time_t second;
    struct date_fields f;
    unsigned words[8],i;
    U8 wire[16];
    int west;
    *result=0; /* GetLocalTime has no return value. */
    if(!ascii_span(address,sizeof wire,P_WRITE))return "invalid GetLocalTime SYSTEMTIME destination";
    if(!fixed_clock_zone(getenv("TZ"),&west))return "unsupported ELKS clock timezone";
    /* Bounded to the signed 32-bit ELKS timeval second range. The libc
       time_t is unsigned but this avoids its post-2038 signed products. */
    if(gettimeofday(&now,0)<0||now.tv_sec<0||now.tv_usec<0||now.tv_usec>=1000000L)
        return "ELKS clock unavailable or out of range";
    second=(time_t)now.tv_sec;
    local=localtime(&second);
    if(!local||timezone!=(long)west*3600L||local->tm_year<69||local->tm_year>138||
       local->tm_mon<0||local->tm_mon>11||local->tm_wday<0||local->tm_wday>6)
        return "unsupported ELKS local clock result";
    f.year=(unsigned)(local->tm_year+1900);f.month=(unsigned)(local->tm_mon+1);
    f.day=(unsigned)local->tm_mday;f.hour=(unsigned)local->tm_hour;
    f.minute=(unsigned)local->tm_min;f.second=(unsigned)local->tm_sec;
    f.millis=(unsigned)(now.tv_usec/1000L);
    if(!date_validate(&f)||!time_validate(&f)||f.weekday!=(unsigned)local->tm_wday)
        return "invalid ELKS local clock fields";
    words[0]=f.year;words[1]=f.month;words[2]=f.weekday;words[3]=f.day;
    words[4]=f.hour;words[5]=f.minute;words[6]=f.second;words[7]=f.millis;
    for(i=0;i<8u;++i){wire[2u*i]=(U8)words[i];wire[2u*i+1u]=(U8)(words[i]>>8);}
    if(!ascii_write(address,wire,sizeof wire))return "invalid GetLocalTime SYSTEMTIME destination";
    return 0;
}
#endif
#ifdef W32_WIDE_GUI
#include "file-model.h"
#define FILE_DIR "/w32files"
#define FILE_FD 3
static struct file_model file_state;
static char file_authorized[FILE_NAME_CAP];
static struct stat file_stat;
static int file_ready;
static unsigned file_error=5u;
static int file_regular(const struct stat *st)
{
    return S_ISREG(st->st_mode)&&st->st_nlink==1&&st->st_uid==geteuid()&&
           !(st->st_mode&(S_IWGRP|S_IWOTH|S_ISUID|S_ISGID))&&st->st_size>=0;
}
static int file_same(const struct stat *a,const struct stat *b)
{
    return a->st_dev==b->st_dev&&a->st_ino==b->st_ino&&a->st_mode==b->st_mode&&
           a->st_uid==b->st_uid&&a->st_nlink==b->st_nlink&&a->st_size==b->st_size&&
           a->st_mtime==b->st_mtime&&a->st_ctime==b->st_ctime;
}
/* The native launcher explicitly provides descriptor 3 with ordinary
   read-only shell redirection. We do not open a pathname supplied by a
   PE. The given directory and pathname are checked only as metadata to
   match that already-opened capability; an invalid capability is never read. */
static void file_prepare(void)
{
    const char *name=getenv("W32FILE");
    char path[sizeof FILE_DIR+FILE_NAME_CAP+1u];
    struct stat dir,entry,fd;
    int flags;
    if(!name||!*name)return;
    if(!file_name_valid(name)){file_error=123u;return;}
    strcpy(file_authorized,name);
    if(lstat(FILE_DIR,&dir)<0||!S_ISDIR(dir.st_mode)||dir.st_uid!=geteuid()||
       (dir.st_mode&0777u)!=0700u)return;
    strcpy(path,FILE_DIR "/");strcat(path,name);
    if(lstat(path,&entry)<0){if(errno==ENOENT)file_error=2u;return;}
    if(!file_regular(&entry)||entry.st_dev!=dir.st_dev)return;
    if((U32)entry.st_size>FILE_SIZE_CAP){file_error=223u;return;}
    flags=fcntl(FILE_FD,F_GETFL);
    if(flags<0||(flags&O_ACCMODE)!=O_RDONLY||fstat(FILE_FD,&fd)<0||
       !file_regular(&fd)||!file_same(&entry,&fd))return;
    /* A subsequently launched Nano-X server must not inherit this file. */
    if(fcntl(FILE_FD,F_SETFD,FD_CLOEXEC)<0)return;
    file_stat=fd;file_state.size=(U32)fd.st_size;file_ready=1;
}
static int file_still_valid(void)
{
    struct stat st;
    return file_ready&&fstat(FILE_FD,&st)>=0&&file_regular(&st)&&file_same(&file_stat,&st);
}
static int file_release_all(void)
{
    unsigned i,remaining=0;
    if(!file_ready)return 1;
    for(i=0;i<FILE_SLOT_CAP;++i)if(file_state.slots[i].handle){
        ++remaining;file_slot_close(&file_state.slots[i]);
    }
    file_ready=0;
    if(close(FILE_FD)<0)return 0;
    printf("W32 FILE CAPABILITY CLOSED: %u remaining guest handles released\n",remaining);
    return 1;
}
static const char *legacy_file_api(unsigned api,U32 *a,U32 *result)
{
    struct file_slot *slot;
    U32 h;
    unsigned n,done;
    U8 buf[FILE_READ_CAP];
    int got;
    *result=0xffffffffuL; /* HFILE_ERROR / unsigned UINT error */
    if(api==API_LOPEN){
        unsigned terminated;
        if(a[1]!=0u&&a[1]!=0x40u){local_last_error=5u;return 0;}
        if(!ascii_scan(a[0],buf,FILE_NAME_CAP,&n,&terminated))return "invalid _lopen counted path";
        if(!terminated||!file_name_valid((const char *)buf)){local_last_error=123u;return 0;}
        if(!file_authorized[0]||!file_name_equal((const char *)buf,file_authorized)){
            local_last_error=5u;return 0;
        }
        if(!file_ready){local_last_error=file_error;return 0;}
        if(!file_still_valid()){local_last_error=30u;return 0;}
        h=file_slot_open(&file_state);
        if(!h){local_last_error=4u;return 0;}
        *result=h;return 0;
    }
    slot=file_slot_find(&file_state,a[0]);
    if(!file_ready||!slot){local_last_error=6u;return 0;}
    if(api==API_LCLOSE){file_slot_close(slot);*result=0;return 0;}
    if(!file_still_valid()){local_last_error=30u;return 0;}
    if(api==API_LLSEEK){
        if(!file_slot_seek(&file_state,slot,a[1],a[2],result))local_last_error=87u;
        return 0;
    }
    if(a[2]>FILE_READ_CAP){local_last_error=87u;return 0;}
    if(!a[2]){*result=0;return 0;}
    n=(unsigned)a[2];
    if(!ascii_span(a[1],n,P_WRITE))return "invalid _lread guest destination";
    if((U32)n>file_state.size-slot->pos)n=(unsigned)(file_state.size-slot->pos);
    if(!n){*result=0;return 0;}
    if(lseek(FILE_FD,(off_t)slot->pos,SEEK_SET)!=(off_t)slot->pos){local_last_error=30u;return 0;}
    /* Only commit the exact bytes after a complete bounded native read. */
    for(done=0;done<n;done+=(unsigned)got){
        got=read(FILE_FD,buf+done,n-done);
        if(got<=0||(unsigned)got>n-done){local_last_error=30u;return 0;}
    }
    if(!file_still_valid()){local_last_error=30u;return 0;}
    if(!ascii_write(a[1],buf,n))return "invalid _lread guest destination";
    slot->pos+=n;*result=n;return 0;
}
#endif
static const char *string_api(unsigned api,U32 *a,U32 *result)
{
    char left[121],right[121];
    unsigned n;
    U8 *p;
    GUI_STORAGE;
    if (api==API_STRLEN) {
        if (!a[0]) {*result=0;return 0;}
        if (!guest_ansi(a[0],left,sizeof left))return "invalid lstrlenA string";
        *result=(U32)strlen(left);return 0;
    }
    if (api==API_STRCPY) {
        if (!guest_ansi(a[1],right,sizeof right))return "invalid lstrcpyA source";
        n=(unsigned)strlen(right)+1u;p=GUI_OUT(a[0],n);
        if (!p)return "invalid lstrcpyA destination";
        memcpy(p,right,n);GUI_COMMIT(a[0],n);*result=a[0];return 0;
    }
    if (!guest_ansi(a[0],left,sizeof left)||!guest_ansi(a[1],right,sizeof right))
        return "invalid lstrcmpA string";
    /* ASCII ordinal equality/comparison; locale collation is not supplied. */
    n=0;
    while(left[n]&&left[n]==right[n])++n;
    *result=(U32)(int32_t)((int)(U8)left[n]-(int)(U8)right[n]);
    return 0;
}
/* Actual cdecl variadic call path, restricted to bounded decimal formatting
 * and %% for ordinary scoreboard labels. Never delegate a guest format to
 * the host's printf; every argument is read from checked guest stack bytes. */
static const char *format_api(U32 out,U32 format,U32 argsp,U32 *result)
{
    char text[121],fmt[81],rev[12];
    unsigned i=0,n=0,k,argn=0,negative;
    U32 value;
    U8 *p;
    GUI_STORAGE;
    if (!guest_ansi(format,fmt,sizeof fmt))return "invalid wsprintfA format";
    while (fmt[i]) {
        char ch=fmt[i++];
        if (ch!='%') {
            if (n>=120u)return "wsprintfA output too long";
            text[n++]=ch;continue;
        }
        ch=fmt[i++];
        if (ch=='%') {
            if(n>=120u)return "wsprintfA output too long";
            text[n++]='%';continue;
        }
        if (ch=='l')ch=fmt[i++];
        if (ch!='u'&&ch!='d')return "unsupported wsprintfA format";
        if (argn>=8 || argsp<STACK_BASE ||
            !in_range(argsp-STACK_BASE,4u*(argn+1u),STACK_SIZE))
            return "invalid wsprintfA argument stack";
        p=GUI_IN(argsp,4u*(argn+1u));
        if(!p)return "invalid wsprintfA argument";
        value=r32(p+4u*argn++);
        negative=ch=='d'&&(value&0x80000000uL)!=0;
        if(negative)value=0uL-value;
        k=0;
        do {rev[k++]=(char)('0'+value%10uL);value/=10uL;}while(value);
        if(n+k+negative>120u)return "wsprintfA output too long";
        if(negative)text[n++]='-';
        while(k)text[n++]=rev[--k];
    }
    p=GUI_OUT(out,n+1u);
    if(!p)return "invalid wsprintfA destination";
    text[n]=0;memcpy(p,text,n+1u);GUI_COMMIT(out,n+1u);*result=n;return 0;
}
#ifdef W32_NANOX
extern int w32_message_box(const char *text, const char *caption);
#endif
static const char *message_box(const U8 *args, U32 *answer)
{
    char title[49], message[77];
    U32 text = r32(args + 4), caption = r32(args + 8);
    if (r32(args) || r32(args + 12))
        return "MessageBoxA: only unowned MB_OK dialogs supported";
    if (text && !guest_string(text, message, sizeof message))
        return "MessageBoxA: unsupported text";
    if (!text) message[0] = 0;
    if (caption && !guest_string(caption, title, sizeof title))
        return "MessageBoxA: unsupported caption";
    if (!caption) strcpy(title, "Error");
#ifdef W32_NANOX
    *answer = w32_message_box(message, title);
    return 0;
#else
    (void)answer;
    return "MessageBoxA: Nano-X backend unavailable";
#endif
}
#endif
struct cpu {
    U32 pc, r[8];
    unsigned zf, sf, of, cf, depth;
    struct callback {
        U32 pc, sp, msg, value;
        unsigned mode;
    } frames[MAX_CALLBACKS];
};

struct operand { unsigned reg, isreg; U32 addr; };

static int pop(U32 *sp, U32 *x)
{
    if (!in_range(*sp - STACK_BASE, 4, STACK_SIZE) || *sp < STACK_BASE) return 0;
    *x = r32(stack + (unsigned)(*sp - STACK_BASE));
    *sp += 4u;
    return 1;
}

/* Ordinary IA-32 addressing within the interpreted virtual image or stack. */
static int decode(struct cpu *c, struct operand *o, unsigned m)
{
    unsigned mod = m >> 6, rm = m & 7u;
    U32 disp, sib;
    o->reg = rm;
    o->isreg = mod == 3;
    o->addr = 0;
    if (o->isreg) return 1;
    if (rm == 4) {
        if (!fetch(&c->pc, 1, &sib)) return 0;
        rm = (unsigned)sib & 7u;
        if (((sib >> 3) & 7u) != 4u)
            o->addr = c->r[(unsigned)(sib >> 3) & 7u] << (unsigned)(sib >> 6);
    }
    if (mod == 0 && rm == 5) {
        if (!fetch(&c->pc, 4, &disp)) return 0;
        o->addr += disp;
    } else {
        o->addr += c->r[rm];
        if (mod == 1 || mod == 2) {
            if (!fetch(&c->pc, mod == 1 ? 1u : 4u, &disp)) return 0;
            if (mod == 1 && disp >= 128u) disp |= 0xffffff00uL;
            o->addr += disp;
        }
    }
    return 1;
}
static int get_operand(struct cpu *c, struct operand *o, U32 *x)
{
#ifdef W32_ELKS_WIDE
    U8 p[4];
#else
    U8 *p;
#endif
    if (o->isreg) { *x = c->r[o->reg]; return 1; }
#ifdef W32_ELKS_WIDE
    if(!wide_guest_read(o->addr,p,4))return 0;
#else
    p = guest_bytes(o->addr, 4, P_READ);
    if (!p) return 0;
#endif
    *x = r32(p);
    return 1;
}
static int put_operand(struct cpu *c, struct operand *o, U32 x)
{
#ifdef W32_ELKS_WIDE
    U8 p[4];
#else
    U8 *p;
#endif
    if (o->isreg) { c->r[o->reg] = x; return 1; }
#ifdef W32_ELKS_WIDE
    w32(p,x);return wide_guest_write(o->addr,p,4);
#else
    p = guest_bytes(o->addr, 4, P_WRITE);
    if (!p) return 0;
    w32(p, x);
    return 1;
#endif
}
/* 386 byte register encodings 0..3 are low bytes; 4..7 high bytes. */
static int get_byte(struct cpu *c,struct operand *o,U32 *x)
{
#ifdef W32_ELKS_WIDE
    U8 p[1];
#else
    U8 *p;
#endif
    if (o->isreg) {
        *x=(c->r[o->reg&3u]>>(o->reg>=4u?8u:0u))&255u;
        return 1;
    }
#ifdef W32_ELKS_WIDE
    if(!wide_guest_read(o->addr,p,1))return 0;
#else
    p=guest_bytes(o->addr,1,P_READ);
    if (!p) return 0;
#endif
    *x=*p; return 1;
}
static int put_byte(struct cpu *c,struct operand *o,U32 x)
{
#ifdef W32_ELKS_WIDE
    U8 p[1];
#else
    U8 *p;
#endif
    unsigned shift;
    if (o->isreg) {
        shift=o->reg>=4u?8u:0u;
        c->r[o->reg&3u]=(c->r[o->reg&3u]&~(255uL<<shift))|((x&255u)<<shift);
        return 1;
    }
#ifdef W32_ELKS_WIDE
    *p=(U8)x;return wide_guest_write(o->addr,p,1);
#else
    p=guest_bytes(o->addr,1,P_WRITE);
    if (!p) return 0;
    *p=(U8)x; return 1;
#endif
}
static void logic_flags(struct cpu *c, U32 x)
{
    c->zf = x == 0;
    c->sf = (x >> 31) != 0;
    c->of = 0; c->cf = 0;
}
static void cmp_flags(struct cpu *c, U32 a, U32 b)
{
    U32 x = a - b;
    logic_flags(c, x);
    c->of = ((a ^ b) & (a ^ x)) >> 31;
    c->cf = a < b;
}
static void add_flags(struct cpu *c,U32 a,U32 b)
{
    U32 x=a+b;
    logic_flags(c,x);
    c->of=(~(a^b)&(a^x))>>31;
    c->cf=x<a;
}
static void byte_flags(struct cpu *c,U32 a,U32 b,unsigned sub)
{
    U32 x=sub?(a-b)&255u:a&b;
    logic_flags(c,x);c->sf=(x>>7)&1u;
    if(sub){c->cf=a<b;c->of=((a^b)&(a^x))>>7;}
}
static U32 imul_flags(struct cpu *c,U32 a,U32 b)
{
    U32 ma=(a>>31)?0uL-a:a,mb=(b>>31)?0uL-b:b;
    U32 limit=((a^b)>>31)?0x80000000uL:0x7fffffffuL;
    c->cf=c->of=mb&&ma>limit/mb;
    return a*b;
}
static int shift32(struct cpu *c,U32 a,unsigned kind,unsigned count,U32 *out)
{
    U32 x;
    if(kind!=4&&kind!=5&&kind!=7)return 0;
    count &= 31u;
    if(!count){*out=a;return 1;}
    if(kind==4){x=a<<count;c->cf=(a>>(32u-count))&1u;}
    else {
        x=a>>count;c->cf=(a>>(count-1u))&1u;
        if(kind==7&&(a>>31))x|=~(0xffffffffuL>>count);
    }
    c->sf=x>>31;c->zf=x==0;
    c->of=count==1?(kind==4?(c->sf!=c->cf):kind==5?(unsigned)(a>>31):0u):0u;
    *out=x;return 1;
}
static int condition(struct cpu *c,unsigned code)
{
    switch (code) {
    case 2: return c->cf;
    case 3: return !c->cf;
    case 4: return c->zf;
    case 5: return !c->zf;
    case 6: return c->cf||c->zf;
    case 7: return !c->cf&&!c->zf;
    case 8: return c->sf;
    case 9: return !c->sf;
    case 12: return c->sf!=c->of;
    case 13: return c->sf==c->of;
    case 14: return c->zf||c->sf!=c->of;
    case 15: return !c->zf&&c->sf==c->of;
    default: return -1;
    }
}
#if !defined(W32_ELKS_WIDE) || defined(W32_WIDE_GUI)
static U32 window_proc;
static char class_name[33];
static unsigned window_live, visible, destroying, paint_pending, quitting, iconic;
#define CURSOR_DEFAULT 0x400uL
#ifdef W32_WIDE_GUI
#define CURSOR_IBEAM 0x401uL
#define CURSOR_WAIT 0x402uL
static U32 class_cursor;
static int cursor_known(U32 h)
{
    return h==CURSOR_DEFAULT||h==CURSOR_IBEAM||h==CURSOR_WAIT;
}
static unsigned cursor_kind(U32 h)
{
    return !h?1u:h==CURSOR_IBEAM?2u:h==CURSOR_WAIT?3u:0u;
}
#endif
static U32 cursor_value;
static unsigned initial_invalid, paint_erase, next_paint_erase, pending_char, last_char;
#ifdef W32_WIDE_GUI
static unsigned last_mods,pending_char_message,last_hwnd,pending_char_hwnd,pending_char_mods;
#include "wide-edit.h"
#include "wide-post.h"
static struct post_queue posts;
static unsigned posted_before_char;
/* Independent opaque 32-bit values: never addresses used by the host. */
static U32 parent_user_data,edit_user_data;
#endif
static U32 class_background;
static unsigned winw, winh;
static U32 quitcode, painting, last_msg, last_wp, last_lp;
static unsigned dispatchable, timer_period, common_live, display_dc_live;
#define BRUSH_BASE 0x100uL
#define BRUSH_COUNT 12
static struct brush { unsigned used; U32 color; } brushes[BRUSH_COUNT];
#define HWND_ONE 1uL
#define DC_ONE 2uL
#define MEMDC_ONE 3uL
#define COMMON_DC 4uL
#define DISPLAY_DC 5uL
#define BMP_STOCK 0x200uL
#define BMP_ONE 0x201uL
#define BMP_LIMIT 64u
#define SRCCOPY 0x00cc0020uL
#define SRCINVERT 0x00660046uL
static unsigned memdc_live, bitmap_live, bitmapw, bitmaph, bitmap_mono;
#define MONO_STRIDE (BMP_LIMIT/8u)
static U8 mono_bits[BMP_LIMIT*MONO_STRIDE];
static U32 selected_bitmap;
#define PEN_BASE 0x110uL
#define PEN_COUNT 4u
#define STOCK_BASE 0x300uL
#define STOCK_WHITE_BRUSH (STOCK_BASE+0u)
#define STOCK_BLACK_BRUSH (STOCK_BASE+4u)
#define STOCK_NULL_BRUSH (STOCK_BASE+5u)
#define STOCK_WHITE_PEN (STOCK_BASE+6u)
#define STOCK_BLACK_PEN (STOCK_BASE+7u)
#define STOCK_NULL_PEN (STOCK_BASE+8u)
#define STOCK_SYSTEM_FONT (STOCK_BASE+13u)
#define STOCK_SYSTEM_FIXED (STOCK_BASE+16u)
#define ELLIPSE_LIMIT 128u
#define POLYGON_LIMIT 32u
#define TRANSPARENT 1u
#define OPAQUE 2u
#define CLR_INVALID 0xffffffffuL
#define R2_NOT 6u
#define R2_XORPEN 7u
#define R2_COPYPEN 13u
#define PATCOPY 0x00f00021uL
#define PATINVERT 0x005a0049uL
#define DSTINVERT 0x00550009uL
#define BLACKNESS 0x00000042uL
#define WHITENESS 0x00ff0062uL
static struct pen { unsigned used; U32 color; } pens[PEN_COUNT];
struct gdi_dc { U32 pen, brush, x, y, font, text_color, bk_color; unsigned bk_mode,rop2; };
static struct gdi_dc screen_dc, memory_dc, display_dc;
static void reset_dc(struct gdi_dc *d)
{
    d->pen=STOCK_BLACK_PEN; d->brush=STOCK_WHITE_BRUSH; d->x=d->y=0;
    d->font=STOCK_SYSTEM_FONT;d->text_color=0;d->bk_color=0xffffffuL;d->bk_mode=OPAQUE;d->rop2=R2_COPYPEN;
}
static struct gdi_dc *lookup_dc(U32 h)
{
    if ((h==DC_ONE&&painting)||(h==COMMON_DC&&common_live)) return &screen_dc;
    if(h==DISPLAY_DC&&display_dc_live)return &display_dc;
    if (h==MEMDC_ONE && memdc_live) return &memory_dc;
    return 0;
}
static int mono_target(struct gdi_dc *d)
{
    return d==&memory_dc&&memdc_live&&bitmap_live&&bitmap_mono&&selected_bitmap==BMP_ONE;
}

#ifdef W32_NANOX
static unsigned mono_get(unsigned x,unsigned y)
{
    return (mono_bits[y*MONO_STRIDE+(x>>3)]>>(7u-(x&7u)))&1u;
}
#endif
static void mono_put(unsigned x,unsigned y,unsigned bit,int xor_mode)
{
    U8 *p=&mono_bits[y*MONO_STRIDE+(x>>3)],mask=(U8)(128u>>(x&7u));
    if(xor_mode){if(bit)*p^=mask;}
    else if(bit)*p|=mask;
    else *p&=(U8)~mask;
}
static int mono_binary(U32 color)
{
    return color==0||color==0xffffffuL;
}
static void mono_fill(unsigned x,unsigned y,unsigned w,unsigned h,unsigned bit,int xor_mode)
{
    unsigned j,k;
    for(j=y;j<y+h;++j)for(k=x;k<x+w;++k)mono_put(k,j,bit,xor_mode);
}
static void mono_line(int x,int y,int tx,int ty,unsigned bit,int xor_mode)
{
    int dx=tx>x?tx-x:x-tx,dy=ty>y?ty-y:y-ty;
    int sx=x<tx?1:-1,sy=y<ty?1:-1,err=dx-dy,e2;
    while(x!=tx||y!=ty) {
        mono_put((unsigned)x,(unsigned)y,bit,xor_mode);
        e2=2*err;
        if(e2>-dy){err-=dy;x+=sx;}
        if(e2<dx){err+=dx;y+=sy;}
    }
}
static int dc_extent(struct gdi_dc *d,unsigned *w,unsigned *h)
{
    if (d==&screen_dc && (painting||common_live)) { *w=winw;*h=winh;return 1; }
    if (d==&memory_dc && memdc_live && bitmap_live && selected_bitmap==BMP_ONE) {
        *w=bitmapw;*h=bitmaph;return 1;
    }
    return 0;
}
/* Return -1 invalid, 0 NULL object, 1 solid object. */
static int brush_color(U32 h,U32 *c)
{
    if (h==STOCK_NULL_BRUSH) return 0;
    if (h==STOCK_WHITE_BRUSH) { *c=0xffffffuL;return 1; }
    if (h==STOCK_BLACK_BRUSH) { *c=0;return 1; }
    if (h>=BRUSH_BASE && h<BRUSH_BASE+BRUSH_COUNT && brushes[(unsigned)(h-BRUSH_BASE)].used) {
        *c=brushes[(unsigned)(h-BRUSH_BASE)].color;return 1;
    }
    return -1;
}
static int pen_color(U32 h,U32 *c)
{
    if (h==STOCK_NULL_PEN) return 0;
    if (h==STOCK_WHITE_PEN) { *c=0xffffffuL;return 1; }
    if (h==STOCK_BLACK_PEN) { *c=0;return 1; }
    if (h>=PEN_BASE && h<PEN_BASE+PEN_COUNT && pens[(unsigned)(h-PEN_BASE)].used) {
        *c=pens[(unsigned)(h-PEN_BASE)].color;return 1;
    }
    return -1;
}
static int is_selected(U32 h)
{
    return ((painting||common_live)&&(screen_dc.pen==h||screen_dc.brush==h)) ||
        (display_dc_live&&(display_dc.pen==h||display_dc.brush==h)) ||
        (memdc_live&&(memory_dc.pen==h||memory_dc.brush==h));
}
#define WM_CREATE 1
#define WM_DESTROY 2
#define WM_SIZE 5
#define WM_PAINT 15
#define WM_CLOSE 16
#define WM_QUIT 18
#define WM_NCCREATE 0x81
#define WM_NCDESTROY 0x82
#define WM_KEYDOWN 0x100
#ifdef W32_WIDE_GUI
#define WM_KEYUP 0x101
#define WM_SYSKEYDOWN 0x104
#define WM_SYSKEYUP 0x105
#define WM_SYSCHAR 0x106
#define WM_INITMENUPOPUP 0x117
#include "key-param.h"
#endif
#define WM_CHAR 0x102
#define WM_COMMAND 0x111
#define WM_SYSCOMMAND 0x112
#define SC_CLOSE 0xf060u

#ifdef W32_NANOX
#include "window-nx.h"
/* Win32 mono-to-color conversion maps bit 0 to destination text color
 * and bit 1 to destination background color. Use bounded real client
 * spans, never address the desktop or an unallocated Nano-X drawable. */
static void mono_blt(unsigned x,unsigned y,unsigned w,unsigned h,unsigned sx,unsigned sy,
                     U32 fg,U32 bg,int xor_mode)
{
    unsigned j,k,start,bit;
    for(j=0;j<h;++j) {
        for(k=0;k<w;) {
            start=k;bit=mono_get(sx+k,sy+j);
            do{++k;}while(k<w&&mono_get(sx+k,sy+j)==bit);
            w32_gdi_patblt(0,(int)(x+start),(int)(y+j),(int)(k-start),1,bit?bg:fg,xor_mode);
        }
    }
}
#endif
static void close_window(void)
{
#ifdef W32_NANOX
    if (bitmap_live&&!bitmap_mono) w32_bitmap_destroy();
    w32_window_close();
#endif
    window_live = visible = destroying = paint_pending = iconic = 0;
    cursor_value=0;
    initial_invalid=paint_erase=next_paint_erase=pending_char=last_char=0;
#ifdef W32_WIDE_GUI
    last_mods=pending_char_message=last_hwnd=pending_char_hwnd=pending_char_mods=0;
    posts.head=posts.count=posted_before_char=0;
    class_menu.count=0;edit_live=edit_ever=0;
    parent_user_data=edit_user_data=0;
#endif
    painting = 0; timer_period=0;common_live=display_dc_live=0;
    memdc_live=bitmap_live=bitmapw=bitmaph=bitmap_mono=0;
    selected_bitmap=0;
}
enum continuation { CB_DISPATCH, CB_NCCREATE, CB_CREATE, CB_SIZE, CB_SHOWSIZE, CB_UPDATE, CB_DEFAULT_CLOSE, CB_DESTROY, CB_NCDESTROY
#ifdef W32_WIDE_GUI
    , CB_ACCEL, CB_EDIT_UPDATE, CB_EDIT_CHANGE, CB_EDIT_LIMIT
#endif
};

static int start_callback(struct cpu *c, unsigned mode, U32 msg, U32 wp, U32 lp)
{
    struct callback *frame;
    if (!window_proc || c->depth == MAX_CALLBACKS ||
        !CODE_CONTAINS(window_proc-image)) return 0;
    frame = &c->frames[c->depth++];
    frame->pc = c->pc;
    frame->sp = c->r[4];
    frame->mode = mode;
    frame->msg = msg;frame->value=0;
    if (!push(&c->r[4], lp) || !push(&c->r[4], wp) || !push(&c->r[4], msg) ||
        !push(&c->r[4], HWND_ONE) || !push(&c->r[4], CALLBACK_RETURN)) return 0;
    c->pc = window_proc;
    return 1;
}
static const char *finish_callback(struct cpu *c)
{
    struct callback frame;
    if (!c->depth) return "callback outside active window procedure";
    frame = c->frames[--c->depth];
    if (c->r[4] != frame.sp) return "callback returned with wrong stdcall stack";
    c->pc = frame.pc;
    switch (frame.mode) {
    case CB_NCCREATE:
        if (!c->r[0]) { close_window(); return 0; }
        if (!start_callback(c, CB_CREATE, WM_CREATE, 0, CREATE_BASE))
            return "cannot call WM_CREATE";
        break;
    case CB_CREATE:
        if (c->r[0] == 0xffffffffuL) { close_window(); c->r[0] = 0; }
        else if(!start_callback(c,CB_SIZE,WM_SIZE,0,((U32)winh<<16)|winw))
            return "cannot send initial WM_SIZE";
        break;
    case CB_SIZE:
        c->r[0]=window_live?HWND_ONE:0;break;
    case CB_SHOWSIZE:
        c->r[0]=frame.value;break;
    case CB_UPDATE:
        if(painting)return "UpdateWindow callback returned before EndPaint";
        c->r[0]=1;break;
    case CB_DEFAULT_CLOSE:
        c->r[0]=0;break;
    case CB_DESTROY:
        if (!start_callback(c, CB_NCDESTROY, WM_NCDESTROY, 0, 0))
            return "cannot call WM_NCDESTROY";
        break;
    case CB_NCDESTROY:
        close_window();
        c->r[0] = 1;
        break;
#ifdef W32_WIDE_GUI
    case CB_ACCEL:
        if(painting)return "accelerator callback returned before EndPaint";
        c->r[0]=1;break;
    case CB_EDIT_UPDATE:
        if(painting)return "edit notification returned before EndPaint";
        if(!edit_live||!window_live){c->r[0]=0;break;}
        w32_edit_redraw();
        if(!start_callback(c,CB_EDIT_CHANGE,WM_COMMAND,((U32)EN_CHANGE<<16)|edit.id,EDIT_HWND))
            return "cannot notify edit change";
        break;
    case CB_EDIT_CHANGE:
    case CB_EDIT_LIMIT:
        if(painting)return "edit notification returned before EndPaint";
        c->r[0]=0;break;
#endif
    case CB_DISPATCH:
        if (painting) return "window procedure returned before EndPaint";
#ifdef W32_WIDE_GUI
        if(frame.msg==WM_INITMENUPOPUP&&!w32_menu_present())return "Nano-X menu popup failed";
#endif
        break;
    }
    return 0;
}
#if defined(W32_WIDE_GUI) && defined(W32_NANOX)
#include "tab-layout.h"
static const char *tabbed_api(U32 *a,U32 *result)
{
    struct gdi_dc *d=lookup_dc(a[0]);
    struct w32_text_metrics fm;
    struct tab_plan plan;
    unsigned stops[TAB_STOP_CAP],i,width,height,n,x,y,origin,nstop,fixed;
    char text[TAB_TEXT_CAP+1u];
    U8 *p;
    GUI_STORAGE;
    *result=0;
    if(!d||!dc_extent(d,&width,&height)||mono_target(d)||
       a[1]>=width||a[2]>=height||a[7]>a[1]||
       !a[4]||a[4]>TAB_TEXT_CAP||a[5]>TAB_STOP_CAP||(!a[5]&&a[6]))return 0;
    n=(unsigned)a[4];x=(unsigned)a[1];y=(unsigned)a[2];
    nstop=(unsigned)a[5];origin=(unsigned)a[7];
    p=GUI_IN(a[3],n);if(!p)return "invalid TabbedTextOutA counted string";
    memcpy(text,p,n);text[n]=0;
    if(nstop) {
        p=GUI_IN(a[6],4u*nstop);if(!p)return "invalid TabbedTextOutA stop array";
        for(i=0;i<nstop;++i) {
            if(!r32(p+4u*i)||r32(p+4u*i)>32767uL)return 0;
            stops[i]=(unsigned)r32(p+4u*i);
        }
    }
    fixed=d->font==STOCK_SYSTEM_FIXED;
    if(!w32_gdi_text_metrics(fixed,&fm)||fm.height>height-y||
       !tab_layout(fixed,text,n,x,origin,width,fm.average,fm.height,
                   stops,nstop,w32_gdi_text_size,&plan))return 0;
    /* Complete validation and measurement precede any drawing. Fill the
       entire opaque span, not just the glyph cells on either side of tabs. */
    if(d->bk_mode==OPAQUE){
        if(d==&memory_dc)w32_bitmap_fill(x,y,x+plan.width,y+fm.height,d->bk_color);
        else w32_window_fill(x,y,x+plan.width,y+fm.height,d->bk_color);
    }
    for(i=0;i<plan.nrun;++i)
        if(!w32_gdi_text(d==&memory_dc,fixed,plan.run[i].x,y,
                        text+plan.run[i].first,plan.run[i].count,
                        d->text_color,d->bk_color,0))return "Nano-X tabbed text render failed";
    *result=((U32)fm.height<<16)|plan.width;return 0;
}
#endif
static const char *win_api(struct cpu *c, unsigned api, U32 *a)
{
    U8 *p;
    GUI_STORAGE;
    unsigned i,m,key,character,width,height,n,tw,th;
#ifdef W32_WIDE_GUI
    unsigned mods=0,target=HWND_ONE,posted=0,peek=0;
    struct post_item item;
    struct w32_geometry g,child_geometry;
    struct accel_table *accel;
    struct w32_menu_item *mi;
#endif
#ifdef W32_NANOX
    struct w32_text_metrics fm;
    struct w32_point points[POLYGON_LIMIT];
#endif
    U32 l=0,t=0,r=0,b=0,pc=0,bc=0;
    int pen,brush,xormode=0;
    struct gdi_dc *d;
    char title[49], name[33], buf[121];
#ifdef W32_WIDE_GUI
    /* Resolve only our own current parent/EDIT child ID. These historical
       convenience APIs send the same synchronous messages as SendMessage.
       The argument vector has twelve slots; normalize it after ID checking.
       Invalid parent/ID returns failure without touching caller buffers. */
    if(api==API_DLGSETTEXT||api==API_DLGGETTEXT||api==API_DLGSENDMESSAGE) {
        c->r[0]=0;
        if(!window_live||destroying||!edit_live||a[0]!=HWND_ONE||a[1]!=(U32)edit.id)return 0;
        if(api==API_DLGSETTEXT){a[3]=a[2];a[2]=0;a[1]=0x000cu;}
        else if(api==API_DLGGETTEXT){l=a[2];a[2]=a[3];a[3]=l;a[1]=0x000du;}
        else{a[1]=a[2];a[2]=a[3];a[3]=a[4];}
        a[0]=EDIT_HWND;api=API_SENDMESSAGE;
    }
#endif
#ifdef W32_WIDE_GUI
    /* The two horizontal text extents use the same fixed/proportional raster
       font and identity mapping. No kerning, spacing overrides or printer DCs. */
    if(api==API_OLDTEXTSIZE)api=API_TEXTSIZE;
#endif
    switch (api) {
#ifdef W32_WIDE_GUI
    case API_TABTEXT:
#ifdef W32_NANOX
        return tabbed_api(a,&c->r[0]);
#else
        c->r[0]=0;return 0;
#endif
    case API_TEXTCHARSET:
        /* Both exposed stock fonts map to the existing ANSI TEXTMETRIC
           convention, with only printable ASCII actually implemented. */
        c->r[0]=1; /* DEFAULT_CHARSET on failure */
        d=lookup_dc(a[0]);
#ifdef W32_NANOX
        if(d&&w32_gdi_text_metrics(d->font==STOCK_SYSTEM_FIXED,&fm))c->r[0]=0;
#endif
        return 0;
    case API_COMMANDLINE:
        c->r[0]=COMMAND_BASE;return 0;
    case API_STARTUPINFO:
        /* STARTUPINFOA, i386 ABI, 68 bytes. No caller-supplied show
           mode/standard handles or inherited desktop/title information.
           dwFlags=0 means every optional override remains unspecified. */
        p=GUI_OUT(a[0],68);
        if(!p)return "invalid GetStartupInfoA output";
        memset(p,0,68);w32(p,68);GUI_COMMIT(a[0],68);
        return 0;
    case API_LOCALALLOC:
        c->r[0]=local_allocate(a[0],a[1]);return 0;
    case API_LOCALLOCK:
        c->r[0]=local_lock(a[0]);return 0;
    case API_LOCALUNLOCK:
        c->r[0]=local_unlock(a[0]);return 0;
    case API_LOCALREALLOC:
        c->r[0]=local_reallocate(a[0],a[1],a[2]);return 0;
    case API_LOCALFREE:
        c->r[0]=local_free(a[0]);return 0;
    case API_GLOBALALLOC:
        c->r[0]=global_allocate(a[0],a[1]);return 0;
    case API_GLOBALLOCK:
        c->r[0]=global_lock(a[0]);return 0;
    case API_GLOBALUNLOCK:
        c->r[0]=global_unlock(a[0]);return 0;
    case API_GLOBALFREE:
        c->r[0]=global_free(a[0]);return 0;
    case API_LASTERROR:
        /* One interpreted thread, not the native process's error state. */
        c->r[0]=local_last_error;return 0;
    case API_LOPEN:
    case API_LREAD:
    case API_LCLOSE:
    case API_LLSEEK:
        return legacy_file_api(api,a,&c->r[0]);
    case API_LOCALTIME:
        return local_clock_api(a[0],&c->r[0]);
    case API_SETLASTERROR:
        local_last_error=a[0];c->r[0]=0;return 0;
    case API_GETWINDOWLONG:
    case API_SETWINDOWLONG: {
        U32 *data;
        c->r[0]=0;
        /* The owned parent remains live through WM_NCDESTROY. A closed
           child or parent is invalid; no lookup outside these two handles. */
        if(!window_live||(a[0]!=HWND_ONE&&(a[0]!=EDIT_HWND||!edit_live))){
            local_last_error=1400;return 0;
        }
        if(a[1]!=0xffffffebuL){local_last_error=50;return 0;} /* GWL_USERDATA only */
        data=a[0]==HWND_ONE?&parent_user_data:&edit_user_data;
        c->r[0]=*data;
        if(api==API_SETWINDOWLONG)*data=a[2];
        /* Success preserves the previous last-error value, even if the
           previous data was zero. Caller may explicitly clear it first. */
        return 0;
    }
    case API_LOADACCEL:
        c->r[0]=0;
        if(a[0]!=image||a[1]>65535uL)return 0;
        if(load_accel(a[1],&c->r[0])<0)return "invalid or unsupported RT_ACCELERATOR resource";
        return 0;
    case API_TRANSLATEACCEL:
        c->r[0]=0;accel=accel_handle(a[1]);
        if(!accel||!window_live||!visible||iconic||destroying||a[0]!=HWND_ONE)return 0;
        p=GUI_IN(a[2],28);
        if(!p||!dispatchable||c->depth||r32(p)!=last_hwnd||r32(p+4)!=last_msg||
           r32(p+8)!=last_wp||r32(p+12)!=last_lp)return "invalid TranslateAcceleratorA message";
        if((last_msg!=WM_KEYDOWN&&last_msg!=WM_SYSKEYDOWN)||pending_char)return 0;
        n=accel_match(accel,(unsigned)last_wp,last_char,last_mods);
        if(!n)return 0;
        mi=menu_item(MENU_FIRST,n,0);
        dispatchable=0;last_char=0;
        if(mi&&(mi->flags&(MENU_GRAYED|MENU_DISABLED))){c->r[0]=1;return 0;}
        return start_callback(c,CB_ACCEL,WM_COMMAND,0x10000uL+n,0)?0:"cannot dispatch accelerator command";
    case API_GETTEXT:
        c->r[0]=0;
        if(!edit_live||a[0]!=EDIT_HWND||!a[2]||a[2]>0x7fffffffuL)return 0;
        n=edit.len;
        if((U32)n>=a[2])n=(unsigned)(a[2]-1uL);
        p=GUI_OUT(a[1],n+1u);if(!p)return "invalid GetWindowTextA output";
        memcpy(p,edit.text,n);p[n]=0;GUI_COMMIT(a[1],n+1u);c->r[0]=n;return 0;
    case API_SETTEXT:
        c->r[0]=0;
        if(!edit_live||a[0]!=EDIT_HWND)return 0;
        wire[0]=0;
        if(a[1]&&!guest_ansi(a[1],(char *)wire,sizeof wire))return 0;
        if(!edit_replace((const char *)wire))return 0;
        /* A programmatic WM_SETTEXT on multiline EDIT does not send
           EN_CHANGE. The real display is updated synchronously. */
        w32_edit_redraw();c->r[0]=1;return 0;
    case API_SENDMESSAGE:
        /* Only an interpreter-owned EDIT control and a bounded, synchronous
           message set. Never forward a guest HWND or message to a host OS. */
        c->r[0]=0;
        if(!edit_live||a[0]!=EDIT_HWND||!window_live||destroying)
            return "SendMessageA requires the live owned EDIT";
        switch(a[1]) {
        case 0x000cu: /* WM_SETTEXT */
            if(a[2])return "unsupported EDIT WM_SETTEXT parameter";
            wire[0]=0;
            if(a[3]&&!guest_ansi(a[3],(char *)wire,sizeof wire))return 0;
            if(!edit_replace((const char *)wire))return 0;
            w32_edit_redraw();c->r[0]=1;return 0;
        case 0x000du: /* WM_GETTEXT, including final NUL */
            if(!a[2]||a[2]>0x7fffffffuL)return 0;
            n=edit.len;
            if((U32)n>=a[2])n=(unsigned)(a[2]-1uL);
            p=GUI_OUT(a[3],n+1u);if(!p)return "invalid EDIT WM_GETTEXT output";
            memcpy(p,edit.text,n);p[n]=0;GUI_COMMIT(a[3],n+1u);c->r[0]=n;return 0;
        case 0x000eu: /* WM_GETTEXTLENGTH */
            if(a[2]||a[3])return "unsupported EDIT WM_GETTEXTLENGTH parameters";
            c->r[0]=edit.len;return 0;
        case 0x00b0u: /* EM_GETSEL, both optional DWORD outputs */
            l=edit_sel_start();r=edit_sel_end();
            if((a[2]&&!wide_guest_writable(a[2],4))||(a[3]&&!wide_guest_writable(a[3],4)))
                return "invalid EDIT EM_GETSEL output";
            if(a[2]){w32(wire,l);GUI_COMMIT(a[2],4);}
            if(a[3]){w32(wire,r);GUI_COMMIT(a[3],4);}
            c->r[0]=(r<<16)|l;return 0;
        case 0x00b1u: /* EM_SETSEL */
            if(!edit_set_selection(a[2],a[3]))return "unsupported EDIT selection boundary";
            w32_edit_redraw();return 0;
        case 0x00c2u: /* EM_REPLACESEL, non-undoable subset */
            if(a[2])return "undoable EDIT replacement unsupported";
            if(!a[3]||!guest_ansi(a[3],(char *)wire,sizeof wire))
                return "invalid EDIT replacement text";
            n=(unsigned)strlen((char *)wire);
            if(!edit_valid_text((char *)wire,n))return "unsupported EDIT replacement text";
            pen=edit_splice((char *)wire,n);
            if(!pen)return 0;
            n=pen>0?EN_UPDATE:EN_MAXTEXT;
            return start_callback(c,pen>0?CB_EDIT_UPDATE:CB_EDIT_LIMIT,
                WM_COMMAND,((U32)n<<16)|edit.id,EDIT_HWND)?0:"cannot notify edit owner";
        case 0x00b8u: /* EM_GETMODIFY */
            if(a[2]||a[3])return "unsupported EDIT EM_GETMODIFY parameters";
            c->r[0]=edit.modified;return 0;
        case 0x00b9u: /* EM_SETMODIFY */
            if(a[3])return "unsupported EDIT EM_SETMODIFY parameter";
            edit.modified=a[2]!=0;return 0;
        case 0x00bau: /* EM_GETLINECOUNT */
            if(a[2]||a[3])return "unsupported EDIT EM_GETLINECOUNT parameters";
            c->r[0]=edit_line_count();return 0;
        case 0x00bbu: /* EM_LINEINDEX */
            if(a[3])return "unsupported EDIT EM_LINEINDEX parameter";
            c->r[0]=edit_line_index(a[2]);return 0;
        case 0x00c1u: /* EM_LINELENGTH */
            if(a[3])return "unsupported EDIT EM_LINELENGTH parameter";
            c->r[0]=edit_line_length(a[2]);return 0;
        case 0x00c9u: /* EM_LINEFROMCHAR */
            if(a[3])return "unsupported EDIT EM_LINEFROMCHAR parameter";
            c->r[0]=edit_line_number(a[2]);return 0;
        case 0x00c4u: /* EM_GETLINE: first WORD is capacity; no trailing NUL */
            if(a[2]==0xffffffffuL)return 0;
            l=edit_line_index(a[2]);if(l==0xffffffffuL)return 0;
            p=GUI_IN(a[3],2);if(!p)return "invalid EDIT EM_GETLINE capacity";
            n=edit_line_length(l);i=r16(p);if(n>i)n=i;
            if(!n)return 0;
            p=GUI_OUT(a[3],n);if(!p)return "invalid EDIT EM_GETLINE output";
            memcpy(p,edit.text+(unsigned)l,n);GUI_COMMIT(a[3],n);c->r[0]=n;return 0;
        default:return "unsupported owned EDIT message";
        }
    case API_GETFOCUS:
        c->r[0]=window_live&&visible&&!iconic?w32_window_focus():0;return 0;
    case API_SETFOCUS:
        c->r[0]=0;
        if(edit_live&&a[0]==EDIT_HWND&&!edit.enabled){local_last_error=87;return 0;}
        if(!window_live||!visible||iconic||destroying||
           (a[0]!=HWND_ONE&&(a[0]!=EDIT_HWND||!edit_live)))return 0;
        n=w32_window_focus();
        if(w32_window_set_focus((unsigned)a[0]))c->r[0]=n;
        return 0;
    case API_GETID:
        c->r[0]=edit_live&&a[0]==EDIT_HWND?edit.id:0;
        return 0;
    case API_GETMENU:
        c->r[0]=window_live&&a[0]==HWND_ONE&&class_menu.count?MENU_FIRST:0;return 0;
    case API_GETSUBMENU:
        c->r[0]=window_live&&a[0]==MENU_FIRST&&a[1]<class_menu.count?MENU_FIRST+1u+a[1]:0;return 0;
    case API_ENABLEMENU:
    case API_CHECKMENU:
        c->r[0]=0xffffffffuL;
        n=api==API_ENABLEMENU?MENU_GRAYED|MENU_DISABLED:MENU_CHECKED;
        if(!window_live||(a[2]&~(U32)(MENU_BYPOSITION|n))||
           !(mi=menu_item(a[0],a[1],(unsigned)a[2])))return 0;
        c->r[0]=mi->flags&n;
        mi->flags=(mi->flags&~n)|((unsigned)a[2]&n);
        w32_menu_refresh();return 0;
    case API_LOADSTRING:
        c->r[0]=0;n=0;
        if(a[0]!=image||!a[2]||!a[3]||a[3]>0x7fffffffuL)return 0;
        pen=resource_string(a[1],a[3],wire,&n);
        if(pen<0)return "invalid or unsupported RT_STRING resource";
        if(!pen)return 0;
        if(n+1u>sizeof wire||!wide_guest_writable(a[2],n+1u))return "invalid LoadStringA output";
        GUI_COMMIT(a[2],n+1u);c->r[0]=n;return 0;
#endif
    case API_MODULE:
        if (a[0]) return "only current module supported";
        c->r[0] = image;
        return 0;
#ifdef W32_WIDE_GUI
    case API_LOADCURSOR:
        /* Shared basic system cursors only; no application cursor resources. */
        c->r[0]=0;
        if(a[0])return 0;
        if(a[1]==32512uL)c->r[0]=CURSOR_DEFAULT;
        else if(a[1]==32513uL)c->r[0]=CURSOR_IBEAM;
        else if(a[1]==32514uL)c->r[0]=CURSOR_WAIT;
        return 0;
    case API_REGISTEREX:
        /* Exact i386 WNDCLASSEXA, not a cast to WNDCLASSA. Numeric single-level class menus are supported;
           icons, extra storage and special class styles are not supplied. */
        p=GUI_IN(a[0],48);
        c->r[0]=0;
        if(!p||window_proc||r32(p)!=48||r32(p+4)||r32(p+12)||r32(p+16)||
           r32(p+20)!=image||r32(p+24)||!cursor_known(r32(p+28))||
           (r32(p+32)!=6&&r32(p+32)!=STOCK_BLACK_BRUSH&&r32(p+32)!=STOCK_WHITE_BRUSH)||
           r32(p+36)>65535uL||r32(p+44)||!guest_string(r32(p+40),class_name,sizeof class_name))
            return "unsupported WNDCLASSEXA";
        if(r32(p+8)<image||!CODE_CONTAINS(r32(p+8)-image))return "invalid window procedure";
        window_proc=r32(p+8);class_cursor=r32(p+28);class_menu_id=(unsigned)r32(p+36);
        class_background=r32(p+32)==STOCK_BLACK_BRUSH?0:0xffffffuL;
        c->r[0]=1;return 0;
#endif
    case API_REGISTER:
        p = GUI_IN(a[0],40);
        c->r[0] = 0;
        if (!p || window_proc || r32(p) || r32(p+8) || r32(p+12) ||
            r32(p+16)!=image || r32(p+20) || r32(p+24) || (r32(p+28)!=6 && r32(p+28)!=STOCK_BLACK_BRUSH && r32(p+28)!=STOCK_WHITE_BRUSH) ||
#ifdef W32_WIDE_GUI
            r32(p+32)>65535uL ||
#else
            r32(p+32) ||
#endif
            !guest_string(r32(p+36),class_name,sizeof class_name))
            return "unsupported WNDCLASSA";
        if (r32(p+4) < image || !CODE_CONTAINS(r32(p+4)-image))
            return "invalid window procedure";
        window_proc = r32(p+4);
#ifdef W32_WIDE_GUI
        class_cursor=CURSOR_DEFAULT;class_menu_id=(unsigned)r32(p+32);
#endif
        class_background=r32(p+28)==STOCK_BLACK_BRUSH?0:0xffffffuL;
        c->r[0] = 1;
        return 0;
    case API_CREATE:
        c->r[0] = 0;
#ifdef W32_WIDE_GUI
        if(window_live&&a[8]==HWND_ONE&&guest_string(a[1],name,sizeof name)&&
           (!strcmp(name,"EDIT")||!strcmp(name,"Edit")||!strcmp(name,"edit"))) {
            if(edit_ever||destroying||painting||common_live||a[0]||a[3]!=EDIT_STYLE||
               a[4]>winw||a[5]>winh||a[6]<48||a[7]<22||
               a[6]>winw-a[4]||a[7]>winh-a[5]||
               !a[9]||a[9]>=0xf000uL||a[10]!=image||a[11])
                return "unsupported owned EDIT window";
            wire[0]=0;
            if(a[2]&&!guest_ansi(a[2],(char *)wire,sizeof wire))return "invalid EDIT initial text";
            if(!edit_replace((const char *)wire))return "unsupported EDIT initial text";
            edit.id=(unsigned)a[9];edit.width=(unsigned)a[6];edit.height=(unsigned)a[7];
            if(!w32_edit_open(&edit,(int)a[4],(int)a[5],(int)a[6],(int)a[7]))return 0;
            edit_user_data=0;edit_live=edit_ever=1;c->r[0]=EDIT_HWND;return 0;
        }
#endif
        if (window_live || !window_proc || a[0] || (a[3]!=0x00c80000uL && a[3]!=0x00ca0000uL) ||
            a[4]>1024 || a[5]>1024 || a[6]<128 || a[6]>1024 ||
            a[7]<80 || a[7]>768 || a[8] || a[9] || a[10]!=image || a[11] ||
            !guest_string(a[1],name,sizeof name) || strcmp(name,class_name) ||
            !guest_string(a[2],title,sizeof title))
            return "unsupported CreateWindowExA";
#ifdef W32_WIDE_GUI
        if(!menu_load(class_menu_id))return "invalid or unsupported RT_MENU resource";
#endif
#ifdef W32_NANOX
        if (!w32_window_open(title,(int)a[4],(int)a[5],(int)a[6],(int)a[7],class_background))
            return 0;
#else
        return "CreateWindowExA: Nano-X backend unavailable";
#endif
#ifdef W32_WIDE_GUI
        if(class_menu.count&&!w32_menu_attach(&class_menu)) {
            w32_window_close();class_menu.count=0;return "class menu does not fit this window";
        }
        if(class_cursor!=CURSOR_DEFAULT&&(!w32_window_cursor_kind(cursor_kind(class_cursor)))) {
            w32_window_close();return "Nano-X class cursor assignment failed";
        }
        parent_user_data=edit_user_data=0;window_live=1;cursor_value=class_cursor;
#else
        window_live = 1;cursor_value=CURSOR_DEFAULT;
#endif
        winw = (unsigned)a[6] - 4u;
        winh = (unsigned)a[7] - 24u;
#ifdef W32_WIDE_GUI
        if(class_menu.count)winh-=MENU_HEIGHT;
#endif
        /* CREATESTRUCTA in read-only interpreted scratch memory. */
        for (i = 0; i < sizeof create_struct; ++i) create_struct[i]=0;
        w32(create_struct+4,image);
#ifdef W32_WIDE_GUI
        if(class_menu.count)w32(create_struct+8,MENU_FIRST);
#endif
        w32(create_struct+16,a[7]); w32(create_struct+20,a[6]);
        w32(create_struct+24,a[5]); w32(create_struct+28,a[4]);
        w32(create_struct+32,a[3]); w32(create_struct+36,a[2]);
        w32(create_struct+40,a[1]);
        return start_callback(c,CB_NCCREATE,WM_NCCREATE,0,CREATE_BASE) ? 0 :
            "cannot call WM_NCCREATE";
    case API_SHOW:
        /* Fixed-size single-window runtime: SW_SHOW, SW_MINIMIZE,
           SW_RESTORE. No taskbar or interactive minimize button yet. */
        c->r[0]=0;
        if(!window_live||a[0]!=HWND_ONE||destroying||painting||common_live||
           (a[1]!=5&&a[1]!=6&&a[1]!=9))return "unsupported ShowWindow";
        i=visible;c->r[0]=i;
        if(a[1]==6) {
            if(iconic)return 0;
#ifdef W32_NANOX
            if(!w32_window_minimize())return "Nano-X minimize failed";
#endif
            iconic=visible=1;initial_invalid=1;
            if(!start_callback(c,CB_SHOWSIZE,WM_SIZE,1,0))return "cannot send minimized WM_SIZE";
            c->frames[c->depth-1].value=i;return 0;
        }
        if(iconic&&a[1]==5)return 0;
#ifdef W32_NANOX
        if(!w32_window_show())return "Nano-X show failed";
#endif
        if(!visible||iconic)initial_invalid=1;
        visible=1;
        if(iconic) {
            iconic=0;
            if(!start_callback(c,CB_SHOWSIZE,WM_SIZE,0,((U32)winh<<16)|winw))
                return "cannot send restored WM_SIZE";
            c->frames[c->depth-1].value=i;
        }
        return 0;
    case API_ISICONIC:
        c->r[0]=window_live&&a[0]==HWND_ONE&&iconic;
        return 0;
    case API_SETCURSOR:
        /* NULL or the runtime default handle, only our own window. */
#ifdef W32_WIDE_GUI
        if(!window_live||destroying||(a[0]&&!cursor_known(a[0])))return "unsupported SetCursor";
        if(!w32_window_cursor_kind(cursor_kind(a[0])))return "Nano-X cursor assignment failed";
#else
        if(!window_live||destroying||(a[0]&&a[0]!=CURSOR_DEFAULT))
            return "unsupported SetCursor";
#ifdef W32_NANOX
        if(!w32_window_cursor(a[0]==0))return "Nano-X cursor assignment failed";
#else
        return "SetCursor: Nano-X backend unavailable";
#endif
#endif
        c->r[0]=cursor_value;cursor_value=a[0];return 0;
#ifdef W32_WIDE_GUI
    case API_POSTMESSAGE:
        c->r[0]=0;
        if(!window_live||destroying||a[0]!=HWND_ONE){local_last_error=1400;return 0;}
        if(!post_allowed(a[1],a[2],a[3])){local_last_error=87;return 0;}
        if(!post_push(&posts,a[1],a[2],a[3])){local_last_error=1816;return 0;}
        c->r[0]=1;return 0;
    case API_PEEKMESSAGE:
        peek=1;
        if(a[4]!=1u)return "only PM_REMOVE PeekMessageA supported";
        /* fall through: one unfiltered message, same dispatch ownership */
#endif
    case API_GETMESSAGE:
        if (a[1] || a[2] || a[3] || c->depth || dispatchable)
            return "only unfiltered main-thread GetMessageA supported";
        p = GUI_OUT(a[0],28); /* classic MSG uses the first 28 bytes */
        if (!p) return "invalid MSG buffer";
        if (quitting) {
            memset(p,0,28);w32(p+4,WM_QUIT);
            w32(p+8,quitcode);GUI_COMMIT(a[0],28);
#ifdef W32_WIDE_GUI
            if(peek){quitting=0;c->r[0]=1;return 0;}
#endif
            c->r[0] = 0;
            return 0;
        }
        if (!window_live || !visible || destroying) return "no active window";
        key=character=0;
#ifdef W32_WIDE_GUI
        /* Preserve arrival order around a real key's translated character:
           posts already queued when TranslateMessage ran precede it; later
           posts follow it. Other posted messages precede input/paint. */
        if(posts.count&&(!pending_char||posted_before_char)){
            if(!post_pop(&posts,&item))return "invalid owned post queue";
            if(pending_char&&posted_before_char)--posted_before_char;
            m=(unsigned)item.message;posted=1;
        } else
#endif
        if(pending_char) {
#ifdef W32_WIDE_GUI
            m=pending_char_message;pending_char_message=0;
            target=pending_char_hwnd;pending_char_hwnd=0;mods=pending_char_mods;pending_char_mods=0;posted_before_char=0;
#else
            m=WM_CHAR;
#endif
            key=pending_char;pending_char=0;
        }
        else if(paint_pending&&!iconic) {
            m=WM_PAINT;
            next_paint_erase=paint_erase||initial_invalid;
#ifdef W32_NANOX
            if(w32_window_take_exposure())next_paint_erase=1;
#endif
            paint_pending=paint_erase=initial_invalid=0;
        }
#ifdef W32_NANOX
        else {
            do {
#ifdef W32_WIDE_GUI
                i=w32_window_event(&m,&key,&character,&mods,&target,(int)peek);
                if(!i)return "Nano-X event failure";
                if(i==2u){c->r[0]=0;return 0;}
#else
                if(!w32_window_event(&m,&key,&character))return "Nano-X event failure";
#endif
            } while(m==WM_PAINT&&iconic);
            if(m==WM_PAINT){next_paint_erase=1;initial_invalid=0;}
        }
#else
        else return "GetMessageA: Nano-X backend unavailable";
#endif
        memset(p,0,28);last_msg=m;last_wp=key;
#ifdef W32_WIDE_GUI
        if(posted){last_wp=item.wp;last_lp=item.lp;}
        else last_lp=m==WM_INITMENUPOPUP?(U32)(key-MENU_FIRST-1u):w32_key_lparam(m);
#else
        last_lp=(m==WM_KEYDOWN||m==WM_CHAR)?1uL:0uL;
#endif
        last_char=character;
#ifdef W32_WIDE_GUI
        last_mods=mods;last_hwnd=target;
        w32(p,last_hwnd);
#else
        w32(p,HWND_ONE);
#endif
        w32(p+4,last_msg); w32(p+8,last_wp); w32(p+12,last_lp);GUI_COMMIT(a[0],28);
        dispatchable=1;
        c->r[0] = 1;
        return 0;
    case API_TRANSLATE:
        p=GUI_IN(a[0],28);
        if(!window_live||!dispatchable||!p||c->depth||
#ifdef W32_WIDE_GUI
           r32(p)!=last_hwnd||
#else
           r32(p)!=HWND_ONE||
#endif
           r32(p+4)!=last_msg||r32(p+8)!=last_wp||r32(p+12)!=last_lp)
            return "unsupported TranslateMessage";
        c->r[0]=0;
#ifdef W32_WIDE_GUI
        if(last_hwnd==EDIT_HWND&&(!edit_live||!edit.enabled))return 0;
        if((last_msg==WM_KEYDOWN||last_msg==WM_SYSKEYDOWN)&&last_char&&!pending_char) {
            pending_char_message=last_msg==WM_SYSKEYDOWN?WM_SYSCHAR:WM_CHAR;
            pending_char_hwnd=last_hwnd;pending_char_mods=last_mods;posted_before_char=posts.count;
#else
        if(last_msg==WM_KEYDOWN&&last_char&&!pending_char) {
#endif
            pending_char=last_char;last_char=0;c->r[0]=1;
        }
        return 0;
    case API_UPDATEWINDOW:
        c->r[0]=0;
        if(!window_live||a[0]!=HWND_ONE||destroying||painting||common_live)return 0;
        c->r[0]=1;
        if(!visible||iconic)return 0;
        next_paint_erase=paint_erase||initial_invalid;
        i=0;
#ifdef W32_NANOX
        i=(unsigned)w32_window_take_exposure();
        if(i)next_paint_erase=1;
#endif
        if(!paint_pending&&!initial_invalid&&!i)return 0;
        paint_pending=paint_erase=initial_invalid=0;
        return start_callback(c,CB_UPDATE,WM_PAINT,0,0)?0:"cannot synchronously dispatch UpdateWindow";
    case API_DISPATCH:
        p = GUI_IN(a[0],28);
        if (!window_live || !dispatchable || !p || c->depth ||
#ifdef W32_WIDE_GUI
            r32(p)!=last_hwnd ||
#else
            r32(p)!=HWND_ONE ||
#endif
            r32(p+4)!=last_msg || r32(p+8)!=last_wp || r32(p+12)!=last_lp)
            return "unsupported DispatchMessageA";
        dispatchable=0;
#ifdef W32_WIDE_GUI
        if(last_hwnd==EDIT_HWND) {
            c->r[0]=0;
            if(!edit_live)return "stale EDIT message";
            if(!edit.enabled)return 0;
            if(last_msg==WM_KEYDOWN&&!(last_mods&~4u)) {
                if(edit_navigation((unsigned)last_wp,last_mods&4u))w32_edit_redraw();
            } else if(last_msg==WM_CHAR&&!(last_mods&(8u|16u|0x8000u))) {
                pen=edit_char((unsigned)last_wp);
                if(pen) {
                    n=pen>0?EN_UPDATE:EN_MAXTEXT;
                    return start_callback(c,pen>0?CB_EDIT_UPDATE:CB_EDIT_LIMIT,
                        WM_COMMAND,((U32)n<<16)|edit.id,EDIT_HWND)?0:"cannot notify edit owner";
                }
            }
            return 0;
        }
#endif
        return start_callback(c,CB_DISPATCH,last_msg,last_wp,last_lp) ? 0 :
            "cannot dispatch window message";
    case API_BEGINPAINT:
        p = GUI_OUT(a[1],64);
        if (!window_live || a[0]!=HWND_ONE || !p || painting || common_live || iconic ||
            !c->depth || c->frames[c->depth-1].msg!=WM_PAINT)
            return "BeginPaint outside WM_PAINT";
        memset(p,0,64); w32(p,DC_ONE); w32(p+16,winw); w32(p+20,winh);GUI_COMMIT(a[1],64);
        painting=a[1];
        reset_dc(&screen_dc);
#ifdef W32_NANOX
        w32_window_beginpaint((int)next_paint_erase,class_background);
#endif
        c->r[0]=DC_ONE;
        return 0;
    case API_SYSMETRICS:
        c->r[0]=0;
        if(a[0]!=0&&a[0]!=1&&a[0]!=4)return 0;
#ifdef W32_NANOX
        if(w32_display_open())c->r[0]=w32_system_metric((unsigned)a[0]);
        return 0;
#else
        return "GetSystemMetrics: Nano-X backend unavailable";
#endif
    case API_GETDC:
        c->r[0]=0;
        if(!a[0]) {
            /* Metrics/stock font only: no root-window drawing. */
            if(display_dc_live)return 0;
#ifdef W32_NANOX
            if(!w32_display_open())return 0;
#else
            return "GetDC: Nano-X backend unavailable";
#endif
            display_dc_live=1;reset_dc(&display_dc);
            c->r[0]=DISPLAY_DC;return 0;
        }
        if(!window_live||a[0]!=HWND_ONE||destroying||painting||common_live)return 0;
        common_live=1;reset_dc(&screen_dc);c->r[0]=COMMON_DC;
        return 0;
    case API_RELEASEDC:
        c->r[0]=0;
        if(!a[0]&&a[1]==DISPLAY_DC&&display_dc_live) {
            display_dc_live=0;c->r[0]=1;return 0;
        }
        if(a[0]!=HWND_ONE||a[1]!=COMMON_DC||!common_live)return 0;
#ifdef W32_NANOX
        w32_window_flush();
#endif
        common_live=0;c->r[0]=1;return 0;
#ifdef W32_WIDE_GUI
    case API_ENABLEWINDOW:
        c->r[0]=0;
        if(window_live&&!destroying&&a[0]==HWND_ONE){local_last_error=50;return 0;}
        if(!window_live||!edit_live||destroying||a[0]!=EDIT_HWND){local_last_error=1400;return 0;}
        n=!edit.enabled;pen=w32_edit_enable(a[1]!=0);
        if(pen<0)return "Nano-X EDIT enable rollback could not be verified";
        if(!pen){local_last_error=31;return 0;}
        if(!edit.enabled){
            if(last_hwnd==EDIT_HWND)last_char=0;
            if(pending_char&&pending_char_hwnd==EDIT_HWND){
                pending_char=pending_char_message=pending_char_hwnd=pending_char_mods=posted_before_char=0;
            }
        }
        /* Win32 returns previous disabled state, not a success Boolean. */
        c->r[0]=n;return 0;
    case API_MOVEWINDOW:
        c->r[0]=0;
        /* Only the existing owned EDIT and repaint=TRUE. The parent stays
           fixed, and the child rectangle must remain within its client. */
        if(!window_live||!edit_live||destroying||painting||common_live||iconic||
           a[0]!=EDIT_HWND||!a[5]||a[1]>winw||a[2]>winh||
           a[3]<48u||a[4]<22u||a[3]>winw-a[1]||a[4]>winh-a[2])return 0;
        pen=w32_edit_move((int)a[1],(int)a[2],(int)a[3],(int)a[4]);
        if(pen<0)return "Nano-X EDIT move rollback or focus could not be verified";
        c->r[0]=(unsigned)pen;return 0;
    case API_LASTPOPUP:
        /* This Win32 subset owns no top-level popups. Its transient Nano-X
           menu surface is chrome, not a guest HWND. */
        c->r[0]=window_live&&!destroying&&(a[0]==HWND_ONE||(edit_live&&a[0]==EDIT_HWND))?a[0]:0;
        return 0;
    case API_SCREENTOCLIENT:
    case API_CHILDFROMPOINT:
        c->r[0]=0;
        if(!window_live||destroying||(a[0]!=HWND_ONE&&(a[0]!=EDIT_HWND||!edit_live))||
           !w32_window_geometry((unsigned)a[0],&g))return 0;
        if(api==API_SCREENTOCLIENT){
            p=GUI_IN(a[1],8);if(!p)return "invalid ScreenToClient POINT";
            l=r32(p);t=r32(p+4);
            /* Both origins are nonnegative, but a negative LONG close to
               INT32_MIN cannot be translated without signed overflow. */
            if((l>=0x80000000uL&&l<0x80000000uL+g.x)||
               (t>=0x80000000uL&&t<0x80000000uL+g.y))return 0;
            p=GUI_OUT(a[1],8);if(!p)return "invalid ScreenToClient POINT output";
            w32(p,l-g.x);w32(p+4,t-g.y);GUI_COMMIT(a[1],8);
            c->r[0]=1;return 0;
        }
        /* POINT is by value, in parent-client coordinates, including the
           child outer border. A negative LONG is outside either rectangle. */
        if(a[1]>=g.width||a[2]>=g.height)return 0;
        c->r[0]=a[0];
        if(a[0]==HWND_ONE&&edit_live){
            if(!w32_window_geometry(EDIT_HWND,&child_geometry)||
               child_geometry.outer_x<g.x||child_geometry.outer_y<g.y){c->r[0]=0;return 0;}
            l=child_geometry.outer_x-g.x;t=child_geometry.outer_y-g.y;
            if(a[1]>=l&&a[1]-l<child_geometry.outer_width&&
               a[2]>=t&&a[2]-t<child_geometry.outer_height)c->r[0]=EDIT_HWND;
        }
        return 0;
#endif
    case API_CLIENTRECT:
        c->r[0]=0;
#ifdef W32_WIDE_GUI
        if(edit_live&&a[0]==EDIT_HWND) {
            p=GUI_OUT(a[1],16);if(!p)return "invalid EDIT client RECT";
            w32(p,0);w32(p+4,0);w32(p+8,edit.width-2u);w32(p+12,edit.height-2u);
            GUI_COMMIT(a[1],16);c->r[0]=1;return 0;
        }
#endif
        if (!window_live || a[0]!=HWND_ONE) return 0;
        p=GUI_OUT(a[1],16);
        if (!p) return "invalid GetClientRect RECT";
        w32(p,0);w32(p+4,0);w32(p+8,winw);w32(p+12,winh);GUI_COMMIT(a[1],16);
        c->r[0]=1;return 0;
    case API_TEXTCOLOR:
    case API_BKCOLOR:
        c->r[0]=CLR_INVALID;
        d=lookup_dc(a[0]);
        if (!d || a[1]>0xffffffuL) return 0;
        if (api==API_TEXTCOLOR) { c->r[0]=d->text_color;d->text_color=a[1]; }
        else { c->r[0]=d->bk_color;d->bk_color=a[1]; }
        return 0;
    case API_BKMODE:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d || (a[1]!=OPAQUE&&a[1]!=TRANSPARENT)) return 0;
        c->r[0]=d->bk_mode;d->bk_mode=(unsigned)a[1];return 0;
    case API_TEXTOUT:
    case API_EXTTEXTOUT:
    case API_TEXTSIZE:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d) return 0;
        if (api==API_TEXTSIZE) {
            if (!a[2] || a[2]>=sizeof buf) return 0;
            n=(unsigned)a[2];p=GUI_IN(a[1],n);
        } else {
            if (!dc_extent(d,&width,&height) || mono_target(d) || a[1]>=width || a[2]>=height) return 0;
            if (api==API_EXTTEXTOUT) {
                /* Wonderland's ETO_OPAQUE whole-row use, no lpDx array.
                 * Optional empty text is supported for erasing a row. */
                if (a[3]!=2u || a[7] || a[6]>=sizeof buf) return 0;
                p=GUI_IN(a[4],16);
                if (!p) return "invalid ExtTextOutA RECT";
                l=r32(p);t=r32(p+4);r=r32(p+8);b=r32(p+12);
                if (l>=r || t>=b || r>width || b>height) return 0;
                n=(unsigned)a[6];p=n?GUI_IN(a[5],n):0;
            } else {
                if (a[4]>=sizeof buf) return 0;
                n=(unsigned)a[4];p=n?GUI_IN(a[3],n):0;
            }
        }
        if (n&&!p) return "invalid GDI text string";
        for (i=0;i<n;++i) {
            if (p[i]<32 || p[i]>126) return "GDI text: printable ASCII only";
            buf[i]=(char)p[i];
        }
        buf[n]=0;
#ifdef W32_NANOX
        if (api==API_TEXTSIZE) {
            p=GUI_OUT(a[3],8);
            if (!p) return "invalid GetTextExtentPoint32A SIZE";
            if (!w32_gdi_text_size(d->font==STOCK_SYSTEM_FIXED,buf,n,&tw,&th)) return 0;
            w32(p,tw);w32(p+4,th);GUI_COMMIT(a[3],8);
        } else if (api==API_EXTTEXTOUT) {
            if (n && (!w32_gdi_text_size(d->font==STOCK_SYSTEM_FIXED,buf,n,&tw,&th) ||
                a[1]<l || a[2]<t || !in_range(a[1],tw,r) || !in_range(a[2],th,b))) return 0;
            if (d==&memory_dc) w32_bitmap_fill((int)l,(int)t,(int)r,(int)b,d->bk_color);
            else w32_window_fill((int)l,(int)t,(int)r,(int)b,d->bk_color);
            if (n && !w32_gdi_text(d==&memory_dc,d->font==STOCK_SYSTEM_FIXED,
                (int)a[1],(int)a[2],buf,n,d->text_color,d->bk_color,0)) return 0;
        } else if (n && !w32_gdi_text(d==&memory_dc,d->font==STOCK_SYSTEM_FIXED,
            (int)a[1],(int)a[2],buf,n,d->text_color,d->bk_color,d->bk_mode==OPAQUE)) return 0;
#else
        (void)tw;(void)th;
        (void)buf;
        return "GDI text: Nano-X backend unavailable";
#endif
        c->r[0]=1;return 0;
    case API_TEXTMETRICS:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d) return 0;
        p=GUI_OUT(a[1],56);
        if (!p) return "invalid GetTextMetricsA TEXTMETRIC";
#ifdef W32_NANOX
        if (!w32_gdi_text_metrics(d->font==STOCK_SYSTEM_FIXED,&fm)) return 0;
        memset(p,0,56);
        w32(p,fm.height);w32(p+4,fm.ascent);w32(p+8,fm.height-fm.ascent);
        w32(p+16,fm.leading);w32(p+20,fm.average);w32(p+24,fm.maximum);w32(p+28,400);
        w32(p+36,96);w32(p+40,96); /* logical raster DPI convention */
        p[44]=32;p[45]=126;p[46]='?';p[47]=' ';
        p[51]=fm.fixed?0:1;GUI_COMMIT(a[1],56); /* TMPF_FIXED_PITCH is inverted */
        c->r[0]=1;
#endif
        return 0;
    case API_DEVCAPS:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d) return 0;
#ifdef W32_NANOX
        if (a[1]<=65535uL)c->r[0]=w32_gdi_caps((unsigned)a[1]);
#endif
        return 0;
    case API_ENDPAINT:
        if (!painting || a[0]!=HWND_ONE || a[1]!=painting)
            return "unmatched EndPaint";
#ifdef W32_NANOX
        w32_window_endpaint();
#endif
        painting=0;
        c->r[0]=1;
        return 0;
    case API_INVALIDATE:
        if (!window_live || a[0]!=HWND_ONE || a[1] || a[2]>1 || destroying)
            return "only whole-window invalidation supported";
        paint_pending=1;if(a[2])paint_erase=1;
        c->r[0]=1;
        return 0;
    case API_SETTIMER:
        if (!window_live || a[0]!=HWND_ONE || a[1]!=1 || a[2]<10 ||
            a[2]>5000 || a[3]) return "only one WM_TIMER, no TIMERPROC supported";
#ifdef W32_NANOX
        c->r[0]=w32_window_settimer((unsigned)a[2])?1u:0u;
#else
        c->r[0]=0;
#endif
        if (c->r[0]) timer_period=(unsigned)a[2];
        return 0;
    case API_KILLTIMER:
        if (!window_live || a[0]!=HWND_ONE || a[1]!=1 || !timer_period) {
            c->r[0]=0; return 0;
        }
#ifdef W32_NANOX
        w32_window_settimer(0);
#endif
        timer_period=0; c->r[0]=1; return 0;
    case API_BRUSH:
        c->r[0]=0;
        if (a[0]>0xffffffuL) return "unsupported COLORREF";
        for (i=0;i<BRUSH_COUNT;++i) if (!brushes[i].used) {
            brushes[i].used=1; brushes[i].color=a[0];
            c->r[0]=BRUSH_BASE+i;
            break;
        }
        return 0;
    case API_PEN:
        c->r[0]=0;
        /* PS_SOLID, width 0 or 1 in MM_TEXT. Stock NULL_PEN is available. */
        if (a[0] || a[1]>1u || a[2]>0xffffffuL) return 0;
        for (i=0;i<PEN_COUNT;++i) if (!pens[i].used) {
            pens[i].used=1;pens[i].color=a[2];c->r[0]=PEN_BASE+i;break;
        }
        return 0;
    case API_STOCK:
        c->r[0]=0;
        if (a[0]==0 || (a[0]>=4 && a[0]<=8) || a[0]==13 || a[0]==16)
            c->r[0]=STOCK_BASE+a[0];
        return 0;
    case API_DELETEOBJECT:
        c->r[0]=0;
        if (is_selected(a[0])) return 0;
        if (a[0]>=PEN_BASE && a[0]<PEN_BASE+PEN_COUNT &&
            pens[(unsigned)(a[0]-PEN_BASE)].used) {
            pens[(unsigned)(a[0]-PEN_BASE)].used=0;c->r[0]=1;
        }
        if (a[0]>=BRUSH_BASE && a[0]<BRUSH_BASE+BRUSH_COUNT &&
            brushes[(unsigned)(a[0]-BRUSH_BASE)].used) {
            brushes[(unsigned)(a[0]-BRUSH_BASE)].used=0; c->r[0]=1;
        }
        if (a[0]==BMP_ONE && bitmap_live && selected_bitmap!=BMP_ONE) {
#ifdef W32_NANOX
            if(!bitmap_mono)w32_bitmap_destroy();
#endif
            bitmap_live=bitmapw=bitmaph=bitmap_mono=0; c->r[0]=1;
        }
        return 0;
    case API_MEMDC:
        c->r[0]=0;
        /* One screen-compatible DC; default stock monochrome bitmap is
         * represented only as a selectable restore handle. */
        if (lookup_dc(a[0])!=&screen_dc || memdc_live) return 0;
        memdc_live=1; selected_bitmap=BMP_STOCK;
        reset_dc(&memory_dc);c->r[0]=MEMDC_ONE;
        return 0;
    case API_BITMAP:
        c->r[0]=0;
        /* A screen-compatible color bitmap, not a memory DC's monochrome
         * default. Keep the allocation small on target. */
        if (lookup_dc(a[0])!=&screen_dc || bitmap_live ||
            !a[1] || !a[2] || a[1]>BMP_LIMIT || a[2]>BMP_LIMIT) return 0;
#ifdef W32_NANOX
        if (!w32_bitmap_create((int)a[1],(int)a[2])) return 0;
#else
        return 0;
#endif
        bitmapw=(unsigned)a[1]; bitmaph=(unsigned)a[2];
        bitmap_mono=0;bitmap_live=1; c->r[0]=BMP_ONE; return 0;
    case API_CREATEBITMAP:
        c->r[0]=0;
        /* One 1-plane, 1-bit DDB, NULL initial bits, bounded 64x64.
           A zero dimension is the documented 1x1 monochrome bitmap.
           Non-NULL packed DDB input and larger/color allocations are
           intentionally unsupported, not silently approximated. */
        if(bitmap_live||a[2]!=1||a[3]!=1||a[4]||a[0]>BMP_LIMIT||a[1]>BMP_LIMIT)return 0;
        bitmapw=(unsigned)a[0];bitmaph=(unsigned)a[1];
        if(!bitmapw||!bitmaph)bitmapw=bitmaph=1;
        memset(mono_bits,0,sizeof mono_bits);
        bitmap_mono=bitmap_live=1;c->r[0]=BMP_ONE;return 0;
    case API_SELECT:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d) return 0;
        if (a[1]==STOCK_SYSTEM_FONT || a[1]==STOCK_SYSTEM_FIXED) {
#ifdef W32_NANOX
            if (!w32_gdi_font(a[1]==STOCK_SYSTEM_FIXED)) return 0;
#endif
            c->r[0]=d->font;d->font=a[1];return 0;
        }
        if (brush_color(a[1],&bc)>=0) {
            c->r[0]=d->brush;d->brush=a[1];return 0;
        }
        if (pen_color(a[1],&pc)>=0) {
            c->r[0]=d->pen;d->pen=a[1];return 0;
        }
        if (d==&memory_dc &&
            (a[1]==BMP_STOCK || (a[1]==BMP_ONE && bitmap_live))) {
            c->r[0]=selected_bitmap;selected_bitmap=a[1];
        }
        return 0;
    case API_DELETEDC:
        c->r[0]=0;
        if (a[0]!=MEMDC_ONE || !memdc_live) return 0;
        memdc_live=0; selected_bitmap=0; c->r[0]=1; return 0;
    case API_BITBLT:
        c->r[0]=0;
        /* Unscaled memory-to-screen SRCCOPY; selected mono DDB also
           supports indexed SRCINVERT with destination color expansion. */
        if (lookup_dc(a[0])!=&screen_dc || a[5]!=MEMDC_ONE ||
            !memdc_live || selected_bitmap!=BMP_ONE || !bitmap_live ||
            (a[8]!=SRCCOPY && (!bitmap_mono||a[8]!=SRCINVERT)) || !a[3] || !a[4] ||
            !in_range(a[1],a[3],winw) || !in_range(a[2],a[4],winh) ||
            !in_range(a[6],a[3],bitmapw) || !in_range(a[7],a[4],bitmaph)) return 0;
#ifdef W32_NANOX
        if(bitmap_mono) {
            if(a[8]==SRCINVERT&&!w32_gdi_xor_supported())return 0;
            mono_blt((unsigned)a[1],(unsigned)a[2],(unsigned)a[3],(unsigned)a[4],
                     (unsigned)a[6],(unsigned)a[7],screen_dc.text_color,screen_dc.bk_color,a[8]==SRCINVERT);
        } else w32_bitmap_blt((int)a[1],(int)a[2],(int)a[3],(int)a[4],(int)a[6],(int)a[7]);
#endif
        c->r[0]=1; return 0;
    case API_FILLRECT:
        if (brush_color(a[2],&bc)!=1)
            return "unsupported FillRect context or brush";
        p=GUI_IN(a[1],16);
        if (!p) return "invalid FillRect RECT";
        l=r32(p);t=r32(p+4);r=r32(p+8);b=r32(p+12);
        d=lookup_dc(a[0]);
        if (!d || !dc_extent(d,&width,&height))
            return "unsupported FillRect context or brush";
        if (l>r || t>b || r>width || b>height)
            return "FillRect outside supported client coordinates";
        if(mono_target(d)) {
            if(!mono_binary(bc))return 0;
            mono_fill((unsigned)l,(unsigned)t,(unsigned)(r-l),(unsigned)(b-t),bc!=0,0);
            c->r[0]=1;return 0;
        }
#ifdef W32_NANOX
        if (r>l&&b>t) {
            if (d==&memory_dc) w32_bitmap_fill((int)l,(int)t,(int)r,(int)b,bc);
            else w32_window_fill((int)l,(int)t,(int)r,(int)b,bc);
        }
#endif
        c->r[0]=1;return 0;
    case API_MOVETO:
    case API_LINETO:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d || !dc_extent(d,&width,&height) || a[1]>=width || a[2]>=height)
            return 0;
        if (api==API_MOVETO) {
            if (a[3]) {
                p=GUI_OUT(a[3],8);
                if (!p) return "invalid MoveToEx POINT";
                w32(p,d->x);w32(p+4,d->y);GUI_COMMIT(a[3],8);
            }
        } else {
            if (d->x>=width || d->y>=height) return 0;
            pen=pen_color(d->pen,&pc);
            if (pen<0) return 0;
            if(mono_target(d)) {
                if(pen) {
                    if(d->rop2!=R2_NOT&&!mono_binary(pc))return 0;
                    mono_line((int)d->x,(int)d->y,(int)a[1],(int)a[2],
                              d->rop2==R2_NOT||pc!=0,d->rop2!=R2_COPYPEN);
                }
            } else {
#ifdef W32_NANOX
            if (pen && (d->x!=a[1] || d->y!=a[2]))
                w32_gdi_line(d==&memory_dc,(int)d->x,(int)d->y,(int)a[1],(int)a[2],
                             d->rop2==R2_NOT?0xffffffuL:pc,d->rop2!=R2_COPYPEN);
#endif
            }
        }
        d->x=a[1];d->y=a[2];c->r[0]=1;return 0;
    case API_RECT:
    case API_ELLIPSE:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        l=a[1];t=a[2];r=a[3];b=a[4];
        if (!d || !dc_extent(d,&width,&height) || mono_target(d) || l>=r || t>=b || r>width || b>height ||
            d->rop2!=R2_COPYPEN) return 0;
        if (api==API_ELLIPSE && (r-l>ELLIPSE_LIMIT || b-t>ELLIPSE_LIMIT)) return 0;
        pen=pen_color(d->pen,&pc);brush=brush_color(d->brush,&bc);
        if (pen<0 || brush<0) return 0;
#ifdef W32_NANOX
        if (api==API_RECT) w32_gdi_rect(d==&memory_dc,(int)l,(int)t,(int)r,(int)b,pen,pc,brush,bc);
        else w32_gdi_ellipse(d==&memory_dc,(int)l,(int)t,(int)r,(int)b,pen,pc,brush,bc);
#endif
        c->r[0]=1;return 0;
    case API_POLYGON:
    case API_POLYLINE:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d || !dc_extent(d,&width,&height) || mono_target(d) || d->rop2!=R2_COPYPEN ||
            a[2]<(api==API_POLYGON?3u:2u) || a[2]>POLYGON_LIMIT) return 0;
        n=(unsigned)a[2];
        p=GUI_IN(a[1],n*8u);
        if (!p) return "invalid polygon POINT array";
        for(i=0;i<n;++i) {
            l=r32(p+i*8u);t=r32(p+i*8u+4u);
            if (l>=width || t>=height) return 0;
#ifdef W32_NANOX
            points[i].x=(int)l;points[i].y=(int)t;
#endif
        }
        pen=pen_color(d->pen,&pc);brush=brush_color(d->brush,&bc);
        if (pen<0 || brush<0) return 0;
#ifdef W32_NANOX
        w32_gdi_polygon(d==&memory_dc,points,n,api==API_POLYGON,
                       pen,pc,api==API_POLYGON&&brush,bc);
#endif
        c->r[0]=1;return 0;
    case API_SETPIXEL:
        c->r[0]=CLR_INVALID;
        d=lookup_dc(a[0]);
        if(!d||!dc_extent(d,&width,&height)||a[1]>=width||a[2]>=height||
           a[3]>0xffffffuL)return 0;
        if(mono_target(d)) {
            if(!mono_binary(a[3]))return 0;
            mono_put((unsigned)a[1],(unsigned)a[2],a[3]!=0,0);
            c->r[0]=a[3];return 0;
        }
#ifdef W32_NANOX
        c->r[0]=w32_gdi_pixel(d==&memory_dc,(int)a[1],(int)a[2],a[3]);
#endif
        return 0;
    case API_ROP2:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d || (a[1]!=R2_COPYPEN && a[1]!=R2_XORPEN && a[1]!=R2_NOT)) return 0;
#ifdef W32_NANOX
        if (a[1]!=R2_COPYPEN && !mono_target(d) && !w32_gdi_xor_supported()) return 0;
#endif
        c->r[0]=d->rop2;d->rop2=(unsigned)a[1];return 0;
    case API_PATBLT:
        c->r[0]=0;
        d=lookup_dc(a[0]);
        if (!d || !dc_extent(d,&width,&height) ||
            !in_range(a[1],a[3],width) || !in_range(a[2],a[4],height))return 0;
        if (a[5]==PATCOPY || a[5]==PATINVERT) {
            brush=brush_color(d->brush,&bc);
            if (brush<0) return 0;
            if (!brush) { c->r[0]=1;return 0; }
            xormode=a[5]==PATINVERT;
        } else if (a[5]==DSTINVERT) { xormode=1;bc=0xffffffuL; }
        else if (a[5]==BLACKNESS) bc=0;
        else if (a[5]==WHITENESS) bc=0xffffffuL;
        else return 0;
        if(mono_target(d)) {
            if(!mono_binary(bc))return 0;
            mono_fill((unsigned)a[1],(unsigned)a[2],(unsigned)a[3],(unsigned)a[4],bc!=0,xormode);
            c->r[0]=1;return 0;
        }
#ifdef W32_NANOX
        if (xormode&&!w32_gdi_xor_supported())return 0;
        if (a[3]&&a[4]) w32_gdi_patblt(d==&memory_dc,(int)a[1],(int)a[2],
                                      (int)a[3],(int)a[4],bc,xormode);
#else
        (void)xormode;
#endif
        c->r[0]=1;return 0;
    case API_DEFAULT:
        if (!window_live || a[0]!=HWND_ONE) return "invalid DefWindowProcA";
        if (a[1]==WM_NCCREATE) { c->r[0]=1; return 0; }
        if(a[1]==WM_SYSCOMMAND&&(a[2]&0xfff0u)==SC_CLOSE) {
            if(destroying||painting||common_live)return "unsupported system close";
            c->r[0]=0;
            return start_callback(c,CB_DEFAULT_CLOSE,WM_CLOSE,0,0)?0:"cannot dispatch system close";
        }
        if (a[1]!=WM_CLOSE) { c->r[0]=0; return 0; }
        /* Default WM_CLOSE follows DestroyWindow. */
        /* fall through */
    case API_DESTROY:
#ifdef W32_WIDE_GUI
        if(edit_live&&a[0]==EDIT_HWND) {
            if(destroying||painting||common_live)return "invalid DestroyWindow for EDIT";
            w32_edit_close();edit_user_data=0;edit_live=0;c->r[0]=1;return 0;
        }
#endif
        if (!window_live || a[0]!=HWND_ONE || destroying || painting || common_live)
            return "unsupported DestroyWindow";
        destroying=1;
        return start_callback(c,CB_DESTROY,WM_DESTROY,0,0) ? 0 :
            "cannot destroy window";
    case API_QUIT:
        quitting=1; quitcode=a[0]; c->r[0]=0; return 0;
    default:
        return "unhandled window API";
    }
}

#endif
static const char *run_pe(U32 *result)
{
    struct cpu c;
    U32 x,y,z,addr,op,m,args[12],ret,burst=0;
#if !defined(W32_ELKS_WIDE) || defined(W32_WIDE_GUI)
    U32 lastsp;
    const char *error;
#endif
#ifdef W32_ELKS_WIDE
    U8 transfer[4];
#endif
    unsigned index,api,n,oldcf;
    int cc;
    U8 *p;
    struct operand o;
    memset(&c,0,sizeof c);
    c.pc=image+entry_rva;
    c.r[4]=STACK_BASE+STACK_SIZE;
    for (steps=1;burst<BUDGET;++steps,++burst) {
#if defined(W32_ELKS_WIDE) && !defined(W32_WIDE_GUI)
        if(c.pc==CALLBACK_RETURN)return "callbacks not supported in native-wide console test";
#else
        while (c.pc==CALLBACK_RETURN) {
            error=finish_callback(&c);
            if (error) return error;
        }
#endif
        last_pc=c.pc;
        if (!fetch(&c.pc,1,&op)) return "execution left mapped code";
        last_op=op;
        if (op>=0x40 && op<=0x4f) {
            index=(unsigned)op&7u; x=c.r[index]; oldcf=c.cf;
            if (op<0x48) { add_flags(&c,x,1); c.r[index]=x+1u; }
            else { cmp_flags(&c,x,1); c.r[index]=x-1u; }
            c.cf=oldcf;
        } else if (op>=0x50 && op<=0x57) {
            x=c.r[(unsigned)op-0x50u];
            if (!push(&c.r[4],x)) return "guest stack limit exceeded";
        } else if (op>=0x58 && op<=0x5f) {
            if (!pop(&c.r[4],&x)) return "guest stack underflow";
            c.r[(unsigned)op-0x58u]=x;
        } else if (op==0x68 || op==0x6a) {
            if (!fetch(&c.pc,op==0x68?4u:1u,&x)) return "truncated PUSH immediate";
            if (op==0x6a && x>=128u) x|=0xffffff00uL;
            if (!push(&c.r[4],x)) return "guest stack limit exceeded";
        } else if (op>=0xb8 && op<=0xbf) {
            if (!fetch(&c.pc,4,&c.r[(unsigned)op-0xb8u])) return "truncated MOV immediate";
        } else if (op>=0x91&&op<=0x97) {
            index=(unsigned)op&7u;x=c.r[0];c.r[0]=c.r[index];c.r[index]=x;
        } else if(op==0x98) { /* CWDE: sign-extend AX into EAX, flags unchanged */
            x=c.r[0]&65535u;c.r[0]=(x&0x8000u)?x|0xffff0000uL:x;
        } else if(op==0x99) {
            c.r[2]=(c.r[0]>>31)?0xffffffffuL:0;
        } else if(op==0x66) {
            U32 ext;
            if(!fetch(&c.pc,1,&ext))return "unsupported operand-size prefix";
            if(ext==0x3d) {
                if(!fetch(&c.pc,2,&y))return "truncated word CMP";
                x=c.r[0]&65535u;z=(x-y)&65535u;
                logic_flags(&c,z);c.sf=(z>>15)&1u;c.cf=x<y;c.of=((x^y)&(x^z))>>15;
                continue;
            }
            if((ext!=0x85&&ext!=0x81&&ext!=0x83)||!fetch(&c.pc,1,&m)||!decode(&c,&o,(unsigned)m))
                return "unsupported operand-size prefix";
            index=((unsigned)m>>3)&7u;
            if(o.isreg)x=c.r[o.reg]&65535u;
#ifdef W32_ELKS_WIDE
            else {if(!wide_guest_read(o.addr,transfer,2))return "word operand outside image";x=r16(transfer);}
#else
            else {p=guest_bytes(o.addr,2,P_READ);if(!p)return "word operand outside image";x=r16(p);}
#endif
            if(ext==0x85) {
                x&=c.r[index]&65535u;logic_flags(&c,x);c.sf=(x>>15)&1u;
            } else {
                if(index!=7||!fetch(&c.pc,ext==0x81?2u:1u,&y))return "unsupported word CMP";
                if(ext==0x83&&y>=128u)y|=0xff00u;
                z=(x-y)&65535u;logic_flags(&c,z);c.sf=(z>>15)&1u;
                c.cf=x<y;c.of=((x^y)&(x^z))>>15;
            }
        } else if(op==0x3c||op==0xa8) {
            if(!fetch(&c.pc,1,&x))return "truncated byte immediate";
            byte_flags(&c,c.r[0]&255u,x,op==0x3c);
        } else if(op==0x05||op==0x2d) {
            if(!fetch(&c.pc,4,&x))return "truncated ADD";
            if(op==0x05){add_flags(&c,c.r[0],x);c.r[0]+=x;}else{cmp_flags(&c,c.r[0],x);c.r[0]-=x;}
        } else if (op==0x89 || op==0x8b || op==0x8d || op==0x31 || op==0x85 ||
                   op==0x83 || op==0x81 || op==0xc7 || op==0xff ||
                   op==0x03 || op==0x39 || op==0x19 || op==0x3b || op==0x09 || op==0x0b || op==0xf7 || op==0xf6 ||
                   op==0x01 || op==0x21 || op==0x23 || op==0x29 || op==0x2b || op==0x08 ||
                   op==0x3a || op==0x38 || op==0x80 || op==0x88 || op==0x8a ||
                   op==0x69 || op==0x6b || op==0xc6 || op==0xc1 || op==0xd3 || op==0xd1) {
            if (!fetch(&c.pc,1,&m)) return "missing ModRM";
            index=((unsigned)m>>3)&7u;
            if (!decode(&c,&o,(unsigned)m)) return "bad ModRM address";
            if (op==0x89) {
                if (!put_operand(&c,&o,c.r[index])) return "data access outside mapped permissions";
            } else if (op==0x8b) {
                if (!get_operand(&c,&o,&c.r[index])) return "data access outside mapped permissions";
            } else if (op==0x8d) {
                if (o.isreg) return "unsupported LEA";
                c.r[index]=o.addr;
            } else if(op==0xc6) {
                if(index||!fetch(&c.pc,1,&x)||!put_byte(&c,&o,x))
                    return "unsupported byte MOV immediate";
            } else if (op==0xc7) {
                if (index || !fetch(&c.pc,4,&x) || !put_operand(&c,&o,x))
                    return "unsupported MOV immediate";
            } else if (op==0xf6) {
                if (index || !get_byte(&c,&o,&x) || !fetch(&c.pc,1,&y))
                    return "unsupported byte TEST operand";
                x &= y;logic_flags(&c,x);c.sf=(x>>7)&1u;
            } else if(op==0x88||op==0x8a||op==0x08||op==0x3a||op==0x38||op==0x80) {
                struct operand reg;
                reg.isreg=1;reg.reg=index;reg.addr=0;
                if(op==0x80) {
                    if(index!=7||!get_byte(&c,&o,&x)||!fetch(&c.pc,1,&y))
                        return "unsupported byte arithmetic";
                    byte_flags(&c,x,y,1);
                } else if(op==0x88) {
                    if(!get_byte(&c,&reg,&x)||!put_byte(&c,&o,x))return "byte destination outside image";
                } else {
                    if(!get_byte(&c,&o,&x)||!get_byte(&c,&reg,&y))return "byte operand outside image";
                    if(op==0x8a){if(!put_byte(&c,&reg,x))return "byte destination outside image";}
                    else if(op==0x08){x|=y;byte_flags(&c,x,255u,0);if(!put_byte(&c,&o,x))return "byte destination outside image";}
                    else byte_flags(&c,op==0x3a?y:x,op==0x3a?x:y,1);
                }
            } else if(op==0x69||op==0x6b) {
                if(!get_operand(&c,&o,&x)||!fetch(&c.pc,op==0x69?4u:1u,&y))return "bad IMUL operand";
                if(op==0x6b&&y>=128u)y|=0xffffff00uL;
                c.r[index]=imul_flags(&c,x,y);
            } else if(op==0xc1||op==0xd3||op==0xd1) {
                if(!get_operand(&c,&o,&x))return "bad shift operand";
                if(op==0xc1){if(!fetch(&c.pc,1,&y))return "truncated shift";}
                else y=op==0xd1?1u:c.r[1]&255u;
                if(!shift32(&c,x,index,(unsigned)y,&z)||!put_operand(&c,&o,z))
                    return "unsupported shift";
            } else if (op==0xf7) {
                if (!get_operand(&c,&o,&x)) return "unsupported group-3 operand";
                if(index==0) {
                    if(!fetch(&c.pc,4,&y))return "truncated TEST";
                    logic_flags(&c,x&y);
                } else if(index==2||index==3) {
                    if(index==3){cmp_flags(&c,0,x);z=0uL-x;}
                    else z=~x;
                    if(!put_operand(&c,&o,z))return "arithmetic destination outside image";
                } else if(index==6) {
                    if(c.r[2]||!x)return "unsupported DIV dividend or quotient";
                    y=c.r[0];c.r[0]=y/x;c.r[2]=y%x;
                } else if(index==7) {
                    int32_t a=(int32_t)c.r[0],b=(int32_t)x;
                    if(c.r[2]!=((c.r[0]>>31)?0xffffffffuL:0)||!b||
                       (c.r[0]==0x80000000uL&&x==0xffffffffuL))
                        return "unsupported IDIV dividend or quotient";
                    c.r[0]=(U32)(a/b);c.r[2]=(U32)(a%b);
                } else return "unsupported group-3 operand";
            } else if(op==0x01||op==0x21||op==0x23||op==0x29||op==0x2b) {
                if(!get_operand(&c,&o,&x))return "arithmetic operand outside image";
                y=c.r[index];
                if(op==0x01){add_flags(&c,x,y);z=x+y;}
                else if(op==0x29){cmp_flags(&c,x,y);z=x-y;}
                else if(op==0x2b){cmp_flags(&c,y,x);z=y-x;}
                else {z=x&y;logic_flags(&c,z);}
                if(op==0x23||op==0x2b)c.r[index]=z;
                else if(!put_operand(&c,&o,z))return "arithmetic destination outside image";
            } else if (op==0x03 || op==0x39 || op==0x19 || op==0x3b || op==0x09 || op==0x0b) {
                if (!get_operand(&c,&o,&x)) return "arithmetic operand outside image";
                y=c.r[index];
                if (op==0x03) { add_flags(&c,x,y);c.r[index]=x+y; }
                else if (op==0x39) cmp_flags(&c,x,y);
                else if (op==0x3b) cmp_flags(&c,y,x);
                else if (op==0x09 || op==0x0b) {
                    z=x|y; logic_flags(&c,z);
                    if (op==0x0b)c.r[index]=z;
                    else if (!put_operand(&c,&o,z)) return "arithmetic destination outside image";
                } else {
                    oldcf=c.cf; z=x-y-oldcf; cmp_flags(&c,x,y);
                    c.cf=x<y || (oldcf&&x==y);
                    c.zf=z==0; c.sf=z>>31;
                    c.of=((x^y)&(x^z))>>31;
                    if (!put_operand(&c,&o,z)) return "arithmetic destination outside image";
                }
            } else if (op==0x83 || op==0x81) {
                if (!get_operand(&c,&o,&x) || !fetch(&c.pc,op==0x81?4u:1u,&y))
                    return "unsupported arithmetic";
                if (op==0x83 && y>=128u) y|=0xffffff00uL;
                if (index==7) cmp_flags(&c,x,y);
                else if (index==0 || index==1 || index==4 || index==5) {
                    if (index==0) { add_flags(&c,x,y); z=x+y; }
                    else if (index==1) { z=x|y; logic_flags(&c,z); }
                    else if (index==4) { z=x&y; logic_flags(&c,z); }
                    else { z=x-y; cmp_flags(&c,x,y); }
                    if (!put_operand(&c,&o,z)) return "arithmetic destination outside image";
                } else return "unsupported arithmetic";
            } else if (op==0x31 || op==0x85) {
                if (!get_operand(&c,&o,&x)) return "operand outside image";
                x=op==0x31 ? x^c.r[index] : x&c.r[index];
                logic_flags(&c,x);
                if (op==0x31 && !put_operand(&c,&o,x)) return "operand outside image";
            } else if (op==0xff && (index==0 || index==1)) {
                if (!get_operand(&c,&o,&x)) return "arithmetic operand outside image";
                oldcf=c.cf;
                if (index==0) { add_flags(&c,x,1);z=x+1u; }
                else { cmp_flags(&c,x,1);z=x-1u; }
                c.cf=oldcf;
                if (!put_operand(&c,&o,z)) return "arithmetic destination outside image";
            } else if (index==6) {
                if (!get_operand(&c,&o,&x) || !push(&c.r[4],x))
                    return "invalid PUSH operand";
#ifdef W32_WIDE_GUI
            } else if (!o.isreg && (index==4 || (index==2&&m==0x15))) {
#else
            } else if (index==4 && !o.isreg) {
#endif
                addr=o.addr;
                for (api=0;api<API_COUNT;++api)
                    if (apis[api].iat && apis[api].iat==addr) break;
                if (api==API_COUNT) return "unsupported indirect transfer";
                if (!get_operand(&c,&o,&x) || x!=SERVICE_TOKEN+4u*api)
                    return "invalid import thunk";
#ifdef W32_WIDE_GUI
                /* MSVC-style CALL [absolute IAT slot]. The same checked
                   token dispatch as the JMP thunk; never execute pointer
                   values on the native CPU or allow arbitrary targets. */
                if(index==2&&!push(&c.r[4],c.pc))return "guest stack limit exceeded";
#endif
                n=apis[api].argc;
#ifdef W32_ELKS_WIDE
                p=wide_stack_bytes(c.r[4],4u*(n+1u));
#else
                p=guest_bytes(c.r[4],4u*(n+1u),P_READ);
#endif
                if (!p || c.r[4]<STACK_BASE ||
                    !in_range(c.r[4]-STACK_BASE,4u*(n+1u),STACK_SIZE))
                    return "invalid imported API stack";
                ret=r32(p);
#if defined(W32_ELKS_WIDE) && !defined(W32_WIDE_GUI)
                if(ret<image||!wide_contains(ret-image,1,P_EXEC,1))return "invalid API call frame";
#else
                if (ret!=CALLBACK_RETURN && (ret<image ||
                    !CODE_CONTAINS(ret-image))) return "invalid API call frame";
                if (ret==CALLBACK_RETURN && !c.depth) return "invalid API callback";
#endif
                for (index=0;index<n;++index) args[index]=r32(p+4u*(index+1u));
#if defined(W32_ELKS_WIDE) && !defined(W32_WIDE_GUI)
                if(api!=API_EXIT)return "native-wide console test supports ExitProcess only";
                *result=args[0];return 0;
#else
                lastsp=c.r[4];
                c.r[4]+=api==API_WSPRINTF?4u:4u*(n+1u);
                c.pc=ret;
                if (api==API_EXIT) { *result=args[0]; return 0; }
                if (api==API_MESSAGE) {
                    U8 data[16];
                    for (index=0;index<4;++index) w32(data+4u*index,args[index]);
                    error=message_box(data,&c.r[0]);
                } else if (api==API_STRLEN||api==API_STRCMP||api==API_STRCPY)
                    error=string_api(api,args,&c.r[0]);
                else if(api>=API_CHARNEXT&&api<=API_STRCAT)
                    error=ascii_api(api,args,&c.r[0]);
                else if(api==API_FILETITLE)error=file_title_api(args,&c.r[0]);
                else if(api==API_DATEFORMAT||api==API_TIMEFORMAT)error=datetime_api(api,args,&c.r[0]);
                else if(api==API_LOCALEINFO)error=locale_api(args,&c.r[0]);
                else if(api==API_WSPRINTF)
                    error=format_api(args[0],args[1],lastsp+12u,&c.r[0]);
                else error=win_api(&c,api,args);
                if (error) return error;
                if (api==API_GETMESSAGE) burst=0;
#ifdef W32_WIDE_GUI
                if(api==API_PEEKMESSAGE&&c.r[0])burst=0;
#endif
#endif
            } else return "unsupported FF operand";
        } else if(op==0xa0||op==0xa2) {
            if(!fetch(&c.pc,4,&addr))return "bad byte data address";
#ifdef W32_ELKS_WIDE
            if(op==0xa0) {
                if(!wide_guest_read(addr,transfer,1))return "byte access outside mapped permissions";
                c.r[0]=(c.r[0]&0xffffff00uL)|transfer[0];
            } else {
                transfer[0]=(U8)c.r[0];
                if(!wide_guest_write(addr,transfer,1))return "byte access outside mapped permissions";
            }
#else
            p=guest_bytes(addr,1,op==0xa0?P_READ:P_WRITE);
            if(!p)return "byte access outside mapped permissions";
            if(op==0xa0)c.r[0]=(c.r[0]&0xffffff00uL)|*p;else *p=(U8)c.r[0];
#endif
        } else if (op==0xa1 || op==0xa3) {
            if (!fetch(&c.pc,4,&addr)) return "bad data address";
#ifdef W32_ELKS_WIDE
            if(op==0xa1) {
                if(!wide_guest_read(addr,transfer,4))return "data access outside mapped permissions";
                c.r[0]=r32(transfer);
            } else {
                w32(transfer,c.r[0]);
                if(!wide_guest_write(addr,transfer,4))return "data access outside mapped permissions";
            }
#else
            p=guest_bytes(addr,4,op==0xa1?P_READ:P_WRITE);
            if (!p) return "data access outside mapped permissions";
            if (op==0xa1)c.r[0]=r32(p); else w32(p,c.r[0]);
#endif
        } else if (op==0x3d) {
            if (!fetch(&c.pc,4,&x))return "truncated CMP";
            cmp_flags(&c,c.r[0],x);
        } else if ((op>=0x70&&op<=0x7f) || op==0x0f) {
            if (op==0x0f) {
                if (!fetch(&c.pc,1,&m)) return "truncated extended instruction";
                if(m==0xba) {
                    if(!fetch(&c.pc,1,&m)||!decode(&c,&o,(unsigned)m)||!o.isreg||
                        (((unsigned)m>>3)&7u)!=4||!fetch(&c.pc,1,&x))
                        return "unsupported immediate bit test";
                    c.cf=(c.r[o.reg]>>(x&31u))&1u;
                    continue;
                }
                if(m==0xaf||m==0xa3) {
                    U32 ext=m;
                    if(!fetch(&c.pc,1,&m)||!decode(&c,&o,(unsigned)m)||!get_operand(&c,&o,&x))
                        return "unsupported arithmetic operand";
                    index=((unsigned)m>>3)&7u;
                    if(ext==0xaf)c.r[index]=imul_flags(&c,c.r[index],x);
                    else if(o.isreg)c.cf=(x>>(c.r[index]&31u))&1u;
                    else return "unsupported memory BT";
                    continue;
                }
                if ((m>=0x90&&m<=0x9f) || m==0xb6 || m==0xb7) {
                    U32 ext=m;
                    if (!fetch(&c.pc,1,&m) || !decode(&c,&o,(unsigned)m))
                        return "bad byte operand";
                    index=((unsigned)m>>3)&7u;
                    if (ext==0xb6) {
                        if (!get_byte(&c,&o,&x)) return "byte outside mapped permissions";
                        c.r[index]=x;
                    } else if(ext==0xb7) {
                        if(o.isreg)x=c.r[o.reg]&65535u;
#ifdef W32_ELKS_WIDE
                        else {if(!wide_guest_read(o.addr,transfer,2))return "word outside mapped permissions";x=r16(transfer);}
#else
                        else {p=guest_bytes(o.addr,2,P_READ);if(!p)return "word outside mapped permissions";x=r16(p);}
#endif
                        c.r[index]=x;
                    } else {
                        cc=condition(&c,(unsigned)ext&15u);
                        if (cc<0 || index || !put_byte(&c,&o,(U32)cc))
                            return "unsupported SETcc";
                    }
                    continue;
                }
                if (m<0x80 || m>0x8f || !fetch(&c.pc,4,&x))
                    return "unsupported extended instruction";
                cc=condition(&c,(unsigned)m&15u);
            } else {
                if (!fetch(&c.pc,1,&x)) return "truncated conditional jump";
                if (x>=128u)x|=0xffffff00uL;
                cc=condition(&c,(unsigned)op&15u);
            }
            if (cc<0) return "unsupported condition";
            if (cc)c.pc+=x;
        } else if (op==0xe8 || op==0xe9 || op==0xeb) {
            if (!fetch(&c.pc,op==0xeb?1u:4u,&x)) return "truncated branch";
            if (op==0xe8&&!push(&c.r[4],c.pc)) return "guest stack limit exceeded";
            if (op==0xeb&&x>=128u)x|=0xffffff00uL;
            c.pc+=x;
        } else if (op==0xc9) {
            c.r[4]=c.r[5];
            if (!pop(&c.r[4],&c.r[5])) return "guest stack underflow";
        } else if (op==0xc2 || op==0xc3) {
            x=0;
            if (op==0xc2&&!fetch(&c.pc,2,&x)) return "truncated return";
            if (!pop(&c.r[4],&c.pc) || x>STACK_SIZE ||
                !in_range(c.r[4]-STACK_BASE,x,STACK_SIZE)) return "return stack outside bounds";
            c.r[4]+=x;
        } else return "instruction outside prototype subset";
    }
    return "guest instruction budget exhausted";
}

int main(int argc, char **argv)
{
    FILE *f;
    const char *error;
    U32 result;
    if (argc != 2) { fprintf(stderr, "usage: w32 example.exe\n"); return 125; }
#ifdef W32_WIDE_GUI
    if(!setup_command_line(argv[1])){fprintf(stderr,"w32: unsupported image name\n");return 125;}
#endif
    f = fopen(argv[1], "rb");
    if (!f) { fprintf(stderr, "w32: cannot open image\n"); return 126; }
    error = load_pe(f);
    fclose(f);
    if (error) { release_sections();fprintf(stderr, "w32: rejected image: %s\n", error);
#ifdef W32_ELKS_WIDE
        if(!wide_cleanup_ok)return 128;
#endif
        return 126; }
#ifdef W32_WIDE_GUI
    if(apis[API_LOPEN].iat)file_prepare();
#endif
    error = run_pe(&result);
#if !defined(W32_ELKS_WIDE) || defined(W32_WIDE_GUI)
    close_window();
#endif
#ifdef W32_WIDE_GUI
    global_release_all();
    local_release_all();
    if(!file_release_all()){release_sections();fprintf(stderr,"w32: file capability close failed\n");return 128;}
#endif
    release_sections();
#ifdef W32_ELKS_WIDE
    if(!wide_cleanup_ok)return 128;
#endif
    if (error) { fprintf(stderr, "w32: stopped: %s (RVA %lx, opcode %lx)\n", error, (unsigned long)(last_pc-image), (unsigned long)last_op); return 127; }
#ifdef W32_ELKS_WIDE
    printf("W32 WIDE INTERPRETED: ExitProcess(%lu), %lu instructions, %lu mapped bytes\n",
           (unsigned long)result,(unsigned long)steps,(unsigned long)used);
#else
    printf("W32 INTERPRETED: ExitProcess(%lu), %lu instructions, %u mapped bytes\n",
           (unsigned long)result, (unsigned long)steps, used);
#endif
    return (int)(result & 0xffu);
}
