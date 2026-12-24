/* Original PE32: actual logical raster beside an independently positioned
 * MM_TEXT reference, plus reflected coordinates and independent memory DC. */
#include "win32.h"
extern int WINAPI SetMapMode(HDC,int);
extern BOOL WINAPI SetWindowExtEx(HDC,int,int,POINT*);
extern BOOL WINAPI SetViewportExtEx(HDC,int,int,POINT*);
extern BOOL WINAPI LPtoDP(HDC,POINT*,int);
extern BOOL WINAPI TextOutA(HDC,int,int,const char*,int);
extern BOOL WINAPI GetTextExtentPoint32A(HDC,const char*,int,POINT*);
#define MM_TEXT 1
#define MM_ANISOTROPIC 8
#define CLR_INVALID 0xffffffffu
#define RED RGB(255,87,87)
#define CYAN RGB(87,255,255)
#define GREEN RGB(87,255,87)
#define GOLD RGB(255,255,87)
#define MAGENTA RGB(255,87,255)
#define BLUE RGB(0,0,168)
static unsigned painted;
static COLORREF mapped_pixel;
static HBRUSH red,green,gold,magenta,blue;
static HPEN cyan,wide;
static HGDIOBJ nullpen,blackpen;
static POINT points[4],old,logical;
static void need(int b,UINT code){if(!b)ExitProcess(code);}
static void point(POINT *p,LONG x,LONG y){p->x=x;p->y=y;}
static void checkpt(const POINT *p,LONG x,LONG y,UINT code){need(p->x==x&&p->y==y,code);}
static void box(HDC d,int l,int t,int r,int b,HBRUSH brush)
{
    RECT q;q.left=l;q.top=t;q.right=r;q.bottom=b;need(FillRect(d,&q,brush),20);
}
/* Same shapes expressed in original logical units on the left and exact
 * expected device positions (plus independent offset) on the right. */
