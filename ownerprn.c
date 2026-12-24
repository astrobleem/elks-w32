/* Original owned main disable/restore, modeless printing and input witness. */
#include "win32.h"
#define WM_ENABLE 0x000au
#define WM_CANCELMODE 0x001fu
#define WM_CHAR 0x0102u
#define WM_SYSKEYDOWN 0x0104u
#define WM_SYSKEYUP 0x0105u
#define WM_SYSCHAR 0x0106u
#define WM_INITDIALOG 0x0110u
#define WM_COMMAND 0x0111u
#define WM_SYSCOMMAND 0x0112u
#define WM_INITMENUPOPUP 0x0117u
#define WM_NCDESTROY 0x0082u
#define WM_START 0x8001u
#define WM_NOTICE 0x8002u
#define EM_SETSEL 0x00b1u
#define WM_SETTEXT 0x000cu
#define EDIT_ID 125u
#define EDIT_STYLE 0x508010c4u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define MARK 0x55667788u
#ifdef OWNER_DROP
#define WM_DROPFILES 0x0233u
#define FINAL_PHASE 5u
#else
#define FINAL_PHASE 4u
#endif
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
extern HWND WINAPI CreateDialogParamA(HINSTANCE,const char*,HWND,WNDPROC,LPARAM);
extern BOOL WINAPI SetDlgItemTextA(HWND,int,const char*);
extern int WINAPI GetDlgCtrlID(HWND);
extern HWND WINAPI GetLastActivePopup(HWND);
extern BOOL WINAPI EnableWindow(HWND,BOOL);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern BOOL WINAPI SetForegroundWindow(HWND);
extern DWORD WINAPI GetLastError(void);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
#ifdef OWNER_DROP
extern void WINAPI DragAcceptFiles(HWND,BOOL);
extern UINT WINAPI DragQueryFileA(HANDLE,UINT,char*,UINT);
extern void WINAPI DragFinish(HANDLE);
#endif
extern PEEKPROC iat_PeekMessageA;
extern DIALOGMSG iat_IsDialogMessageA;
extern TRANSLATEPROC iat_TranslateMessage;
extern DISPATCHPROC iat_DispatchMessageA;
static HWND owner,child,dialog;
static HINSTANCE module;
static HDC printdc;
static unsigned phase,notices,ready,cancelled,dlgmsg,destroyed,ncdestroyed,empty;
static unsigned cancelmode,disable_notice,enable_notice,updates,changes,menu_open,menu_count;
static DI doc={20,"Callback witness",0,0,0};
static char got[24];
static void need(int ok,unsigned code){if(!ok)ExitProcess(code);}
static void exact(const char *s,unsigned n)
{
    unsigned i;
    got[23]='!';need(GetWindowTextA(child,got,24)==n&&got[23]=='!',43);
    for(i=0;i<=n;++i)need(got[i]==s[i],44);
}
static LRESULT WINAPI dialogproc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_INITDIALOG){
        need(phase==1,10);need(lp==1234,10);need(wp!=0,10);need(cancelmode==1&&disable_notice==1&&!enable_notice,10);
        need(SetDlgItemTextA(w,101,"Printing..."),11);return TRUE;
    }
    if(m==WM_COMMAND){
        need(w==dialog&&phase==1&&ready&&wp==2&&GetDlgCtrlID((HWND)lp)==2,12);
        need(!updates&&!changes&&!menu_open&&!menu_count,13);
        ++cancelled;need(cancelled==1,63);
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
    for(j=0;j<16000u&&!cancelled;++j){
        m.message=0x12345678u;
        if(peek(&m,0,0,0,1)){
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
    need(cancelled==1&&dlgmsg&&empty&&notices==1&&!updates&&!changes&&!menu_open&&!menu_count,19);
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
    phase=1;
    need(GetFocus()==child&&!EnableWindow(owner,FALSE)&&cancelmode==1&&disable_notice==1&&!enable_notice,45);
    need(EnableWindow(owner,FALSE)&&cancelmode==1&&disable_notice==1&&!GetFocus(),46);
    need(!SetFocus(owner)&&GetLastError()==87&&!SetFocus(child)&&GetLastError()==87&&!GetFocus(),47);
    need(!SetForegroundWindow(owner)&&!GetFocus(),48);
    need(SendMessageA(child,WM_SETTEXT,0,(LPARAM)"Program")&&!updates&&!changes,49);
    SendMessageA(child,EM_SETSEL,7,7);exact("Program",7);
    printdc=CreateDCA(0,"W32PS",0,0);
    need(printdc&&SetAbortProc(printdc,abortproc)>0,22);
    dialog=CreateDialogParamA(module,(const char*)2,owner,dialogproc,1234);
    need(dialog,23);ShowWindow(dialog,5);need(GetLastActivePopup(owner)==dialog&&GetFocus()!=0&&GetFocus()!=owner&&GetFocus()!=child,24);
    need(PostMessageA(owner,WM_NOTICE,0x10203040u,(LPARAM)0x55667788u),25);
    need(job("CANCELLED",9)==-2,26);
    exact("Program",7);
    need(EnableWindow(owner,TRUE)&&!EnableWindow(owner,TRUE)&&enable_notice==1&&cancelmode==1&&disable_notice==1,50);
    need(GetFocus()!=0&&GetFocus()!=owner&&GetFocus()!=child,51);
    need(dialog&&cancelled==1&&dlgmsg&&notices==1&&DestroyWindow(dialog),27);
    need(destroyed==1&&ncdestroyed==1&&GetLastActivePopup(owner)==owner&&GetFocus()==child,28);
    dialog=0;phase=2;cancelled=0;
    need(PostMessageA(owner,WM_NOTICE,0x10203040u,(LPARAM)0x55667788u),29);
    need(job("ACCEPTED",8)>0&&notices==2&&DeleteDC(printdc)&&InvalidateRect(owner,0,FALSE),30);
}
static LRESULT WINAPI proc(HWND w,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_CREATE){
        owner=w;child=CreateWindowExA(0,"EDIT","Alpha",EDIT_STYLE,12,16,210,80,w,EDIT_ID,module,0);
        need(child,31);
#ifdef OWNER_DROP
        DragAcceptFiles(w,TRUE);
#endif
        return 0;
    }
    if(msg==WM_START){print_flow();return 0;}
    if(msg==WM_CANCELMODE){
        need(!wp&&!lp&&phase==1&&GetFocus()==child&&!cancelmode,32);
        ++cancelmode;need(!EnableWindow(w,FALSE)&&GetLastError()==50,33);return 0;
    }
    if(msg==WM_ENABLE){
        need(!lp&&phase==1&&cancelmode==1,34);
        if(!wp)need(!disable_notice++&&!GetFocus(),35);
        else need(wp==1&&disable_notice==1&&!enable_notice++,36);
        return 0;
    }
    if(msg==WM_NOTICE){
        need(w==owner&&(phase==1||phase==2)&&wp==0x10203040u&&(DWORD)lp==0x55667788u,37);
        ++notices;need(EndDoc(printdc)<0&&!DeleteDC(printdc),38);return MARK;
    }
    if(msg==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HGDIOBJ old;
        HBRUSH b=CreateSolidBrush(phase==1&&ready?RGB(255,87,87):phase==2?RGB(87,255,87):phase==3?RGB(255,255,87):phase==4?RGB(255,87,255):phase==5?RGB(0,168,168):RGB(87,255,255));
        need(d&&b,39);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,24,12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),40);return 0;
    }
    if(msg==WM_INITMENUPOPUP){need(phase==3&&!menu_open++,52);return 0;}
    if(msg==WM_COMMAND){
        if(!lp&&wp==401u){need(phase==3&&menu_open==1&&!menu_count++,53);phase=4;InvalidateRect(w,0,FALSE);return 0;}
        need(phase==2&&LOWORD(wp)==EDIT_ID&&(HWND)lp==child&&GetFocus()==child,54);
        exact("Programb",8);
        if(HIWORD(wp)==EN_UPDATE&&!updates){++updates;return 0;}
        if(HIWORD(wp)==EN_CHANGE&&updates==1&&!changes){++changes;phase=3;InvalidateRect(w,0,FALSE);return 0;}
        ExitProcess(55);
    }
