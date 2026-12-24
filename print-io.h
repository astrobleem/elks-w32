#ifndef W32_PRINT_IO_H
#define W32_PRINT_IO_H
#include <stdint.h>
enum { PRINT_CREATE,PRINT_START,PRINT_PAGE,PRINT_PAGE_END,PRINT_END,PRINT_ABORT,
       PRINT_DELETE,PRINT_DRAW,PRINT_CAPS,PRINT_BKMODE,PRINT_METRICS,PRINT_TEXTSIZE,PRINT_CHARSET,PRINT_TAB };
#define PRINT_W 612u
#define PRINT_H 792u
#define PRINT_CELL_W 6u
#define PRINT_CELL_H 12u
#define PRINT_ASCENT 10u
#define PRINT_TEXT_CAP 100u
void w32_ps_begin(const char *title,unsigned n);
void w32_ps_page(void);
int w32_ps_end(void);
int w32_print_ascii(uint8_t *p,unsigned n);
const char *w32_ps_draw(uint32_t *a,uint32_t *result,unsigned opaque);
struct tab_plan;
int w32_ps_plan(unsigned x,unsigned y,unsigned opaque,const struct tab_plan *plan,const uint8_t *text);
const char *w32_ps_tabs(uint32_t *a,uint32_t *result,unsigned opaque);
uint32_t w32_ps_caps(uint32_t n);
int w32_print_ready(void);
int w32_print_commit(uint8_t *buf,unsigned count);
struct w32_gdi_map;
struct w32_gdi_map *w32_print_mapping(uint32_t h);
/* The default query creates two process-owned movable HGLOBALs.
 * No native printer handles or callback addresses cross the boundary. */
uint32_t w32_print_global_copy(const uint8_t *from,unsigned n);
void w32_print_global_free(uint32_t handle);
unsigned w32_print_setup(uint32_t address,uint32_t owner,uint32_t *result);
unsigned w32_print_set_abort(uint32_t h,uint32_t proc);
uint32_t w32_print_end_proc(uint32_t h);
void w32_print_suspend(unsigned active);
const char *w32_print_api(unsigned op,uint32_t *a,uint32_t *result);
#endif
