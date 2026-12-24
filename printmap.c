/* Original PE32 exercises the printer's classic margin conversion path:
 * logical paper dimensions and two POINTs to device coordinates, then
 * explicit MM_TEXT for actual fixed text. */
#include "win32.h"
typedef struct { int cbSize;const char *title,*output,*datatype;DWORD flags; } DI;
extern HDC WINAPI CreateDCA(const char*,const char*,const char*,const void*);
extern int WINAPI StartDocA(HDC,const DI*);
extern int WINAPI StartPage(HDC);
extern int WINAPI EndPage(HDC);
extern int WINAPI EndDoc(HDC);
extern int WINAPI AbortDoc(HDC);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern BOOL WINAPI GetTextExtentPointA(HDC,const char*,int,POINT*);
extern LONG WINAPI TabbedTextOutA(HDC,int,int,const char*,int,int,const int*,int);
extern int WINAPI SetMapMode(HDC,int);
extern BOOL WINAPI SetWindowExtEx(HDC,int,int,POINT*);
extern BOOL WINAPI SetViewportExtEx(HDC,int,int,POINT*);
extern BOOL WINAPI LPtoDP(HDC,POINT*,int);
static DI doc={20,"Printer margin conversion",0,0,0};
static struct {DWORD before;POINT margin[2];DWORD after;} guarded;
static POINT point[2],old,size;
static TEXTMETRIC tm;
static void need(int b,unsigned c){if(!b)ExitProcess(c);}
static void margins(void)
{
    guarded.before=0x12345678u;guarded.after=0x90abcdefu;
    guarded.margin[0].x=500;guarded.margin[0].y=1000;
    guarded.margin[1].x=8000;guarded.margin[1].y=10000;
}
static void checked_margins(HDC h,unsigned code)
{
    margins();
    need(LPtoDP(h,guarded.margin,2),code);
    need(guarded.before==0x12345678u&&guarded.after==0x90abcdefu,code+1u);
    need(guarded.margin[0].x==36&&guarded.margin[0].y==72&&
         guarded.margin[1].x==576&&guarded.margin[1].y==720,code+2u);
}
void entry(void)
{
    HDC h=CreateDCA(0,"W32PS",0,0),retired;
    need(h!=0,1);
#ifdef MAP_BADPOINT
    need(SetMapMode(h,8)==1,2);
    LPtoDP(h,(POINT*)1,2);ExitProcess(98);
#elif defined(MAP_BADSIZE)
    need(SetMapMode(h,8)==1,2);
    SetWindowExtEx(h,8500,11000,(POINT*)1);ExitProcess(98);
#else
    need(SetMapMode(h,8)==1,3);retired=h;
    need(DeleteDC(h),4);
    h=CreateDCA("WINSPOOL","W32PS",0,0);need(h&&h!=retired,5);
    need(!SetMapMode(retired,8)&&!LPtoDP(retired,point,1),6);
    need(SetMapMode(h,8)==1&&GetDeviceCaps(h,8)==612&&GetDeviceCaps(h,10)==792,7);
    /* Classic letter paper in thousandths of an inch; device points. */
    need(SetViewportExtEx(h,612,792,&old)&&old.x==1&&old.y==1,8);
    need(SetWindowExtEx(h,8500,11000,&old)&&old.x==1&&old.y==1,9);
    checked_margins(h,10);
    /* Neither invalid extents nor a partial failed POINT array mutate state. */
    old.x=123;old.y=456;
    need(!SetWindowExtEx(h,0,11000,&old)&&old.x==123&&old.y==456,13);
    need(!SetViewportExtEx(h,32768,792,&old)&&old.x==123&&old.y==456,14);
    need(!SetMapMode(h,2),15);checked_margins(h,16);
    point[0].x=500;point[0].y=1000;point[1].x=32768;point[1].y=0;
    need(!LPtoDP(h,point,2)&&point[0].x==500&&point[0].y==1000&&point[1].x==32768,19);
    need(SetViewportExtEx(h,-612,792,&old)&&old.x==612&&old.y==792,20);
    point[0].x=1000;point[0].y=1000;
    need(LPtoDP(h,point,1)&&point[0].x==-72&&point[0].y==72,21);
    need(SetViewportExtEx(h,612,792,0),22);checked_margins(h,23);
    /* No mapped physical text metrics or marks, even with equal extents. */
    size.x=345;size.y=678;tm.tmHeight=444;
    need(!GetTextExtentPointA(h,"A",1,&size)&&size.x==345&&size.y==678,26);
    need(!GetTextMetricsA(h,&tm)&&tm.tmHeight==444,27);
    need(StartDocA(h,&doc)>0&&StartPage(h)>0,28);
    need(!TextOutA(h,36,72,"NO MAPPED DRAW",14),29);
    need(!TabbedTextOutA(h,36,72,"A\tB",3,0,0,36),30);
    need(SetWindowExtEx(h,612,792,0),31);
    need(!TextOutA(h,36,72,"NO EVEN IDENTITY",16)&&!GetTextMetricsA(h,&tm),32);
    need(SetMapMode(h,1)==8,33);
    point[0]=guarded.margin[0];point[1]=guarded.margin[1];
    need(LPtoDP(h,point,2)&&point[0].x==36&&point[0].y==72&&point[1].x==576&&point[1].y==720,34);
    need(GetTextMetricsA(h,&tm)&&tm.tmHeight==12&&tm.tmAveCharWidth==6,35);
    need(GetTextExtentPointA(h,"Margin proof",12,&size)&&size.x==72&&size.y==12,36);
    need(TextOutA(h,point[0].x,point[0].y,"Margin proof",12),37);
    need(TextOutA(h,point[1].x,point[1].y,"END",3),38);
    need(EndPage(h)>0&&EndDoc(h)>0&&DeleteDC(h),39);
    need(!SetMapMode(h,8)&&!LPtoDP(h,point,2),40);
    ExitProcess(0);
#endif
}