#ifdef OWNER_DROP
    if(msg==WM_DROPFILES){
        static const char want[]="NOTE.TXT";unsigned i;
        need(phase==4,64);need(wp!=0,64);need(!lp,64);need(DragQueryFileA(wp,0xffffffffu,0,0)==1,64);
        need(DragQueryFileA(wp,0,got,sizeof got)==8,65);
        for(i=0;i<9;++i)need(got[i]==want[i],66);
        DragFinish(wp);need(!DragQueryFileA(wp,0xffffffffu,0,0),67);
        phase=5;InvalidateRect(w,0,FALSE);return 0;
    }
#endif
    if(msg==WM_KEYDOWN||msg==WM_KEYUP||msg==WM_CHAR||msg==WM_SYSKEYDOWN||msg==WM_SYSKEYUP||msg==WM_SYSCHAR)ExitProcess(56);
    if(msg==WM_SYSCOMMAND||msg==WM_CLOSE)need(phase==FINAL_PHASE,57);
    if(msg==WM_DESTROY){need(phase==FINAL_PHASE&&updates==1&&changes==1&&menu_count==1,58);PostQuitMessage(0);return 0;}
    return DefWindowProcA(w,msg,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,(const char*)1,"OwnerEnable"};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(0);need(RegisterClassA(&cls),41);
    w=CreateWindow("OwnerEnable","Owned main input gate",WS_CAPTION|WS_SYSMENU,88,74,280,220,0,0,module,0);
    need(w&&w==owner,42);ShowWindow(w,5);need(UpdateWindow(w)&&SetFocus(child)==w,59);
    need(!EnableWindow(99,FALSE)&&GetLastError()==1400,60);
    need(PostMessageA(w,WM_START,0,0),61);
    while(GetMessageA(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageA(&m);}
    need(phase==FINAL_PHASE&&notices==2&&cancelmode==1&&disable_notice==1&&enable_notice==1&&updates==1&&changes==1&&menu_count==1,62);ExitProcess(0);
}
