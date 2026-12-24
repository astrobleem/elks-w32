/* Bounded existing TabbedTextOutA implementation in an ordinary code bank.
 * All interpreted data comes through the checked guest-copy boundary. */
#include <stdint.h>
#include <string.h>
#include "tab-draw.h"
#include "tab-layout.h"
#include "window-nx.h"
#include "text-api.h"
typedef uint8_t U8;
typedef uint32_t U32;
static U32 rd32(const U8 *p)
{return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);}
const char *w32_tab_draw(U32 *a,const struct w32_tab_dc *dc,U32 *result)
{
    struct w32_text_metrics fm;
    struct tab_plan plan;
    unsigned stops[TAB_STOP_CAP],i,width=dc->width,height=dc->height,n,x,y,origin,nstop,fixed=dc->fixed;
    char text[TAB_TEXT_CAP+1u];
    U8 wire[4u*TAB_STOP_CAP];
    *result=0;
    if(a[1]>=width||a[2]>=height||a[7]>a[1]||
       !a[4]||a[4]>TAB_TEXT_CAP||a[5]>TAB_STOP_CAP||(!a[5]&&a[6]))return 0;
    n=(unsigned)a[4];x=(unsigned)a[1];y=(unsigned)a[2];
    nstop=(unsigned)a[5];origin=(unsigned)a[7];
    if(!w32_guest_read(a[3],(U8*)text,n))return "invalid TabbedTextOutA counted string";
    text[n]=0;
    if(nstop){
        if(!w32_guest_read(a[6],wire,4u*nstop))return "invalid TabbedTextOutA stop array";
        for(i=0;i<nstop;++i){
            U32 v=rd32(wire+4u*i);
            if(!v||v>32767uL)return 0;
            stops[i]=(unsigned)v;
        }
    }
    if(!w32_gdi_text_metrics(fixed,&fm)||fm.height>height-y||
       !tab_layout(fixed,text,n,x,origin,width,fm.average,fm.height,
                   stops,nstop,w32_gdi_text_size,&plan))return 0;
    /* Complete validation and measurement precede any drawing. Fill the
       entire opaque span, not just the glyph cells on either side of tabs. */
    if(dc->opaque){
        if(dc->memory)w32_bitmap_fill(x,y,x+plan.width,y+fm.height,dc->bk_color);
        else w32_window_fill(x,y,x+plan.width,y+fm.height,dc->bk_color);
    }
    for(i=0;i<plan.nrun;++i)
        if(!w32_gdi_text(dc->memory,fixed,plan.run[i].x,y,
                        text+plan.run[i].first,plan.run[i].count,
                        dc->text_color,dc->bk_color,0))return "Nano-X tabbed text render failed";
    *result=((U32)fm.height<<16)|plan.width;return 0;
}
