#ifndef W32_ICON_PAINT_H
#define W32_ICON_PAINT_H
#include "nano-X.h"
#include "icon-io.h"
/* Paint identical-color runs of the already decoded, owned 16x16 icon
 * against the supplied solid background. No guest/native handle mapping. */
void w32_icon_paint(GR_DRAW_ID target,GR_GC_ID gc,const struct w32_icon *icon,
                    unsigned left,unsigned top,unsigned scale,uint32_t background);
#endif
