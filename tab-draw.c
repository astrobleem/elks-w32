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
const char *w32_tab_read(U32 *a,unsigned width,unsigned height,unsigned cap,struct w32_tab_input *in)
{
    U8 wire[4u*TAB_STOP_CAP];
    unsigned i,n,nstop;
    in->n=0;
    if(a[1]>=width||a[2]>=height||a[7]>a[1]||
       !a[4]||a[4]>cap||a[5]>TAB_STOP_CAP||(!a[5]&&a[6]))return 0;
    n=(unsigned)a[4];nstop=(unsigned)a[5];
    if(!w32_guest_read(a[3],(U8*)in->text,n))return "invalid TabbedTextOutA counted string";
    in->text[n]=0;
    if(nstop){
        if(!w32_guest_read(a[6],wire,4u*nstop))return "invalid TabbedTextOutA stop array";
        for(i=0;i<nstop;++i){
            U32 v=rd32(wire+4u*i);
            if(!v||v>32767uL)return 0;
            in->stops[i]=(unsigned)v;
        }
    }
    in->n=n;in->nstop=nstop;return 0;
}
const char *w32_tab_draw(U32 *a,const struct w32_tab_dc *dc,U32 *result)
{
    struct w32_text_metrics fm;
    struct tab_plan plan;
    struct w32_tab_input in;
    unsigned i,width=dc->width,height=dc->height,x=(unsigned)a[1],y=(unsigned)a[2],fixed=dc->fixed;
    const char *error;
    *result=0;
    error=w32_tab_read(a,width,height,TAB_TEXT_CAP,&in);
    if(error||!in.n)return error;
    if(!w32_gdi_text_metrics(fixed,&fm)||fm.height>height-y||
       !tab_layout(fixed,in.text,in.n,x,(unsigned)a[7],width,fm.average,fm.height,
                   in.stops,in.nstop,w32_gdi_text_size,&plan))return 0;
    /* Complete validation and measurement precede any drawing. Fill the
       entire opaque span, not just the glyph cells on either side of tabs. */
    if(dc->opaque){
        if(dc->memory)w32_bitmap_fill(x,y,x+plan.width,y+fm.height,dc->bk_color);
        else w32_window_fill(x,y,x+plan.width,y+fm.height,dc->bk_color);
    }
    for(i=0;i<plan.nrun;++i)
        if(!w32_gdi_text(dc->memory,fixed,plan.run[i].x,y,
                        in.text+plan.run[i].first,plan.run[i].count,
                        dc->text_color,dc->bk_color,0))return "Nano-X tabbed text render failed";
    *result=((U32)fm.height<<16)|plan.width;return 0;
}
