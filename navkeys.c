/* Original PE32 navigation/function/edit-key and actual Alt witness. */
#include "win32.h"
#define WM_CHAR 0x102u
#define WM_SYSKEYDOWN 0x104u
#define WM_SYSKEYUP 0x105u
#define WM_SYSCHAR 0x106u
static const unsigned keys[]={8,9,13,0x25,0x27,0x26,0x28,0x24,0x23,0x70,0x74,0x7a};
static unsigned step,pending;
#define KEY_STEPS (sizeof(keys)/sizeof(keys[0]))
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));
        HGDIOBJ old;
        if(!d||!b)ExitProcess(80);
        old=SelectObject(d,b);
        if(!old||!PatBlt(d,12,28,8*(step+1),16,PATCOPY)||SelectObject(d,old)!=b||
           !DeleteObject(b)||!EndPaint(w,&ps))ExitProcess(81);
        return 0;
    }
    if(m==WM_KEYDOWN) {
        if(wp==27) {
            if(step!=KEY_STEPS+1||pending)ExitProcess(82);
            DestroyWindow(w);return 0;
        }
        if(pending||step>=KEY_STEPS||wp!=keys[step]||(DWORD)lp!=1u)ExitProcess(83);
        if(step<3)pending=wp;
        else {++step;InvalidateRect(w,NULL,FALSE);}
        return 0;
    }
    if(m==WM_CHAR) {
        if(!pending||step>=3||wp!=pending||(DWORD)lp!=1u)ExitProcess(84);
        pending=0;++step;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_SYSKEYDOWN) {
        if(step!=KEY_STEPS||pending||wp!='B'||(DWORD)lp!=0x20000001u)ExitProcess(85);
        pending='b';return 0;
    }
    if(m==WM_SYSCHAR) {
        if(step!=KEY_STEPS||pending!='b'||wp!='b'||(DWORD)lp!=0x20000001u)ExitProcess(86);
        pending=0;++step;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_KEYUP||m==WM_SYSKEYUP)ExitProcess(87); /* stock source has none */
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"NavKeys"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    if(!RegisterClass(&cls))ExitProcess(88);
    w=CreateWindow("NavKeys","Actual navigation keys",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w)ExitProcess(89);
    ShowWindow(w,5);
    if(!UpdateWindow(w))ExitProcess(90);
    while(GetMessage(&m,NULL,0,0)>0) {
        TranslateMessage(&m);
        DispatchMessage(&m);
    }
    ExitProcess((UINT)m.wParam);
}
