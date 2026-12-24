/* The same bounded parser is used by the explicitly delegated guest profile. */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "profile-model.h"
static struct profile_model m;
static int parse(const char *s){return profile_parse(&m,(const unsigned char *)s,(unsigned)strlen(s));}
static void expect(const char *s,const char *section,const char *key,const char *value)
{
    const struct profile_span *v=profile_lookup(&m,(const unsigned char *)s,
        (const unsigned char *)section,(unsigned)strlen(section),(const unsigned char *)key,(unsigned)strlen(key));
    if(!value)assert(!v);
    else assert(v&&v->n==strlen(value)&&!memcmp(s+v->at,value,v->n));
}
int main(void)
{
    const char *s="; comment\r\n[WINDOWS]\r\nDevice = \"DEMO,DRIVER,LPT1\"\r\n"
                  "Blank=\r\nQuoted=' Space kept '\r\nOther=left=right;data\r\n"
                  "\n[Notepad]\nDevice=Writer\nWordWrap=1";
    char huge[PROFILE_CAP+2];
    assert(parse(s)&&m.sections==2&&m.keys==6);
    expect(s,"Windows","dEvIcE","DEMO,DRIVER,LPT1");
    expect(s,"windows","Blank","");expect(s,"windows","Quoted"," Space kept ");
    expect(s,"windows","Other","left=right;data");expect(s,"notepad","device","Writer");
    expect(s,"NOTEPAD","wordwrap","1");expect(s,"notepad","Blank",0);expect(s,"no","key",0);
    assert(parse("")&&!m.sections&&!m.keys);
    assert(!parse("[bad\rthing]")&&!parse("orphan=value\n"));
    assert(!parse("[A]\nx=1\n[a]\ny=2")&&!parse("[A]\nKey=1\nkey=2"));
    assert(!parse("[A]\nbadline")&&!parse("[A]\n=value")&&!parse("[]\n"));
    memset(huge,'x',sizeof huge-1);huge[sizeof huge-1]=0;assert(!parse(huge));
    puts("Bounded profile parsing, actual section/key values, quotes, empty/missing, duplicate and syntax checks passed");
    return 0;
}
