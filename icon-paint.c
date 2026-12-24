#include "icon-paint.h"
static uint32_t rgb_at(const struct w32_icon *icon,unsigned i,uint32_t background)
{
    unsigned v=icon->pixels[i];
    return icon->palette[v&15u]^((v&0x80u)?background:0uL);
}
void w32_icon_paint(GR_DRAW_ID target,GR_GC_ID gc,const struct w32_icon *icon,
                    unsigned left,unsigned top,unsigned scale,uint32_t background)
{
    unsigned x,y,end;
    uint32_t rgb;
    for(y=0;y<W32_ICON_SIDE;++y)for(x=0;x<W32_ICON_SIDE;x=end){
        rgb=rgb_at(icon,y*W32_ICON_SIDE+x,background);end=x+1u;
        while(end<W32_ICON_SIDE&&rgb_at(icon,y*W32_ICON_SIDE+end,background)==rgb)++end;
        if(rgb!=background){
            GrSetGCForeground(gc,GR_RGB(rgb&255u,(rgb>>8)&255u,(rgb>>16)&255u));
            GrFillRect(target,gc,(int)(left+scale*x),(int)(top+scale*y),
                       (int)(scale*(end-x)),(int)scale);
        }
    }
}
