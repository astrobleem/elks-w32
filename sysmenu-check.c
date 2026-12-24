/* Check owned system-menu command state, including non-recycled handles. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
typedef uint32_t U32;
#include "wide-sysmenu.h"
int main(void)
{
    U32 a,b;
    assert(!sysmenu.handle&&!sysmenu.flags);
    assert(!sysmenu_get(1));
    a=sysmenu_get(0);assert(a&&sysmenu_get(0)==a);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,1)==0&&sysmenu.flags==1);
    assert(sysmenu_enable(a,1,0)==UINT32_MAX&&sysmenu.flags==1);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,0x400u)==UINT32_MAX&&sysmenu.flags==1);
    assert(sysmenu_enable(a+1,SYSMENU_CLOSE,0)==UINT32_MAX&&sysmenu.flags==1);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,2)==1&&sysmenu.flags==2);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,0)==2&&!sysmenu.flags);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,3)==0&&sysmenu.flags==3);
    assert(!sysmenu_get(1)&&!sysmenu.flags&&!sysmenu.handle);
    assert(sysmenu_enable(a,SYSMENU_CLOSE,0)==UINT32_MAX);
    b=sysmenu_get(0);assert(b&&a!=b&&sysmenu_enable(b,SYSMENU_CLOSE,0)==0);
    sysmenu_reset();assert(sysmenu_enable(b,SYSMENU_CLOSE,1)==UINT32_MAX&&sysmenu_get(0)!=b);
    sysmenu_reset();sysmenu.serial=SYSMENU_LIMIT;assert(!sysmenu_get(0));
    puts("Owned SC_CLOSE state, revert, invalid menu operations and stale handles passed");
    return 0;
}
