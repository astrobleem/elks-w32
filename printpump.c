/* Original owned-window print cancellation witness. No external event source. */
#include "win32.h"
#define WM_START 0x8001u
#define WM_NOTICE 0x8002u
#define WM_COMMAND 0x0111u
#define WM_INITDIALOG 0x0110u
#define WM_NCDESTROY 0x0082u
#define MARK 0x55667788u
typedef struct {int size;const char *title,*output,*datatype;DWORD flags;} DI;
typedef BOOL (WINAPI *ABORTPROC)(HDC,int);
typedef BOOL (WINAPI *PEEKPROC)(MSG*,HWND,UINT,UINT,UINT);
typedef BOOL (WINAPI *DIALOGMSG)(HWND,MSG*);
typedef BOOL (WINAPI *TRANSLATEPROC)(const MSG*);
typedef LRESULT (WINAPI *DISPATCHPROC)(const MSG*);
extern HDC WINAPI CreateDCA(const char*,const char*,const char*,const void*);
extern int WINAPI StartDocA(HDC,const DI*);
extern int WINAPI StartPage(HDC);
extern int WINAPI EndPage(HDC);
extern int WINAPI EndDoc(HDC);
extern int WINAPI SetAbortProc(HDC,ABORTPROC);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern BOOL WINAPI PostMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI CreateDialogParamA(HINSTANCE,const char*,HWND,LRESULT (WINAPI *)(HWND,UINT,WPARAM,LPARAM),LPARAM);
extern BOOL WINAPI SetDlgItemTextA(HWND,int,const char*);
extern int WINAPI GetDlgCtrlID(HWND);
extern HWND WINAPI GetLastActivePopup(HWND);
extern PEEKPROC iat_PeekMessageA;
extern DIALOGMSG iat_IsDialogMessageA;
extern TRANSLATEPROC iat_TranslateMessage;
extern DISPATCHPROC iat_DispatchMessageA;
static HWND owner,dialog;
static HINSTANCE module;
static HDC printdc;
static unsigned phase,notices,ready,cancelled,dlgmsg,destroyed,ncdestroyed,empty;
static MSG outer_msg;
static DI doc={20,"Callback witness",0,0,0};
static void need(int ok,unsigned code){if(!ok)ExitProcess(code);}
static LRESULT WINAPI dialogproc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_INITDIALOG){
        need(phase==1&&lp==1234&&wp,10);
        need(SetDlgItemTextA(w,101,"Printing..."),11);
        return TRUE;
    }
    if(m==WM_COMMAND){
        need(w==dialog&&phase==1&&ready&&wp==2&&GetDlgCtrlID((HWND)lp)==2,12);
        ++cancelled;need(cancelled==1,13);
        return TRUE;
    }
    if(m==WM_DESTROY){++destroyed;return TRUE;}
    if(m==WM_NCDESTROY){++ncdestroyed;return TRUE;}
    return FALSE;
}
static BOOL WINAPI abortproc(HDC dc,int status)
{
    MSG m;unsigned j;PEEKPROC peek=iat_PeekMessageA;
    DIALOGMSG isdlg=iat_IsDialogMessageA;
    TRANSLATEPROC translate=iat_TranslateMessage;
    DISPATCHPROC dispatch=iat_DispatchMessageA;
    need(dc==printdc&&!status,14);
#ifdef PUMP_BLOCK
    GetMessageA(&m,0,0,0);ExitProcess(91);
#elif defined(PUMP_FILTER)
    peek(&m,owner,0,0,1);ExitProcess(92);
#elif defined(PUMP_MODE)
    peek(&m,0,0,0,0);ExitProcess(93);
#elif defined(PUMP_OUTER)
    dispatch(&outer_msg);ExitProcess(94);
#endif
    for(j=0;j<16000u&&!cancelled;++j){
        m.message=0x12345678u;
        if(peek(&m,0,0,0,1)){
#ifdef PUMP_PENDING
            return TRUE;
#elif defined(PUMP_FORGED)
            ++m.wParam;dispatch(&m);ExitProcess(95);
#endif
            if(dialog&&isdlg(dialog,&m)){++dlgmsg;continue;}
            translate(&m);
            if(m.message==WM_NOTICE)need((DWORD)dispatch(&m)==MARK,15);
            else dispatch(&m);
        }else{
            need(m.message==0x12345678u,16);++empty;
            if(phase==2)return TRUE;
            if(!ready){
                need(notices==1,17);ready=1;
                need(SetDlgItemTextA(dialog,101,"Cancel now")&&InvalidateRect(owner,0,FALSE),18);
            }
        }
    }
    need(cancelled==1&&dlgmsg&&empty&&notices==1,19);
    return FALSE;
}
static int job(const char *text,int n)
{
    need(StartDocA(printdc,&doc)>0&&StartPage(printdc)>0,20);
    need(TextOutA(printdc,36,72,text,n)&&EndPage(printdc)>0,21);
    return EndDoc(printdc);
}
static void print_flow(void)
{
    printdc=CreateDCA(0,"W32PS",0,0);
    need(printdc&&SetAbortProc(printdc,abortproc)>0,22);
    phase=1;
#if !defined(PUMP_BLOCK)&&!defined(PUMP_FILTER)&&!defined(PUMP_MODE)&&!defined(PUMP_PENDING)&&!defined(PUMP_FORGED)&&!defined(PUMP_LIMIT)&&!defined(PUMP_NEST)&&!defined(PUMP_OUTER)&&!defined(PUMP_REENTER)&&!defined(PUMP_QUIT)
    dialog=CreateDialogParamA(module,(const char*)2,owner,dialogproc,1234);
    need(dialog,23);ShowWindow(dialog,5);need(GetLastActivePopup(owner)==dialog,24);
#endif
#ifndef PUMP_OUTER
    need(PostMessageA(owner,WM_NOTICE,0x10203040u,(LPARAM)0x55667788u),25);
#endif
    need(job("CANCELLED",9)==-2,26);
    need(dialog&&cancelled==1&&dlgmsg&&notices==1&&DestroyWindow(dialog),27);
    need(destroyed==1&&ncdestroyed==1&&GetLastActivePopup(owner)==owner,28);
    dialog=0;phase=2;cancelled=0;
    need(PostMessageA(owner,WM_NOTICE,0x10203040u,(LPARAM)0x55667788u),29);
    need(job("ACCEPTED",8)>0&&notices==2&&DeleteDC(printdc),30);
    need(DestroyWindow(owner),31);
}
static LRESULT WINAPI proc(HWND w,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_CREATE){owner=w;return 0;}
    if(msg==WM_START){
#ifdef PUMP_NEST
        MSG m;iat_PeekMessageA(&m,0,0,0,1);ExitProcess(96);
#else
        print_flow();return 0;
#endif
    }
    if(msg==WM_NOTICE){
        need(w==owner&&(phase==1||phase==2)&&wp==0x10203040u&&(DWORD)lp==0x55667788u,32);
        ++notices;
        /* The nested guest procedure still cannot recursively append or
         * destroy the suspended printer. */
        need(EndDoc(printdc)<0&&!DeleteDC(printdc),33);
#ifdef PUMP_LIMIT
        need(PostMessageA(w,WM_NOTICE,wp,lp),34);
#elif defined(PUMP_REENTER)
        {MSG m;iat_PeekMessageA(&m,0,0,0,1);ExitProcess(97);}
#elif defined(PUMP_QUIT)
        PostQuitMessage(0);
#endif
        return MARK;
    }
    if(msg==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(ready?RGB(255,87,87):RGB(87,255,255));
        HGDIOBJ old;
        need(d&&b,35);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,24,12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),36);
        return 0;
    }
    if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProcA(w,msg,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"PumpOwner"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(0);
    need(RegisterClassA(&cls),37);
    w=CreateWindow("PumpOwner","Owned print pump",WS_CAPTION|WS_SYSMENU,88,74,280,220,0,0,module,0);
    need(w&&w==owner,38);ShowWindow(w,5);need(UpdateWindow(w),39);
    need(PostMessageA(w,WM_START,0,0),40);
#ifdef PUMP_OUTER
    need(GetMessageA(&outer_msg,0,0,0)&&outer_msg.message==WM_START,41);
    print_flow();ExitProcess(98);
#endif
    while(GetMessageA(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}
    need(notices==2&&phase==2&&cancelled==0&&dlgmsg,42);ExitProcess(0);
}
