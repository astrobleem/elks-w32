/* Original PE32 fixture for the Win95-style no-UI printer default query.
 * Exactly the returned owned ANSI strings and mode drive the existing PS DC. */
#include "win32.h"
typedef struct {
    DWORD size; HWND owner; DWORD mode,names,flags;
    POINT paper; RECT minmargin,margin;
    DWORD instance,custom,setup_hook,paint_hook,template_name,template_handle;
} PSD;
typedef struct { int size;const char *title,*output,*type;DWORD flags; } DI;
extern BOOL WINAPI PageSetupDlgA(PSD *);
extern DWORD WINAPI CommDlgExtendedError(void);
extern DWORD WINAPI GlobalAlloc(DWORD,DWORD);
extern void *WINAPI GlobalLock(DWORD);
extern BOOL WINAPI GlobalUnlock(DWORD);
extern DWORD WINAPI GlobalFree(DWORD);
#ifndef SETUP_META_ONLY
extern HDC WINAPI CreateDCA(const char *,const char *,const char *,const void *);
extern int WINAPI StartDocA(HDC,const DI *);
extern int WINAPI StartPage(HDC);
extern int WINAPI EndPage(HDC);
extern int WINAPI EndDoc(HDC);
extern int WINAPI SetMapMode(HDC,int);
extern BOOL WINAPI SetWindowExtEx(HDC,int,int,POINT *);
extern BOOL WINAPI SetViewportExtEx(HDC,int,int,POINT *);
extern BOOL WINAPI LPtoDP(HDC,POINT *,int);
extern BOOL WINAPI TextOutA(HDC,int,int,const char *,int);
static DI document={20,"Owned printer defaults",0,0,0};
#endif
static struct { DWORD head;PSD p;DWORD tail; } guarded;
#define p guarded.p

