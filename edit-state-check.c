/* Host check of the same bounded text-state functions used by the guest UI. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t U32;
#include "wide-edit.h"
int main(void)
{
    unsigned i;char full[256];
    assert(!edit_live&&!edit_ever);
    assert(edit_replace("")&&edit_line_count()==1&&edit_line_index(0)==0&&
           edit_line_index(1)==UINT32_MAX&&edit_line_length(0)==0);
    assert(edit_replace("A\r\nBeta\r\n")&&!edit.modified&&edit.len==9);
    assert(edit_line_count()==3&&edit_line_index(0)==0&&edit_line_index(1)==3&&edit_line_index(2)==9&&edit_line_index(3)==UINT32_MAX);
    for(i=0;i<3;++i)assert(edit_line_number(i)==0&&edit_line_length(i)==1);
    for(i=3;i<9;++i)assert(edit_line_number(i)==1&&edit_line_length(i)==4);
    assert(edit_line_number(9)==2&&edit_line_length(9)==0&&edit_line_number(10)==UINT32_MAX&&edit_line_length(10)==0);
    assert(edit_navigation(0x23)&&edit.caret==1&&!edit.modified);
    assert(edit_char('b')==1&&edit.modified&&!strcmp(edit.text,"Ab\r\nBeta\r\n"));
    assert(edit_line_index(1)==4&&edit_line_count()==3);
    edit.modified=0;assert(edit_navigation(0x28)&&edit_line_number(UINT32_MAX)==1&&
        edit_line_index(UINT32_MAX)==4&&edit_line_length(UINT32_MAX)==4&&!edit.modified);
    assert(!edit_replace("broken\n")&&!edit.modified&&edit.len==10);
    assert(edit_replace("\r\n")&&edit_line_count()==2&&!edit_char(8)&&!edit.modified);
    assert(edit_navigation(0x28)&&edit_char(8)==1&&!edit.len&&edit.modified&&edit_line_count()==1);
    memset(full,'z',255);full[255]=0;assert(edit_replace(full)&&edit_navigation(0x23));
    assert(edit_char('a')==-1&&!edit.modified&&edit.len==255);
    assert(edit_char(8)==1&&edit.modified&&edit.len==254);
    puts("Owned EDIT line indices, CRLF, capacity, and modified state passed");
    return 0;
}
