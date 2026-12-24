/* Original owned ShellAboutA witness. Three real, separately dismissed
 * modal displays; the app does not include any Windows branding or art. */
#include "win32.h"
typedef struct {
    UINT cbSize,style;WNDPROC proc;int cbClsExtra,cbWndExtra;
    HINSTANCE hInstance;HANDLE hIcon,hCursor;HBRUSH hbrBackground;
    const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HANDLE WINAPI LoadIconA(HINSTANCE,const char*);
extern int WINAPI ShellAboutA(HWND,const char*,const char*,HANDLE);
extern HWND WINAPI GetFocus(void);
static HWND owner;
static unsigned phase;
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,11);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,4u*(phase+1u),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),12);return 0;
    }
    if(m==WM_KEYDOWN){need(wp==27&&phase==4,13);DestroyWindow(w);return 0;}
    if(m==WM_DESTROY){need(phase==4,14);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,0,"AboutWitness",0};
static char app[]="Application information#Guest notebook";
static char lines[]="Original PE32 example\r\nActual Nano-X modal\nNo Windows media";
static const char toolong[]="012345678901234567890123456789012345678901234567890123456789";
static void paint(unsigned n){phase=n;need(InvalidateRect(owner,NULL,TRUE)&&UpdateWindow(owner),15);}
void entry(void)
{
    HWND w;MSG m;HANDLE icon1,icon2;
    cls.hInstance=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    icon1=LoadIconA(cls.hInstance,(const char*)1);icon2=LoadIconA(cls.hInstance,(const char*)2);
    need(cls.hCursor!=0,16);need(icon1!=0,16);need(icon2!=0,16);need(icon1!=icon2,16);need(RegisterClassExA(&cls)!=0,16);
    need(!ShellAboutA(0,"Invisible owner",0,0),17);
    w=CreateWindow("AboutWitness","About owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,cls.hInstance,NULL);
    need(w&&w==owner&&!ShellAboutA(w,"Hidden owner",0,0),18);
    ShowWindow(w,5);
    need(!ShellAboutA((HWND)999,"Wrong owner",0,0)&&!ShellAboutA(w,0,0,0)&&
         !ShellAboutA(w,"",0,0)&&!ShellAboutA(w,"#Empty caption",0,0)&&
         !ShellAboutA(w,"Invalid#",0,0)&&!ShellAboutA(w,"A#B#C",0,0)&&
         !ShellAboutA(w,toolong,0,0)&&!ShellAboutA(w,"Invalid","A\rB",0)&&
         !ShellAboutA(w,"Invalid","A\nB\nC\nD",0)&&!ShellAboutA(w,"Invalid",toolong,0)&&
         !ShellAboutA(w,"Invalid",0,1234)&&!ShellAboutA(w,(const char *)1,0,0)&&
         !ShellAboutA(w,"Invalid",(const char *)1,0),19);
    paint(1);
    need(ShellAboutA(w,app,lines,icon1)&&GetFocus()==w&&app[23]=='#'&&lines[22]=='\n',20);
    paint(2);
    need(ShellAboutA(w,"Second example","Own monochrome icon",icon2)&&GetFocus()==w,21);
    paint(3);
    need(ShellAboutA(w,"Plain example",0,0)&&GetFocus()==w,22);
    paint(4);
    while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
    ExitProcess((UINT)m.wParam);
}
