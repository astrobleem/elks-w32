/* Controlled event translation unit test. These are explicit synthetic
 * Nano-X event records, not a claim of native raw-key delivery. */
#include <assert.h>
#include <stdio.h>
#define W32_ELKS_WIDE 1
#define W32_NANOX 1
#define GR_EVENT_TYPE_KEY_DOWN 8
#define GR_EVENT_TYPE_KEY_UP 9
#define MWKEY_ESCAPE 27
#define MWKEY_BACKSPACE 8
#define MWKEY_TAB 9
#define MWKEY_ENTER 13
#define MWKEY_LEFT 0xf800u
#define MWKEY_RIGHT 0xf801u
#define MWKEY_UP 0xf802u
#define MWKEY_DOWN 0xf803u
#define MWKEY_INSERT 0xf804u
#define MWKEY_DELETE 0xf805u
#define MWKEY_HOME 0xf806u
#define MWKEY_END 0xf807u
#define MWKEY_PAGEUP 0xf808u
#define MWKEY_PAGEDOWN 0xf809u
#define MWKEY_F1 0xf81bu
#define MWKEY_F11 0xf825u
#define MWKEY_F12 0xf827u
#include "key-event.h"
#include "key-param.h"
int main(void)
{
    unsigned msg,key,ch,i;
    for(i=0;i<50;++i) {
        assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,'a',&msg,&key,&ch));
        assert(msg==0x100&&key=='A'&&ch=='a'&&w32_key_lparam(msg)==1uL);
    }
    msg=key=ch=0x7777;
    assert(!translate_key_event(0,'a',&msg,&key,&ch));
    assert(msg==0x7777&&key==0x7777&&ch==0x7777);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_UP,'A',&msg,&key,&ch));
    assert(msg==0x101&&key=='A'&&ch==0&&w32_key_lparam(msg)==0xc0000001uL);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,'!',&msg,&key,&ch));
    assert(msg==0x100&&key=='1'&&ch=='!');
    assert(translate_key_event(GR_EVENT_TYPE_KEY_UP,'1',&msg,&key,&ch));
    assert(msg==0x101&&key=='1'&&ch==0);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_UP,' ',&msg,&key,&ch));
    assert(msg==0x101&&key==32&&ch==0);
    assert(!translate_key_event(GR_EVENT_TYPE_KEY_UP,0xf8ff,&msg,&key,&ch));
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_LEFT,&msg,&key,&ch)&&key==0x25&&ch==0);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_UP,MWKEY_RIGHT,&msg,&key,&ch)&&key==0x27&&ch==0);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_F1+4,&msg,&key,&ch)&&key==0x74&&ch==0);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_F12,&msg,&key,&ch)&&key==0x7b&&ch==0);
    assert(!translate_key_event(GR_EVENT_TYPE_KEY_DOWN,0xf826u,&msg,&key,&ch));
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_DELETE,&msg,&key,&ch)&&key==0x2e&&ch==0);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_BACKSPACE,&msg,&key,&ch)&&key==8&&ch==8);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_TAB,&msg,&key,&ch)&&key==9&&ch==9);
    assert(translate_key_event(GR_EVENT_TYPE_KEY_DOWN,MWKEY_ENTER,&msg,&key,&ch)&&key==13&&ch==13);
    assert(w32_key_lparam(0x102)==1uL&&w32_key_lparam(0x113)==0);
    assert(reported_system_key(0x100,0)==0x100&&reported_system_key(0x101,0)==0x101);
    assert(reported_system_key(0x100,1)==0x104&&w32_key_lparam(0x104)==0x20000001uL);
    assert(reported_system_key(0x101,1)==0x105&&w32_key_lparam(0x105)==0xe0000001uL);
    assert(w32_key_lparam(0x106)==0x20000001uL);
    puts("Explicit key-up required; 50 downs remain downs; release flags/character suppression verified");
    return 0;
}
