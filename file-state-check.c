#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t U32;
#include "file-model.h"
int main(void)
{
    struct file_model m={{{0,0}},535u,0};
    struct file_slot *slot;
    U32 a,b,c,d,e,pos;
    assert(file_name_valid("NOTE.TXT")&&file_name_valid("abcdefgh.123"));
    assert(file_name_valid("A")&&file_name_valid("a_b-c.TXT"));
    assert(!file_name_valid("")&&!file_name_valid(".")&&!file_name_valid("..")&&!file_name_valid("NOTE."));
    assert(!file_name_valid("123456789.TXT")&&!file_name_valid("FILE.ABCD")&&!file_name_valid("A..B"));
    assert(!file_name_valid("../NOTE.TXT")&&!file_name_valid("C:\\NOTE.TXT")&&!file_name_valid("/NOTE.TXT"));
    assert(!file_name_valid("NUL.TXT")&&!file_name_valid("con")&&!file_name_valid("LPT9.FOO")&&!file_name_valid("COM1"));
    assert(file_name_equal("NOTE.TXT","note.txt")&&!file_name_equal("NOTE.TXT","OTHER.TXT"));
    a=file_slot_open(&m);b=file_slot_open(&m);c=file_slot_open(&m);d=file_slot_open(&m);
    assert(a&&b&&c&&d&&a!=b&&b!=c&&c!=d&&!file_slot_open(&m));
    slot=file_slot_find(&m,a);assert(slot&&slot->pos==0);
    assert(file_slot_seek(&m,slot,512,0,&pos)&&pos==512&&file_slot_find(&m,b)->pos==0);
    assert(file_slot_seek(&m,slot,(U32)-7,2,&pos)&&pos==528);
    assert(file_slot_seek(&m,slot,7,1,&pos)&&pos==535);
    assert(!file_slot_seek(&m,slot,1,1,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,(U32)-1,0,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,0x80000000u,2,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,0,3,&pos)&&slot->pos==535);
    file_slot_close(slot);assert(!file_slot_find(&m,a));
    e=file_slot_open(&m);assert(e&&e!=a&&file_slot_find(&m,e)->pos==0);
    file_slot_close(file_slot_find(&m,e));m.next=FILE_TOKEN_LIMIT;
    assert(!file_slot_open(&m));
    puts("File capability basename/virtual-handle/independent bounded seek model passed");
}
