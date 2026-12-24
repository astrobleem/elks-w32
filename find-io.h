#ifndef W32_FIND_IO_H
#define W32_FIND_IO_H
#include <stdint.h>
/* The common Find dialog works only with an existing owned interpreter
 * window and a checked, caller-owned 32-bit FINDREPLACEA/buffer pair. */
#define W32_FIND_CAP 256u
#define W32_FR_DOWN 1UL
#define W32_FR_WHOLEWORD 2UL
#define W32_FR_MATCHCASE 4UL
#define W32_FR_FINDNEXT 8UL
#define W32_FR_DIALOGTERM 0x40UL
#define W32_FR_NOUPDOWN 0x400UL
#define W32_FR_NOMATCHCASE 0x800UL
#define W32_FR_NOWHOLEWORD 0x1000UL
#define W32_FR_HIDEUPDOWN 0x4000UL
#define W32_FR_HIDEMATCHCASE 0x8000UL
#define W32_FR_HIDEWHOLEWORD 0x10000UL
#define W32_FIND_STRUCTSIZE 1UL
#define W32_FIND_INITIALIZATION 2UL
#define W32_FIND_REGISTER 12UL
#define W32_FIND_BUFFER 0x4001UL
uint32_t w32_find_error(void);
void w32_find_error_set(uint32_t error);
void w32_find_clear(void);
uint32_t w32_find_address(void);
uint32_t w32_find_message(void);
void w32_find_set_message(uint32_t message);
int w32_find_prepare(uint32_t address,uint32_t owner,char *text,unsigned *cap,uint32_t *flags);
int w32_find_notify(const char *text,uint32_t options,uint32_t event);
#endif
