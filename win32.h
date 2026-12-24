#ifndef W32_GUEST_ABI_H
#define W32_GUEST_ABI_H
/* Minimal documented i386 Win32 C ABI spellings required by this source.
 * No Windows proprietary headers or runtime copied. */
typedef unsigned int UINT, DWORD, WPARAM, HANDLE, HWND, HDC, HGDIOBJ,
                     HBRUSH, HBITMAP, HPEN, HFONT, HINSTANCE, COLORREF;
typedef long LONG, LPARAM, LRESULT;
typedef int BOOL;
typedef char *LPSTR;
#define NULL 0
#define TRUE 1
#define FALSE 0
#define FAR
#define PASCAL __attribute__((stdcall))
#define WINAPI PASCAL
#define RGB(r,g,b) ((COLORREF)((unsigned)(r)|((unsigned)(g)<<8)|((unsigned)(b)<<16)))
#define LOWORD(v) ((unsigned)(v)&65535u)
#define HIWORD(v) ((unsigned)(v)>>16)
typedef struct { LONG x,y; } POINT;
typedef struct { LONG left,top,right,bottom; } RECT;
typedef LRESULT (WINAPI *WNDPROC)(HWND,UINT,WPARAM,LPARAM);
typedef struct {
    UINT style; WNDPROC lpfnWndProc; int cbClsExtra,cbWndExtra;
    HINSTANCE hInstance; HANDLE hIcon,hCursor; HBRUSH hbrBackground;
    const char *lpszMenuName,*lpszClassName;
} WNDCLASS;
typedef struct {
    HDC hdc; BOOL fErase; RECT rcPaint; BOOL fRestore,fIncUpdate;
    unsigned char rgbReserved[32];
} PAINTSTRUCT;
typedef struct {
    HWND hwnd; UINT message; WPARAM wParam; LPARAM lParam;
    DWORD time; POINT pt; DWORD lPrivate;
} MSG;
typedef struct {
    LONG tmHeight,tmAscent,tmDescent,tmInternalLeading,tmExternalLeading,
         tmAveCharWidth,tmMaxCharWidth,tmWeight,tmOverhang,
         tmDigitizedAspectX,tmDigitizedAspectY;
    unsigned char tmFirstChar,tmLastChar,tmDefaultChar,tmBreakChar,
                  tmItalic,tmUnderlined,tmStruckOut,tmPitchAndFamily,tmCharSet;
} TEXTMETRIC;
#define WM_CREATE 1u
#define WM_DESTROY 2u
#define WM_SIZE 5u
#define WM_KILLFOCUS 8u
#define WM_PAINT 15u
#define WM_CLOSE 16u
#define WM_ERASEBKGND 20u
#define WM_SETCURSOR 32u
#define WM_KEYDOWN 0x100u
#define WM_KEYUP 0x101u
#define WM_TIMER 0x113u
#define HTCLIENT 1
#define VK_SPACE 32
#define WS_OVERLAPPED 0u
#define WS_CAPTION 0x00c00000u
#define WS_SYSMENU 0x00080000u
#define WS_MINIMIZEBOX 0x00020000u
#define WS_MAXIMIZEBOX 0x00010000u
#define HORZRES 8
#define VERTRES 10
#define NUMCOLORS 24
#define SM_CXSCREEN 0
#define SM_CYSCREEN 1
#define SM_CYCAPTION 4
#define WHITE_BRUSH 0
#define BLACK_BRUSH 4
#define NULL_BRUSH 5
#define WHITE_PEN 6
#define BLACK_PEN 7
#define NULL_PEN 8
#define SYSTEM_FIXED_FONT 16
#define PS_SOLID 0
#define R2_NOT 6
#define R2_COPYPEN 13
#define ETO_OPAQUE 2u
#define BLACKNESS 0x00000042u
#define WHITENESS 0x00ff0062u
#define PATCOPY 0x00f00021u
#define DSTINVERT 0x00550009u
#define SRCCOPY 0x00cc0020u
#define SRCINVERT 0x00660046u
#define SRCAND 0x008800c6u
#define SRCPAINT 0x00ee0086u
extern HINSTANCE WINAPI GetModuleHandleA(const char *);
extern void WINAPI __attribute__((noreturn)) ExitProcess(UINT);
extern HDC WINAPI BeginPaint(HWND,PAINTSTRUCT*);
extern BOOL WINAPI EndPaint(HWND,const PAINTSTRUCT*);
extern BOOL WINAPI BitBlt(HDC,int,int,int,int,HDC,int,int,DWORD);
extern HBITMAP WINAPI CreateBitmap(int,int,UINT,UINT,const void*);
extern HBITMAP WINAPI CreateCompatibleBitmap(HDC,int,int);
extern HDC WINAPI CreateCompatibleDC(HDC);
extern HPEN WINAPI CreatePen(int,int,COLORREF);
extern HBRUSH WINAPI CreateSolidBrush(COLORREF);
extern HWND WINAPI CreateWindowExA(DWORD,const char*,const char*,DWORD,int,int,int,int,HWND,HANDLE,HINSTANCE,void*);
#define CreateWindow(cls,title,style,x,y,w,h,parent,menu,instance,param) \
    CreateWindowExA(0,cls,title,style,x,y,w,h,parent,menu,instance,param)
