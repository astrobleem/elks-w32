/* Original PE32 witness: real drag from an explicit file tile, with
 * cancel, registration lifecycle, bounded ANSI queries and exact reads. */
#include "win32.h"
extern void WINAPI DragAcceptFiles(HWND,BOOL);
extern UINT WINAPI DragQueryFileA(HANDLE,UINT,char*,UINT);
extern void WINAPI DragFinish(HANDLE);
extern int WINAPI _lopen(const char*,int);
extern UINT WINAPI _lread(int,void*,UINT);
extern int WINAPI _lclose(int);
extern DWORD WINAPI GetLastError(void);
extern void WINAPI SetLastError(DWORD);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
static unsigned stage,drops;
static HANDLE olddrop;
static HBRUSH colors[4];
static const RECT phase={14,40,238,86};
static const char want[]="NOTE.TXT";
static const char digits[]="0123456789ABCDEF";
static const char ending[]="\r\nEND\r\n";
static unsigned char buf[513];
static char name[16],shortname[6];
static const char bad[]="BAD";
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static unsigned __attribute__((noinline)) readbyte(const volatile unsigned char *p){return *p;}
static void verify_drop(HANDLE h)
{
    int f;unsigned i;
    need(h&&h!=olddrop,40);
    need(!DragQueryFileA((HANDLE)0x64000001,0xffffffffu,0,0)&&
         !DragQueryFileA((HANDLE)0x65000001,0xffffffffu,0,0)&&
         !DragQueryFileA(olddrop,0xffffffffu,0,0),39);
    need(DragQueryFileA(h,0xffffffffu,0,0)==1,41);
    need(DragQueryFileA(h,1,name,sizeof name)==0,42);
    need(DragQueryFileA(h,0,0,0)==8,43);
    ((volatile char*)shortname)[4]='!';((volatile char*)shortname)[5]='?';
    need(DragQueryFileA(h,0,shortname,4)==3,44);
    need(shortname[0]=='N'&&shortname[1]=='O'&&shortname[2]=='T'&&!shortname[3]&&shortname[4]=='!'&&shortname[5]=='?',45);
    need(DragQueryFileA(h,0,(char *)1,9)==0,46);
    need(DragQueryFileA(h,0,(char *)bad,9)==0,47);
    need(DragQueryFileA(h,0,name,0)==0,48);
    name[9]='!';
    need(DragQueryFileA(h,0,name,sizeof name)==8,49);
    for(i=0;i<9;i++)need(readbyte((const unsigned char*)name+i)==readbyte((const unsigned char*)want+i),50);
    need(name[9]=='!',51);
    f=_lopen(name,0);need(f>0,52);
    need(_lread(f,buf,512)==512,53);
    for(i=0;i<512;i++)need(readbyte(buf+i)==readbyte((const unsigned char*)digits+(i&15u)),54);
    need(_lread(f,buf,24)==23,55);
    for(i=0;i<16;i++)need(readbyte(buf+i)==readbyte((const unsigned char*)digits+i),56);
    for(i=0;i<7;i++)need(readbyte(buf+16+i)==readbyte((const unsigned char*)ending+i),57);
    need(_lread(f,buf,1)==0&&_lclose(f)==0,58);
    need(_lopen("OTHER.TXT",0)==-1&&GetLastError()==5,59);
    DragFinish(h);DragFinish(h);
    need(DragQueryFileA(h,0xffffffffu,0,0)==0,60);
    olddrop=h;
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
#ifdef BOX_OWNER
    if(m==0x0112u&&(wp==0xf030u||wp==0xf120u))ExitProcess(90);
#endif
    if(m==WM_CREATE){
        colors[0]=CreateSolidBrush(RGB(87,255,255));
        colors[1]=CreateSolidBrush(RGB(255,87,255));
        colors[2]=CreateSolidBrush(RGB(87,255,87));
        colors[3]=CreateSolidBrush(RGB(255,255,87));
        need(colors[0]&&colors[1]&&colors[2]&&colors[3],61);
        SetLastError(0);DragAcceptFiles((HWND)0x10001,TRUE);
        need(GetLastError()==1400,62);
        need(!DragQueryFileA((HANDLE)0x66000001,0xffffffffu,0,0),63);
        DragAcceptFiles(w,TRUE);return 0;
    }
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);
        need(d&&TextOutA(d,14,9,"Drop the authorized file here",29),64);
        need(FillRect(d,&phase,colors[stage])&&EndPaint(w,&ps),65);return 0;
    }
    if(m==0x0233u){
#ifdef NO_CAP
        ExitProcess(89);
#else
        need(lp==0&&(stage==1||stage==2)&&drops<2,66);
        verify_drop((HANDLE)wp);
        ++drops;
        if(drops==1){stage=2;DragAcceptFiles(w,FALSE);}
        else{stage=3;DragAcceptFiles(w,FALSE);}
        need(InvalidateRect(w,NULL,TRUE),67);return 0;
#endif
    }
    if(m==WM_KEYDOWN&&wp=='C'){
        need(!stage&&!drops,68);stage=1;need(InvalidateRect(w,NULL,TRUE),69);return 0;
    }
    if(m==WM_KEYDOWN&&wp=='R'){
        need(stage==2&&drops==1,70);DragAcceptFiles(w,TRUE);return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){
#ifdef NO_CAP
        need(stage==1&&!drops,71);
#else
        need(stage==3&&drops==2,71);
#endif
        need(DestroyWindow(w),72);return 0;
    }
    if(m==WM_DESTROY){
        unsigned i;
        DragAcceptFiles(w,FALSE);
        for(i=0;i<4;i++)need(DeleteObject(colors[i]),73);
        PostQuitMessage(0);return 0;
    }
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"DropWitness"};
void entry(void)
{
    HWND w;MSG msg;cls.hInstance=GetModuleHandleA(NULL);need(RegisterClass(&cls),74);
    w=CreateWindow("DropWitness","Delegated file drop",WS_CAPTION|WS_SYSMENU
#ifdef BOX_OWNER
                   |WS_MAXIMIZEBOX
#endif
                   ,88,74,320,170,NULL,NULL,cls.hInstance,NULL);
    need(w,75);ShowWindow(w,5);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    ExitProcess((UINT)msg.wParam);
}
