#ifndef W32_KEY_PARAM_H
#define W32_KEY_PARAM_H
/* Win32 key-release messages always set transition and previous-state
 * flags. The only repeat count available from this backend is one.
 * System-key context is set only after a reported Alt modifier selects
 * the system message. No fabricated OEM scan code or extended-key flag. */
static unsigned long w32_key_lparam(unsigned msg)
{
    if(msg==0x0101u)return 0xc0000001uL;
    if(msg==0x0105u)return 0xe0000001uL;
    if(msg==0x0104u||msg==0x0106u)return 0x20000001uL;
    return (msg==0x0100u||msg==0x0102u)?1uL:0uL;
}
#endif
