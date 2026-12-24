#ifndef W32_ICON_IO_H
#define W32_ICON_IO_H
#include <stdint.h>
#define W32_ICON_SIDE 16u
#define W32_ICON_PIXELS (W32_ICON_SIDE*W32_ICON_SIDE)
/* Fixed internally owned titlebar representation, not a guest address.
   Packed index 0..15 plus classic AND-mask flag 0x80. */
struct w32_icon { uint32_t palette[16]; uint8_t pixels[W32_ICON_PIXELS]; };
uint32_t w32_icon_load(uint32_t id);
const struct w32_icon *w32_icon_get(uint32_t handle);
int w32_icon_resource_data(uint32_t kind,uint32_t id,uint32_t *at,uint32_t *bytes);
int w32_icon_resource_read(uint32_t relative,uint8_t *out,unsigned n);
#endif
