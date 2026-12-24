/* Ordinary FINDREPLACEA checked translation; all writes stay inside the
 * exact two delegated guest spans. No native pointers or filesystem access. */
#include "find-io.h"
#include "text-api.h"
#define FIND_SIZE 40u
#define OPTIONS (W32_FR_DOWN|W32_FR_WHOLEWORD|W32_FR_MATCHCASE)
#define CONTROL (W32_FR_NOUPDOWN|W32_FR_NOMATCHCASE|W32_FR_NOWHOLEWORD|W32_FR_HIDEUPDOWN|W32_FR_HIDEMATCHCASE|W32_FR_HIDEWHOLEWORD)
#define EVENTS (W32_FR_FINDNEXT|W32_FR_DIALOGTERM)
typedef uint8_t U8;
typedef uint32_t U32;
static struct find_state {U32 address,owner,buffer,flags,message;unsigned cap;} state;
static U32 extended_error;
static unsigned rd16(const U8 *p){return (unsigned)p[0]|((unsigned)p[1]<<8);}
static U32 rd32(const U8 *p){return (U32)rd16(p)|((U32)rd16(p+2)<<16);}
static void wr32(U8 *p,U32 n){unsigned i;for(i=0;i<4u;++i,n>>=8)p[i]=(U8)n;}
static int read_structure(U32 address,U8 *b)
{
    if(!address||!w32_guest_span(address,FIND_SIZE,0)||!w32_guest_span(address,FIND_SIZE,1)||
       !w32_guest_read(address,b,FIND_SIZE)){extended_error=W32_FIND_INITIALIZATION;return 0;}
    if(rd32(b)!=FIND_SIZE){extended_error=W32_FIND_STRUCTSIZE;return 0;}
    return 1;
}
static int valid_buffer(U32 address,U32 buffer,unsigned cap)
{
    if(!buffer||!cap||cap>W32_FIND_CAP||w32_guest_overlaps(address,FIND_SIZE,buffer,cap)||
       !w32_guest_span(buffer,cap,0)||!w32_guest_span(buffer,cap,1)){
        extended_error=W32_FIND_BUFFER;return 0;
    }
    return 1;
}
uint32_t w32_find_error(void){return extended_error;}
void w32_find_error_set(U32 error){extended_error=error;}
void w32_find_clear(void){state.address=state.owner=state.buffer=state.flags=state.message=0;state.cap=0;}
U32 w32_find_address(void){return state.address;}
U32 w32_find_message(void){return state.message;}
void w32_find_set_message(U32 message){state.message=message;}
int w32_find_prepare(U32 address,U32 owner,char *text,unsigned *cap,U32 *flags)
{
    U8 b[FIND_SIZE];
    U32 f,buffer;
    unsigned n,i;
    extended_error=0;
    if(state.address){extended_error=W32_FIND_INITIALIZATION;return 0;}
    if(!read_structure(address,b))return 0;
    f=rd32(b+12);buffer=rd32(b+16);n=rd16(b+24);
    if(!owner||rd32(b+4)!=owner||(f&~(OPTIONS|CONTROL|EVENTS))){
        extended_error=W32_FIND_INITIALIZATION;return 0;
    }
    if(!valid_buffer(address,buffer,n)||!w32_guest_read(buffer,(U8*)text,n)){
        extended_error=W32_FIND_BUFFER;return 0;
    }
    for(i=0;i<n&&text[i];++i)if((unsigned char)text[i]<32u||(unsigned char)text[i]>126u){
        extended_error=W32_FIND_BUFFER;return 0;
    }
    if(i==n){extended_error=W32_FIND_BUFFER;return 0;}
    state.address=address;state.owner=owner;state.buffer=buffer;state.cap=n;state.flags=f&~EVENTS;
    *cap=n;*flags=state.flags;return 1;
}
int w32_find_notify(const char *text,U32 options,U32 event)
{
    U8 b[FIND_SIZE],out[W32_FIND_CAP];
    unsigned n=0;
    extended_error=0;
    if(!state.address||!state.message||(options&~OPTIONS)||(event!=W32_FR_FINDNEXT&&event!=W32_FR_DIALOGTERM)){
        extended_error=W32_FIND_INITIALIZATION;return 0;
    }
    if(!read_structure(state.address,b))return 0;
    if(rd32(b+4)!=state.owner||rd32(b+16)!=state.buffer||rd16(b+24)!=state.cap){
        extended_error=W32_FIND_BUFFER;return 0;
    }
    if(!valid_buffer(state.address,state.buffer,state.cap))return 0;
    while(n<state.cap&&text[n]){
        if((unsigned char)text[n]<32u||(unsigned char)text[n]>126u){extended_error=W32_FIND_BUFFER;return 0;}
        out[n]=(U8)text[n];++n;
    }
    if(n==state.cap){extended_error=W32_FIND_BUFFER;return 0;}
    if(event==W32_FR_FINDNEXT&&!n){extended_error=W32_FIND_INITIALIZATION;return 0;}
    out[n]=0;wr32(b+12,(state.flags&CONTROL)|options|event);
    if(!w32_guest_write(state.buffer,out,n+1u)||!w32_guest_write(state.address+12u,b+12,4u)){
        extended_error=W32_FIND_BUFFER;return 0;
    }
    return 1;
}
