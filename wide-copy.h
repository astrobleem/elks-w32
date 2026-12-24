#ifndef W32_WIDE_COPY_H
#define W32_WIDE_COPY_H
/* All callers have validated an extent within an owned native allocation.
 * This just shares the existing bounded byte loop, without translating a
 * guest address or crossing an allocation boundary. */
static __attribute__((noinline)) void copy_owned_far(U8 __far *native,U8 *buf,unsigned n,int write)
{
    unsigned i;
    if(write)for(i=0;i<n;++i)native[i]=buf[i];
    else for(i=0;i<n;++i)buf[i]=native[i];
}
#endif
