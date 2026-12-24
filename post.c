/* Original PE32 witness: owner-only posted messages and nonblocking removal. */
#include "win32.h"
#define WM_USER 0x0400u
#define WM_APP 0x8000u
#define WM_COMMAND 0x0111u
#define WM_CHAR 0x0102u
#define WM_QUIT 0x0012u
#define PM_REMOVE 1u
extern BOOL WINAPI PostMessageA(HWND,UINT,WPARAM,LPARAM);
extern BOOL WINAPI PeekMessageA(MSG*,HWND,UINT,UINT,UINT);
extern DWORD WINAPI GetLastError(void);
static unsigned phase,received,polls,after_key,timer_seen;
static HWND owner;
static void need(int b,UINT c){if(!b)ExitProcess(c);}
static void __attribute__((noinline)) put(volatile DWORD *p,DWORD v){*p=v;}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    unsigned i;
    if(m==WM_CREATE){
        owner=w;
        need(!PostMessageA(0,WM_USER,0,0)&&GetLastError()==1400,20);
        need(!PostMessageA(0xffffu,WM_USER,0,0)&&GetLastError()==1400,21);
        need(!PostMessageA(w,WM_KEYDOWN,'A',1)&&GetLastError()==87,22);
        need(!PostMessageA(w,WM_PAINT,0,0)&&!PostMessageA(w,WM_QUIT,0,0),23);
        need(!PostMessageA(w,WM_COMMAND,20,1)&&!PostMessageA(w,0xc000u,0,0),24);
        for(i=0;i<8;++i)need(PostMessageA(w,WM_USER+i,0xabc00000u+i,(LPARAM)(0xfed00000u+i)),25);
        need(!received&&!PostMessageA(w,WM_APP,0,0)&&GetLastError()==1816,26);
        return 0;
    }
    if(m>=WM_USER&&m<WM_USER+8u){
        need(!phase&&received==m-WM_USER&&wp==0xabc00000u+received&&(DWORD)lp==0xfed00000u+received,27);
        if(!received)need(PostMessageA(w,WM_COMMAND,32,0),28);
        ++received;return (LRESULT)(0x5a0000u+received);
    }
    if(m==WM_COMMAND){
        need(wp==32&&lp==0&&received==8&&!phase,29);
        phase=1;need(SetTimer(w,1,120,NULL)==1,51);return 0;
    }
    if(m==WM_TIMER){need(phase==1&&!timer_seen&&wp==1&&lp==0&&KillTimer(w,1),52);timer_seen=1;InvalidateRect(w,NULL,FALSE);return 0;}
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(!timer_seen?RGB(255,87,87):phase==1?RGB(87,255,255):RGB(255,87,255));
        HGDIOBJ old;
        need(d&&b,30);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,80,12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),31);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'){need(phase==1&&timer_seen&&after_key==0&&PostMessageA(w,WM_APP+2,44,55),32);return 0;}
        if(wp==27){need(phase==2&&PostMessageA(w,WM_CLOSE,0,0),33);return 0;}
        ExitProcess(34);
    }
    if(m==WM_APP+1){need(phase==1&&after_key==0&&wp==11&&lp==22,35);after_key=1;return 0;}
    if(m==WM_CHAR){
        if(wp=='a'){need(phase==1&&after_key==1&&lp==1,36);after_key=2;}
        else need(wp==27&&phase==2,37);
        return 0;
    }
    if(m==WM_APP+2){
        need(phase==1&&after_key==2&&wp==44&&lp==55,38);
        phase=2;InvalidateRect(w,NULL,FALSE);return 0;
    }
    if(m==WM_CLOSE){need(phase==2&&wp==0&&lp==0,39);DestroyWindow(w);return 0;}
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"PostedQueue"};
void entry(void)
{
    HWND w;MSG m;unsigned i;BOOL found;LRESULT returned;
    cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls)!=0,40);
    w=CreateWindow("PostedQueue","Owned posted FIFO",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(w&&owner==w&&!received,41);ShowWindow(w,5);need(UpdateWindow(w),42);
#ifdef BAD_PEEK_MODE
    PeekMessageA(&m,NULL,0,0,0);ExitProcess(99);
#elif defined(BAD_PEEK_BUFFER)
    PeekMessageA((MSG*)1,NULL,0,0,PM_REMOVE);ExitProcess(99);
#endif
    for(i=0;i<8;++i){
        found=i<4?PeekMessageA(&m,NULL,0,0,PM_REMOVE):GetMessage(&m,NULL,0,0);
        need(found&&m.hwnd==w&&m.message==WM_USER+i&&m.wParam==0xabc00000u+i&&
             (DWORD)m.lParam==0xfed00000u+i,43);
        need(!TranslateMessage(&m)&&received==i,44);
        returned=DispatchMessage(&m);need((DWORD)returned==0x5a0000u+i+1u&&received==i+1u,45);
    }
    need(PeekMessageA(&m,NULL,0,0,PM_REMOVE)&&m.message==WM_COMMAND&&m.wParam==32,46);
    DispatchMessage(&m);need(phase==1,47);
    /* Empty polls are observable without overwriting the caller's buffer.
       The genuine QEMU key will arrive through Nano-X's poll operation. */
    for(;;){
        put(&m.message,0x12345678u);
        if(!PeekMessageA(&m,NULL,0,0,PM_REMOVE)){
            need(m.message==0x12345678u,48);++polls;
            continue;
        }
        if(m.message==WM_QUIT){
            need(!m.hwnd&&!m.wParam&&phase==2&&polls&&received==8&&!PostMessageA(w,WM_USER,0,0),49);
            ExitProcess(0);
        }
        if(m.message==WM_KEYDOWN&&m.wParam=='A'){
            need(PostMessageA(w,WM_APP+1,11,22)&&TranslateMessage(&m),50);
        } else TranslateMessage(&m);
        DispatchMessage(&m);
    }
}
