#ifndef W32_TAB_DRAW_H
#define W32_TAB_DRAW_H
#include <stdint.h>
#include "tab-layout.h"
/* Ordinary owned raster DC state, already resolved by the interpreter.
 * No guest pointer or native display handle is exposed in this context. */
struct w32_tab_dc {
    unsigned width,height,fixed,memory,opaque;
    uint32_t text_color,bk_color;
};
/* Counted text and stop positions are private copies, not guest pointers. */
struct w32_tab_input {
    unsigned n,nstop;
    char text[TAB_TEXT_CAP+1u];
    unsigned stops[TAB_STOP_CAP];
};
const char *w32_tab_read(uint32_t *a,unsigned width,unsigned height,unsigned cap,struct w32_tab_input *in);
const char *w32_tab_draw(uint32_t *a,const struct w32_tab_dc *dc,uint32_t *result);
#endif
