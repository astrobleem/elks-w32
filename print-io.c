/* One explicitly delegated virtual PostScript printer (72dpi, Letter,
 * fixed Courier 10). No native paths, ports, spooler or external programs.
 * The complete, bounded page is staged before writing; abort discards it. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "print-io.h"
#include "file-io.h"
#include "wire-store.h"
#include "gdi-map.h"
typedef uint32_t U32;
typedef uint8_t U8;
#define PRINT_BASE 0x67000000uL
static unsigned state,serial,job,opaque;
static U32 handle,abort_proc;
static unsigned suspended;
static struct w32_gdi_map mapping;
/* This bridge is built only for ordinary little-endian ELKS x86. The
 * copy obtains exactly five validated wire DWORDs, not native addresses. */
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error print DOCINFO wire data requires little endian
#endif
/* A fixed postscript Letter device; DEVNAMES offsets are ANSI bytes.
 * DEVMODEA fields describe only the options this device actually uses. */
#define PRINT_DRIVER "WINSPOOL"
#define PRINT_DEVICE "W32PS"
static const U8 print_names[]="\010\0\021\0\027\0\1\0" PRINT_DRIVER "\0" PRINT_DEVICE "\0";
static const U8 print_mode[156]={
    'W','3','2','P','S',
    [32]=1,[33]=4,                 /* DM_SPECVERSION 0x0401 */
    [34]=1,[36]=156,              /* driver v1, dmSize, no extra bytes */
    [40]=3,[41]=1,                /* orientation, paper size, copies */
    [44]=1,[46]=1,[54]=1          /* portrait, Letter, one copy */
};
enum { PSD_SIZE=84, PSD_MINMARGINS=1, PSD_MARGINS=2, PSD_INCH=4,
       PSD_MM=8, PSD_DEFAULT=0x400, PSD_NO_UI=0xa08f };
unsigned w32_print_setup(U32 address,U32 owner,U32 *result)
{
    U8 b[PSD_SIZE];
    U32 flags,names,mode;
    unsigned metric,min,margin,i;
    *result=0;
    if(!w32_file_read(address,b,sizeof b)||!w32_file_span(address,sizeof b,1))return 2;
    if(w32_load_le32(b)!=sizeof b)return 1;
    flags=w32_load_le32(b+16);
    /* Template/hook flags may already be present (as in Win95 Notepad).
     * They are irrelevant for RETURNDEFAULT: no UI or callback runs. */
    if(!(flags&PSD_DEFAULT)||(flags&~(U32)(PSD_NO_UI|PSD_DEFAULT))||
       ((flags&(PSD_INCH|PSD_MM))==(PSD_INCH|PSD_MM))||
       (w32_load_le32(b+4)&&w32_load_le32(b+4)!=owner))return 2;
    if(w32_load_le32(b+8)|w32_load_le32(b+12))return 0x1003;
    if(!w32_print_ready())return 0x1008;
    min=(flags&PSD_MINMARGINS)!=0;margin=(flags&PSD_MARGINS)!=0;
    metric=(flags&PSD_MM)!=0;
    w32_store_le32(b+16,flags|(metric?PSD_MM:PSD_INCH));
    w32_store_le32(b+20,metric?21590u:8500u);
    w32_store_le32(b+24,metric?27940u:11000u);
    /* The virtual device has no hardware clipping margin. Keep caller
     * margins when requested, otherwise give the documented one inch. */
    for(i=28;i<44;i+=4){
        if(!min)w32_store_le32(b+i,0);
        if(!margin)w32_store_le32(b+i+16,metric?2540u:1000u);
    }
    mode=w32_print_global_copy(print_mode,sizeof print_mode);
    if(!mode)return 9;
    names=w32_print_global_copy(print_names,sizeof print_names);
    if(names){
        w32_store_le32(b+8,mode);w32_store_le32(b+12,names);
        if(w32_file_write(address,b,sizeof b)){*result=1;return 0;}
        w32_print_global_free(names);
    }
    w32_print_global_free(mode);return 9;
}
static int valid_mode(U32 address)
{
    U8 b[sizeof print_mode];
    return w32_file_read(address,b,sizeof b)&&!memcmp(b,print_mode,sizeof b);
}
static int strarg(U32 addr,U8 *s,unsigned cap,unsigned *n)
{
    unsigned term;
    return addr&&w32_file_scan(addr,s,cap,n,&term)&&term&&w32_print_ascii(s,*n);
}
/* Only the current live printer returns its private ordinary map.
 * The PE's token is checked in full; it is never a native address. */
struct w32_gdi_map *w32_print_mapping(U32 h){return !suspended&&handle&&h==handle?&mapping:0;}
/* Register only on the current device. A completed page is the single
 * synchronous spool boundary; no bytes are sent while the guest runs.
 * With the bridge suspended, even recursive printer API calls cannot
 * alter or commit its staged page or retire the handle. */
