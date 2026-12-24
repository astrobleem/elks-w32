#ifndef W32_LEGACY_TEXT_H
#define W32_LEGACY_TEXT_H
#include <stdint.h>
#define W32_LEGACY_STACK_BASE 0x80000000uL
#define W32_LEGACY_STACK_SIZE 2048u
enum w32_legacy_text_id { W32_LEGACY_STRLEN,W32_LEGACY_STRCMP,W32_LEGACY_STRCPY };
int w32_guest_ansi(uint32_t addr,char *out,unsigned cap);
const char *w32_legacy_string_api(unsigned api,uint32_t *a,uint32_t *result);
const char *w32_legacy_format_api(uint32_t out,uint32_t format,uint32_t argsp,uint32_t *result);
#endif