extern LONG WINAPI DefWindowProcA(HWND,UINT,WPARAM,LPARAM);
#define DefWindowProc DefWindowProcA
extern BOOL WINAPI DeleteDC(HDC);
extern BOOL WINAPI DeleteObject(HGDIOBJ);
extern LONG WINAPI DispatchMessageA(const MSG*);
#define DispatchMessage DispatchMessageA
extern BOOL WINAPI Ellipse(HDC,int,int,int,int);
extern BOOL WINAPI ExtTextOutA(HDC,int,int,UINT,const RECT*,const char*,UINT,const int*);
#define ExtTextOut ExtTextOutA
extern int WINAPI FillRect(HDC,const RECT*,HBRUSH);
extern HDC WINAPI GetDC(HWND);
extern int WINAPI GetDeviceCaps(HDC,int);
extern int WINAPI GetMessageA(MSG*,HWND,UINT,UINT);
#define GetMessage GetMessageA
extern HGDIOBJ WINAPI GetStockObject(int);
extern int WINAPI GetSystemMetrics(int);
extern BOOL WINAPI GetTextMetricsA(HDC,TEXTMETRIC*);
#define GetTextMetrics GetTextMetricsA
extern BOOL WINAPI InvalidateRect(HWND,const RECT*,BOOL);
extern BOOL WINAPI IsIconic(HWND);
extern BOOL WINAPI KillTimer(HWND,UINT);
extern BOOL WINAPI LineTo(HDC,int,int);
extern BOOL WINAPI MoveToEx(HDC,int,int,POINT*);
#define MoveTo(d,x,y) MoveToEx(d,x,y,NULL)
extern BOOL WINAPI PatBlt(HDC,int,int,int,int,DWORD);
extern BOOL WINAPI Polygon(HDC,const POINT*,int);
extern void WINAPI PostQuitMessage(int);
extern BOOL WINAPI Rectangle(HDC,int,int,int,int);
extern unsigned short WINAPI RegisterClassA(const WNDCLASS*);
#define RegisterClass RegisterClassA
extern int WINAPI ReleaseDC(HWND,HDC);
extern HGDIOBJ WINAPI SelectObject(HDC,HGDIOBJ);
extern COLORREF WINAPI SetBkColor(HDC,COLORREF);
extern HANDLE WINAPI SetCursor(HANDLE);
extern COLORREF WINAPI SetPixel(HDC,int,int,COLORREF);
extern int WINAPI SetROP2(HDC,int);
extern COLORREF WINAPI SetTextColor(HDC,COLORREF);
extern UINT WINAPI SetTimer(HWND,UINT,UINT,void*);
extern BOOL WINAPI ShowWindow(HWND,int);
extern BOOL WINAPI TranslateMessage(const MSG*);
extern BOOL WINAPI UpdateWindow(HWND);
extern BOOL WINAPI GetClientRect(HWND,RECT*);
extern BOOL WINAPI DestroyWindow(HWND);
extern int WINAPI lstrlenA(const char*);
extern char* WINAPI lstrcpyA(char*,const char*);
extern int WINAPI lstrcmpA(const char*,const char*);
#define lstrlen lstrlenA
#define lstrcpy lstrcpyA
#define lstrcmp lstrcmpA
extern int wsprintfA(char*,const char*,...); /* documented cdecl varargs */
#define wsprintf wsprintfA
#endif
