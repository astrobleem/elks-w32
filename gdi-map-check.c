/* Host check of the independent mapping arithmetic and checked copy ABI. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "gdi-map.h"
#include "text-api.h"
typedef uint32_t U32;
typedef uint8_t U8;
static U8 memory[512];
static unsigned writes;
int w32_guest_span(U32 a,unsigned n,int writable)
{
    unsigned cap=writable?400u:sizeof memory;
    return a&&a<=cap&&n<=cap-a;
}
int w32_guest_read(U32 a,U8 *p,unsigned n)
{
    if(!w32_guest_span(a,n,0))return 0;
    memcpy(p,memory+a,n);return 1;
}
int w32_guest_write(U32 a,U8 *p,unsigned n)
{
    if(!w32_guest_span(a,n,1))return 0;
    memcpy(memory+a,p,n);++writes;return 1;
}
static void p32(unsigned at,U32 v){unsigned j;for(j=0;j<4u;++j){memory[at+j]=(U8)v;v>>=8;}}
static U32 g32(unsigned at){return (U32)memory[at]|((U32)memory[at+1]<<8)|((U32)memory[at+2]<<16)|((U32)memory[at+3]<<24);}
static U32 call(struct w32_gdi_map *m,unsigned api,U32 b,U32 c,U32 d)
{
    U32 a[]={1,b,c,d},r=99;assert(!w32_map_api(m,api,a,&r));return r;
}
int main(void)
{
    struct w32_gdi_map m,other,before;
    U32 x,y,l,t,r,b,ans,a[4]={1,2,3,499},old;
    U8 snapshot[64];
    w32_map_reset(&m);w32_map_reset(&other);
    assert(w32_map_identity(&m)&&m.mode==1);
    assert(call(&m,W32_MAP_WINDOW,0,0,16)==1&&g32(16)==1&&g32(20)==1);
    assert(call(&m,W32_MAP_VIEWPORT,(U32)-111,999999,16)==1&&m.vx==1&&m.vy==1);
    assert(call(&m,W32_MAP_MODE,7,0,0)==0&&m.mode==1);
    assert(call(&m,W32_MAP_MODE,8,0,0)==1&&m.mode==8);
    assert(call(&m,W32_MAP_WINDOW,2,3,16)==1&&g32(16)==1&&g32(20)==1);
    assert(call(&m,W32_MAP_VIEWPORT,5,(U32)-7,16)==1&&g32(16)==1&&g32(20)==1);
    assert(!w32_map_identity(&m)&&w32_map_identity(&other));
    assert(call(&m,W32_MAP_MODE,8,0,0)==8&&m.vx==5&&m.vy==-7);
    p32(64,4);p32(68,(U32)-3);p32(72,1);p32(76,1);
    p32(80,(U32)-1);p32(84,(U32)-1);p32(88,0);p32(92,0);
    assert(call(&m,W32_MAP_POINTS,64,4,0)==1);
    assert(g32(64)==10&&g32(68)==7&&g32(72)==3&&g32(76)==(U32)-2&&
           g32(80)==(U32)-3&&g32(84)==2&&!g32(88)&&!g32(92));
    before=m;old=writes;
    assert(!call(&m,W32_MAP_WINDOW,0,3,16)&&!call(&m,W32_MAP_VIEWPORT,32768,1,16));
    assert(!memcmp(&before,&m,sizeof m)&&writes==old);
    assert(w32_map_api(&m,W32_MAP_WINDOW,a,&ans)&&!ans&&!memcmp(&before,&m,sizeof m));
    p32(64,4);p32(68,(U32)-3);p32(72,0x80000000u);p32(76,1);
    memcpy(snapshot,memory+64,16);old=writes;
    assert(!call(&m,W32_MAP_POINTS,64,2,0)&&!memcmp(snapshot,memory+64,16)&&writes==old);
    assert(!call(&m,W32_MAP_POINTS,64,0,0)&&!call(&m,W32_MAP_POINTS,64,33,0)&&writes==old);
    a[1]=400;a[2]=1;a[3]=0;
    assert(w32_map_api(&m,W32_MAP_POINTS,a,&ans)&&!ans&&writes==old);
    l=2;t=(U32)-6;r=6;b=(U32)-3;
    assert(w32_map_rect(&m,&l,&t,&r,&b)&&l==5&&t==7&&r==15&&b==14);
    assert(w32_map_span(&m,2,(U32)-6,4,3,&l,&t,&r,&b)&&l==5&&t==7&&r==15&&b==14);
    assert(!w32_map_span(&m,0,0,32768,1,&l,&t,&r,&b));
    assert(call(&m,W32_MAP_VIEWPORT,32767,1,16)==1&&g32(16)==5&&g32(20)==(U32)-7);
    assert(call(&m,W32_MAP_WINDOW,1,1,0)==1);
    x=32767;y=1;assert(!w32_map_point(&m,&x,&y)&&x==32767&&y==1);
    assert(call(&m,W32_MAP_MODE,1,0,0)==8&&w32_map_identity(&m)&&m.wx==1&&m.vx==1);
    x=0x03ffffff;y=0xfc000000u;assert(w32_map_point(&m,&x,&y));
    x=0x04000000;y=0;assert(!w32_map_point(&m,&x,&y));
    puts("Bounded GDI mapping mode, signed extents, axis rounding, atomic points and rectangle transforms passed");
    return 0;
}
