/* Original PE32: a genuine window command requests the inherited
 * console alert. The board itself is a separate visual indicator. */
#include "win32.h"
extern BOOL WINAPI MessageBeep(UINT);
extern DWORD WINAPI GetLastError(void);
extern void WINAPI SetLastError(DWORD);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
static unsigned accepted;
static HBRUSH inactive,active;
static const RECT phase_rect={12,36,220,76};
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        inactive=CreateSolidBrush(RGB(87,255,255));
        active=CreateSolidBrush(RGB(255,87,87));need(inactive&&active,57);
        return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        need(d&&TextOutA(d,12,8,"A: Request terminal bell",24),58);
        need(FillRect(d,&phase_rect,accepted?active:inactive)&&EndPaint(w,&ps),59);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp=='A'){
        need(!accepted,60);SetLastError(1234);
        need(MessageBeep(0xffffffffu)&&GetLastError()==1234,61);
        accepted=1;need(InvalidateRect(w,NULL,TRUE),62);return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){need(accepted&&DestroyWindow(w),63);return 0;}
    if(m==WM_DESTROY){need(DeleteObject(inactive)&&DeleteObject(active),64);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"ConsoleBell"};
void entry(void)
{
    HWND w;MSG msg;cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls),65);
    w=CreateWindow("ConsoleBell","Terminal alert request",WS_CAPTION|WS_SYSMENU,88,74,240,130,NULL,NULL,cls.hInstance,NULL);
    need(w,66);ShowWindow(w,5);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    ExitProcess((UINT)msg.wParam);
}
