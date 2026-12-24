/* Original PE32 single-line dialog EDIT lifecycle witness. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define WM_INITDIALOG 0x110u
#define WM_INITMENUPOPUP 0x117u
#define WM_NCDESTROY 0x82u
#define EN_UPDATE 0x0400u
#define EN_CHANGE 0x0300u
#define EN_MAXTEXT 0x0501u
#define EM_GETSEL 0xb0u
#define EM_SETSEL 0xb1u
#define WM_GETTEXTLENGTH 0x0eu
#define EDIT_ID 102u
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
extern LRESULT WINAPI SendDlgItemMessageA(HWND,int,UINT,WPARAM,LPARAM);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI SetFocus(HWND);
extern int WINAPI GetWindowTextA(HWND,char*,int);
extern BOOL WINAPI SetWindowTextA(HWND,const char*);
extern int WINAPI lstrcmpA(const char*,const char*);
static const char full[]="123456789012345678901234567890123456789012345678";
static HINSTANCE module;
static HWND owner,dialog,entry_control,oldentry;
static unsigned phase,updates,changes,init,limits,destroyed,ncdestroyed,defaults,cancels,closes;
static DWORD first,last;
static char text[49],other[49];
static void need(int ok,UINT n){if(!ok)ExitProcess(n);}
static void expect_text(HWND w,const char *want,unsigned n)
{
    need(GetDlgItemTextA(w,EDIT_ID,text,sizeof text)==n&&!lstrcmpA(text,want),20);
    need(GetWindowTextA(entry_control,other,sizeof other)==n&&!lstrcmpA(other,want),21);
    need(SendDlgItemMessageA(w,EDIT_ID,WM_GETTEXTLENGTH,0,0)==n&&
         SendMessageA(entry_control,WM_GETTEXTLENGTH,0,0)==n,22);
}
static void selection(HWND w,unsigned a,unsigned b)
{
    first=last=0xffffffffu;
    need((DWORD)SendDlgItemMessageA(w,EDIT_ID,EM_GETSEL,(WPARAM)&first,(LPARAM)&last)==((b<<16)|a)&&first==a&&last==b,23);
}
static const char *expected(unsigned i)
{
    if(i==1)return "a";
    if(i==2)return "ab";
    if(i==3)return "abc";
    if(i==4)return "ac";
    if(i==5)return "dac";
    if(i==6)return full;
    if(i==7)return "";
    return "Seed";
}
static unsigned expected_len(unsigned i)
{
    if(i==1)return 1;
    if(i==2||i==4)return 2;
    if(i==3||i==5)return 3;
    if(i==6)return 48;
    if(i==7)return 0;
    return 4;
}
static LRESULT WINAPI dialogproc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_INITDIALOG){
        need(wp&&GetDlgCtrlID((HWND)wp)==EDIT_ID&&(DWORD)lp==0x12345678u,24);
        entry_control=(HWND)wp;++init;
        need(init==1||(phase==9&&entry_control!=oldentry&&!GetDlgCtrlID(oldentry)),25);
        expect_text(w,"Seed",4);
        if(init==2){
            need(SetDlgItemTextA(w,EDIT_ID,"")&&SetWindowTextA(entry_control,"Seed")&&updates==8&&changes==8,26);
        }
        SendDlgItemMessageA(w,EDIT_ID,EM_SETSEL,0,-1);selection(w,0,4);
        phase=init==1?1:10;InvalidateRect(owner,NULL,FALSE);return TRUE;
    }
    if(m==WM_COMMAND){
        if((wp&0xffffu)==EDIT_ID){
            need((HWND)lp==entry_control,27);
            if((wp>>16)==EN_UPDATE){
                need(updates==changes&&updates<8,28);++updates;
                expect_text(w,expected(updates),expected_len(updates));return TRUE;
            }
            if((wp>>16)==EN_CHANGE){
                need(updates==changes+1,29);++changes;
                expect_text(w,expected(changes),expected_len(changes));
                if(changes<=5){phase=changes+1;InvalidateRect(owner,NULL,FALSE);}
                return TRUE;
            }
            need((wp>>16)==EN_MAXTEXT&&phase==7&&changes==6&&!limits,30);
            expect_text(w,full,48);++limits;phase=8;
            need(SetDlgItemTextA(w,101,"Limit reached"),31);InvalidateRect(owner,NULL,FALSE);return TRUE;
        }
        need((wp>>16)==0,32);
        if(wp==1){
            need(phase==6&&!defaults&&(HWND)lp!=entry_control&&GetDlgCtrlID((HWND)lp)==1&&GetFocus()==entry_control,33);
            expect_text(w,"dac",3);selection(w,1,1);++defaults;
            need(SetDlgItemTextA(w,101,"Found dac"),34);
            phase=7;
            need(SetWindowTextA(entry_control,full)&&updates==6&&changes==6,35);
            SendMessageA(entry_control,EM_SETSEL,48,48);selection(w,48,48);
            InvalidateRect(owner,NULL,FALSE);return TRUE;
        }
        need(wp==2&&phase==8&&!cancels&&GetDlgCtrlID((HWND)lp)==2&&GetFocus()==entry_control,36);
        ++cancels;oldentry=entry_control;need(DestroyWindow(w),37);dialog=0;
        need(!GetDlgCtrlID(oldentry)&&!SendDlgItemMessageA(w,EDIT_ID,WM_GETTEXTLENGTH,0,0),38);
        phase=9;InvalidateRect(owner,NULL,FALSE);return TRUE;
    }
    if(m==WM_CLOSE){need(phase==10&&!closes,39);++closes;need(DestroyWindow(w),40);dialog=0;phase=11;InvalidateRect(owner,NULL,FALSE);return TRUE;}
    if(m==WM_DESTROY){++destroyed;return TRUE;}
    if(m==WM_NCDESTROY){++ncdestroyed;return TRUE;}
    return FALSE;
}
static void open_dialog(void)
{
    HWND h=CreateDialogParamA(module,(const char*)2,owner,dialogproc,0x12345678u);
    need(h&&h!=owner&&GetLastActivePopup(owner)==owner,41);
    dialog=h;need(!ShowWindow(dialog,5)&&GetFocus()==entry_control&&GetLastActivePopup(owner)==dialog,42);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==WM_COMMAND){need(wp==401&&!lp&&phase==9&&!dialog,43);open_dialog();return 0;}
    if(m==WM_INITMENUPOPUP)return 0;
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,44);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),45);
        return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){need(phase==11&&init==2&&updates==8&&changes==8&&limits==1&&defaults==1&&cancels==1&&closes==1&&destroyed==2&&ncdestroyed==2,46);DestroyWindow(w);return 0;}
    if(m==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,(const char*)1,"DialogEdit",0};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    need(cls.hCursor&&RegisterClassExA(&cls),47);
    w=CreateWindow("DialogEdit","Dialog EDIT owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w&&w==owner,48);ShowWindow(w,5);need(UpdateWindow(w),49);open_dialog();
    while(GetMessage(&m,NULL,0,0)>0)if(!dialog||!IsDialogMessageA(dialog,&m)){TranslateMessage(&m);DispatchMessage(&m);}
    need(!dialog&&phase==11,50);ExitProcess((UINT)m.wParam);
}
