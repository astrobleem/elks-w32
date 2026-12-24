/* Original resource icon witness. Loaded shared numeric tokens are not
   native pointers; the runtime draws the chosen class icon in its titlebar. */
#include "win32.h"
typedef struct {
    UINT cbSize,style;WNDPROC lpfnWndProc;int cbClsExtra,cbWndExtra;
    HINSTANCE hInstance;HANDLE hIcon,hCursor;HBRUSH hbrBackground;
    const char *lpszMenuName,*lpszClassName;HANDLE hIconSm;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadIconA(HINSTANCE,const char*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
static unsigned repainted;
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        need(d&&PatBlt(d,12,8,84,18,BLACKNESS)&&EndPaint(w,&ps),11);return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'&&!repainted){repainted=1;need(InvalidateRect(w,NULL,TRUE)&&UpdateWindow(w),12);return 0;}
        if(wp==27&&repainted){DestroyWindow(w);return 0;}
        ExitProcess(13);
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
#ifdef OLD_CLASS
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"IconWitness"};
#else
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,0,"IconWitness",0};
#endif
void entry(void)
{
    HWND w;MSG msg;HANDLE large,small;
    cls.hInstance=GetModuleHandleA(NULL);
    large=LoadIconA(cls.hInstance,(const char*)1);
#ifdef BAD_RESOURCE
    need(!large,14);ExitProcess(82);
#endif
    small=LoadIconA(cls.hInstance,(const char*)2);
    need(large&&small&&large!=small,15);
    need(LoadIconA(cls.hInstance,(const char*)1)==large&&LoadIconA(cls.hInstance,(const char*)2)==small,16);
    need(!LoadIconA(cls.hInstance,(const char*)3)&&!LoadIconA(NULL,(const char*)1)&&
         !LoadIconA(cls.hInstance,"NAMED")&&!LoadIconA(cls.hInstance,(const char*)0),17);
    cls.hIcon=large;
#ifdef BAD_CLASS_ICON
    cls.hIcon=1234;
#endif
#ifdef OLD_CLASS
    need(RegisterClass(&cls)!=0,18);
#else
    cls.hCursor=LoadCursorA(NULL,(const char*)32512);
#ifndef LARGE_ONLY
    cls.hIconSm=small;
#endif
    need(RegisterClassExA(&cls)!=0,19);
#endif
    w=CreateWindow("IconWitness","Resource icon",WS_CAPTION|WS_SYSMENU,
                   88,74,240,160,NULL,NULL,cls.hInstance,NULL);
    need(w!=0,20);ShowWindow(w,5);need(UpdateWindow(w),21);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    ExitProcess((UINT)msg.wParam);
}
