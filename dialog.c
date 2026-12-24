/* Original real modeless Win32 dialog: owner menu remains usable. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define WM_INITDIALOG 0x110u
#define WM_INITMENUPOPUP 0x117u
#define WM_NCDESTROY 0x82u
typedef struct {
    UINT cbSize,style;LRESULT (WINAPI *proc)(HWND,UINT,WPARAM,LPARAM);
    int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HWND WINAPI CreateDialogParamA(HINSTANCE,const char*,HWND,LRESULT (WINAPI *)(HWND,UINT,WPARAM,LPARAM),LPARAM);
extern BOOL WINAPI IsDialogMessageA(HWND,MSG*);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI GetLastActivePopup(HWND);
extern int WINAPI GetDlgCtrlID(HWND);
extern UINT WINAPI GetDlgItemTextA(HWND,int,char*,int);
extern BOOL WINAPI SetDlgItemTextA(HWND,int,const char*);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND owner,dialog,former,button,oldbutton;
static unsigned phase,init,clicks,closes,destroyed,ncdestroyed,owner_commands,cancels;
static char text[48];
static void need(int ok,UINT n){if(!ok)ExitProcess(n);}
static void label(HWND w,const char *want,unsigned n)
{
    need(GetDlgItemTextA(w,101,text,sizeof text)==n&&!lstrcmpA(text,want),20);
}
static LRESULT WINAPI dialogproc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_INITDIALOG){
        need(phase==0||phase==6,44);
        need(wp!=0,45);need(GetDlgCtrlID((HWND)wp)==1,46);
        need((DWORD)lp==0x12345678u,47);
        button=(HWND)wp;
        if(init)need(w!=former&&button!=oldbutton&&!GetDlgCtrlID(oldbutton),22);
        label(w,"Actual label",12);need(SetDlgItemTextA(w,101,"Ready"),23);
        label(w,"Ready",5);++init;phase=init==1?1:7;InvalidateRect(owner,NULL,FALSE);
        return TRUE;
    }
    if(m==WM_COMMAND){
        need(w==dialog&&GetDlgCtrlID((HWND)lp)==(int)wp,24);
        if(phase==3&&!cancels){
            need(wp==2&&(HWND)lp!=button&&GetFocus()==button,53);
            label(w,"Ready",5);need(SetDlgItemTextA(w,101,"Cancel key"),54);
            label(w,"Cancel key",10);++cancels;return TRUE;
        }
        need((HWND)lp==GetFocus(),55);
        ++clicks;
        if(phase==3){
            need(wp==2&&(HWND)lp!=button,48);
            need(cancels==1,56);label(w,"Cancel key",10);need(SetDlgItemTextA(w,101,"Keyboard"),49);
            label(w,"Keyboard",8);phase=4;InvalidateRect(owner,NULL,FALSE);return TRUE;
        }
        need(wp==1&&(HWND)lp==button,50);
        if(phase==4){
            label(w,"Keyboard",8);
            need(SetDlgItemTextA(w,101,"Clicked")&&SetDlgItemTextA(w,1,"Close"),25);
            label(w,"Clicked",7);phase=5;InvalidateRect(owner,NULL,FALSE);return TRUE;
        }
        need(phase==5&&clicks==3,26);
        former=dialog;oldbutton=button;
        need(DestroyWindow(w),27);dialog=0;phase=6;
        need(!GetDlgCtrlID(oldbutton)&&GetLastActivePopup(owner)==owner,28);
        InvalidateRect(owner,NULL,FALSE);return TRUE;
    }
    if(m==WM_CLOSE){
        need(w==dialog&&phase==7&&init==2&&!closes,29);
        ++closes;need(DestroyWindow(w),30);dialog=0;phase=8;InvalidateRect(owner,NULL,FALSE);return TRUE;
    }
    if(m==WM_DESTROY){++destroyed;return TRUE;}
    if(m==WM_NCDESTROY){++ncdestroyed;
#ifdef AUTO_DIALOG
        dialog=0;
#endif
        return TRUE;}
    return FALSE;
}
static void open_dialog(void)
{
    HWND h=CreateDialogParamA(module,(const char*)2,owner,dialogproc,0x12345678u);
#ifdef AUTO_DIALOG
    need(h&&h!=owner&&GetLastActivePopup(owner)==h&&GetFocus()==button,31);
    dialog=h;need(ShowWindow(dialog,5)&&GetFocus()==button,32);
#else
    need(h&&h!=owner&&h!=former&&GetLastActivePopup(owner)==owner,31);
    dialog=h;need(!ShowWindow(dialog,5)&&GetFocus()==button&&GetLastActivePopup(owner)==dialog,32);
#endif
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==WM_COMMAND){
        need(wp==401&&!lp,33);++owner_commands;
#ifdef AUTO_DIALOG
        need(phase==1&&dialog&&GetLastActivePopup(w)==dialog,34);
        phase=2;need(DestroyWindow(w)&&!dialog&&destroyed==1&&ncdestroyed==1,35);
#else
        if(phase==1){
            need(dialog&&GetLastActivePopup(w)==dialog&&ShowWindow(dialog,0)&&GetLastActivePopup(w)==w,34);
            phase=2;InvalidateRect(w,NULL,FALSE);
        }else if(phase==2){
            need(!ShowWindow(dialog,5)&&GetFocus()==button&&GetLastActivePopup(w)==dialog,51);
            phase=3;InvalidateRect(w,NULL,FALSE);
        }else if(phase==6){open_dialog();}
        else ExitProcess(35);
#endif
        return 0;
    }
    if(m==WM_INITMENUPOPUP)return 0;
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,36);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),37);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){
        need(phase==8&&init==2&&clicks==3&&cancels==1&&closes==1&&owner_commands==3&&destroyed==2&&ncdestroyed==2,38);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){
#ifdef AUTO_DIALOG
        need(phase==2&&!dialog&&destroyed==1&&ncdestroyed==1,52);
#endif
        PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,(const char*)1,"Modeless",0};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    need(cls.hCursor&&RegisterClassExA(&cls),39);
    w=CreateWindow("Modeless","Modeless owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w&&w==owner,40);ShowWindow(w,5);need(UpdateWindow(w),41);
    need(!CreateDialogParamA(module,(const char*)2,(HWND)777,dialogproc,0)&&
         !CreateDialogParamA(module,(const char*)2,w,(void*)1,0),42);
    open_dialog();
    while(GetMessage(&m,NULL,0,0)>0)
        if(!dialog||!IsDialogMessageA(dialog,&m)){TranslateMessage(&m);DispatchMessage(&m);}
#ifdef AUTO_DIALOG
    need(!dialog&&phase==2&&init==1&&owner_commands==1&&destroyed==1&&ncdestroyed==1&&!clicks&&!closes,43);
#else
    need(!dialog&&phase==8&&owner_commands==3&&destroyed==2&&ncdestroyed==2,43);
#endif
    ExitProcess((UINT)m.wParam);
}
