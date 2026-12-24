/* Original PE32 guest-defined modal callback/EDIT lifetime fixture. */
#include "win32.h"
#define WM_INITDIALOG 0x110u
#define WM_COMMAND 0x111u
#define WM_NCDESTROY 0x82u
#define EN_UPDATE 0x400u
#define EN_CHANGE 0x300u
#define EM_SETSEL 0xb1u
typedef struct {
    UINT cbSize,style;WNDPROC proc;int cbClsExtra,cbWndExtra;
    HINSTANCE hInstance;HANDLE hIcon,hCursor;HBRUSH hbrBackground;
    const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern LRESULT WINAPI DialogBoxParamA(HINSTANCE,const char*,HWND,WNDPROC,LPARAM);
extern BOOL WINAPI EndDialog(HWND,LRESULT);
extern HWND WINAPI GetDlgItem(HWND,int);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI GetDlgCtrlID(HWND);
extern UINT WINAPI GetDlgItemTextA(HWND,int,char*,int);
extern BOOL WINAPI SetDlgItemTextA(HWND,int,const char*);
extern LRESULT WINAPI SendDlgItemMessageA(HWND,int,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetLastActivePopup(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND owner,active,edit,ok,cancel,previous,previous_edit;
static unsigned phase,opened,destroyed,retired,updates,changes,closes,deferred;
static char buf[49];
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void expect_text(HWND w,const char *s,unsigned len)
{
    need(GetDlgItemTextA(w,102,buf,sizeof buf)==len,10);
    need(!lstrcmpA(buf,s),11);
}
static void deferred_end(HWND w,LRESULT result,const char *s,unsigned len)
{
    need(!EndDialog(owner,0),12);
    need(!DestroyWindow(w),13);
    need(EndDialog(w,result),14);
    need(!EndDialog(w,0x76543210),15);
    need(GetDlgItem(w,102)==edit,16);
    expect_text(w,s,len);++deferred;
}
static LRESULT WINAPI dlgproc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_INITDIALOG){
        need((DWORD)lp==0x12345678u+phase,17);
        need(w&&w!=owner&&!active,18);
        active=w;edit=GetDlgItem(w,102);ok=GetDlgItem(w,1);cancel=GetDlgItem(w,2);
        need(edit==(HWND)wp&&GetDlgCtrlID(edit)==102,19);
        need(GetDlgCtrlID(ok)==1&&GetDlgCtrlID(cancel)==2,20);
        need(!GetDlgItem(w,999)&&!GetDlgItem(owner,102),21);
        need(!previous||previous!=w,22);
        need(!previous_edit||previous_edit!=edit,23);
        need(!GetDlgItem(previous,102)&&!GetDlgCtrlID(previous_edit),24);
        need(GetLastActivePopup(owner)==owner&&GetFocus()==owner,25);
        expect_text(w,"Seed",4);++opened;
        need(DialogBoxParamA(module,(const char*)2,owner,dlgproc,0)==-1,26);
        if(phase==1){
            need(SetDlgItemTextA(w,102,"Ready"),27);
            need(updates==1&&changes==1,28);
            SendDlgItemMessageA(w,102,EM_SETSEL,0,-1);
            return TRUE;
        }
        if(phase==3){
            SetFocus(cancel);return FALSE;
        }
        if(phase==5)return TRUE;
        need(phase==6,29);
        deferred_end(w,0x11223344,"Seed",4);
        need(GetLastActivePopup(owner)==owner&&GetFocus()==owner,30);
        return TRUE;
    }
    need(w==active,31);
    if(m==WM_COMMAND){
        if((wp&0xffffu)==102){
            need(phase==1&&(HWND)lp==edit,32);
            if((wp>>16)==EN_UPDATE){
                need(updates==changes&&updates<3,33);++updates;
                expect_text(w,updates==1?"Ready":updates==2?"a":"ab",updates==1?5:updates==2?1:2);
                return TRUE;
            }
            need((wp>>16)==EN_CHANGE&&updates==changes+1,34);++changes;
            expect_text(w,changes==1?"Ready":changes==2?"a":"ab",changes==1?5:changes==2?1:2);
            return TRUE;
        }
        need(!(wp>>16),35);
        if(wp==1){
            need(phase==1&&(HWND)lp==ok&&GetFocus()==edit&&updates==3&&changes==3,36);
            deferred_end(w,(LRESULT)0x87654321u,"ab",2);return TRUE;
        }
        need(wp==2&&(HWND)lp==cancel,37);
        if(phase==3){
            need(GetFocus()==cancel&&!closes,38);
            deferred_end(w,0x10203040,"Seed",4);return TRUE;
        }
        need(phase==5&&closes==1,39);
        deferred_end(w,0,"Seed",4);return TRUE;
    }
    if(m==WM_CLOSE){need(phase==5&&!closes,40);++closes;return FALSE;}
    if(m==WM_DESTROY){need(deferred==destroyed+1&&destroyed==retired&&!EndDialog(w,1),41);++destroyed;return TRUE;}
    if(m==WM_NCDESTROY){need(destroyed==retired+1,42);++retired;return TRUE;}
    return FALSE;
}
static void paint(unsigned n)
{
    phase=n;need(InvalidateRect(owner,NULL,TRUE)&&UpdateWindow(owner),43);
}
static void run_dialog(unsigned n,LRESULT expected)
{
    paint(n);
    need(DialogBoxParamA(module,(const char*)2,owner,dlgproc,0x12345678u+n)==expected,44);
    need(opened==retired&&destroyed==retired&&deferred==retired,45);
    need(active&&edit&&!GetDlgItem(active,102)&&!GetDlgCtrlID(edit),46);
    need(!EndDialog(active,1)&&GetFocus()==owner&&GetLastActivePopup(owner)==owner,47);
    previous=active;previous_edit=edit;active=edit=ok=cancel=0;
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,48);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),49);
        return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp==0x70&&phase==2){run_dialog(3,0x10203040);paint(4);return 0;}
        if(wp==0x74&&phase==4){run_dialog(5,0);run_dialog(6,0x11223344);paint(7);return 0;}
        need(wp==27&&phase==7&&opened==4&&retired==4,50);
        DestroyWindow(w);return 0;
    }
    if(m==WM_DESTROY){need(phase==7&&opened==4&&deferred==4&&closes==1,51);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,0,"ModalWitness",0};
void entry(void)
{
    HWND w;MSG msg;
    module=cls.hInstance=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    need(cls.hCursor&&RegisterClassExA(&cls),52);
    w=CreateWindow("ModalWitness","Modal owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w==owner&&w,53);ShowWindow(w,5);
    need(!EndDialog(w,1),54);
    need(DialogBoxParamA(module,(const char*)2,(HWND)999,dlgproc,0)==0,55);
    need(DialogBoxParamA(module,(const char*)99,w,dlgproc,0)==-1,56);
    need(DialogBoxParamA(module,(const char*)2,w,(WNDPROC)1,0)==-1,57);
    need(DialogBoxParamA((HINSTANCE)99,(const char*)2,w,dlgproc,0)==-1,58);
    run_dialog(1,(LRESULT)0x87654321u);paint(2);
    while(GetMessage(&msg,NULL,0,0)>0){TranslateMessage(&msg);DispatchMessage(&msg);}
    ExitProcess((UINT)msg.wParam);
}
