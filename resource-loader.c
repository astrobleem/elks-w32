/* Ordinary medium-model resource parsing. The checked resource read remains
 * in the interpreter, with no native pointer derived from a guest address. */
#include "resource-io.h"
#include "icon-io.h"
typedef uint8_t U8;
typedef uint32_t U32;
static U32 resource_rva,resource_size;
static unsigned r16(const U8 *p){return (unsigned)p[0]|((unsigned)p[1]<<8);}
static U32 r32(const U8 *p){return (U32)r16(p)|((U32)r16(p+2)<<16);}
static int in_range(U32 at,U32 bytes,U32 limit){return at<=limit&&bytes<=limit-at;}
#define resource_read w32_resource_read
#include "wide-resource.h"
#include "wide-menu.h"
#include "wide-accel.h"
void w32_resource_init(U32 base,U32 size){resource_rva=base;resource_size=size;}
int w32_resource_data(U32 kind,U32 id,U32 *at,U32 *bytes){return resource_data(kind,id,at,bytes);}
int w32_resource_string(U32 id,U32 capacity,U8 *out,unsigned *copied){return resource_string(id,capacity,out,copied);}
int w32_icon_resource_data(U32 kind,U32 id,U32 *at,U32 *bytes){return w32_resource_data(kind,id,at,bytes);}
int w32_icon_resource_read(U32 relative,U8 *out,unsigned n){return w32_resource_read(relative,out,n);}
int w32_menu_load(unsigned id){return menu_load(id);}
struct w32_menu_item *w32_menu_item(U32 h,U32 value,unsigned flags){return menu_item(h,value,flags);}
int w32_load_accel(U32 id,U32 *result){return load_accel(id,result);}
int w32_accel_known(U32 h){return accel_handle(h)!=0;}
unsigned w32_accel_match(U32 h,unsigned key,unsigned character,unsigned mods)
{
    struct accel_table *t=accel_handle(h);
    return t?accel_match(t,key,character,mods):0;
}
