#ifndef W32_MONO_SURFACE_H
#define W32_MONO_SURFACE_H
#include <stdint.h>
#define BMP_LIMIT 64u
void mono_clear(void);
void mono_put(unsigned x,unsigned y,unsigned bit,int xor_mode);
void mono_fill(unsigned x,unsigned y,unsigned w,unsigned h,unsigned bit,int xor_mode);
void mono_line(int x,int y,int tx,int ty,unsigned bit,int xor_mode);
#ifdef W32_NANOX
void mono_blt(unsigned x,unsigned y,unsigned w,unsigned h,unsigned sx,unsigned sy,
              uint32_t fg,uint32_t bg,int xor_mode);
#endif
#endif
