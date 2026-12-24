#ifndef W32_TTY_BELL_H
#define W32_TTY_BELL_H
#include <stdint.h>
int w32_message_beep(uint32_t type,uint32_t *last_error);
#endif
