/* Original PE32 modeless common Find dialog witness. The owner receives the
 * registered message and the actual text/options; the dialog never searches. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define WM_INITMENUPOPUP 0x117u
#define FR_DOWN 1u
#define FR_WHOLEWORD 2u
#define FR_MATCHCASE 4u
#define FR_FINDNEXT 8u
#define FR_DIALOGTERM 0x40u
#define FR_HIDE 0x1c000u
#define FR_DISABLE 0x1c00u
typedef struct {
    UINT cbSize,style;LRESULT (WINAPI *proc)(HWND,UINT,WPARAM,LPARAM);
    int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
typedef struct {
    DWORD size;HWND owner;HINSTANCE instance;DWORD flags;
    char *find,*replace;DWORD lengths; /* low/high WORD capacities, exact i386 wire layout */
    LPARAM custom;void *hook;const char *template_name;
} FINDREPLACE;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HWND WINAPI FindTextA(FINDREPLACE*);
extern DWORD WINAPI CommDlgExtendedError(void);
extern UINT WINAPI RegisterWindowMessageA(const char*);
extern BOOL WINAPI IsDialogMessageA(HWND,MSG*);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI GetLastActivePopup(HWND);
extern int WINAPI GetDlgCtrlID(HWND);
extern int WINAPI lstrcmpA(const char*,const char*);
static HINSTANCE module;
static HWND owner,dialog,entry_control,old_control;
static UINT msg,phase,finds,terms;
static FINDREPLACE fr;
static char buffer[80];
static const char longtext[]="1234567890123456789012345678901234567890123456789012345678901234567890123456789";
static void need(int ok,UINT n){if(!ok)ExitProcess(n);}
static void text(const char *s,unsigned n){unsigned i;for(i=0;i<n;++i)buffer[i]=s[i];buffer[n]=0;}
static void fields(void)
{
    need(fr.size==40&&fr.owner==owner&&fr.instance==(HINSTANCE)0x1234&&fr.find==buffer&&
         fr.replace==(char*)0x2222&&fr.lengths==(80u|(99u<<16))&&(DWORD)fr.custom==0x65432178u&&
         fr.hook==(void*)0x3333&&fr.template_name==(const char*)0x4444,20);
}
static void bad(void)
{
    fr.size=39;need(!FindTextA(&fr)&&CommDlgExtendedError()==1,21);fr.size=40;
    fr.owner=(HWND)777;need(!FindTextA(&fr)&&CommDlgExtendedError()==2,22);fr.owner=owner;
    fr.flags=0x100;need(!FindTextA(&fr)&&CommDlgExtendedError()==2,23);fr.flags=FR_DOWN;
    fr.lengths=99u<<16;need(!FindTextA(&fr)&&CommDlgExtendedError()==0x4001,24);fr.lengths=257u|(99u<<16);
    need(!FindTextA(&fr)&&CommDlgExtendedError()==0x4001,25);fr.lengths=80u|(99u<<16);
    fr.find=(char*)&fr;need(!FindTextA(&fr)&&CommDlgExtendedError()==0x4001,26);fr.find=buffer;fields();
}
static void open_find(void)
{
    dialog=FindTextA(&fr);
    need(dialog&&dialog!=owner&&GetLastActivePopup(owner)==dialog&&!CommDlgExtendedError(),27);
    entry_control=GetFocus();need(entry_control&&GetDlgCtrlID(entry_control)==0x480&&entry_control!=old_control,28);
    need(!FindTextA(&fr)&&CommDlgExtendedError()==2,29);
    fields();InvalidateRect(owner,NULL,FALSE);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==msg){
        need(!wp&&lp==(LPARAM)&fr&&dialog,30);fields();
        need(!CommDlgExtendedError(),31);
        if(fr.flags&FR_FINDNEXT){
            need(GetLastActivePopup(owner)==dialog,32);++finds;
            if(phase==1){need(fr.flags==(FR_FINDNEXT|FR_WHOLEWORD|FR_MATCHCASE)&&!lstrcmpA(buffer,"x"),33);phase=2;}
            else{need(phase==4&&fr.flags==(FR_FINDNEXT|FR_HIDE)&&!lstrcmpA(buffer,"k"),34);phase=5;}
        }else{
            ++terms;old_control=entry_control;dialog=0;
            need(!GetDlgCtrlID(old_control),35);
            if(phase==2){need(GetLastActivePopup(owner)==owner&&fr.flags==(FR_DIALOGTERM|FR_WHOLEWORD|FR_MATCHCASE)&&!lstrcmpA(buffer,"x"),36);phase=3;}
            else if(phase==5){need(GetLastActivePopup(owner)==owner&&fr.flags==(FR_DIALOGTERM|FR_HIDE)&&!lstrcmpA(buffer,"k"),37);phase=6;}
            else{need(phase==7&&fr.flags==(FR_DIALOGTERM|FR_DOWN|FR_DISABLE)&&!lstrcmpA(buffer,longtext),38);phase=8;}
        }
        if(phase!=8)InvalidateRect(w,NULL,FALSE);
        return 0;
    }
    if(m==WM_COMMAND){
        need(wp==401&&!lp,39);
        if(phase==3){need(!dialog,40);phase=4;fr.flags=FR_HIDE;text("",0);open_find();}
        else if(phase==6){need(!dialog,41);phase=7;fr.flags=FR_DOWN|FR_DISABLE;text(longtext,79);open_find();}
        else{need(phase==7&&dialog&&DestroyWindow(w),42);}
        return 0;
    }
    if(m==WM_INITMENUPOPUP)return 0;
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,43);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),44);return 0;
    }
    if(m==WM_DESTROY){need(phase==8&&!dialog&&finds==2&&terms==3,45);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,(const char*)1,"FindDemo",0};
void entry(void)
{
    HWND w;MSG m;
    cls.hInstance=module=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    msg=RegisterWindowMessageA("commdlg_FindReplace");
    need(msg>=0xc000&&msg==RegisterWindowMessageA("COMMDLG_FINDREPLACE"),46);
    need(cls.hCursor&&RegisterClassExA(&cls),47);
    w=CreateWindow("FindDemo","Find API owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w&&w==owner,48);ShowWindow(w,5);need(UpdateWindow(w),49);
    fr.size=40;fr.owner=w;fr.instance=(HINSTANCE)0x1234;fr.flags=FR_DOWN;fr.find=buffer;
    fr.replace=(char*)0x2222;fr.lengths=80u|(99u<<16);fr.custom=0x65432178u;
    fr.hook=(void*)0x3333;fr.template_name=(const char*)0x4444;text("Seed",4);
    bad();phase=1;open_find();
    while(GetMessage(&m,NULL,0,0)>0)if(!dialog||!IsDialogMessageA(dialog,&m)){TranslateMessage(&m);DispatchMessage(&m);}
    need(phase==8&&!dialog&&finds==2&&terms==3,50);ExitProcess((UINT)m.wParam);
}
