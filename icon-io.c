/* Numeric private PE icon resources, independently implemented bounded
   classic DIB/AND-mask decode. Only shared process-owned icon tokens. */
#include <string.h>
#include "icon-io.h"
typedef uint8_t U8;
typedef uint32_t U32;
#define ICON_BASE 0x440uL
#define ICON_SLOTS 4u
#define RT_ICON 3u
#define RT_GROUP_ICON 14u
#define ICON_GROUP_MAX 8u
#define ICON_DATA_MAX 744uL
static struct icon_slot { unsigned id; struct w32_icon icon; } icons[ICON_SLOTS];
static unsigned le16(const U8 *p){return (unsigned)p[0]|((unsigned)p[1]<<8);}
static U32 le32(const U8 *p){return (U32)le16(p)|((U32)le16(p+2)<<16);}
static int read_part(U32 at,U32 len,U32 off,U8 *out,unsigned n)
{
    return off<=len&&(U32)n<=len-off&&at<=0xffffffffuL-off&&
           w32_icon_resource_read(at+off,out,n);
}
static int decode_icon(struct w32_icon *out,U32 at,U32 bytes,unsigned side,unsigned bpp,unsigned count)
{
    U8 hdr[40],palette[64],row[16],mask[4];
    U32 ncolors,important,sz,base,xorbytes,andbytes,off;
    unsigned colors=1u<<bpp,xstride=(side*bpp+31u)/32u*4u,astride=(side+31u)/32u*4u;
    unsigned x,y,index,step=side/W32_ICON_SIDE,a;
    if(bytes>ICON_DATA_MAX||!read_part(at,bytes,0,hdr,sizeof hdr)||
       le32(hdr)!=40u||le32(hdr+4)!=side||le32(hdr+8)!=2u*side||
       le16(hdr+12)!=1u||le16(hdr+14)!=bpp||le32(hdr+16))return 0;
    ncolors=le32(hdr+32);important=le32(hdr+36);
    if(!ncolors)ncolors=colors;
    if(ncolors>colors||important>ncolors||(count&&count!=ncolors))return 0;
    colors=(unsigned)ncolors;base=40uL+4uL*colors;
    xorbytes=(U32)xstride*side;andbytes=(U32)astride*side;sz=le32(hdr+20);
    if((sz&&sz!=xorbytes&&sz!=xorbytes+andbytes)||bytes!=base+xorbytes+andbytes||
       !read_part(at,bytes,40,palette,4u*colors))return 0;
    memset(out,0,sizeof *out);
    for(x=0;x<colors;++x){
        const U8 *q=palette+4u*x;
        if(q[3])return 0;
        out->palette[x]=(U32)q[2]|((U32)q[1]<<8)|((U32)q[0]<<16);
    }
    /* Every source pixel, including those not used by nearest-neighbor
       reduction, must reference a real color in the bounded palette. */
    for(y=0;y<side;++y){
        off=side-1u-y;
        if(!read_part(at,bytes,base+off*xstride,row,xstride)||
           !read_part(at,bytes,base+xorbytes+off*astride,mask,astride))return 0;
        for(x=0;x<side;++x){
            index=bpp==4u?(unsigned)((row[x>>1]>>((x&1u)?0:4))&15u):
                         (unsigned)((row[x>>3]>>(7u-(x&7u)))&1u);
            if(index>=colors)return 0;
            a=mask[x>>3]&(0x80u>>(x&7u));
            if(!(x%step)&&!(y%step))
                out->pixels[(y/step)*W32_ICON_SIDE+x/step]=(U8)(index|(a?0x80u:0u));
        }
    }
    return 1;
}
uint32_t w32_icon_load(U32 id)
{
    U8 hdr[6],e[14];
    U32 at,bytes,len=0,entry_id=0;
    unsigned i,n,side=0,bpp=0,colors=0,score=0,slot;
    if(!id||id>65535uL)return 0;
    for(slot=0;slot<ICON_SLOTS;++slot){
        if(icons[slot].id==id)return ICON_BASE+slot;
    }
    for(slot=0;slot<ICON_SLOTS&&icons[slot].id;++slot){}
    if(slot==ICON_SLOTS||w32_icon_resource_data(RT_GROUP_ICON,id,&at,&bytes)!=1||
       !read_part(at,bytes,0,hdr,sizeof hdr)||le16(hdr)!=0||le16(hdr+2)!=1)return 0;
    n=le16(hdr+4);
    if(!n||n>ICON_GROUP_MAX||bytes!=6uL+14uL*n)return 0;
    for(i=0;i<n;++i){
        unsigned s,d,rank;
        if(!read_part(at,bytes,6uL+14uL*i,e,sizeof e)||e[3]||
           !le16(e+12)||!le32(e+8))return 0;
        s=e[0];d=le16(e+6);
        if(s!=e[1]||(s!=16u&&s!=32u)||le16(e+4)!=1u||(d!=1u&&d!=4u))continue;
        if(e[2]>(1u<<d))return 0;
        rank=(s==32u?8u:0u)+(d==4u?2u:1u);
        if(rank>score){score=rank;side=s;bpp=d;colors=e[2];len=le32(e+8);entry_id=le16(e+12);}
    }
    if(!score||len>ICON_DATA_MAX||
       w32_icon_resource_data(RT_ICON,entry_id,&at,&bytes)!=1||len!=bytes||
       !decode_icon(&icons[slot].icon,at,bytes,side,bpp,colors))return 0;
    icons[slot].id=(unsigned)id;return ICON_BASE+slot;
}
const struct w32_icon *w32_icon_get(U32 handle)
{
    unsigned slot;
    if(handle<ICON_BASE||handle>=ICON_BASE+ICON_SLOTS)return 0;
    slot=(unsigned)(handle-ICON_BASE);
    return icons[slot].id?&icons[slot].icon:0;
}
