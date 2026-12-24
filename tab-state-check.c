#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "tab-layout.h"
static int measure(int fixed,char *s,unsigned n,unsigned *w,unsigned *h)
{
    unsigned i;
    *w=0;*h=13;
    for(i=0;i<n;++i)*w+=fixed?6u:s[i]=='I'?3u:s[i]=='W'?9u:6u;
    return 1;
}
static int layout(char *s,unsigned n,unsigned x,unsigned origin,unsigned end,
                  const unsigned *stops,unsigned count,int fixed,struct tab_plan *p)
{
    return tab_layout(fixed,s,n,x,origin,end,6,13,stops,count,measure,p);
}
int main(void)
{
    struct tab_plan p;
    unsigned rep[]={20},multi[]={24,65,95},bad[]={40,39},zero[]={0},large[]={32768};
    char all[120],invalid[3]={'A',0,'B'};
    assert(layout("A\tB\tC",5,12,0,200,0,0,1,&p)&&p.width==90&&p.nrun==3&&
           p.run[0].x==12&&p.run[1].x==48&&p.run[2].x==96);
    assert(layout("AB\tC\tD",6,12,10,200,rep,1,1,&p)&&p.width==44&&
           p.run[1].x==30&&p.run[2].x==50);
    assert(layout("A\t\tB\tC",6,12,12,200,multi,3,1,&p)&&p.width==101&&
           p.run[1].x==77&&p.run[2].x==107);
    assert(layout("\t\t",2,48,0,144,0,0,1,&p)&&p.width==96&&!p.nrun);
    assert(layout("W\tI",3,12,10,100,rep,1,0,&p)&&p.width==21&&p.run[1].x==30);
    assert(layout("A\t",2,12,0,48,0,0,1,&p)&&p.width==36&&p.nrun==1);
    assert(!layout("A\t",2,12,0,47,0,0,1,&p));
    assert(!layout("A\t\t\t\tB",6,12,12,200,multi,3,1,&p));
    assert(!layout("ABC",3,12,13,200,0,0,1,&p));
    assert(!layout("A",1,12,0,200,bad,2,1,&p));
    assert(!layout("A",1,12,0,200,zero,1,1,&p));
    assert(!layout("A",1,12,0,200,large,1,1,&p));
    assert(!layout(invalid,3,12,0,200,0,0,1,&p));
    assert(!layout("A",121,12,0,200,0,0,1,&p));
    for(unsigned i=0;i<sizeof all;++i)all[i]=i%2?'\t':'A';
    assert(layout(all,sizeof all,0,0,2880,0,0,1,&p)&&p.nrun==60&&p.width==2880);
    assert(!layout(all,sizeof all,0,0,2879,0,0,1,&p));
    puts("Bounded tab layout passed default/repeat/list, exact edge, proportional, counted text and rejection checks");
}
