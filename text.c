/* Original PE32 scoreboard text and metric fixture. */
typedef unsigned U32;
typedef int I32;
typedef I32 (__attribute__((stdcall)) *WNDPROC)(U32,U32,U32,I32);
struct WNDCLASSA { U32 style; WNDPROC proc; I32 cls_extra, wnd_extra;
                   U32 instance, icon, cursor, background; const char *menu, *name; };
struct RECT { I32 l, t, r, b; };
struct PAINTSTRUCT { U32 dc; I32 erase; struct RECT rect; I32 restore, update;
                     unsigned char reserved[32]; };
struct MSG { U32 hwnd, message, wp; I32 lp; U32 time; I32 x, y; U32 lprivate; };
#define API __attribute__((stdcall))
extern U32 API GetModuleHandleA(const char *);
extern U32 API RegisterClassA(const struct WNDCLASSA *);
extern U32 API CreateWindowExA(U32, const char *, const char *, U32, I32, I32,
                              I32, I32, U32,U32,U32,U32);
extern I32 API ShowWindow(U32,I32);
extern I32 API GetMessageA(struct MSG *, U32,U32,U32);
extern I32 API DispatchMessageA(const struct MSG *);
extern U32 API BeginPaint(U32,struct PAINTSTRUCT *);
extern I32 API EndPaint(U32,const struct PAINTSTRUCT *);
extern U32 API CreateCompatibleDC(U32);
extern U32 API CreateCompatibleBitmap(U32,I32,I32);
extern U32 API SelectObject(U32,U32);
extern I32 API DeleteDC(U32);
extern I32 API BitBlt(U32,I32,I32,I32,I32,U32,I32,I32,U32);
extern U32 API CreateSolidBrush(U32);
extern I32 API DeleteObject(U32);
extern I32 API FillRect(U32,const struct RECT*,U32);
extern I32 API GetClientRect(U32,struct RECT*);
extern U32 API GetStockObject(I32);
extern U32 API SetTextColor(U32,U32);
extern U32 API SetBkColor(U32,U32);
extern I32 API SetBkMode(U32,I32);
struct SIZE { I32 cx,cy; };
struct TEXTMETRIC {
 I32 height,ascent,descent,internal,external,average,maxwidth,weight,overhang,aspectx,aspecty;
 unsigned char first,last,defch,breakch,italic,underlined,struckout,pitch,charset;
};
extern I32 API GetTextMetricsA(U32,struct TEXTMETRIC*);
extern I32 API GetTextExtentPoint32A(U32,const char*,I32,struct SIZE*);
extern I32 API GetDeviceCaps(U32,I32);
extern I32 API ExtTextOutA(U32,I32,I32,U32,const struct RECT*,const char*,U32,const I32*);
extern I32 API TextOutA(U32,I32,I32,const char *,I32);
extern I32 API InvalidateRect(U32,const struct RECT *,I32);
extern I32 API DestroyWindow(U32);
extern I32 API DefWindowProcA(U32,U32,U32,I32);
extern void API PostQuitMessage(I32);
extern void API __attribute__((noreturn)) ExitProcess(U32);


