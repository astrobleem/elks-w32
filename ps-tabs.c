/* Print the same bounded tab plan as the owned display, but measure the
 * virtual device's real Courier cells and write actual PostScript runs. */
#include "tab-draw.h"
#include "print-io.h"
typedef uint32_t U32;
typedef uint8_t U8;
static int measure(int fixed,char *text,unsigned n,unsigned *w,unsigned *h)
{
    (void)fixed;(void)text;
    *w=n*PRINT_CELL_W;*h=PRINT_CELL_H;return 1;
}
const char *w32_ps_tabs(U32 *a,U32 *result,unsigned opaque)
{
    struct w32_tab_input in;
    struct tab_plan plan;
    const char *error=w32_tab_read(a,PRINT_W,PRINT_H,PRINT_TEXT_CAP,&in);
    unsigned x=(unsigned)a[1],y=(unsigned)a[2];
    if(error||!in.n)return error;
    if(y>PRINT_H-PRINT_CELL_H||
       !tab_layout(1,in.text,in.n,x,(unsigned)a[7],PRINT_W,PRINT_CELL_W,PRINT_CELL_H,
                   in.stops,in.nstop,measure,&plan)||
       !w32_ps_plan(x,y,opaque,&plan,(U8 *)in.text))return 0;
    *result=((U32)PRINT_CELL_H<<16)|plan.width;
    return 0;
}
