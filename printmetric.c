/* Original PE32: measure and place actual fixed printer marks, including
 * the repeated single-stop form used by classic Win32 text applications. */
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
extern int WINAPI GetTextCharset(HDC);
extern BOOL WINAPI GetTextExtentPointA(HDC,const char*,int,POINT*);
extern BOOL WINAPI GetTextExtentPoint32A(HDC,const char*,int,POINT*);
extern LONG WINAPI TabbedTextOutA(HDC,int,int,const char*,int,int,const int*,int);
static DI doc={20,"Printer metrics and tabs",0,0,0};
static struct {DWORD before;TEXTMETRIC tm;DWORD after;} guarded;
static POINT size;
static const int repeat[]={20},multi[]={24,65,95},bad[]={40,39},zero[]={0};
static void need(int b,unsigned c){if(!b)ExitProcess(c);}
static void metrics(HDC h)
{
    const TEXTMETRIC *m=&guarded.tm;
    guarded.before=0x12345678u;guarded.after=0x90abcdefu;
    need(GetTextMetricsA(h,&guarded.tm),10);
    need(guarded.before==0x12345678u&&guarded.after==0x90abcdefu,11);
    need(m->tmHeight==12&&m->tmAscent==10&&m->tmDescent==2&&m->tmInternalLeading==2&&m->tmExternalLeading==0,12);
    need(m->tmAveCharWidth==6&&m->tmMaxCharWidth==6&&m->tmWeight==400&&m->tmOverhang==0,13);
    need(m->tmDigitizedAspectX==72&&m->tmDigitizedAspectY==72&&m->tmFirstChar==32&&m->tmLastChar==126,14);
    need(m->tmDefaultChar=='?'&&m->tmBreakChar==' '&&m->tmPitchAndFamily==0x38&&m->tmCharSet==0,15);
    need(!m->tmItalic&&!m->tmUnderlined&&!m->tmStruckOut&&GetTextCharset(h)==0,16);
    need(GetTextExtentPointA(h,"ABCDE",5,&size)&&size.x==30&&size.y==12,17);
    need(GetTextExtentPoint32A(h,"XYZ",3,&size)&&size.x==18&&size.y==12,18);
    need(!GetTextExtentPointA(h,"a\tb",3,&size)&&size.x==18&&size.y==12,19);
    need(!GetTextExtentPointA(h,(const char*)1,101,&size)&&size.x==18&&size.y==12,20);
    need(!GetTextExtentPointA(h,"",0,&size),21);
}
void entry(void)
{
    HDC h=CreateDCA("WINSPOOL","W32PS",0,0);
    need(h!=0,1);
#ifdef METRIC_BAD
    GetTextMetricsA(h,(TEXTMETRIC*)1);ExitProcess(98);
#elif defined(SIZE_BAD)
    GetTextExtentPointA(h,"A",1,(POINT*)1);ExitProcess(98);
#elif defined(TAB_BAD)
    need(StartDocA(h,&doc)>0&&StartPage(h)>0,2);
    TabbedTextOutA(h,12,36,"A\tB",3,1,(const int*)1,10);ExitProcess(98);
#else
    metrics(h);
    need(StartDocA(h,&doc)>0&&StartPage(h)>0,2);
    /* Exact repeated interval from origin 10, despite start x12. */
    need(TabbedTextOutA(h,12,36,"AB\tC\tD",6,1,repeat,10)==0x000c002cu,22);
    need(SetBkMode(h,1)==2,23);
    need(TabbedTextOutA(h,72,60,"A\tB",3,0,0,72)==0x000c0036u,24);
    need(TabbedTextOutA(h,12,84,"A\t\tB\tC",6,3,multi,12)==0x000c0065u,25);
    need(!TabbedTextOutA(h,12,96,"A\tB",3,2,bad,12),26);
    need(!TabbedTextOutA(h,12,96,"A\tB",3,1,zero,12),27);
    need(!TabbedTextOutA(h,12,96,"A\t\t\t\tB",6,3,multi,12),28);
    need(!TabbedTextOutA(h,608,96,"A\tB",3,0,0,0),29);
    need(!TabbedTextOutA(h,12,782,"A",1,0,0,0),30);
    need(!TabbedTextOutA(h,12,96,"A",1,0,0,13),31);
    need(!TabbedTextOutA(h,12,96,"A\nB",3,0,0,0),32);
    need(SetBkMode(h,2)==1,33);
    need(TabbedTextOutA(h,48,108,"\t\t",2,0,0,0)==0x000c0060u,34);
    need(EndPage(h)>0&&EndDoc(h)>0,35);
    need(DeleteDC(h),36);
    need(!GetTextMetricsA(h,&guarded.tm)&&GetTextCharset(h)==1,37);
    ExitProcess(0);
#endif
}