static void need(int b,unsigned code){if(!b)ExitProcess(code);}
static void setup(DWORD flags)
{
    guarded.head=0x11223344u; guarded.tail=0x98765432u;
    p.size=84;p.flags=flags;p.owner=0;p.mode=0;p.names=0;
    p.paper.x=777;p.paper.y=888;p.margin.left=500;p.margin.top=1000;
    p.margin.right=500;p.margin.bottom=1000;p.minmargin.right=321;
    p.instance=123;p.custom=456;
    /* No callbacks or template accesses are allowed for RETURNDEFAULT. */
    p.setup_hook=1;p.paint_hook=2;p.template_name=3;p.template_handle=4;
}
static void refused(DWORD err,unsigned c)
{
    need(!PageSetupDlgA(&p)&&CommDlgExtendedError()==err,c);
    need(p.paper.x==777&&p.paper.y==888&&p.minmargin.right==321&&p.margin.left==500,c+1);
    need(guarded.head==0x11223344u&&guarded.tail==0x98765432u,c+2);
}
void entry(void)
{
#ifdef SETUP_NO_CAP
    setup(0xa406u);
    refused(0x1008u,1);
    need(!p.mode&&!p.names,4);
#elif defined(SETUP_META_ONLY)
    setup(0x400u);
    need(PageSetupDlgA(&p)&&p.flags==0x404u&&p.paper.x==8500&&p.paper.y==11000,5);
    need(p.margin.left==1000&&p.margin.right==1000&&p.margin.top==1000&&p.margin.bottom==1000,6);
    need(p.mode&&p.names&&p.mode!=p.names&&!GlobalFree(p.mode)&&!GlobalFree(p.names),7);
#else
    unsigned short *nm;
    char *dm;
    HDC dc;
    DWORD alloc[4];
    POINT pt;
    unsigned i;
    setup(0xa406u);
    p.size=80;refused(1,10);need(!p.mode&&!p.names,13);
    setup(0xa006u);refused(2,14);             /* interactive dialog not supported */
    setup(0xa40eu);refused(2,17);             /* conflicting paper units */
    setup(0xa406u);p.owner=0x1234u;refused(2,20);
    setup(0xa406u);p.names=0x1234u;refused(0x1003u,23);need(p.names==0x1234u&&!p.mode,26);
    setup(0xa406u);
    need(!PageSetupDlgA((PSD*)1)&&CommDlgExtendedError()==2,27);
    for(i=0;i<3;i++){alloc[i]=GlobalAlloc(2,4);need(alloc[i]!=0,28);}
    refused(9,29);need(!p.names&&!p.mode,32);
    alloc[3]=GlobalAlloc(2,4);need(alloc[3]!=0,33);  /* second-allocation failure rolled back */
    for(i=0;i<4;i++)need(!GlobalFree(alloc[i]),34);
    setup(0xa40au);                          /* classic Notepad metric flags */
    need(PageSetupDlgA(&p)&&!CommDlgExtendedError()&&p.mode&&p.names&&p.mode!=p.names,35);
    need(p.paper.x==21590&&p.paper.y==27940&&p.flags==0xa40au&&p.margin.left==500&&p.margin.top==1000&&p.minmargin.right==0,36);
    need(!GlobalFree(p.mode)&&!GlobalFree(p.names),37);
    setup(0xa406u);                          /* classic Notepad imperial flags */
    need(PageSetupDlgA(&p)&&!CommDlgExtendedError(),38);
    need(p.paper.x==8500&&p.paper.y==11000&&p.flags==0xa406u&&p.margin.left==500&&p.margin.top==1000&&p.minmargin.right==0,39);
    need(guarded.head==0x11223344u&&guarded.tail==0x98765432u&&p.setup_hook==1&&p.template_name==3&&p.custom==456,40);
    nm=(unsigned short*)GlobalLock(p.names);dm=(char*)GlobalLock(p.mode);
    need(nm&&dm,41);
    /* Read the same 16-bit offsets using Win95 Notepad's MOVZX form. */
    need(*(unsigned char*)nm==8&&*((unsigned char*)nm+1)==0&&
         *((unsigned char*)nm+2)==17&&*((unsigned char*)nm+3)==0&&
         *((unsigned char*)nm+4)==23&&*((unsigned char*)nm+5)==0&&
         *((unsigned char*)nm+6)==1&&*((unsigned char*)nm+7)==0,42);
    need(dm[0]=='W'&&dm[4]=='S'&&dm[5]==0&&(unsigned char)dm[36]==156&&dm[38]==0&&dm[44]==1&&dm[46]==1&&dm[54]==1,43);
    need(!CreateDCA((char*)nm+nm[0],(char*)nm+nm[1],"LPT1",dm),44);
    need(!CreateDCA((char*)nm+nm[0],(char*)nm+nm[1],(char*)nm+nm[2],(void*)1),45);
    dm[38]=1;need(!CreateDCA((char*)nm+nm[0],(char*)nm+nm[1],(char*)nm+nm[2],dm),46);dm[38]=0;
    dc=CreateDCA((char*)nm+nm[0],(char*)nm+nm[1],(char*)nm+nm[2],dm);
    need(dc&&GetDeviceCaps(dc,8)==612&&GetDeviceCaps(dc,10)==792,47);
    need(!GlobalUnlock(p.mode)&&!GlobalUnlock(p.names)&&!GlobalFree(p.mode)&&!GlobalFree(p.names),48);
    need(SetMapMode(dc,8)==1&&SetWindowExtEx(dc,p.paper.x,p.paper.y,0)&&SetViewportExtEx(dc,612,792,0),49);
    pt.x=p.margin.left;pt.y=p.margin.top;
    need(LPtoDP(dc,&pt,1)&&pt.x==36&&pt.y==72&&SetMapMode(dc,1)==8,50);
    need(StartDocA(dc,&document)>0&&StartPage(dc)>0&&TextOutA(dc,pt.x,pt.y,"Page setup",10),51);
    need(EndPage(dc)>0&&EndDoc(dc)>0&&DeleteDC(dc),52);
#endif
    ExitProcess(0);
}
