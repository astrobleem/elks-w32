/* Host check of the same bounded text-state functions used by the guest UI. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t U32;
#include "wide-edit.h"
#include "wide-clipboard.h"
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
    assert(edit_navigation(0x23,0)&&edit.caret==1&&!edit.modified);
    assert(edit_char('b')==1&&edit.modified&&!strcmp(edit.text,"Ab\r\nBeta\r\n"));
    assert(edit_line_index(1)==4&&edit_line_count()==3);
    edit.modified=0;assert(edit_navigation(0x28,0)&&edit_line_number(UINT32_MAX)==1&&
        edit_line_index(UINT32_MAX)==4&&edit_line_length(UINT32_MAX)==4&&!edit.modified);
    assert(!edit_replace("broken\n")&&!edit.modified&&edit.len==10);
    assert(edit_replace("\r\n")&&edit_line_count()==2&&!edit_char(8)&&!edit.modified);
    assert(edit_navigation(0x28,0)&&edit_char(8)==1&&!edit.len&&edit.modified&&edit_line_count()==1);
    memset(full,'z',255);full[255]=0;assert(edit_replace(full)&&edit_navigation(0x23,0));
    assert(edit_char('a')==-1&&!edit.modified&&edit.len==255);
    assert(edit_char(8)==1&&edit.modified&&edit.len==254);
    assert(edit_replace("Alpha\r\nBeta")&&!edit.modified&&edit.anchor==0&&edit.caret==0);
    assert(edit_set_selection(4,1)&&edit_sel_start()==1&&edit_sel_end()==4&&edit.caret==1);
    assert(edit_line_length(UINT32_MAX)==2&&edit_line_number(UINT32_MAX)==0&&!edit.modified);
    assert(edit_navigation(0x25,1)&&edit.caret==0&&edit.anchor==4&&edit_sel_end()==4);
    assert(edit_navigation(0x27,0)&&edit.caret==4&&edit.anchor==4);
    assert(!edit_set_selection(6,0)&&edit.caret==4&&edit.anchor==4); /* inside CRLF */
    assert(edit_set_selection(1,9)&&edit_line_length(UINT32_MAX)==3&&edit_line_number(UINT32_MAX)==0);
    assert(edit_set_selection(UINT32_MAX,0)&&edit.caret==9&&edit.anchor==9);
    assert(edit_set_selection(0,UINT32_MAX)&&edit_sel_start()==0&&edit_sel_end()==11);
    assert(edit_splice("X\r\nY",4)==1&&!strcmp(edit.text,"X\r\nY")&&edit.caret==4&&edit.anchor==4&&edit.modified);
    assert(edit_set_selection(1,3)&&edit_char(8)==1&&!strcmp(edit.text,"XY")&&edit.caret==1&&edit.anchor==1);
    assert(edit_set_selection(0,2)&&edit_char('z')==1&&!strcmp(edit.text,"z")&&edit.anchor==1&&edit.caret==1);
    assert(edit_replace(full)&&edit_set_selection(1,3)&&edit_splice("abc",3)==-1&&edit.len==255&&edit.anchor==1&&edit.caret==3&&!edit.modified);
    assert(edit_splice("ab",2)==1&&edit.len==255&&edit.anchor==3&&edit.caret==3&&edit.modified);
    assert(edit_replace("Alpha\r\nBeta")&&!clipboard_available(1)&&!edit_clipboard(CLIP_PASTE));
    assert(!clipboard_available(13)&&!clipboard_close()&&clipboard_open()&&!clipboard_open()&&clipboard_close());
    assert(edit_set_selection(9,1)&&!edit_clipboard(CLIP_COPY)&&clipboard_available(1)&&
           !strcmp(clipboard.text,"lpha\r\nBe")&&clipboard.len==8&&
           !edit.modified&&edit.anchor==9&&edit.caret==1);
    assert(clipboard_open()&&clipboard_available(1)&&!edit_clipboard(CLIP_CUT)&&
           !edit_clipboard(CLIP_COPY)&&!edit_clipboard(CLIP_PASTE)&&
           !strcmp(edit.text,"Alpha\r\nBeta")&&!edit.modified&&clipboard_close());
    assert(edit_clipboard(CLIP_CUT)==1&&!strcmp(edit.text,"Ata")&&edit.caret==1&&edit.modified);
    assert(!edit_clipboard(CLIP_COPY)&&!edit_clipboard(CLIP_CUT)&&clipboard.len==8);
    assert(edit_clipboard(CLIP_PASTE)==1&&!strcmp(edit.text,"Alpha\r\nBeta")&&edit.caret==9);
    assert(edit_set_selection(7,11)&&clipboard_open()&&edit_clipboard(CLIP_CLEAR)==1&&
           !strcmp(edit.text,"Alpha\r\n")&&clipboard.len==8&&clipboard_close());
    assert(edit_clipboard(CLIP_PASTE)==1&&!strcmp(edit.text,"Alpha\r\nlpha\r\nBe")&&edit.caret==15);
    assert(edit_replace(full)&&edit_set_selection(1,3));
    assert(edit_clipboard(CLIP_PASTE)==-1&&edit.len==255&&edit.anchor==1&&edit.caret==3&&
           !edit.modified&&clipboard.len==8&&!strcmp(clipboard.text,"lpha\r\nBe"));
    assert(edit_set_selection(0,255)&&edit_clipboard(CLIP_COPY)==0&&clipboard.len==255&&clipboard.text[255]==0);
    assert(edit_replace("")&&edit_clipboard(CLIP_PASTE)==1&&edit.len==255&&!strcmp(edit.text,full));
    /* One inverse operation, CRLF restoration, redo and no stale record. */
    assert(edit_replace("Alpha\r\nBeta")&&!edit_can_undo()&&!edit_undo());
    assert(edit_set_selection(9,1)&&edit_clipboard(CLIP_CUT)==1&&edit_can_undo()&&!strcmp(edit.text,"Ata"));
    assert(edit_undo()&&!strcmp(edit.text,"Alpha\r\nBeta")&&edit.anchor==1&&edit.caret==9&&edit.modified);
    assert(edit_undo()&&!strcmp(edit.text,"Ata")&&edit.anchor==1&&edit.caret==1);
    assert(!strcmp(clipboard.text,"lpha\r\nBe")&&clipboard.len==8);
    assert(edit_splice_mode("Q\r\nR",4,1)==1&&!strcmp(edit.text,"AQ\r\nRta")&&edit_can_undo());
    assert(edit_navigation(0x25,0)&&edit_undo()&&!strcmp(edit.text,"Ata")&&edit.caret==1);
    assert(edit_undo()&&!strcmp(edit.text,"AQ\r\nRta")&&edit.anchor==1&&edit.caret==5);
    edit_undo_clear();assert(!edit_can_undo()&&!edit_undo());
    assert(edit_char('x')==1&&!strcmp(edit.text,"Axta")&&edit_undo());
    assert(!strcmp(edit.text,"AQ\r\nRta")&&edit.anchor==1&&edit.caret==5);
    assert(edit_splice_mode("Z",1,0)==1&&!strcmp(edit.text,"AZta")&&!edit_can_undo()&&!edit_undo());
    assert(edit_replace("A\r\nB")&&edit_set_selection(3,3)&&edit_char(8)==1&&!strcmp(edit.text,"AB"));
    assert(edit_undo()&&!strcmp(edit.text,"A\r\nB")&&edit.anchor==1&&edit.caret==3);
    assert(edit_undo()&&!strcmp(edit.text,"AB")&&edit.anchor==1&&edit.caret==1);
    assert(edit_replace(full)&&edit_set_selection(255,255)&&edit_char(8)==1&&edit_can_undo());
    assert(edit_splice("XY",2)==-1&&edit_splice("",0)==0&&edit_can_undo()&&edit_undo()&&!strcmp(edit.text,full));
    assert(edit_replace("")&&!edit_can_undo());
    puts("Owned EDIT line indices, CRLF, bounded selection/replacement, capacity, modified state, process-only clipboard, and one reversible edit passed");
    return 0;
}
