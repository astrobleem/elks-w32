/* Original PE32 modal Open/Save capability witness. Selection is verified
 * separately from actual legacy read and separate empty output writes. */
#include "win32.h"
#define WM_COMMAND 0x111u
#define WM_INITMENUPOPUP 0x117u
#define F_OPEN 0x8180cu
#define F_SAVE 0x80806u
typedef struct {
    UINT cbSize,style;LRESULT (WINAPI *proc)(HWND,UINT,WPARAM,LPARAM);
    int cbClsExtra,cbWndExtra;HINSTANCE hInstance;HANDLE hIcon,hCursor;
    HBRUSH hbrBackground;const char *menu,*className;HANDLE iconSmall;
} WNDCLASSEX;
typedef struct {
    DWORD size;HWND owner;HINSTANCE instance;const char *filter;char *custom_filter;DWORD custom_max,index;
    char *file;DWORD file_max;char *file_title;DWORD title_max;const char *dir,*title;
    DWORD flags,offsets;const char *extension;LPARAM custom;void *hook;const char *template_name;
    void *reserved;DWORD reserved_word,flags_ex;
} OPENFILENAME;
extern unsigned short WINAPI RegisterClassExA(const WNDCLASSEX*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern BOOL WINAPI GetOpenFileNameA(OPENFILENAME*);
extern BOOL WINAPI GetSaveFileNameA(OPENFILENAME*);
extern DWORD WINAPI CommDlgExtendedError(void);
extern int WINAPI lstrcmpA(const char*,const char*);
extern HWND WINAPI GetLastActivePopup(HWND);
extern int WINAPI _lopen(const char*,int);
extern UINT WINAPI _lread(int,void*,UINT);
extern int WINAPI _lclose(int);
extern int WINAPI _lcreat(const char*,int);
extern UINT WINAPI _lwrite(int,const void*,UINT);
static HINSTANCE module;
static HWND owner;
static OPENFILENAME ofn;
static unsigned phase,owner_commands,completed;
static char name[260],title[16],data[17];
static const char filter[]="Text files\0*.TXT\0Binary files\0*.BIN\0\0";
static const char payload[]="modal save OK\r\n";
static void need(int ok,UINT n){if(!ok)ExitProcess(n);}
static void copy(char *dst,const char *src,unsigned n){unsigned i;for(i=0;i<n;++i)dst[i]=src[i];dst[n]=0;}
static void paint_phase(unsigned n){phase=n;InvalidateRect(owner,NULL,FALSE);need(UpdateWindow(owner),20);}
static void bad(void)
{
    ofn.size=75;need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==1,21);ofn.size=76;
    ofn.owner=(HWND)777;need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==2,22);ofn.owner=owner;
    ofn.flags=0x20;need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==2,23);ofn.flags=F_OPEN;
    ofn.file_max=0;need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==0x3003,24);ofn.file_max=sizeof name;
    ofn.file_title=name;need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==0x3003,25);ofn.file_title=title;
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){owner=w;return 0;}
    if(m==WM_COMMAND){++owner_commands;ExitProcess(60);}
    if(m==WM_INITMENUPOPUP)return 0;
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);HBRUSH b=CreateSolidBrush(RGB(87,255,255));HGDIOBJ old;
        need(d&&b,26);old=SelectObject(d,b);
        need(old&&PatBlt(d,12,130,8*(phase+1),12,PATCOPY)&&SelectObject(d,old)==b&&DeleteObject(b)&&EndPaint(w,&ps),27);return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){need(phase==5&&completed&&!owner_commands,28);DestroyWindow(w);return 0;}
    if(m==WM_DESTROY){need(phase==5&&completed&&!owner_commands,29);PostQuitMessage(0);return 0;}
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASSEX cls={48,0,proc,0,0,0,0,0,6,(const char*)1,"FileDialog",0};
void entry(void)
{
    HWND w;MSG m;int h;
    cls.hInstance=module=GetModuleHandleA(NULL);cls.hCursor=LoadCursorA(0,(const char*)32512);
    need(cls.hCursor&&RegisterClassExA(&cls),30);
    w=CreateWindow("FileDialog","File picker owner",WS_CAPTION|WS_SYSMENU,88,74,280,220,NULL,NULL,module,NULL);
    need(w==owner&&w,31);ShowWindow(w,5);
    ofn.size=76;ofn.owner=w;ofn.instance=(HINSTANCE)0x1234;ofn.filter=filter;ofn.index=1;
    ofn.file=name;ofn.file_max=sizeof name;ofn.file_title=title;ofn.title_max=sizeof title;
    ofn.flags=F_OPEN;ofn.extension="TXT";ofn.custom=0x12345678u;ofn.hook=(void*)0x2222;ofn.template_name=(const char*)0x3333;
    bad();paint_phase(1);
    need(GetOpenFileNameA(&ofn)&&!CommDlgExtendedError()&&GetLastActivePopup(w)==w,32);
    need(!lstrcmpA(name,"NOTE.TXT")&&!lstrcmpA(title,"NOTE.TXT")&&ofn.offsets==0x50000u&&ofn.flags==F_OPEN&&ofn.index==1,33);
    need(ofn.size==76&&ofn.owner==w&&ofn.instance==(HINSTANCE)0x1234&&ofn.filter==filter&&ofn.file==name&&
         ofn.file_max==sizeof name&&ofn.file_title==title&&ofn.title_max==sizeof title&&(DWORD)ofn.custom==0x12345678u&&
         ofn.hook==(void*)0x2222&&ofn.template_name==(const char*)0x3333,34);
    h=_lopen(name,0);need(h!=-1&&_lread(h,data,16)==16&&!lstrcmpA(data,"0123456789ABCDEF")&&!_lclose(h),35);
    copy(name,"KEEP",4);copy(title,"UNCHANGED",9);ofn.index=2;ofn.offsets=0x11223344u;
    paint_phase(2);
    need(!GetOpenFileNameA(&ofn)&&!CommDlgExtendedError()&&!owner_commands,36);
    need(!lstrcmpA(name,"KEEP")&&!lstrcmpA(title,"UNCHANGED")&&ofn.index==2&&ofn.offsets==0x11223344u,37);
    *(DWORD*)name=0;ofn.file_max=2;ofn.index=1;paint_phase(3);
    need(!GetOpenFileNameA(&ofn)&&CommDlgExtendedError()==0x3003&&*(DWORD*)name==9&&!lstrcmpA(title,"UNCHANGED")&&ofn.offsets==0x11223344u,38);
    ofn.size=88;ofn.file_max=sizeof name;ofn.flags=F_SAVE;ofn.index=1;ofn.offsets=0;
    copy(name,"WRONG.TXT",9);paint_phase(4);
    need(GetSaveFileNameA(&ofn)&&!CommDlgExtendedError()&&!lstrcmpA(name,"OUT.TXT")&&!lstrcmpA(title,"OUT.TXT")&&ofn.offsets==0x40000u&&ofn.flags==F_SAVE,39);
    h=_lcreat(name,0);need(h!=-1&&_lwrite(h,payload,15)==15&&!_lclose(h),40);
    need(_lcreat(name,0)==-1&&!GetSaveFileNameA(&ofn)&&CommDlgExtendedError()==2,41);
    completed=1;paint_phase(5);
    while(GetMessage(&m,NULL,0,0)>0){TranslateMessage(&m);DispatchMessage(&m);}
    need(!owner_commands&&phase==5&&completed,42);ExitProcess((UINT)m.wParam);
}
