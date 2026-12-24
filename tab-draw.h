#ifndef W32_TAB_DRAW_H
#define W32_TAB_DRAW_H
#include <stdint.h>
/* Ordinary owned raster DC state, already resolved by the interpreter.
 * No guest pointer or native display handle is exposed in this context. */
struct w32_tab_dc {
    unsigned width,height,fixed,memory,opaque;
    uint32_t text_color,bk_color;
};
const char *w32_tab_draw(uint32_t *a,const struct w32_tab_dc *dc,uint32_t *result);
#endif