static void shapes(HDC d,int sx,int sy,int off)
{
    HGDIOBJ p,q;COLORREF actual;
    box(d,off+4*sx,4*sy,off+14*sx,10*sy,red);
    p=SelectObject(d,cyan);need(p==blackpen,21);
    need(MoveToEx(d,off+4*sx,12*sy,&old),22);checkpt(&old,0,0,23);
    need(LineTo(d,off+14*sx,12*sy),24);
    need(MoveToEx(d,off+14*sx,12*sy,&old),25);checkpt(&old,off+14*sx,12*sy,26);
    need(LineTo(d,off+14*sx,18*sy),27);
    need(SelectObject(d,nullpen)==cyan,28);
    q=SelectObject(d,green);need(q!=0,29);
    need(Rectangle(d,off+18*sx,4*sy,off+28*sx,10*sy),30);
    need(SelectObject(d,gold)==green,31);
    need(Ellipse(d,off+32*sx,4*sy,off+42*sx,10*sy),32);
    need(SelectObject(d,magenta)==gold,33);
    point(&points[0],off+18*sx,12*sy);point(&points[1],off+28*sx,12*sy);point(&points[2],off+23*sx,18*sy);
    need(Polygon(d,points,3),34);
    need(SelectObject(d,blue)==magenta,35);
    need(PatBlt(d,off+4*sx,20*sy,10*sx,4*sy,PATCOPY),36);
    actual=SetPixel(d,off+15*sx,20*sy,RED);need(actual!=CLR_INVALID,37);
    if(!off)mapped_pixel=actual;else need(actual==mapped_pixel,37);
    need(SelectObject(d,q)==blue&&SelectObject(d,p)==nullpen,38);
    need(MoveToEx(d,0,0,0),39);
}
static void verify_scaled(HDC d)
{
    point(&points[0],5,7);point(&points[1],-5,7);point(&points[2],1,1);point(&points[3],60,30);
    need(LPtoDP(d,points,4),40);
    checkpt(&points[0],10,21,41);checkpt(&points[1],-10,21,42);
    checkpt(&points[2],2,3,43);checkpt(&points[3],120,90,44);
}
static LRESULT WINAPI proc(HWND w,UINT msg,WPARAM wp,LPARAM lp)
{
    if(msg==WM_PAINT){
        PAINTSTRUCT ps;HDC d=BeginPaint(w,&ps),mem;HBITMAP bitmap;HGDIOBJ oldbmp;
        need(d,45);
        /* DC starts as identity on every acquisition, even though the
           previous paint deliberately left a nonidentity mapping. */
        need(SetMapMode(d,MM_TEXT)==MM_TEXT,46);
        need(SetMapMode(d,7)==0,47);
        need(SetWindowExtEx(d,0,0,&old),48);checkpt(&old,1,1,49);
        red=CreateSolidBrush(RED);green=CreateSolidBrush(GREEN);gold=CreateSolidBrush(GOLD);
        magenta=CreateSolidBrush(MAGENTA);blue=CreateSolidBrush(BLUE);
        cyan=CreatePen(0,0,CYAN);wide=CreatePen(0,1,RED);
        need(red!=0,50);need(green!=0,50);need(gold!=0,50);need(magenta!=0,50);need(blue!=0,50);
        need(cyan!=0,51);need(wide!=0,51);
        nullpen=GetStockObject(NULL_PEN);blackpen=GetStockObject(BLACK_PEN);
        need(SetMapMode(d,MM_ANISOTROPIC)==MM_TEXT,52);
        need(SetWindowExtEx(d,2,3,&old),53);checkpt(&old,1,1,54);
        need(SetViewportExtEx(d,4,9,&old),55);checkpt(&old,1,1,56);
        verify_scaled(d);
        point(&old,123,456);
        need(!SetWindowExtEx(d,0,3,&old),57);checkpt(&old,123,456,58);
        need(!SetViewportExtEx(d,32768,9,&old),59);checkpt(&old,123,456,60);
        verify_scaled(d);
        point(&points[0],7,3);point(&points[1],0x7fffffff,1);
        need(!LPtoDP(d,points,2),61);checkpt(&points[0],7,3,62);checkpt(&points[1],0x7fffffff,1,63);
        need(!LPtoDP(d,points,33)&&!LPtoDP(d,points,0),64);
        need(!TextOutA(d,4,4,"Unsupported mapped text",23),65);
        point(&old,17,19);need(!GetTextExtentPoint32A(d,"A",1,&old),66);checkpt(&old,17,19,67);
        need(SelectObject(d,wide)==blackpen,68);
        need(MoveToEx(d,5,5,0),69);
        need(!LineTo(d,6,6),70);
        need(MoveToEx(d,0,0,&old),71);checkpt(&old,5,5,72);
        need(SelectObject(d,blackpen)==wide,73);
        need(!Rectangle(d,120,120,130,130)&&SetPixel(d,120,120,RED)==CLR_INVALID,74);
        shapes(d,1,1,0);
        /* Reflection: negative logical coordinates map into the owned
           positive device rectangle, with normalized device endpoints. */
        need(SetViewportExtEx(d,-4,-9,&old),75);checkpt(&old,4,9,76);
        point(&logical,-7,-25);need(LPtoDP(d,&logical,1),77);checkpt(&logical,14,75,78);
        box(d,-14,-28,-4,-24,magenta);
        need(SelectObject(d,cyan)==blackpen,79);
        need(MoveToEx(d,-4,-30,0)&&LineTo(d,-14,-30),80);
        need(SelectObject(d,blackpen)==cyan,81);
        need(SetMapMode(d,MM_TEXT)==MM_ANISOTROPIC,82);
        need(SetViewportExtEx(d,48,64,&old),83);checkpt(&old,1,1,84);
        point(&logical,-4,5);need(LPtoDP(d,&logical,1),85);checkpt(&logical,-4,5,86);
        need(MoveToEx(d,0,0,0),87);
        shapes(d,2,3,108);
        box(d,116,72,136,84,magenta);
        need(SelectObject(d,cyan)==blackpen,88);
        need(MoveToEx(d,116,90,0)&&LineTo(d,136,90),89);
        need(SelectObject(d,blackpen)==cyan,90);
        /* Independent bitmap DC; identity-only BitBlt refuses an implicit
           stretch, but the earlier scaled fill is actual bitmap content. */
        mem=CreateCompatibleDC(d);need(mem!=0,91);
        bitmap=CreateCompatibleBitmap(d,32,24);need(bitmap!=0,92);
        oldbmp=SelectObject(mem,bitmap);need(oldbmp!=0,93);
        box(mem,0,0,32,24,GetStockObject(WHITE_BRUSH));
        need(SetMapMode(mem,MM_ANISOTROPIC)==MM_TEXT,94);
        need(SetWindowExtEx(mem,2,2,0)&&SetViewportExtEx(mem,4,4,0),95);
        box(mem,2,2,8,6,green);
        point(&logical,4,5);need(LPtoDP(d,&logical,1),96);checkpt(&logical,4,5,97);
        need(!BitBlt(d,8,96,32,24,mem,0,0,SRCCOPY),98);
        need(SetMapMode(mem,MM_TEXT)==MM_ANISOTROPIC,99);
        need(BitBlt(d,8,96,32,24,mem,0,0,SRCCOPY),100);
        box(d,116,96,148,120,GetStockObject(WHITE_BRUSH));
        box(d,120,100,132,108,green);
        need(SelectObject(mem,oldbmp)==bitmap&&DeleteObject(bitmap)&&DeleteDC(mem),101);
        need(DeleteObject(red)&&DeleteObject(green)&&DeleteObject(gold)&&DeleteObject(magenta)&&DeleteObject(blue),102);
        need(DeleteObject(cyan)&&DeleteObject(wide),103);
        need(SetMapMode(d,MM_ANISOTROPIC)==MM_TEXT&&SetViewportExtEx(d,3,4,0),104);
        ++painted;need(EndPaint(w,&ps),105);return 0;
    }
    if(msg==WM_KEYDOWN&&wp=='A'){InvalidateRect(w,NULL,TRUE);return 0;}
    if(msg==WM_KEYDOWN&&wp==27){need(painted>=2,106);DestroyWindow(w);return 0;}
    if(msg==WM_DESTROY){PostQuitMessage(0);return 0;}
    return DefWindowProc(w,msg,wp,lp);
}
static WNDCLASS cls={0,proc,0,0,0,0,0,6,0,"LogicalMap"};
void entry(void)
{
    HWND w;MSG m;cls.hInstance=GetModuleHandleA(NULL);
    need(RegisterClass(&cls),107);
    w=CreateWindow("LogicalMap","Logical map and device reference",WS_CAPTION|WS_SYSMENU,88,74,240,180,NULL,NULL,cls.hInstance,NULL);
    need(w,108);ShowWindow(w,5);
    while(GetMessage(&m,NULL,0,0)>0)DispatchMessage(&m);
    ExitProcess((UINT)m.wParam);
}