unsigned w32_print_set_abort(U32 h,U32 proc)
{
    if(!proc||!w32_print_mapping(h))return 0;
    abort_proc=proc;return 1;
}
U32 w32_print_end_proc(U32 h)
{
    return state==4&&w32_print_mapping(h)&&w32_print_ready()?abort_proc:0;
}
void w32_print_suspend(unsigned active){suspended=active;}
/* Fixed logical Courier cell metrics describe the real PostScript marks
 * already used by this device: 6-point advance, 12-point line cell,
 * 10-point baseline and 2-point descent. This is not a screen font. */
static U8 printer_tm[56]={
    [0]=PRINT_CELL_H,[4]=PRINT_ASCENT,[8]=PRINT_CELL_H-PRINT_ASCENT,[12]=2,
    [20]=PRINT_CELL_W,[24]=PRINT_CELL_W,[28]=0x90,[29]=1,
    [36]=72,[40]=72,[44]=32,[45]=126,[46]='?',[47]=' ',[51]=0x38
};
static const char *print_text_size(U32 *a,U32 *result)
{
    U8 text[PRINT_TEXT_CAP],size[8];
    unsigned n;
    if(!a[2]||a[2]>sizeof text)return 0;
    n=(unsigned)a[2];
    if(!w32_file_read(a[1],text,n))return "invalid printer metric string";
    if(!w32_print_ascii(text,n))return 0;
    w32_store_le32(size,(U32)(n*PRINT_CELL_W));w32_store_le32(size+4,PRINT_CELL_H);
    if(!w32_file_write(a[3],size,sizeof size))return "invalid printer SIZE";
    *result=1;return 0;
}
const char *w32_print_api(unsigned op,U32 *a,U32 *result)
{
    U8 text[49];U32 doc[5];
    unsigned n;
    *result=(op>=PRINT_START&&op<=PRINT_ABORT)?0xffffffffuL:0;
    if(op==PRINT_CREATE){
        if(handle||serial==65535u||!w32_print_ready())return 0;
        if(a[2]&&(!w32_file_read(a[2],text,1)||*text))return 0;
        if(a[3]&&!valid_mode(a[3]))return 0;
        if(a[0]&&(!strarg(a[0],text,10,&n)||strcmp((char *)text,PRINT_DRIVER)))return 0;
        if(!strarg(a[1],text,8,&n)||strcmp((char *)text,PRINT_DEVICE))return 0;
        handle=PRINT_BASE+ ++serial;abort_proc=0;state=1;opaque=2;w32_map_reset(&mapping);*result=handle;return 0;
    }
    if(!w32_print_mapping(a[0]))return 0;
    /* Only margin/coordinate queries use anisotropic mapping. The
     * application must explicitly restore MM_TEXT before measuring or
     * painting the fixed physical Courier cells. */
    if(mapping.mode!=W32_MM_TEXT&&(op==PRINT_DRAW||op==PRINT_TAB||
          op==PRINT_METRICS||op==PRINT_TEXTSIZE))return 0;
    switch(op){
    case PRINT_DELETE:
        if(state!=1)return 0;
        handle=abort_proc=0;state=0;break;
    case PRINT_START:
        if(state!=1||job==65535u||!w32_print_ready())return 0;
        if(!w32_file_read(a[1],(U8 *)doc,sizeof doc))return "invalid StartDocA DOCINFO";
        if(doc[0]!=20u||doc[2]||doc[3]||doc[4])return 0;
        if(!strarg(doc[1],text,49,&n))return 0;
        w32_ps_begin((char *)text,n);
        state=2;*result=++job;return 0;
    case PRINT_PAGE:
        if(state!=2)return 0;
        w32_ps_page();state=3;break;
    case PRINT_DRAW:
        return state==3?w32_ps_draw(a,result,opaque==2):0;
    case PRINT_TAB:
        return state==3?w32_ps_tabs(a,result,opaque==2):0;
    case PRINT_BKMODE:
        if(a[1]!=1&&a[1]!=2)return 0;
        *result=opaque;opaque=(unsigned)a[1];return 0;
    case PRINT_PAGE_END:
        if(state!=3)return 0;
        state=4;break;
    case PRINT_END:
        if(state!=4)return 0;
        state=1;if(!w32_ps_end())return 0;break;
    case PRINT_ABORT:
        if(state<2)return 0;
        state=1;break;
    case PRINT_METRICS:
        if(!w32_file_write(a[1],printer_tm,sizeof printer_tm))return "invalid printer TEXTMETRIC";
        break;
    case PRINT_TEXTSIZE:
        return print_text_size(a,result);
    case PRINT_CHARSET:
        return 0; /* ANSI_CHARSET; actual printable ASCII subset */
    case PRINT_CAPS:
        *result=w32_ps_caps(a[1]);
        return 0;
    default:return 0;
    }
    *result=1;return 0;
}
