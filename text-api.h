#ifndef W32_TEXT_API_H
#define W32_TEXT_API_H
#include <stdint.h>
/* Ordinary checked guest-copy boundary for bounded text/clock APIs.
   Addresses are interpreted offsets, never native pointers. */
enum w32_text_api_id {
    W32_TEXT_CHARNEXT,W32_TEXT_CHARPREV,W32_TEXT_STRCPYN,W32_TEXT_STRCMPI,
    W32_TEXT_STRCAT,W32_TEXT_FILETITLE,W32_TEXT_DATEFORMAT,
    W32_TEXT_TIMEFORMAT,W32_TEXT_LOCALEINFO
};
int w32_guest_span(uint32_t addr,unsigned n,int writable);
int w32_guest_read(uint32_t addr,uint8_t *out,unsigned n);
int w32_guest_write(uint32_t addr,uint8_t *buf,unsigned n);
int w32_guest_scan(uint32_t addr,uint8_t *buf,unsigned limit,unsigned *len,unsigned *terminated);
int w32_guest_overlaps(uint32_t a,uint32_t na,uint32_t b,uint32_t nb);
const char *w32_text_api(unsigned api,uint32_t *a,uint32_t *result,uint32_t *last_error);
#if defined(W32_ELKS_WIDE) && defined(W32_NANOX)
const char *w32_local_clock_api(uint32_t address,uint32_t *result);
#endif
#endif
