#ifndef W32_WIRE_STORE_H
#define W32_WIRE_STORE_H
#include <stdint.h>
/* Only used on caller-owned, already validated byte buffers. A constant
 * byte copy is safe at any alignment; retain portable fallback byte order. */
static inline void w32_store_le32(uint8_t *p,uint32_t value)
{
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    __builtin_memcpy(p,&value,4);
#else
    unsigned i;
    for(i=0;i<4u;++i,value>>=8)p[i]=(uint8_t)value;
#endif
}
#endif
