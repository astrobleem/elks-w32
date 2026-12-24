#ifndef W32_WIRE_STORE_H
#define W32_WIRE_STORE_H
#include <stdint.h>
/* Only used on caller-owned, already validated local byte buffers. A
 * constant byte copy is safe at any alignment; portable fallback retains
 * exact byte order. Never construct a native pointer from a guest VA. */
static inline uint16_t w32_load_le16(const uint8_t *p)
{
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    uint16_t value;
    __builtin_memcpy(&value,p,2);
    return value;
#else
    return (uint16_t)((uint16_t)p[0]|(uint16_t)p[1]<<8);
#endif
}
static inline uint32_t w32_load_le32(const uint8_t *p)
{
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    uint32_t value;
    __builtin_memcpy(&value,p,4);
    return value;
#else
    return (uint32_t)w32_load_le16(p)|((uint32_t)w32_load_le16(p+2)<<16);
#endif
}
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
