#ifndef W32_WIDE_SYSMENU_H
#define W32_WIDE_SYSMENU_H
#include <stdint.h>
/* Only our current owned close command and non-recycled copy handles. */
#define SYSMENU_BASE 0x65000000uL
#define SYSMENU_LIMIT 0xffffuL
#define SYSMENU_CLOSE 0xf060uL
#define SYSMENU_FLAGS 3u
struct system_menu_state {
    uint32_t serial,handle;
    unsigned flags;
};
extern struct system_menu_state sysmenu;
void sysmenu_reset(void);
uint32_t sysmenu_get(int revert);
uint32_t sysmenu_enable(uint32_t handle,uint32_t command,uint32_t flags);
#endif
