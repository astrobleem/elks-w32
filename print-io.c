/* One explicitly delegated virtual PostScript printer (72dpi, Letter,
 * fixed Courier 10). No native paths, ports, spooler or external programs.
 * The complete, bounded page is staged before writing; abort discards it. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "print-io.h"
#include "file-io.h"
typedef uint32_t U32;
typedef uint8_t U8;
#define PRINT_BASE 0x67000000uL
static unsigned state,serial,job,opaque;
static U32 handle;
/* This bridge is built only for ordinary little-endian ELKS x86. The
 * copy obtains exactly five validated wire DWORDs, not native addresses. */
#if __BYTE_ORDER__ != __ORDER_LITTLE_ENDIAN__
#error print DOCINFO wire data requires little endian
#endif
static int strarg(U32 addr,U8 *s,unsigned cap,unsigned *n)
{
    unsigned term;
    return addr&&w32_file_scan(addr,s,cap,n,&term)&&term&&w32_print_ascii(s,*n);
}
int w32_print_owns(U32 h){return handle&&h==handle;}
const char *w32_print_api(unsigned op,U32 *a,U32 *result)
{
    U8 text[49];U32 doc[5];
    unsigned n;
    *result=(op>=PRINT_START&&op<=PRINT_ABORT)?0xffffffffuL:0;
    if(op==PRINT_CREATE){
        if(handle||serial==65535u||!w32_print_ready()||a[2]||a[3])return 0;
        if(a[0]&&(!strarg(a[0],text,10,&n)||strcmp((char *)text,"WINSPOOL")))return 0;
        if(!strarg(a[1],text,8,&n)||strcmp((char *)text,"W32PS"))return 0;
        handle=PRINT_BASE+ ++serial;state=1;opaque=2;*result=handle;return 0;
    }
    if(!w32_print_owns(a[0]))return 0;
    switch(op){
    case PRINT_DELETE:
        if(state!=1)return 0;
        handle=0;state=0;break;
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
    case PRINT_CAPS:
        *result=w32_ps_caps(a[1]);
        return 0;
    default:return 0;
    }
    *result=1;return 0;
}
