/* Original PE32 class-registration and real standard cursor witness. */
#include "win32.h"
typedef struct {
    UINT cbSize,style;
    WNDPROC lpfnWndProc;
    int cbClsExtra,cbWndExtra;
    HINSTANCE hInstance;
    HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;
    const char *lpszMenuName,*lpszClassName;
    HANDLE hIconSm;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
#define IDC_ARROW ((const char*)32512u)
#define IDC_IBEAM ((const char*)32513u)
#define IDC_WAIT ((const char*)32514u)
static HANDLE arrow,beam,waiter,expected;
static unsigned key_count;
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;
        HDC d=BeginPaint(w,&ps);
        if(!d||!PatBlt(d,12,8,84,18,BLACKNESS)||!EndPaint(w,&ps))ExitProcess(31);
        return 0;
    }
    if(m==WM_KEYDOWN) {
        HANDLE next=0;
        if(wp==27) {
            if(key_count!=5)ExitProcess(32);
            DestroyWindow(w);
            return 0;
        }
        if(wp=='H') {
            if(key_count!=0&&key_count!=4)ExitProcess(33);
        } else if(wp=='I'&&key_count==1)next=beam;
        else if(wp=='W'&&key_count==2)next=waiter;
        else if(wp=='A'&&key_count==3)next=arrow;
        else ExitProcess(34);
        if(SetCursor(next)!=expected)ExitProcess(35);
        expected=next;++key_count;return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
#ifdef BAD_CLASS_SIZE
#define CLASS_BYTES 40
#else
#define CLASS_BYTES sizeof(WNDCLASSEX)
#endif
static WNDCLASSEX cls={CLASS_BYTES,0,proc,0,0,0,0,0,6,0,"CursorWitness",0};
void entry(void)
{
    HWND w; MSG m;
    cls.hInstance=GetModuleHandleA(NULL);
    arrow=LoadCursorA(NULL,IDC_ARROW);
    beam=LoadCursorA(NULL,IDC_IBEAM);
    waiter=LoadCursorA(NULL,IDC_WAIT);
    if(!arrow||!beam||!waiter||arrow==beam||arrow==waiter||beam==waiter||
       LoadCursorA(NULL,IDC_IBEAM)!=beam||LoadCursorA(NULL,(const char*)1)||
       LoadCursorA(cls.hInstance,(const char*)1))ExitProcess(36);
    cls.hCursor=beam;expected=beam;
    if(!RegisterClassExA(&cls))ExitProcess(37);
    w=CreateWindow("CursorWitness","ClassEx and cursors",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    if(!w||SetCursor(beam)!=beam)ExitProcess(38);
    ShowWindow(w,5);
    if(!UpdateWindow(w))ExitProcess(39);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
