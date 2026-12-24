#ifndef W32_WINDOW_NX_H
#define W32_WINDOW_NX_H
#include <stdint.h>
int w32_display_open(void);
unsigned w32_system_metric(unsigned index);
int w32_window_open(const char *title, int x, int y, int w, int h, unsigned long background, unsigned maximize_box);
int w32_window_show(void);
int w32_window_minimize(void);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
struct w32_icon;
int w32_window_accept_drop(int accept);
void w32_window_set_icon(const struct w32_icon *icon);
int w32_window_cursor_kind(unsigned kind);
int w32_window_foreground(void);
int w32_window_input_enabled(void);
int w32_window_enable(int enabled);
int w32_window_return_focus(void);
const char *w32_window_caption(void);
int w32_window_set_caption(const char *title);
int w32_window_cursor_position(int *x,int *y);
void w32_window_close_enabled(unsigned enabled);
struct w32_geometry {
    unsigned x,y,width,height,outer_x,outer_y,outer_width,outer_height;
};
/* Query the Nano-X properties of the caller's own window/control only. */
int w32_window_geometry(unsigned wanted,struct w32_geometry *g);
/* 1 changed, 2 unchanged, 0 refused/restored, -1 unverified rollback. */
int w32_window_default_geometry(uint32_t *g);
/* mode0 fixed-origin size, mode1 maximize, mode2 restore. Actual client dimensions committed only on verified change. */
int w32_window_size(unsigned mode,const uint32_t *rect,unsigned *cw,unsigned *ch);
int w32_window_zoomed(void);
int w32_window_maxbox(void);
#else
int w32_window_cursor(int hide);
#endif
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
int w32_window_event(unsigned *msg, unsigned *key, unsigned *character,unsigned *mods,unsigned *target,int poll);
#else
int w32_window_event(unsigned *msg, unsigned *key, unsigned *character);
#endif
int w32_window_take_exposure(void);
void w32_window_beginpaint(int erase,unsigned long background);
void w32_window_endpaint(void);
void w32_window_flush(void);
int w32_window_settimer(unsigned ms);
void w32_window_fill(int l,int t,int r,int b,unsigned long colorref);
void w32_window_close(void);
int w32_bitmap_create(int w,int h);
void w32_bitmap_fill(int l,int t,int r,int b,unsigned long colorref);
void w32_bitmap_blt(int x,int y,int w,int h,int sx,int sy);
void w32_bitmap_destroy(void);
void w32_gdi_line(int mem,int x,int y,int tx,int ty,unsigned long pc,int xormode);
int w32_gdi_xor_supported(void);
void w32_gdi_patblt(int mem,int x,int y,int w,int h,unsigned long colorref,int xormode);
void w32_gdi_rect(int mem,int l,int t,int r,int b,int pen,unsigned long pc,int brush,unsigned long bc);
void w32_gdi_ellipse(int mem,int l,int t,int r,int b,int pen,unsigned long pc,int brush,unsigned long bc);
struct w32_text_metrics { unsigned height,ascent,leading,average,maximum,fixed; };
int w32_gdi_font(int fixed);
int w32_gdi_text_size(int fixed,char *s,unsigned n,unsigned *w,unsigned *h);
int w32_gdi_text_metrics(int fixed,struct w32_text_metrics *m);
int w32_gdi_text(int mem,int fixed,int x,int y,char *s,unsigned n,
                 unsigned long fg,unsigned long bg,int opaque);
unsigned long w32_gdi_caps(unsigned index);
struct w32_point { int x,y; };
void w32_gdi_polygon(int mem,const struct w32_point *p,unsigned n,int closed,
                     int pen,unsigned long pc,int brush,unsigned long bc);
unsigned long w32_gdi_pixel(int mem,int x,int y,unsigned long colorref);
#endif
