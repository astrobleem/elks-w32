#ifndef W32_GDI_MAP_H
#define W32_GDI_MAP_H
#include <stdint.h>
/* Owned DC mapping only; both origins remain zero and no world transform.
 * Signed axis extents are nonzero and at most 32767 in magnitude. */
#define W32_MM_TEXT 1u
#define W32_MM_ANISOTROPIC 8u
struct w32_gdi_map { int16_t wx,wy,vx,vy; unsigned mode; };
enum w32_map_api_id { W32_MAP_MODE,W32_MAP_WINDOW,W32_MAP_VIEWPORT,W32_MAP_POINTS };
void w32_map_reset(struct w32_gdi_map *m);
int w32_map_identity(const struct w32_gdi_map *m);
int w32_map_point(const struct w32_gdi_map *m,uint32_t *x,uint32_t *y);
int w32_map_rect(const struct w32_gdi_map *m,uint32_t *l,uint32_t *t,uint32_t *r,uint32_t *b);
int w32_map_span(const struct w32_gdi_map *m,uint32_t x,uint32_t y,uint32_t width,uint32_t height,
                 uint32_t *l,uint32_t *t,uint32_t *r,uint32_t *b);
const char *w32_map_api(struct w32_gdi_map *m,unsigned api,uint32_t *a,uint32_t *result);
#endif
