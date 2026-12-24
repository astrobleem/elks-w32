/* Independently authored bounded owned caption witness. */
#include "win32.h"
#define WM_SETTEXT 0x000cu
#define WM_GETTEXT 0x000du
#define WM_GETTEXTLENGTH 0x000eu
#define EDIT_STYLE 0x508010c4u
#define EDIT_ID 125u
extern BOOL WINAPI SetWindowTextA(HWND,const char*);
extern UINT WINAPI GetWindowTextA(HWND,char*,int);
extern DWORD WINAPI GetLastError(void);
extern LRESULT WINAPI SendMessageA(HWND,UINT,WPARAM,LPARAM);
extern HWND WINAPI GetFocus(void);
extern HANDLE WINAPI LoadIconA(HINSTANCE,const char*);
static HWND owner,child;
static HINSTANCE module;
static unsigned phase,sets,gets,lengths,rejects,aliases,overrides,before_len;
static char got[80],out[80];
static const char longname[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789ABCDEFGHIJKL";
static const char too_long[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789ABCDEFGHIJKLM";
static const char alias[]="ALIAS.TXT - Notepad";
static const char special[]="Override";
static void __attribute__((noinline)) need(int ok,unsigned code){if(!ok)ExitProcess(code);}
static unsigned __attribute__((noinline)) byte_at(const volatile unsigned char *s){return *s;}
static unsigned slen(const char *s)
{
    unsigned i=0;while(byte_at((const unsigned char*)s+i))++i;return i;
}
static void same(const char *a,const char *b,unsigned n,unsigned code)
{
    unsigned i;for(i=0;i<n;++i)need(byte_at((const unsigned char*)a+i)==byte_at((const unsigned char*)b+i),code);
}
static void textcheck(HWND w,const char *s)
{
    unsigned n=slen(s),oldgets=gets;
    got[n+1]='!';need(GetWindowTextA(w,got,sizeof got)==n,10);
    same(got,s,n+1,11);need(got[n+1]=='!',12);
    if(w==owner){
        need(gets==oldgets+1,13);
        need((UINT)SendMessageA(w,WM_GETTEXTLENGTH,0,0)==n,14);
    }else need(gets==oldgets,15);
}
static void stack_set(HWND w,const char *s)
{
    char title[49];unsigned i,n=slen(s);
    for(i=0;i<=n;++i)title[i]=(char)byte_at((const unsigned char*)s+i);
    need(SetWindowTextA(w,title)==1,40);
}
static void truncation(HWND w)
{
    unsigned n=gets;
    got[5]='!';need(GetWindowTextA(w,got,5)==4,16);need(gets==n+1,16);
    same(got,"NOTE",5,17);need(got[5]=='!',17);
    got[1]='!';need(!GetWindowTextA(w,got,1),18);need(!got[0]&&got[1]=='!',18);
    got[0]='!';n=gets;need(!GetWindowTextA(w,got,0),19);
    need(got[0]=='!'&&gets==n,19);
    need(!SendMessageA(w,WM_GETTEXT,0,1),20);need(gets==n+1,20);
}
static void refused(HWND w)
{
    unsigned n=sets,g=gets,l=lengths;
    need(!SetWindowTextA(w,too_long)&&GetLastError()==87,21);
    need(!SetWindowTextA(w,"bad\ncaption")&&GetLastError()==87,22);
    need(!SetWindowTextA(w,(const char*)1)&&GetLastError()==87,23);
    need(!SetWindowTextA((HWND)99,"Not owned"),24);
    need(!SendMessageA(w,WM_SETTEXT,1,(LPARAM)"reject"),25);
    got[0]='!';
    need(!GetWindowTextA(w,got,1025)&&GetLastError()==87,26);
    need(!GetWindowTextA(w,(char*)1,4)&&GetLastError()==87,27);
    need(!GetWindowTextA((HWND)99,got,5),28);
    need(!SendMessageA(w,WM_GETTEXTLENGTH,1,0),29);
    need(got[0]=='!'&&sets==n&&gets==g&&lengths==l,30);
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        owner=w;child=CreateWindowExA(0,"EDIT","Child remains",EDIT_STYLE,12,16,210,80,w,EDIT_ID,module,0);
        need(child,31);return 0;
    }
    if(m==WM_SETTEXT){
        const char *s=(const char*)lp;
        ++sets;need(!wp&&w==owner,32);
        before_len=(unsigned)SendMessageA(w,WM_GETTEXTLENGTH,0,0);
        if(s&&byte_at((const unsigned char*)s)=='R'){++rejects;return 0;}
        if(s&&byte_at((const unsigned char*)s)=='a'){
            ++aliases;need(DefWindowProcA(w,m,0,(LPARAM)alias)==1,33);return 7;
        }
        return DefWindowProcA(w,m,wp,lp);
    }
    if(m==WM_GETTEXT){
        ++gets;need(w==owner,34);
        if(wp==9u){
            unsigned i;char *p=(char*)lp;
            ++overrides;for(i=0;i<9u;++i)p[i]=(char)byte_at((const unsigned char*)special+i);
            return 8;
        }
        return DefWindowProcA(w,m,wp,lp);
    }
    if(m==WM_GETTEXTLENGTH){++lengths;return DefWindowProcA(w,m,wp,lp);}
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        need(d&&PatBlt(d,12,130,80,18,BLACKNESS)&&EndPaint(w,&ps),35);return 0;
    }
    if(m==WM_KEYDOWN){
        if(wp=='A'){
            need(phase==0,41);phase=1;stack_set(w,"NOTE.TXT - Notepad");
            need(sets==2&&before_len==15,42);textcheck(w,"NOTE.TXT - Notepad");
            truncation(w);textcheck(child,"Child remains");return 0;
        }
        if(wp=='B'){
            need(phase==1,43);phase=2;need(!SetWindowTextA(w,"Reject"),44);
            need(rejects==1&&sets==3&&before_len==18,45);textcheck(w,"NOTE.TXT - Notepad");return 0;
        }
        if(wp=='C'){
            need(phase==2,46);phase=3;
            need(SetWindowTextA(w,"alias")==1&&aliases==1&&sets==4,47);
            need(SendMessageA(w,WM_SETTEXT,0,(LPARAM)"alias")==7,48);
            need(aliases==2&&sets==5,49);
            textcheck(w,alias);out[9]='!';
            need(GetWindowTextA(w,out,9)==8&&overrides==1,50);same(out,special,9,51);need(out[9]=='!',51);
            textcheck(w,alias);return 0;
        }
        if(wp=='D'){
            need(phase==3,52);phase=4;need(SetWindowTextA(w,0)==1,53);
            textcheck(w,"");need(SendMessageA(w,WM_SETTEXT,0,(LPARAM)"")==1,54);
            textcheck(w,"");need(sets==7,55);return 0;
        }
        if(wp=='E'){
            need(phase==4,56);phase=5;stack_set(w,longname);
            need(sets==8&&before_len==0,57);textcheck(w,longname);
            refused(w);textcheck(w,longname);return 0;
        }
        if(wp=='F'){
            need(phase==5,58);phase=6;stack_set(w,"FINAL - Notepad");
            need(sets==9&&before_len==48,59);textcheck(w,"FINAL - Notepad");
            textcheck(child,"Child remains");need(GetFocus()==w,60);return 0;
        }
        if(wp==27){need(phase==6&&sets==9&&aliases==2&&rejects==1&&overrides==1,61);need(DestroyWindow(w),62);return 0;}
        ExitProcess(63);
    }
    if(m==WM_DESTROY){need(phase==6,64);PostQuitMessage(0);return 0;}
    return DefWindowProcA(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,
#ifdef CAP_ICON
    0,
#else
    (const char*)1,
#endif
    "CaptionWitness"};
void entry(void)
{
    HWND w;MSG msg;
    cls.hInstance=module=GetModuleHandleA(0);
#ifdef CAP_ICON
    cls.hIcon=LoadIconA(module,(const char*)1);need(cls.hIcon,65);
#endif
    need(RegisterClassA(&cls),36);
    w=CreateWindow("CaptionWitness","Initial caption",WS_CAPTION|WS_SYSMENU,88,74,280,220,0,0,module,0);
    need(w&&w==owner,37);
    stack_set(w,"START - Notepad");need(sets==1&&before_len==15,38);textcheck(w,"START - Notepad");
    ShowWindow(w,5);need(UpdateWindow(w)&&GetFocus()==w,39);
    textcheck(child,"Child remains");
    while(GetMessageA(&msg,0,0,0)>0)DispatchMessageA(&msg);
    need(phase==6,66);ExitProcess(0);
}
