/* Private bounded 1-bit memory surface. Existing interpreter call sites
 * validate dimensions, coordinates and color/ROP before calling. */
#include <string.h>
#include "mono-surface.h"
#define MONO_STRIDE (BMP_LIMIT/8u)
typedef uint8_t U8;
static U8 mono_bits[BMP_LIMIT*MONO_STRIDE];
void mono_clear(void){memset(mono_bits,0,sizeof mono_bits);}
#ifdef W32_NANOX
static unsigned mono_get(unsigned x,unsigned y)
{
    return (mono_bits[y*MONO_STRIDE+(x>>3)]>>(7u-(x&7u)))&1u;
}
#endif
void mono_put(unsigned x,unsigned y,unsigned bit,int xor_mode)
{
    U8 *p=&mono_bits[y*MONO_STRIDE+(x>>3)],mask=(U8)(128u>>(x&7u));
    if(xor_mode){if(bit)*p^=mask;}
    else if(bit)*p|=mask;
    else *p&=(U8)~mask;
}
void mono_fill(unsigned x,unsigned y,unsigned w,unsigned h,unsigned bit,int xor_mode)
{
    unsigned j,k;
    for(j=y;j<y+h;++j)for(k=x;k<x+w;++k)mono_put(k,j,bit,xor_mode);
}
void mono_line(int x,int y,int tx,int ty,unsigned bit,int xor_mode)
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
#ifdef W32_NANOX
#include "window-nx.h"
typedef uint32_t U32;
/* Win32 mono-to-color conversion maps bit 0 to destination text color
 * and bit 1 to destination background color. Use bounded real client
 * spans, never address the desktop or an unallocated Nano-X drawable. */
void mono_blt(unsigned x,unsigned y,unsigned w,unsigned h,unsigned sx,unsigned sy,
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
