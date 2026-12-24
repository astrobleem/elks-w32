/* Original fixture for a real synchronous W32PS guest abort procedure. */
#include "win32.h"
typedef struct {int size;const char *title,*output,*datatype;DWORD flags;} DI;
typedef BOOL (WINAPI *CB)(HDC,int);
extern HDC WINAPI CreateDCA(const char*,const char*,const char*,const void*);
extern int WINAPI StartDocA(HDC,const DI*);
extern int WINAPI StartPage(HDC);
extern int WINAPI EndPage(HDC);
extern int WINAPI EndDoc(HDC);
extern int WINAPI AbortDoc(HDC);
extern int WINAPI SetAbortProc(HDC,CB);
extern int WINAPI SetBkMode(HDC,int);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
static DI doc={20,"Callback witness",0,0,0};
static HDC h;
static unsigned calls,allow;
static void need(int b,unsigned code){if(!b)ExitProcess(code);}
static BOOL WINAPI decide(HDC dc,int status)
{
    ++calls;
    need(dc==h&&!status,11);
    need(EndDoc(dc)<0&&AbortDoc(dc)<0&&StartPage(dc)<0,12);
    need(!DeleteDC(dc)&&SetBkMode(dc,1)==0,13);
    need(!TextOutA(dc,10,10,"REENTRY",7),14);
    need(SetAbortProc(dc,decide)<0,15);
    return allow;
}
#ifdef PRINT_CB_BADRETURN
static BOOL bad_frame(HDC dc,int status){return dc==h&&!status;}
#endif
#ifdef PRINT_CB_GUI
static void run_flow(void)
#else
void entry(void)
#endif
{
    HDC old;
    h=CreateDCA(0,"W32PS",0,0);
#ifdef PRINT_CB_NOCAP
    need(!h&&SetAbortProc(h,decide)<0&&!calls,1);
    ExitProcess(90);
#endif
    need(h!=0,2);
    need(SetAbortProc(0,decide)<0&&SetAbortProc(h,0)<0,3);
    need(SetAbortProc(h,(CB)1)<0&&SetAbortProc(h,(CB)&doc)<0,4);
    need(SetAbortProc(h,decide)>0,5);
    need(SetAbortProc(h,(CB)&doc)<0,6);
    need(EndDoc(h)<0&&!calls,7);
    need(StartDocA(h,&doc)>0&&StartPage(h)>0,8);
    need(TextOutA(h,24,24,"CANCELLED",9),9);
    need(EndDoc(h)<0&&!calls,10);
    need(EndPage(h)>0&&!calls,16);
#ifdef PRINT_CB_BADRETURN
    need(SetAbortProc(h,(CB)bad_frame)>0,17);
    EndDoc(h);ExitProcess(18); /* wrong stdcall stack must stop before output */
#else
    need(EndDoc(h)==-2&&calls==1,19);
    need(EndDoc(h)<0&&AbortDoc(h)<0&&calls==1,20);
    old=h;need(DeleteDC(h),21);
    need(SetAbortProc(old,decide)<0,22);
    h=CreateDCA(0,"W32PS",0,0);need(h&&h!=old,23);
    need(SetAbortProc(old,decide)<0,24);
#ifndef PRINT_CB_NEWDC
    allow=7;need(SetAbortProc(h,decide)>0,25);
#endif
    need(StartDocA(h,&doc)>0&&StartPage(h)>0,26);
    need(TextOutA(h,36,72,"ACCEPTED",8),27);
    need(EndPage(h)>0&&EndDoc(h)>0,28);
#ifdef PRINT_CB_NEWDC
    need(calls==1,29);
#else
    need(calls==2,29);
#endif
    need(DeleteDC(h)&&!CreateDCA(0,"W32PS",0,0),30);
#ifndef PRINT_CB_GUI
    ExitProcess(0);
#endif
#endif
}
#ifdef PRINT_CB_GUI
static LRESULT WINAPI owner(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_CREATE){run_flow();return 0;}
    return DefWindowProcA(hwnd,msg,wp,lp);
}
static WNDCLASS cls={0,owner,0,0,0,0,0,6,0,"PrintCB"};
void entry(void)
{
    HWND hwnd;
    cls.hInstance=GetModuleHandleA(0);
    need(RegisterClassA(&cls),41);
    hwnd=CreateWindow("PrintCB","Print callback",WS_CAPTION|WS_SYSMENU,
                        100,100,260,120,0,0,cls.hInstance,0);
    need(hwnd&&calls==2,42);
    need(DestroyWindow(hwnd),43);
    ExitProcess(0);
}
#endif
