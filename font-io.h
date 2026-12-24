#ifndef W32_FONT_IO_H
#define W32_FONT_IO_H
#include <stdint.h>
/* Bounded logical fonts mapped only to the measured resident Nano-X rasters. */
const char *w32_font_create(const uint32_t *args,uint32_t *result);
int w32_font_kind(uint32_t handle);
int w32_font_delete(uint32_t handle);
void w32_font_release_all(void);
#endif
