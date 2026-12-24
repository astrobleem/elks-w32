#ifndef W32_RESOURCE_IO_H
#define W32_RESOURCE_IO_H
#include <stdint.h>
#include "menu-nx.h"
#define RESOURCE_LIMIT 32768uL
/* These interfaces carry only validated PE-relative resource offsets and
 * bounded native buffers. The interpreter owns the checked storage read. */
void w32_resource_init(uint32_t base,uint32_t size);
int w32_resource_read(uint32_t relative,uint8_t *out,unsigned count);
int w32_resource_data(uint32_t kind,uint32_t id,uint32_t *at,uint32_t *bytes);
int w32_resource_string(uint32_t id,uint32_t capacity,uint8_t *out,unsigned *copied);
extern struct w32_menu class_menu;
int w32_menu_load(unsigned id);
struct w32_menu_item *w32_menu_item(uint32_t handle,uint32_t value,unsigned flags);
int w32_load_accel(uint32_t id,uint32_t *result);
int w32_accel_known(uint32_t handle);
unsigned w32_accel_match(uint32_t handle,unsigned key,unsigned character,unsigned mods);
#endif