#define RGB(r,g,b) ((U32)(r)|((U32)(g)<<8)|((U32)(b)<<16))
#define SRCCOPY 0x00cc0020u
#define TRANSPARENT 1
#define OPAQUE 2
#define ETO_OPAQUE 2
static struct PAINTSTRUCT ps;
static struct MSG msg;
static struct TEXTMETRIC tm;
static struct SIZE sz,other;
static struct RECT client;
static U32 board,blue,changed;
static const struct RECT box={0,0,64,64},score={2,36,62,50},status={2,51,62,64};
static const struct RECT invalid={65,0,66,10},patch={118,56,178,72};
static void __attribute__((noinline)) need(U32 ok,U32 error)
{
    if (!ok) ExitProcess(error);
}
static void __attribute__((noinline)) textmode(U32 dc)
{
    need(GetTextMetricsA(dc,&tm),30);
    if (tm.height!=13 || tm.ascent!=11 || tm.descent!=2 ||
        tm.average!=6 || tm.maxwidth!=6 || (tm.pitch&1)) ExitProcess(31);
    need(GetTextExtentPoint32A(dc,"AB 9",4,&sz),32);
    if (sz.cx!=24 || sz.cy!=13) ExitProcess(33);
    need(GetTextExtentPoint32A(dc,"I W",3,&sz),34);
    if (sz.cx!=18 || sz.cy!=13) ExitProcess(35);
    if (SetTextColor(dc,RGB(255,255,0))!=0 ||
        SetBkColor(dc,RGB(128,0,0))!=RGB(255,255,255)) ExitProcess(36);
    if (SetBkMode(dc,OPAQUE)!=OPAQUE || SetBkMode(dc,3)!=0 ||
        SetTextColor(dc,0xffffffffu)!=0xffffffffu) ExitProcess(37);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    U32 dc,mem,oldbmp,fixed,sys;
    if (m==1) {
        need(GetClientRect(hwnd,&client),20);
        if (client.l||client.t||client.r!=356||client.b!=186) ExitProcess(21);
        return 0;
    }
    if (m==15) {
        dc=BeginPaint(hwnd,&ps);
        need(GetClientRect(hwnd,&client),22);
        if (client.r!=356 || client.b!=186 || GetClientRect(99,&client)) ExitProcess(23);
        if (GetDeviceCaps(dc,8)!=640 || GetDeviceCaps(dc,10)!=480 ||
            GetDeviceCaps(dc,24)!=16 || GetDeviceCaps(dc,12345)) ExitProcess(24);
        sys=GetStockObject(13);fixed=GetStockObject(16);
        need(sys,25);need(fixed,26);
        need(GetTextExtentPoint32A(dc,"II",2,&sz),27);
        need(GetTextExtentPoint32A(dc,"WW",2,&other),28);
        if (other.cx<=sz.cx || other.cy!=sz.cy) ExitProcess(29);
        mem=CreateCompatibleDC(dc);
        need(mem,38);
        if (!board) {
            board=CreateCompatibleBitmap(dc,64,64);
            blue=CreateSolidBrush(RGB(0,0,128));
        }
        need(board,39);need(blue,40);
        oldbmp=SelectObject(mem,board);
        need(oldbmp,41);
        if (SelectObject(mem,fixed)!=sys) ExitProcess(42);
        textmode(mem);
        if (!changed) {
            need(FillRect(mem,&box,blue),43);
            need(TextOutA(mem,4,4,"AB 9",4),44);
            if (SetBkMode(mem,TRANSPARENT)!=OPAQUE) ExitProcess(45);
            need(TextOutA(mem,4,20,"AB 9",4),46);
            need(ExtTextOutA(mem,4,36,ETO_OPAQUE,&score,"SCORE 10",8,0),47);
            need(ExtTextOutA(mem,4,51,ETO_OPAQUE,&status,"READY",5,0),48);
        } else {
            if (SetBkMode(mem,TRANSPARENT)!=OPAQUE) ExitProcess(49);
            need(ExtTextOutA(mem,4,36,ETO_OPAQUE,&score,"SCORE 2",7,0),50);
            need(ExtTextOutA(mem,4,51,ETO_OPAQUE,&status,0,0,0),51);
        }
        if (ExtTextOutA(mem,4,4,ETO_OPAQUE,&invalid,"BAD",3,0) ||
            ExtTextOutA(mem,4,4,4,&box,"BAD",3,0)) ExitProcess(52);
        if (SelectObject(mem,sys)!=fixed) ExitProcess(53);
        /* Screen DC has independent font, colors and background mode. */
        if (SelectObject(dc,fixed)!=sys) ExitProcess(54);
        textmode(dc);
        if (SetTextColor(dc,RGB(255,255,255))!=RGB(255,255,0) ||
            SetBkColor(dc,RGB(0,0,128))!=RGB(128,0,0)) ExitProcess(55);
        need(TextOutA(dc,120,36,"AB 9",4),56);
        need(FillRect(dc,&patch,blue),57);
        if (SetBkMode(dc,TRANSPARENT)!=OPAQUE ||
            SetTextColor(dc,RGB(0,255,255))!=RGB(255,255,255)) ExitProcess(58);
        need(TextOutA(dc,120,56,"AB 9",4),59);
        /* Restore default system font before chrome/help. */
        if (SelectObject(dc,sys)!=fixed ||
            SetTextColor(dc,RGB(0,0,0))!=RGB(0,255,255)) ExitProcess(60);
        need(TextOutA(dc,14,12,"GDI text and client metrics",27),61);
        need(TextOutA(dc,24,106,"Memory bitmap",13),62);
        need(TextOutA(dc,118,76,"Direct DC",9),63);
        need(TextOutA(dc,14,134,"A updates score and erases row",30),64);
        need(TextOutA(dc,14,150,"Esc exits",9),65);
        need(BitBlt(dc,24,36,64,64,mem,0,0,SRCCOPY),66);
        if (SelectObject(mem,oldbmp)!=board || !DeleteDC(mem)) ExitProcess(67);
        EndPaint(hwnd,&ps);
        return 0;
    }
    if (m==0x100) {
        if (wp==27) DestroyWindow(hwnd);
        else if(wp=='A') { changed=1;InvalidateRect(hwnd,0,1); }
        return 0;
    }
    if (m==0x10) { DestroyWindow(hwnd);return 0; }
    if (m==2) {
        if(!DeleteObject(board)||!DeleteObject(blue)) ExitProcess(68);
        PostQuitMessage(0);return 0;
    }
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls={0,wndproc,0,0,0,0,0,6,0,"W32Score"};
void entry(void)
{
    U32 window;
    cls.instance=GetModuleHandleA(0);
    if (!RegisterClassA(&cls)) ExitProcess(10);
    window=CreateWindowExA(0,"W32Score","W32 GDI - Scoreboard",0x00c80000u,
                          120,80,360,210,0,0,cls.instance,0);
    if (!window) ExitProcess(11);
    ShowWindow(window,5);
    while (GetMessageA(&msg,0,0,0)>0) DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
