/* Independent bounded logical/device mapping; all pointers passed here
 * are owned runtime state or checked guest copies, never guest addresses. */
#include <stdint.h>
#include "gdi-map.h"
#include "text-api.h"
typedef uint32_t U32;
typedef uint8_t U8;
#define MAP_TEXT 1u
#define MAP_ANISOTROPIC 8u
#define MAP_LIMIT 32767uL
static U32 get32(const U8 *p)
{
    return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);
}
static void put32(U8 *p,U32 v)
{
    unsigned i;for(i=0;i<4u;++i){p[i]=(U8)v;v>>=8;}
}
void w32_map_reset(struct w32_gdi_map *m)
{
    m->mode=MAP_TEXT;m->wx=m->wy=m->vx=m->vy=1;
}
int w32_map_identity(const struct w32_gdi_map *m)
{
    return m->mode==MAP_TEXT||(m->wx==m->vx&&m->wy==m->vy);
}
static U32 magnitude(U32 v){return v&0x80000000uL?0uL-v:v;}
static int signed_extent(U32 v)
{
    return v&&magnitude(v)<=MAP_LIMIT;
}
static int axis(U32 v,int16_t window,int16_t viewport,U32 *out)
{
    U32 q,den,num;
    unsigned negative=(v&0x80000000uL)!=0;
    if(window==viewport)q=magnitude(v);
    else{
        U32 mag=magnitude(v);
        if(!window||!viewport||mag>MAP_LIMIT)return 0;
        den=window<0?(unsigned)(-window):(unsigned)window;
        num=viewport<0?(unsigned)(-viewport):(unsigned)viewport;
        negative^=(window<0)!=(viewport<0);
        /* Bounded product of two 15-bit magnitudes. Round nearest,
           ties away from zero; never native floating point or overflow. */
        q=(mag*num+den/2u)/den;
    }
    if(q>(negative?0x04000000uL:0x03ffffffuL))return 0;
    *out=negative?0uL-q:q;return 1;
}
int w32_map_point(const struct w32_gdi_map *m,U32 *x,U32 *y)
{
    U32 px,py;
    if(!axis(*x,m->wx,m->vx,&px)||!axis(*y,m->wy,m->vy,&py))return 0;
    *x=px;*y=py;return 1;
}
static int less(U32 a,U32 b){return (a^0x80000000uL)<(b^0x80000000uL);}
int w32_map_rect(const struct w32_gdi_map *m,U32 *l,U32 *t,U32 *r,U32 *b)
{
    U32 left=*l,top=*t,right=*r,bottom=*b,tmp;
    if(less(right,left)||less(bottom,top)||
       !w32_map_point(m,&left,&top)||!w32_map_point(m,&right,&bottom))return 0;
    if(less(right,left)){tmp=left;left=right;right=tmp;}
    if(less(bottom,top)){tmp=top;top=bottom;bottom=tmp;}
    *l=left;*t=top;*r=right;*b=bottom;return 1;
}
int w32_map_span(const struct w32_gdi_map *m,U32 x,U32 y,U32 width,U32 height,
                 U32 *l,U32 *t,U32 *r,U32 *b)
{
    U32 left=x,top=y,right=x+width,bottom=y+height;
    /* GDI subset uses nonnegative logical sizes. For scaled spans,
       small operands guarantee the signed endpoint addition is safe. */
    if(width>MAP_LIMIT||height>MAP_LIMIT||magnitude(x)>MAP_LIMIT||magnitude(y)>MAP_LIMIT||
       !w32_map_rect(m,&left,&top,&right,&bottom))return 0;
    *l=left;*t=top;*r=right;*b=bottom;return 1;
}
const char *w32_map_api(struct w32_gdi_map *m,unsigned api,U32 *a,U32 *result)
{
    U8 buf[256];
    unsigned n,i;
    int16_t *x,*y;
    U32 px,py;
    *result=0;
    if(!m)return 0;
    if(api==W32_MAP_MODE){
        if(a[1]!=MAP_TEXT&&a[1]!=MAP_ANISOTROPIC)return 0;
        *result=m->mode;
        if(a[1]==MAP_TEXT)w32_map_reset(m);else m->mode=MAP_ANISOTROPIC;
        return 0;
    }
    if(api==W32_MAP_WINDOW||api==W32_MAP_VIEWPORT){
        x=api==W32_MAP_WINDOW?&m->wx:&m->vx;
        y=api==W32_MAP_WINDOW?&m->wy:&m->vy;
        if(m->mode!=MAP_TEXT&&(!signed_extent(a[1])||!signed_extent(a[2])))return 0;
        if(a[3]){
            if(!w32_guest_span(a[3],8,1))return "invalid mapping SIZE output";
            put32(buf,(U32)(int32_t)*x);put32(buf+4,(U32)(int32_t)*y);
            if(!w32_guest_write(a[3],buf,8))return "invalid mapping SIZE output";
        }
        /* MM_TEXT ignores extent changes. */
        if(m->mode!=MAP_TEXT){*x=(int16_t)a[1];*y=(int16_t)a[2];}
        *result=1;return 0;
    }
    if(api!=W32_MAP_POINTS||!a[2]||a[2]>32u)return 0;
    n=(unsigned)a[2]*8u;
    if(!w32_guest_span(a[1],n,1)||!w32_guest_read(a[1],buf,n))
        return "invalid LPtoDP POINT array";
    for(i=0;i<n;i+=8u){
        px=get32(buf+i);py=get32(buf+i+4u);
        if(!w32_map_point(m,&px,&py))return 0;
        put32(buf+i,px);put32(buf+i+4u,py);
    }
    if(!w32_guest_write(a[1],buf,n))return "invalid LPtoDP POINT output";
    *result=1;return 0;
}
