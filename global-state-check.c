/* Host check of the same guest-global state logic with an ordinary allocator. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef uint8_t U8;
typedef uint32_t U32;
#define __far
#define fmemalloc(n) malloc(n)
#define fmemset memset
static int fmemfree(void *p){free(p);return 0;}
#define ERROR_INVALID_HANDLE 6u
#define ERROR_NOT_ENOUGH_MEMORY 8u
#define ERROR_INVALID_PARAMETER 87u
#define ERROR_NOT_LOCKED 158u
static unsigned local_last_error,wide_cleanup_ok=1;
static int in_range(U32 at,U32 n,U32 size){return at<=size&&n<=size-at;}
#include "wide-copy.h"
#include "wide-global-heap.h"
int main(void)
{
    U32 f,h,p,discard,slot[4];U8 b[2]={7,9};unsigned i;
    assert(!global_allocate(0x4000u,4)&&local_last_error==ERROR_INVALID_PARAMETER);
    assert(!global_allocate(2,GLOBAL_CAP+1u)&&local_last_error==ERROR_NOT_ENOUGH_MEMORY);
    f=global_allocate(64,2);assert(f&&global_lock(f)==f&&global_unlock(f));
    assert(global_exchange(f,b,2,0)&&!b[0]&&!b[1]);
    b[0]=7;b[1]=9;assert(global_exchange(f,b,2,1)&&!global_region(f+2,1));
    assert(!global_free(f)&&!global_region(f,1)&&!global_lock(f)&&local_last_error==ERROR_INVALID_HANDLE);
    h=global_allocate(0x2042u,2);assert(h&&h!=f);p=global_lock(h);assert(p&&p!=h&&global_lock(h)==p);
    b[0]=4;b[1]=5;assert(global_exchange(p,b,2,1)&&global_unlock(h));
    assert(!global_unlock(h)&&!local_last_error&&!global_region(p,1));
    assert(!global_unlock(h)&&local_last_error==ERROR_NOT_LOCKED&&global_lock(h)==p);
    assert(global_exchange(p,b,2,0)&&b[0]==4&&b[1]==5&&!global_free(h));
    discard=global_allocate(2,0);assert(discard&&!global_lock(discard)&&local_last_error==ERROR_DISCARDED&&!global_free(discard));
    for(i=0;i<4;++i){slot[i]=global_allocate(2,1);assert(slot[i]);}
    assert(!global_allocate(2,1)&&local_last_error==ERROR_NOT_ENOUGH_MEMORY);
    assert(global_free(0x92000001u)==0x92000001u&&local_last_error==ERROR_INVALID_HANDLE);
    for(i=0;i<3;++i)assert(!global_free(slot[i]));
    global_release_all();assert(wide_cleanup_ok&&global_alloc_count==global_freed_count&&global_alloc_count==6);
    puts("Guest GlobalAlloc fixed/movable/discarded, bounds, locks and cleanup passed");return 0;
}
