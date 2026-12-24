/* Bounded in-memory one-page PostScript output for the explicit virtual
 * printer. Fixed Courier 10 at 72 dpi, 6pt advance and 12pt text cells. */
#include <stdint.h>
#include <string.h>
#include "print-io.h"
#include "file-io.h"
#include "wire-store.h"
typedef uint32_t U32;
typedef uint8_t U8;
#define PRINT_CAP 2048u
static U8 spool[PRINT_CAP];
static unsigned used;
static void append(const char *s,unsigned n)
{
    memcpy(spool+used,s,n);used+=n;
}
int w32_print_ascii(U8 *p,unsigned n)
{
    while(n--){if(*p<32||*p>126)return 0;++p;}return 1;
}
void w32_ps_begin(const char *title,unsigned n)
{
    static const char head[]="%!PS-Adobe-3.0\n%%Pages: 1\n%%BoundingBox: 0 0 612 792\n%%Title: ";
    used=0;append(head,sizeof head-1u);append(title,n);
}
void w32_ps_page(void)
{
    static const char page[]="\n%%Page: 1 1\n<< /PageSize [612 792] >> setpagedevice\n/Courier findfont 10 scalefont setfont\n";
    append(page,sizeof page-1u);
}
static const char tail[]="showpage\n%%EOF\n";
int w32_ps_end(void)
{
    append(tail,sizeof tail-1u);
    return w32_print_commit(spool,used);
}
/* All coordinates are already below 1000. Fixed three decimal digits
 * require neither a formatter nor unchecked string writes. */
static void num(unsigned v)
{
    spool[used++]=(U8)('0'+v/100u);
    spool[used++]=(U8)('0'+v/10u%10u);
    spool[used++]=(U8)('0'+v%10u);
    spool[used++]=' ';
}
const char *w32_ps_draw(U32 *a,U32 *result,unsigned opaque)
{
    U8 text[100];
    unsigned n,i,x,y;
    static const char hex[]="0123456789ABCDEF";
    if(a[1]>=PRINT_W||a[2]>PRINT_H-12u||a[4]>sizeof text)return 0;
    n=(unsigned)a[4];x=(unsigned)a[1];y=PRINT_H-(unsigned)a[2];
    if(n>(PRINT_W-x)/6u||used+2u*n+96u+sizeof tail>PRINT_CAP)return 0;
    if(n&&!w32_file_read(a[3],text,n))return "invalid printer text";
    if(!w32_print_ascii(text,n))return 0;
    if(n){
        if(opaque){
            append("1 setgray ",10);num(x);num(y-12u);num(n*6u);
            append("12 rectfill 0 setgray\n",22);
        }
        num(x);num(y-10u);append("moveto <",8);
        for(i=0;i<n;++i){spool[used++]=hex[text[i]>>4];spool[used++]=hex[text[i]&15u];}
        append("> show\n",7);
    }
    *result=1;return 0;
}
U32 w32_ps_caps(U32 n)
{
    switch(n){
    case 2:return 2;
    case 4:return 216;
    case 6:return 279;
    case 8:case 110:return PRINT_W;
    case 10:case 111:return PRINT_H;
    case 12:case 14:return 1;
    case 88:case 90:return 72;
    }
    return 0;
}
