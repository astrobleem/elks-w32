#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "icon-io.h"
typedef uint8_t U8;
typedef uint32_t U32;
static U8 r[1024];
static unsigned group_len,icon_len,missing,mode;
static void s16(U8 *p,unsigned v){p[0]=(U8)v;p[1]=(U8)(v>>8);}
static void s32(U8 *p,U32 v){s16(p,(unsigned)v&65535u);s16(p+2,(unsigned)(v>>16));}
int w32_icon_resource_read(U32 at,U8 *out,unsigned n)
{
    if(at>sizeof r||n>sizeof r-at)return 0;
    memcpy(out,r+(unsigned)at,n);return 1;
}
int w32_icon_resource_data(U32 kind,U32 id,U32 *at,U32 *bytes)
{
    if(kind==14&&id>=1&&id<=9){*at=0;*bytes=group_len;return 1;}
    if(kind==3&&id==7&&!missing){*at=64;*bytes=icon_len;return 1;}
    return 0;
}
static void fixture(unsigned side,unsigned bpp,unsigned palette)
{
    U8 *e=r+6,*d=r+64;unsigned stride=((side*bpp+31)/32)*4,mask=((side+31)/32)*4;
    unsigned i,xbytes=side*stride,abytes=side*mask;
    memset(r,0,sizeof r);
    group_len=20;icon_len=40+4*palette+xbytes+abytes;
    s16(r+2,1);s16(r+4,1);
    e[0]=e[1]=(U8)side;e[2]=(U8)palette;s16(e+4,1);s16(e+6,bpp);
    s32(e+8,icon_len);s16(e+12,7);
    s32(d,40);s32(d+4,side);s32(d+8,side*2);s16(d+12,1);s16(d+14,bpp);
    s32(d+20,xbytes+abytes);s32(d+32,palette);
    d[40+4+2]=255; /* palette 1 red */
    i=40+4*palette;
    d[i+(side-1)*stride]=bpp==1?0x80:0x10; /* top-left pixel index 1 */
    d[i+xbytes+(side-1)*mask]=0x80; /* its corresponding AND bit */
    d[i]=bpp==1?0x40:0x02; /* bottom row source only */
    if(bpp==1)d[i]=0x40;
    mode=bpp;
}
int main(void)
{
    U32 h,j;
    const struct w32_icon *ic;
    fixture(16,1,2);
    h=w32_icon_load(1);assert(h&&w32_icon_load(1)==h);
    ic=w32_icon_get(h);assert(ic&&ic->pixels[0]==0x81&&ic->pixels[15*16+1]==1&&ic->palette[1]==0xff);
    assert(!w32_icon_get(0)&&!w32_icon_get(h+4)&&!w32_icon_load(0)&&!w32_icon_load(65536u));
    fixture(32,4,16);
    /* Prefer the larger valid entry even if a smaller alternative precedes it. */
    memmove(r+20,r+6,14);r[6]=r[7]=16;s16(r+18,8);s16(r+4,2);group_len=34;
    j=w32_icon_load(2);assert(j&&j!=h);ic=w32_icon_get(j);
    assert(ic&&ic->pixels[0]==0x81&&ic->pixels[1]==0);
    fixture(16,4,16);
    --group_len;assert(!w32_icon_load(3));++group_len;
    missing=1;assert(!w32_icon_load(3));missing=0;
    --icon_len;assert(!w32_icon_load(3));++icon_len;
    r[64+8]=31;assert(!w32_icon_load(3));r[64+8]=32;
    r[64+16]=1;assert(!w32_icon_load(3));r[64+16]=0;
    r[64+40+3]=1;assert(!w32_icon_load(3));r[64+40+3]=0;
    fixture(32,4,2); /* a malformed palette index only in a non-sampled row */
    assert(!w32_icon_load(3));r[64+40+8]=0;assert(w32_icon_load(3));
    fixture(16,4,16);assert(w32_icon_load(4));assert(!w32_icon_load(5));
    assert(w32_icon_load(1)==h&&w32_icon_load(2)==j&&mode==4);
    puts("Numeric icon group/DIB bounds, AND mask, row orientation, selection and shared handles passed");
    return 0;
}
