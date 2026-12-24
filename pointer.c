/* Original PE32, queried live guest cursor hotspot on a timer. */
#include "win32.h"
extern BOOL WINAPI GetCursorPos(POINT*);
extern HANDLE WINAPI LoadCursorA(HINSTANCE,const char*);
extern HWND WINAPI GetFocus(void);
extern HWND WINAPI SetFocus(HWND);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
static POINT last;
static unsigned samples,changed,restored,focus_checked;
static HWND edit;static HINSTANCE module;
static const POINT read_only={17,29};
static HBRUSH field,marker,off,on;
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void cannot_query(void)
{
    POINT p={21,37};
    need(!GetCursorPos(&p)&&p.x==21&&p.y==37,21);
}
static void box(HDC d,int l,int t,int r,int b,HBRUSH brush)
{
    RECT q;q.left=l;q.top=t;q.right=r;q.bottom=b;
    need(FillRect(d,&q,brush),22);
}
static void sample(HWND w)
{
    struct { POINT p; DWORD guard; } q;
    q.p.x=-1;q.p.y=-1;q.guard=0x12345678u;
    need(GetCursorPos(&q.p)&&q.guard==0x12345678u,23);
    need(q.p.x>=0&&q.p.x<640&&q.p.y>=0&&q.p.y<480,24);
    ++samples;
    if(samples==1||last.x!=q.p.x||last.y!=q.p.y){
        last=q.p;++changed;InvalidateRect(w,NULL,TRUE);
    }
}
static LRESULT WINAPI proc(HWND w,UINT m,WPARAM wp,LPARAM lp)
{
    if(m==WM_CREATE){
        cannot_query();
        field=CreateSolidBrush(RGB(0,0,168));marker=CreateSolidBrush(RGB(255,87,87));
        off=CreateSolidBrush(RGB(87,87,87));on=CreateSolidBrush(RGB(87,255,255));
        need(field&&marker&&off&&on,25);
        edit=CreateWindowExA(0,"EDIT","Focus",0x508010c4u,180,115,88,30,w,123,module,NULL);need(edit,44);
        return 0;
    }
    if(m==WM_TIMER){if(wp==1)sample(w);return 0;}
    if(m==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps);unsigned i;
        need(d,26);
        need(TextOutA(d,8,4,"Live mouse hotspot",18),27);
        box(d,8,22,168,142,field);
        if(samples){
            /* Plot quarter-size actual screen; also show exact bits of
               x and y, least-significant bit first, for a pixel witness. */
            int x=8+(last.x>>2),y=22+(last.y>>2);
            box(d,x,y,x+1,y+1,marker);
            need(TextOutA(d,180,26,"X",1)&&TextOutA(d,180,75,"Y",1),28);
            for(i=0;i<10;i++){
                int u=196+(int)(i%5u)*10,v=(int)(i/5u)*12;
                box(d,u,25+v,u+9,35+v,(last.x&(1u<<i))?on:off);
                box(d,u,74+v,u+9,84+v,(last.y&(1u<<i))?on:off);
            }
        }
        need(TextOutA(d,8,152,"Move mouse. Esc exits.",22),29);
        box(d,8,180,268,226,field);
        need(EndPaint(w,&ps),30);return 0;
    }
    if(m==WM_KEYDOWN&&wp=='A'){
        POINT child;need(SetFocus(edit)==w&&GetFocus()==edit,45);
        need(GetCursorPos(&child)&&child.x==last.x&&child.y==last.y,46);
        need(SetFocus(w)==edit&&GetFocus()==w,47);++focus_checked;return 0;
    }
    if(m==WM_KEYDOWN&&wp=='M'){
        need(ShowWindow(w,6)&&IsIconic(w),42);cannot_query();
        need(ShowWindow(w,9)&&!IsIconic(w),43);sample(w);++restored;return 0;
    }
    if(m==WM_KEYDOWN&&wp==27){
        need(samples>=4&&changed>=3&&restored==1&&focus_checked==1,31);need(KillTimer(w,1),32);
        need(DestroyWindow(w),33);return 0;
    }
    if(m==WM_DESTROY){
        need(DeleteObject(field)&&DeleteObject(marker)&&DeleteObject(off)&&DeleteObject(on),34);
        PostQuitMessage(0);return 0;
    }
    return DefWindowProc(w,m,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"LivePointer"};
void entry(void)
{
    HWND w;MSG msg;
    cannot_query();cls.hInstance=module=GetModuleHandleA(NULL);
    HANDLE beam=LoadCursorA(NULL,(const char*)32513u);need(beam,40);
    need(RegisterClass(&cls),35);
    w=CreateWindow("LivePointer","Live cursor position",WS_CAPTION|WS_SYSMENU,88,74,280,260,NULL,NULL,cls.hInstance,NULL);
    need(w,36);cannot_query();ShowWindow(w,5);need(SetCursor(beam)!=0,41);
    need(!GetCursorPos(NULL)&&!GetCursorPos((POINT*)1)&&!GetCursorPos((POINT*)&read_only),37);
    need(read_only.x==17&&read_only.y==29,38);
    need(SetTimer(w,1,250,NULL),39);
    while(GetMessage(&msg,NULL,0,0)>0)DispatchMessage(&msg);
    cannot_query();ExitProcess((UINT)msg.wParam);
}
