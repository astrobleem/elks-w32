/* Host check of the same bounded guest-only FIFO used by W32. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t U32;
#include "wide-post.h"
int main(void)
{
    struct post_queue q={0};struct post_item i;unsigned n;
    assert(!post_pop(&q,&i));
    assert(!post_allowed(0x100u,65,1)&&!post_allowed(0x101u,65,1));
    assert(!post_allowed(0x0fu,0,0)&&!post_allowed(0x12u,0,0));
    assert(!post_allowed(0xc000u,0,0)&&!post_allowed(0x111u,1,1));
    assert(!post_allowed(0x10u,1,0)&&post_allowed(0x10u,0,0));
    assert(post_allowed(0x111u,0x10002u,0)&&post_allowed(0xbfffu,0xffffffffu,0xffffffffu));
    for(n=0;n<POST_CAP;++n)assert(post_push(&q,0x0400u+n,0xabc00000u+n,0xfed00000u+n));
    assert(!post_push(&q,0x400u,0,0));
    for(n=0;n<POST_CAP;++n) {
        assert(post_pop(&q,&i)&&i.message==0x400u+n&&i.wp==0xabc00000u+n&&i.lp==0xfed00000u+n);
        assert(post_push(&q,0x8000u+n,0x12340000u+n,0x76540000u+n));
    }
    assert(!post_push(&q,0x10u,0,0));
    for(n=0;n<POST_CAP;++n)
        assert(post_pop(&q,&i)&&i.message==0x8000u+n&&i.wp==0x12340000u+n&&i.lp==0x76540000u+n);
    assert(!post_pop(&q,&i)&&!q.count);
    {
        U32 error=0x12345678u, id;char name[256],longname[257];
        assert(!regmsg_register("",&error)&&error==87&&!regmsg_register("#17",&error));
        assert(!regmsg_register("X\n",&error)&&error==87);
        memset(longname,'a',256);longname[256]=0;
        assert(!regmsg_register(longname,&error)&&error==87);
        memset(name,'X',255);name[255]=0;error=0x12345678u;
        assert(regmsg_register(name,&error)==0xc000u&&error==0x12345678u);
        memset(name,'x',255);assert(regmsg_register(name,&error)==0xc000u);
        assert(regmsg_register("X",&error)==0xc001u&&!regmsg_known(0xc002u));
        for(n=2;n<REGMSG_CAP;++n){name[0]=(char)('0'+n);name[1]=0;assert(regmsg_register(name,&error)==REGMSG_BASE+n);}
        assert(!regmsg_register("overflow",&error)&&error==8&&regmsg_register("x",&error)==0xc001u);
        id=regmsg_register("X",&error);assert(post_push(&q,id,0x12345678u,0xfedcba98u)&&
            post_pop(&q,&i)&&i.message==id&&i.wp==0x12345678u&&i.lp==0xfedcba98u);
        assert(!post_allowed(0xc008u,0,0)&&!post_allowed(0xffffu,0,0));
    }
    puts("Owned post FIFO capacity, wrap, scalar payload allowed-message and registered name checks passed");
    return 0;
}
