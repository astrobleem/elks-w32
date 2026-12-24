/* Original logical GDI mapping witness imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl RegisterClassA
RegisterClassA:
    jmp *iat_RegisterClassA
.globl CreateWindowExA
CreateWindowExA:
    jmp *iat_CreateWindowExA
.globl ShowWindow
ShowWindow:
    jmp *iat_ShowWindow
.globl GetMessageA
GetMessageA:
    jmp *iat_GetMessageA
.globl DispatchMessageA
DispatchMessageA:
    jmp *iat_DispatchMessageA
.globl BeginPaint
BeginPaint:
    jmp *iat_BeginPaint
.globl EndPaint
EndPaint:
    jmp *iat_EndPaint
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl DestroyWindow
DestroyWindow:
    jmp *iat_DestroyWindow
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl InvalidateRect
InvalidateRect:
    jmp *iat_InvalidateRect
.globl FillRect
FillRect:
    jmp *iat_FillRect
.globl SetMapMode
SetMapMode:
    jmp *iat_SetMapMode
.globl SetWindowExtEx
SetWindowExtEx:
    jmp *iat_SetWindowExtEx
.globl SetViewportExtEx
SetViewportExtEx:
    jmp *iat_SetViewportExtEx
.globl LPtoDP
LPtoDP:
    jmp *iat_LPtoDP
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl CreatePen
CreatePen:
    jmp *iat_CreatePen
.globl SelectObject
SelectObject:
    jmp *iat_SelectObject
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl GetStockObject
GetStockObject:
    jmp *iat_GetStockObject
.globl MoveToEx
MoveToEx:
    jmp *iat_MoveToEx
.globl LineTo
LineTo:
    jmp *iat_LineTo
.globl Rectangle
Rectangle:
    jmp *iat_Rectangle
.globl Ellipse
Ellipse:
    jmp *iat_Ellipse
.globl Polygon
Polygon:
    jmp *iat_Polygon
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl SetPixel
SetPixel:
    jmp *iat_SetPixel
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
.globl GetTextExtentPoint32A
GetTextExtentPoint32A:
    jmp *iat_GetTextExtentPoint32A
.globl CreateCompatibleDC
CreateCompatibleDC:
    jmp *iat_CreateCompatibleDC
.globl CreateCompatibleBitmap
CreateCompatibleBitmap:
    jmp *iat_CreateCompatibleBitmap
.globl DeleteDC
DeleteDC:
    jmp *iat_DeleteDC
.globl BitBlt
BitBlt:
    jmp *iat_BitBlt
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetModuleHandleA-0x400000
    .long 0
ilt_USER32:
    .long api_RegisterClassA-0x400000
    .long api_CreateWindowExA-0x400000
    .long api_ShowWindow-0x400000
    .long api_GetMessageA-0x400000
    .long api_DispatchMessageA-0x400000
    .long api_BeginPaint-0x400000
    .long api_EndPaint-0x400000
    .long api_DefWindowProcA-0x400000
    .long api_DestroyWindow-0x400000
    .long api_PostQuitMessage-0x400000
    .long api_InvalidateRect-0x400000
    .long api_FillRect-0x400000
    .long 0
ilt_GDI32:
    .long api_SetMapMode-0x400000
    .long api_SetWindowExtEx-0x400000
    .long api_SetViewportExtEx-0x400000
    .long api_LPtoDP-0x400000
    .long api_CreateSolidBrush-0x400000
    .long api_CreatePen-0x400000
    .long api_SelectObject-0x400000
    .long api_DeleteObject-0x400000
    .long api_GetStockObject-0x400000
    .long api_MoveToEx-0x400000
    .long api_LineTo-0x400000
    .long api_Rectangle-0x400000
    .long api_Ellipse-0x400000
    .long api_Polygon-0x400000
    .long api_PatBlt-0x400000
    .long api_SetPixel-0x400000
    .long api_TextOutA-0x400000
    .long api_GetTextExtentPoint32A-0x400000
    .long api_CreateCompatibleDC-0x400000
    .long api_CreateCompatibleBitmap-0x400000
    .long api_DeleteDC-0x400000
    .long api_BitBlt-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
    .long 0
iat_USER32:
iat_RegisterClassA: .long api_RegisterClassA-0x400000
iat_CreateWindowExA: .long api_CreateWindowExA-0x400000
iat_ShowWindow: .long api_ShowWindow-0x400000
iat_GetMessageA: .long api_GetMessageA-0x400000
iat_DispatchMessageA: .long api_DispatchMessageA-0x400000
iat_BeginPaint: .long api_BeginPaint-0x400000
iat_EndPaint: .long api_EndPaint-0x400000
iat_DefWindowProcA: .long api_DefWindowProcA-0x400000
iat_DestroyWindow: .long api_DestroyWindow-0x400000
iat_PostQuitMessage: .long api_PostQuitMessage-0x400000
iat_InvalidateRect: .long api_InvalidateRect-0x400000
iat_FillRect: .long api_FillRect-0x400000
    .long 0
iat_GDI32:
iat_SetMapMode: .long api_SetMapMode-0x400000
iat_SetWindowExtEx: .long api_SetWindowExtEx-0x400000
iat_SetViewportExtEx: .long api_SetViewportExtEx-0x400000
iat_LPtoDP: .long api_LPtoDP-0x400000
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_CreatePen: .long api_CreatePen-0x400000
iat_SelectObject: .long api_SelectObject-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
iat_GetStockObject: .long api_GetStockObject-0x400000
iat_MoveToEx: .long api_MoveToEx-0x400000
iat_LineTo: .long api_LineTo-0x400000
iat_Rectangle: .long api_Rectangle-0x400000
iat_Ellipse: .long api_Ellipse-0x400000
iat_Polygon: .long api_Polygon-0x400000
iat_PatBlt: .long api_PatBlt-0x400000
iat_SetPixel: .long api_SetPixel-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
iat_GetTextExtentPoint32A: .long api_GetTextExtentPoint32A-0x400000
iat_CreateCompatibleDC: .long api_CreateCompatibleDC-0x400000
iat_CreateCompatibleBitmap: .long api_CreateCompatibleBitmap-0x400000
iat_DeleteDC: .long api_DeleteDC-0x400000
iat_BitBlt: .long api_BitBlt-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_RegisterClassA: .word 0
    .asciz "RegisterClassA"
api_CreateWindowExA: .word 0
    .asciz "CreateWindowExA"
api_ShowWindow: .word 0
    .asciz "ShowWindow"
api_GetMessageA: .word 0
    .asciz "GetMessageA"
api_DispatchMessageA: .word 0
    .asciz "DispatchMessageA"
api_BeginPaint: .word 0
    .asciz "BeginPaint"
api_EndPaint: .word 0
    .asciz "EndPaint"
api_DefWindowProcA: .word 0
    .asciz "DefWindowProcA"
api_DestroyWindow: .word 0
    .asciz "DestroyWindow"
api_PostQuitMessage: .word 0
    .asciz "PostQuitMessage"
api_InvalidateRect: .word 0
    .asciz "InvalidateRect"
api_FillRect: .word 0
    .asciz "FillRect"
api_SetMapMode: .word 0
    .asciz "SetMapMode"
api_SetWindowExtEx: .word 0
    .asciz "SetWindowExtEx"
api_SetViewportExtEx: .word 0
    .asciz "SetViewportExtEx"
api_LPtoDP: .word 0
    .asciz "LPtoDP"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_CreatePen: .word 0
    .asciz "CreatePen"
api_SelectObject: .word 0
    .asciz "SelectObject"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_GetStockObject: .word 0
    .asciz "GetStockObject"
api_MoveToEx: .word 0
    .asciz "MoveToEx"
api_LineTo: .word 0
    .asciz "LineTo"
api_Rectangle: .word 0
    .asciz "Rectangle"
api_Ellipse: .word 0
    .asciz "Ellipse"
api_Polygon: .word 0
    .asciz "Polygon"
api_PatBlt: .word 0
    .asciz "PatBlt"
api_SetPixel: .word 0
    .asciz "SetPixel"
api_TextOutA: .word 0
    .asciz "TextOutA"
api_GetTextExtentPoint32A: .word 0
    .asciz "GetTextExtentPoint32A"
api_CreateCompatibleDC: .word 0
    .asciz "CreateCompatibleDC"
api_CreateCompatibleBitmap: .word 0
    .asciz "CreateCompatibleBitmap"
api_DeleteDC: .word 0
    .asciz "DeleteDC"
api_BitBlt: .word 0
    .asciz "BitBlt"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
