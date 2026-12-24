#ifndef W32_DROP_IO_H
#define W32_DROP_IO_H
#include <stdint.h>
#include "nano-X.h"
#define W32_DROP_BASE 0x66000000UL
unsigned w32_drop_accept(GR_WINDOW_ID parent,unsigned width,int accept);
void w32_drop_close(void);
void w32_drop_cancel(void);
int w32_drop_input(int enabled);
unsigned w32_drop_title_limit(void);
/* Genuine Nano-X button gesture: 0 = unrelated, 1 = consumed, 2 = drop. */
int w32_drop_event(const GR_EVENT *ev,GR_WINDOW_ID parent,GR_WINDOW_ID edit,
                   unsigned top,unsigned blocked,unsigned *serial);
int w32_drop_available(void);
unsigned w32_drop_claim(const char *name);
void w32_drop_reset(void);
uint32_t w32_drop_query(const uint32_t *args);
void w32_drop_finish(uint32_t handle);
#endif
