#include <assert.h>
#include <stdio.h>
#include "dialog-edit.h"
int main(void)
{
    struct dlg_edit e,copy;
    assert(dedit_init(&e,"Seed",48)&&e.len==4&&e.caret==0);
    assert(dedit_selection(&e,0,0xffffffffUL)&&dedit_first(&e)==0&&dedit_last(&e)==4);
    assert(dedit_char(&e,'a')==1&&!strcmp(e.text,"a"));
    assert(dedit_char(&e,'b')==1&&dedit_char(&e,'c')==1);
    assert(dedit_nav(&e,0x25,0)&&dedit_char(&e,8)==1&&!strcmp(e.text,"ac")&&e.caret==1);
    assert(dedit_nav(&e,0x23,0)&&dedit_char(&e,'&')==1&&!strcmp(e.text,"ac&"));
    assert(dedit_selection(&e,3,1)&&dedit_first(&e)==1&&dedit_last(&e)==3);
    assert(dedit_char(&e,'Z')==1&&!strcmp(e.text,"aZ"));
    assert(dedit_nav(&e,0x24,0)&&!dedit_char(&e,8)&&!dedit_char(&e,13));
    assert(dedit_nav(&e,0x27,1)&&dedit_first(&e)==0&&dedit_last(&e)==1);
    assert(dedit_selection(&e,0xffffffffUL,0)&&e.anchor==e.caret);
    assert(!dedit_selection(&e,0xfffffffeUL,0));
    assert(dedit_set(&e,"123456789012345678901234567890123456789012345678")&&e.len==48);
    assert(dedit_nav(&e,0x23,0));copy=e;
    assert(dedit_char(&e,'x')==-1&&!memcmp(&e,&copy,sizeof e));
    assert(!dedit_set(&e,"1234567890123456789012345678901234567890123456789"));
    assert(!dedit_set(&e,"bad\rtext")&&!memcmp(&e,&copy,sizeof e));
    assert(dedit_selection(&e,0,48)&&dedit_char(&e,8)==1&&!e.len&&!e.text[0]);
    assert(dedit_set(&e,"")&&e.len==0);
    {
        char full[256];memset(full,'q',255);full[255]=0;
        assert(dedit_init(&e,full,255)&&e.len==255&&dedit_nav(&e,0x23,0));
        copy=e;assert(dedit_char(&e,'x')==-1&&!memcmp(&e,&copy,sizeof e));
        assert(dedit_char(&e,8)==1&&e.len==254&&dedit_char(&e,'x')==1&&e.len==255);
        assert(dedit_init(&e,"",0)&&dedit_char(&e,'x')==-1);
    }
    puts("Bounded dialog single-line EDIT selection, text, navigation and full-buffer checks passed");
    return 0;
}
