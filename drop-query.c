/* Process-owned one-entry HDROP table; no native handles or path opens. */
#include <stdint.h>
#include <string.h>
#include "drop-io.h"
#include "text-api.h"
static unsigned sequence,active;
static char drop_name[13];
int w32_drop_available(void){return !active&&sequence<65535u;}
unsigned w32_drop_claim(const char *name)
{
    if(!w32_drop_available())return 0;
    strcpy(drop_name,name);return active=++sequence;
}
void w32_drop_reset(void){active=0;drop_name[0]=0;}
uint32_t w32_drop_query(const uint32_t *a)
{
    unsigned n;
    if(!active||a[0]!=W32_DROP_BASE+active)return 0;
    if(a[1]==0xffffffffUL)return 1;
    if(a[1])return 0;
    n=(unsigned)strlen(drop_name);
    if(!a[2])return n;
    if(!a[3])return 0;
    if(a[3]<=n)n=(unsigned)a[3]-1u;
    /* Only write the bounded string and its NUL. No partial output for
       a bad range; capacity beyond the name is not dereferenced. */
    {
        uint8_t buf[13];
        memcpy(buf,drop_name,n);buf[n]=0;
        if(!w32_guest_write(a[2],buf,n+1u))return 0;
    }
    return n;
}
void w32_drop_finish(uint32_t handle)
{
    if(active&&handle==W32_DROP_BASE+active)w32_drop_reset();
}
