/* Original PE32 witness: synchronous text and message helpers for an owned child ID. */
#include "win32.h"
#define WM_COMMAND 0x0111u
#define WM_GETTEXTLENGTH 0x000eu
#define EM_GETSEL 0x00b0u
#define EM_SETSEL 0x00b1u
#define EM_GETLINECOUNT 0x00bau
#define EM_REPLACESEL 0x00c2u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 116u
extern BOOL WINAPI SetDlgItemTextA(HWND,int,const char*);
extern UINT WINAPI GetDlgItemTextA(HWND,int,char*,int);
extern LRESULT WINAPI SendDlgItemMessageA(HWND,int,UINT,WPARAM,LPARAM);
extern HWND WINAPI SetFocus(HWND);
extern HWND WINAPI GetFocus(void);
extern int WINAPI GetDlgCtrlID(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HWND parent,child;
static HINSTANCE module;
static unsigned phase,updates,changes;
static DWORD first,last;
static char got[16];
static __attribute__((noinline)) void put(volatile char *p,char v){*p=v;}
static void need(int ok,UINT status){if(!ok)ExitProcess(status);}
static DWORD item(UINT m,WPARAM wp,LPARAM lp){return (DWORD)SendDlgItemMessageA(parent,EDIT_ID,m,wp,lp);}
static void exact(const char *s,unsigned len)
{
    got[15]='!';
    need(GetDlgItemTextA(parent,EDIT_ID,got,sizeof got)==len&&
         item(WM_GETTEXTLENGTH,0,0)==len&&!lstrcmpA(got,s)&&got[15]=='!',30);
}
static void sel(DWORD a,DWORD b)
{
    first=last=0xffffffffu;
    need(item(EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,31);
}
static void absent(HWND p,int id)
{
    got[0]='!';
    need(!SetDlgItemTextA(p,id,(const char*)1)&&!GetDlgItemTextA(p,id,got,sizeof got)&&
         got[0]=='!'&&!GetDlgItemTextA(p,id,(char*)1,16)&&!SendDlgItemMessageA(p,id,0x0400u,0,1),32);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE) {
        parent=w;absent(parent,EDIT_ID);
        child=CreateWindowExA(0,"EDIT","",EDIT_STYLE,12,20,220,96,w,EDIT_ID,module,NULL);
        need(!!child&&GetDlgCtrlID(child)==EDIT_ID,33);
        absent(NULL,EDIT_ID);absent(child,EDIT_ID);absent(parent,EDIT_ID+1);
        absent(parent,0x10000u+EDIT_ID);absent(parent,-1);
        need(SetDlgItemTextA(parent,EDIT_ID,"Ab\r\nNote"),34);
        exact("Ab\r\nNote",8);
        got[4]='!';
        need(GetDlgItemTextA(parent,EDIT_ID,got,4)==3&&got[0]=='A'&&got[1]=='b'&&got[2]==13&&
             !got[3]&&got[4]=='!',35);
        put(got,'!');put(got+1,'!');
        need(!GetDlgItemTextA(parent,EDIT_ID,got,0)&&got[0]=='!'&&
             !GetDlgItemTextA(parent,EDIT_ID,got,-1)&&got[0]=='!'&&
             !GetDlgItemTextA(parent,EDIT_ID,got,1)&&!got[0]&&got[1]=='!',36);
        need(!SetDlgItemTextA(parent,EDIT_ID,"bad\n")&&item(EM_GETLINECOUNT,0,0)==2,37);
        exact("Ab\r\nNote",8);sel(0,0);
#ifdef BAD_OUTPUT
        GetDlgItemTextA(parent,EDIT_ID,(char*)1,8);ExitProcess(99);
#elif defined(BAD_MESSAGE)
        item(0x0400u,0,0);ExitProcess(99);
#endif
        return 0;
    }
    if(m==WM_COMMAND) {
        need(LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,38);
        if(phase==0){exact("Ax\r\nNote",8);sel(2,2);}
        else if(phase==2){exact("AxQ\r\nNote",9);sel(3,3);}
        else ExitProcess(39);
        if(HIWORD(wp)==EN_UPDATE&&updates==changes){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==changes+1){
            ++changes;++phase;InvalidateRect(w,NULL,FALSE);return 0;
        }
        ExitProcess(40);
    }
    if(m==WM_PAINT) {
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,41);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&
             DeleteObject(b)&&EndPaint(w,&ps),42);return 0;
    }
    if(m==WM_KEYDOWN&&wp==27) {
        need(phase==4&&changes==2&&updates==2&&DestroyWindow(child),43);
        absent(parent,EDIT_ID);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"EditByID"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);
    need(RegisterClass(&cls)!=0,44);
    w=CreateWindow("EditByID","Owned child ID",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(!!w,45);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,46);
    item(EM_SETSEL,1,2);sel(1,2);
    while(GetMessage(&m,NULL,0,0)>0) {
        TranslateMessage(&m);DispatchMessage(&m);
        if(m.hwnd==child&&m.message==WM_KEYDOWN) {
            if(m.wParam==0x70u&&phase==1){
                phase=2;InvalidateRect(w,NULL,FALSE);
            } else if(m.wParam==0x74u&&phase==2){
                item(EM_REPLACESEL,0,(LPARAM)"Q");need(phase==3&&updates==2&&changes==2,47);
            } else if(m.wParam==0x7au&&phase==3){
                need(SetDlgItemTextA(w,EDIT_ID,"Done\r\nNote"),48);
                exact("Done\r\nNote",10);sel(0,0);
                need(SetFocus(w)==child,49);phase=4;InvalidateRect(w,NULL,FALSE);
            }
        }
    }
    ExitProcess((UINT)m.wParam);
}
