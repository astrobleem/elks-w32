/* Independent original PE32 exercise of the explicit virtual document
 * printer, including abort, normal save separation and stale handles. */
#include "win32.h"
typedef struct { int cbSize;const char *title,*output,*datatype;DWORD flags; } DI;
extern HDC WINAPI CreateDCA(const char*,const char*,const char*,const void*);
extern int WINAPI StartDocA(HDC,const DI*);
extern int WINAPI StartPage(HDC);
extern int WINAPI EndPage(HDC);
extern int WINAPI EndDoc(HDC);
extern int WINAPI AbortDoc(HDC);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern int WINAPI SetBkMode(HDC,int);
extern int WINAPI _lcreat(const char*,int);
static DI doc={20,"ELKS W32 witness",0,0,0};
static const char long_text[]="0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789";
static const char sample[]="(safe <&> \\) % user text";
static void need(int b,unsigned c){if(!b)ExitProcess(c);}
void entry(void)
{
    HDC h,old;
    int id;unsigned i;
    h=CreateDCA(0,"W32PS",0,0);
#ifdef PRINT_NOCAP
    need(!h,70);ExitProcess(90);
#endif
    need(h!=0,1);
    need(!CreateDCA(0,"W32PS",0,0),2);
    need(DeleteDC(h),3);old=h;
    need(!CreateDCA(0,"OTHER",0,0),4);
    need(!CreateDCA("BAD","W32PS",0,0),5);
    need(!CreateDCA("WINSPOOL","W32PS","LPT1",0),6);
    need(!CreateDCA(0,"W32PS",0,(void *)1),7);
    h=CreateDCA("WINSPOOL","W32PS",0,0);need(h&&h!=old,8);
    need(!DeleteDC(old)&&GetDeviceCaps(old,8)==0,9);
    need(GetDeviceCaps(h,2)==2&&GetDeviceCaps(h,8)==612&&GetDeviceCaps(h,10)==792,10);
    need(GetDeviceCaps(h,88)==72&&GetDeviceCaps(h,90)==72&&GetDeviceCaps(h,110)==612,11);
    need(_lcreat("PRINT.PS",0)==-1,12);
    need(StartPage(h)<0&&EndDoc(h)<0&&AbortDoc(h)<0&&EndPage(h)<0,13);
    need(!TextOutA(h,10,10,"pre",3),14);
    doc.output="C:\\NO.PS";need(StartDocA(h,&doc)<0,15);doc.output=0;
    doc.cbSize=16;need(StartDocA(h,&doc)<0,16);doc.cbSize=20;
    id=StartDocA(h,&doc);need(id>0,17);
    need(StartDocA(h,&doc)<0&&StartPage(h)>0&&StartPage(h)<0,18);
    need(TextOutA(h,72,36,"CANCELLED",9),19);
    /* Overfull spool must decline a real additional mark. No partial
     * document may reach the append-only output before the abort. */
    for(i=0;i<20u&&TextOutA(h,0,100,long_text,sizeof long_text-1);++i){}
    need(i>0&&i<20u&&AbortDoc(h)>0,33);
#ifdef PRINT_ABORT
    need(DeleteDC(h),20);ExitProcess(91);
#else
    need(StartDocA(h,&doc)>id,21);
    need(StartPage(h)>0,22);
    need(!TextOutA(h,-1,0,"no",2)&&!TextOutA(h,608,0,"no",2),23);
    need(!TextOutA(h,0,781,"no",2)&&!TextOutA(h,0,0,"\n",1),24);
    need(!TextOutA(old,0,0,"no",2)&&!TextOutA(h,0,0,"no",101),25);
    need(TextOutA(h,72,36,"Hello ELKS",10),26);
    need(SetBkMode(h,1)==2&&SetBkMode(h,0)==0,27);
    need(TextOutA(h,72,60,sample,sizeof sample-1),28);
    need(TextOutA(h,0,84,long_text,sizeof long_text-1),34);
    need(EndPage(h)>0&&EndPage(h)<0&&StartPage(h)<0,29);
    need(!TextOutA(h,0,0,"no",2)&&EndDoc(h)>0,30);
    need(StartDocA(h,&doc)<0&&EndDoc(h)<0,31);
    need(DeleteDC(h)&&!DeleteDC(h)&&!CreateDCA(0,"W32PS",0,0),32);
    ExitProcess(0);
#endif
}
