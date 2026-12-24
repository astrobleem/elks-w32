/* Optional host linker wrap for section allocation lifetime. It observes
 * runner calloc/free calls; ASan separately checks actual pointer accesses. */
#include <stddef.h>
#include <stdlib.h>
static unsigned live;
extern void *__real_calloc(size_t,size_t);
extern void __real_free(void *);
void *__wrap_calloc(size_t n,size_t z)
{
    void *p=__real_calloc(n,z);
    if(p)++live;
    return p;
}
void __wrap_free(void *p)
{
    if(p) {if(!live)_Exit(98);--live;}
    __real_free(p);
}
__attribute__((destructor)) static void no_retained_sections(void)
{
    if(live)_Exit(97);
}
