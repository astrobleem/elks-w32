#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
typedef uint32_t U32;
#include "file-model.h"
int main(void)
{
    struct file_model m={{{0,0,0}},535u,0};
    struct file_model sharing={{{0,0,0}},16u,0};
    U32 args[7]={1,0x80000000uL,1,0,3,0x80,0},err=99;
    struct file_slot *slot;
    struct output_model out={0,0,0,0};
    U32 a,b,c,d,e,pos;
    struct find_model find={0,0};
    unsigned char data[FIND_DATA_SIZE];
    unsigned i;
    assert(file_name_valid("NOTE.TXT")&&file_name_valid("abcdefgh.123"));
    assert(file_name_valid("A")&&file_name_valid("a_b-c.TXT"));
    assert(!file_name_valid("")&&!file_name_valid(".")&&!file_name_valid("..")&&!file_name_valid("NOTE."));
    assert(!file_name_valid("123456789.TXT")&&!file_name_valid("FILE.ABCD")&&!file_name_valid("A..B"));
    assert(!file_name_valid("../NOTE.TXT")&&!file_name_valid("C:\\NOTE.TXT")&&!file_name_valid("/NOTE.TXT"));
    assert(!file_name_valid("NUL.TXT")&&!file_name_valid("con")&&!file_name_valid("LPT9.FOO")&&!file_name_valid("COM1"));
    assert(file_name_equal("NOTE.TXT","note.txt")&&!file_name_equal("NOTE.TXT","OTHER.TXT"));
    a=file_slot_open_mode(&m,0);b=file_slot_open_mode(&m,0);c=file_slot_open_mode(&m,0);d=file_slot_open_mode(&m,0);
    assert(a&&b&&c&&d&&a!=b&&b!=c&&c!=d&&!file_slot_open_mode(&m,0));
    slot=file_slot_find(&m,a);assert(slot&&slot->pos==0);
    assert(file_slot_seek(&m,slot,512,0,&pos)&&pos==512&&file_slot_find(&m,b)->pos==0);
    assert(file_slot_seek(&m,slot,(U32)-7,2,&pos)&&pos==528);
    assert(file_slot_seek(&m,slot,7,1,&pos)&&pos==535);
    assert(!file_slot_seek(&m,slot,1,1,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,(U32)-1,0,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,0x80000000u,2,&pos)&&slot->pos==535);
    assert(!file_slot_seek(&m,slot,0,3,&pos)&&slot->pos==535);
    file_slot_close(slot);assert(!file_slot_find(&m,a));
    e=file_slot_open_mode(&m,0);assert(e&&e!=a&&file_slot_find(&m,e)->pos==0);
    file_slot_close(file_slot_find(&m,e));m.next=FILE_TOKEN_LIMIT;
    assert(!file_slot_open_mode(&m,0));
    a=file_slot_open_mode(&sharing,1);
    assert(a&&!file_share_ok(&sharing,0)&&!file_share_ok(&sharing,1)&&
           !file_slot_open_mode(&sharing,0)&&!file_slot_open_mode(&sharing,1));
    file_slot_close(file_slot_find(&sharing,a));
    b=file_slot_open_mode(&sharing,0);c=file_slot_open_mode(&sharing,0);
    assert(b&&c&&b!=a&&c!=b&&file_share_ok(&sharing,0)&&!file_share_ok(&sharing,1));
    assert(!file_slot_open_mode(&sharing,1));
    file_slot_close(file_slot_find(&sharing,b));file_slot_close(file_slot_find(&sharing,c));
    assert(file_slot_open_mode(&sharing,1)>c);
    assert(file_modern_mode(args,&err)==FILE_MODERN_READ&&err==99);
    args[2]=0;args[5]=0;assert(file_modern_mode(args,&err)==FILE_MODERN_READ&&err==99);
    args[1]=4;assert(file_modern_mode(args,&err)==FILE_MODERN_APPEND);
    args[1]=0x40000000uL;assert(!file_modern_mode(args,&err)&&err==5);
    args[1]=0xc0000000uL;assert(!file_modern_mode(args,&err)&&err==5);
    args[1]=0;assert(!file_modern_mode(args,&err)&&err==5);
    args[1]=0x80000000uL;
    for(i=1;i<=5u;++i)if(i!=3){args[4]=i;assert(!file_modern_mode(args,&err)&&err==87);}
    args[4]=3;args[2]=2;assert(!file_modern_mode(args,&err)&&err==87);args[2]=1;
    args[3]=1;assert(!file_modern_mode(args,&err)&&err==87);args[3]=0;
    args[5]=0x04000000uL;assert(!file_modern_mode(args,&err)&&err==87);args[5]=0;
    args[6]=1;assert(!file_modern_mode(args,&err)&&err==87);args[6]=0;
    assert(output_claim(&out)==FILE_OUTPUT_HANDLE&&!output_claim(&out));
    assert(output_query(&out,0,0,&pos)&&pos==0);
    assert(!output_accepts(&out,0)&&!output_accepts(&out,513));
    assert(output_commit(&out,512,128)&&out.size==128); /* verified short count */
    assert(!output_commit(&out,512,513)&&out.size==128);
    assert(!output_commit(&out,1,0)&&out.size==128);
    assert(output_query(&out,0,1,&pos)&&pos==128);
    assert(output_query(&out,0,2,&pos)&&pos==128);
    assert(!output_query(&out,0,0,&pos)&&!output_query(&out,(U32)-1,1,&pos));
    assert(output_commit(&out,384,384));
    while(out.size<FILE_SIZE_CAP)assert(output_commit(&out,512,512));
    assert(out.size==FILE_SIZE_CAP&&!output_accepts(&out,1));
    output_close(&out);assert(!output_claim(&out)&&!output_query(&out,0,1,&pos));
    a=find_claim(&find);assert(a==FILE_FIND_BASE+1&&!find_claim(&find));
    assert(!find_close(&find,FILE_OUTPUT_HANDLE)&&!find_close(&find,0)&&find_close(&find,a));
    b=find_claim(&find);assert(b!=a&&!find_close(&find,a)&&find_close(&find,b));
    find.next=FILE_TOKEN_LIMIT;assert(!find_claim(&find));
    find_data(data,"NOTE.TXT",535,1709251234u,1);
    assert(data[0]==0x80&&data[32]==0x17&&data[33]==2&&data[34]==0&&data[35]==0);
    assert(!memcmp(data+20,"\x00\xbd\x96\x7b\x6b\x6b\xda\x01",8));
    assert(!strcmp((char*)data+44,"NOTE.TXT"));
    for(i=4;i<20;++i)assert(!data[i]);
    for(i=53;i<FIND_DATA_SIZE;++i)assert(!data[i]);
    find_data(data,"NOTE.TXT",0,0,0);
    assert(data[0]==1&&!memcmp(data+20,"\x00\x80\x3e\xd5\xde\xb1\x9d\x01",8));
    find_filetime(data,0xffffffffu);
    assert(!memcmp(data,"\x80\xe9\xa5\xd4\x5e\x48\x36\x02",8));
    puts("File capability basename/read handles/bounded seek and one-use append-only output model passed");
}
