/* Original PE32 offscreen GDI fixture: a persistent sprite and source crop. */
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
extern I32 API TextOutA(U32,I32,I32,const char *,I32);
extern I32 API InvalidateRect(U32,const struct RECT *,I32);
extern I32 API DestroyWindow(U32);
extern I32 API DefWindowProcA(U32,U32,U32,I32);
extern void API PostQuitMessage(I32);
extern void API __attribute__((noreturn)) ExitProcess(U32);


#define RGB(r,g,b) ((U32)(r)|((U32)(g)<<8)|((U32)(b)<<16))
#define SRCCOPY 0x00cc0020u
static struct PAINTSTRUCT ps;
static struct MSG msg;
static U32 sprite,changed,swatch[5];
static void __attribute__((noinline))
box(U32 dc,I32 l,I32 t,I32 r,I32 b,U32 brush)
{
    struct RECT rc;
    rc.l=l; rc.t=t; rc.r=r; rc.b=b;
    if (!FillRect(dc,&rc,brush)) ExitProcess(24);
}
static I32 API wndproc(U32 hwnd,U32 m,U32 wp,I32 lp)
{
    U32 dc,mem,old;
    if (m==1) {
        swatch[0]=CreateSolidBrush(RGB(0,0,128));
        swatch[1]=CreateSolidBrush(RGB(0,255,255));
        swatch[2]=CreateSolidBrush(RGB(255,255,0));
        swatch[3]=CreateSolidBrush(RGB(255,0,255));
        swatch[4]=CreateSolidBrush(RGB(255,255,255));
        if (!swatch[0] || !swatch[1] || !swatch[2] || !swatch[3] || !swatch[4]) return -1;
        return 0;
    }
    if (m==15) {
        dc=BeginPaint(hwnd,&ps);
        mem=CreateCompatibleDC(dc);
        if (!mem) ExitProcess(20);
        if (!sprite) {
            /* Bounded failure path must not allocate an oversized bitmap. */
            if (CreateCompatibleBitmap(dc,65,48)) ExitProcess(21);
            sprite=CreateCompatibleBitmap(dc,64,48);
            if (!sprite) ExitProcess(22);
            old=SelectObject(mem,sprite);
            if (!old || DeleteObject(sprite)) ExitProcess(23);
            /* Draw only into the memory DC. Pixel motif is built by actual
             * GDI calls and stored in its selected color bitmap. */
            box(mem,0,0,64,48,swatch[0]);
            box(mem,0,0,64,3,swatch[1]);
            box(mem,0,45,64,48,swatch[1]);
            box(mem,0,0,3,48,swatch[1]);
            box(mem,61,0,64,48,swatch[1]);
            box(mem,16,12,48,36,swatch[3]);
            box(mem,24,8,40,40,swatch[3]);
            box(mem,8,8,14,14,swatch[4]);
            box(mem,50,34,56,40,swatch[4]);
        } else old=SelectObject(mem,sprite);
        if (!old) ExitProcess(25);
        /* User input changes only a subrect of the existing bitmap. */
        box(mem,26,18,38,30,changed?swatch[4]:swatch[2]);
        /* These rejected transfers must not affect any destination pixel. */
        if (BitBlt(dc,100,40,64,48,mem,1,0,SRCCOPY)) ExitProcess(26);
        if (BitBlt(dc,100,40,8,8,mem,0,0,0x00660046u)) ExitProcess(27);
        if (!BitBlt(dc,28,36,64,48,mem,0,0,SRCCOPY)) ExitProcess(28);
        if (!BitBlt(dc,190,40,32,24,mem,16,12,SRCCOPY)) ExitProcess(29);
        if (SelectObject(mem,old)!=sprite || !DeleteDC(mem)) ExitProcess(30);
        TextOutA(dc,16,12,"GDI memory bitmap",17);
        TextOutA(dc,28,90,"64 x 48",7);
        TextOutA(dc,172,90,"32 x 24 crop",12);
        TextOutA(dc,16,120,"A updates sprite; Esc exits",27);
        EndPaint(hwnd,&ps);
        return 0;
    }
    if (m==0x100) {
        if (wp==27) DestroyWindow(hwnd);
        else if (wp=='A') {
            changed=1;
            InvalidateRect(hwnd,0,1);
        }
        return 0;
    }
    if (m==0x10) { DestroyWindow(hwnd); return 0; }
    if (m==2) {
        if (!DeleteObject(sprite) || DeleteObject(sprite)) ExitProcess(31);
        if (!DeleteObject(swatch[0]) || !DeleteObject(swatch[1]) ||
            !DeleteObject(swatch[2]) || !DeleteObject(swatch[3]) ||
            !DeleteObject(swatch[4])) ExitProcess(32);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcA(hwnd,m,wp,lp);
}
static struct WNDCLASSA cls={0,wndproc,0,0,0,0,0,6,0,"W32Blit"};
void entry(void)
{
    U32 window;
    cls.instance=GetModuleHandleA(0);
    if (!RegisterClassA(&cls)) ExitProcess(10);
    window=CreateWindowExA(0,"W32Blit","W32 GDI - BitBlt",0x00c80000u,
                          120,80,320,190,0,0,cls.instance,0);
    if (!window) ExitProcess(11);
    ShowWindow(window,5);
    while (GetMessageA(&msg,0,0,0)>0) DispatchMessageA(&msg);
    ExitProcess(msg.wp);
}
