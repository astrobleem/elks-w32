/* PE32 import descriptors for the original reversible raster witness. */
.text
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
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
.globl InvalidateRect
InvalidateRect:
    jmp *iat_InvalidateRect
.globl DestroyWindow
DestroyWindow:
    jmp *iat_DestroyWindow
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl CreateCompatibleDC
CreateCompatibleDC:
    jmp *iat_CreateCompatibleDC
.globl CreateCompatibleBitmap
CreateCompatibleBitmap:
    jmp *iat_CreateCompatibleBitmap
.globl SelectObject
SelectObject:
    jmp *iat_SelectObject
.globl DeleteDC
DeleteDC:
    jmp *iat_DeleteDC
.globl BitBlt
BitBlt:
    jmp *iat_BitBlt
.globl CreatePen
CreatePen:
    jmp *iat_CreatePen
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
.globl SetROP2
SetROP2:
    jmp *iat_SetROP2
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.section .idata$2,"aw"
    .long ilt_KERNEL32 - 0x400000
    .long 0, 0
    .long dll_KERNEL32 - 0x400000
    .long iat_KERNEL32 - 0x400000
    .long ilt_USER32 - 0x400000
    .long 0, 0
    .long dll_USER32 - 0x400000
    .long iat_USER32 - 0x400000
    .long ilt_GDI32 - 0x400000
    .long 0, 0
    .long dll_GDI32 - 0x400000
    .long iat_GDI32 - 0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_GetModuleHandleA - 0x400000
    .long api_ExitProcess - 0x400000
    .long 0
ilt_USER32:
    .long api_RegisterClassA - 0x400000
    .long api_CreateWindowExA - 0x400000
    .long api_ShowWindow - 0x400000
    .long api_GetMessageA - 0x400000
    .long api_DispatchMessageA - 0x400000
    .long api_BeginPaint - 0x400000
    .long api_EndPaint - 0x400000
    .long api_InvalidateRect - 0x400000
    .long api_DestroyWindow - 0x400000
    .long api_DefWindowProcA - 0x400000
    .long api_PostQuitMessage - 0x400000
    .long 0
ilt_GDI32:
    .long api_TextOutA - 0x400000
    .long api_CreateSolidBrush - 0x400000
    .long api_DeleteObject - 0x400000
    .long api_CreateCompatibleDC - 0x400000
    .long api_CreateCompatibleBitmap - 0x400000
    .long api_SelectObject - 0x400000
    .long api_DeleteDC - 0x400000
    .long api_BitBlt - 0x400000
    .long api_CreatePen - 0x400000
    .long api_GetStockObject - 0x400000
    .long api_MoveToEx - 0x400000
    .long api_LineTo - 0x400000
    .long api_Rectangle - 0x400000
    .long api_SetROP2 - 0x400000
    .long api_PatBlt - 0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_GetModuleHandleA:
    .long api_GetModuleHandleA - 0x400000
iat_ExitProcess:
    .long api_ExitProcess - 0x400000
    .long 0
iat_USER32:
iat_RegisterClassA:
    .long api_RegisterClassA - 0x400000
iat_CreateWindowExA:
    .long api_CreateWindowExA - 0x400000
iat_ShowWindow:
    .long api_ShowWindow - 0x400000
iat_GetMessageA:
    .long api_GetMessageA - 0x400000
iat_DispatchMessageA:
    .long api_DispatchMessageA - 0x400000
iat_BeginPaint:
    .long api_BeginPaint - 0x400000
iat_EndPaint:
    .long api_EndPaint - 0x400000
iat_InvalidateRect:
    .long api_InvalidateRect - 0x400000
iat_DestroyWindow:
    .long api_DestroyWindow - 0x400000
iat_DefWindowProcA:
    .long api_DefWindowProcA - 0x400000
iat_PostQuitMessage:
    .long api_PostQuitMessage - 0x400000
    .long 0
iat_GDI32:
iat_TextOutA:
    .long api_TextOutA - 0x400000
iat_CreateSolidBrush:
    .long api_CreateSolidBrush - 0x400000
iat_DeleteObject:
    .long api_DeleteObject - 0x400000
iat_CreateCompatibleDC:
    .long api_CreateCompatibleDC - 0x400000
iat_CreateCompatibleBitmap:
    .long api_CreateCompatibleBitmap - 0x400000
iat_SelectObject:
    .long api_SelectObject - 0x400000
iat_DeleteDC:
    .long api_DeleteDC - 0x400000
iat_BitBlt:
    .long api_BitBlt - 0x400000
iat_CreatePen:
    .long api_CreatePen - 0x400000
iat_GetStockObject:
    .long api_GetStockObject - 0x400000
iat_MoveToEx:
    .long api_MoveToEx - 0x400000
iat_LineTo:
    .long api_LineTo - 0x400000
iat_Rectangle:
    .long api_Rectangle - 0x400000
iat_SetROP2:
    .long api_SetROP2 - 0x400000
iat_PatBlt:
    .long api_PatBlt - 0x400000
    .long 0
.section .idata$6,"aw"
api_GetModuleHandleA:
    .word 0
    .asciz "GetModuleHandleA"
    .align 2
api_ExitProcess:
    .word 0
    .asciz "ExitProcess"
    .align 2
api_RegisterClassA:
    .word 0
    .asciz "RegisterClassA"
    .align 2
api_CreateWindowExA:
    .word 0
    .asciz "CreateWindowExA"
    .align 2
api_ShowWindow:
    .word 0
    .asciz "ShowWindow"
    .align 2
api_GetMessageA:
    .word 0
    .asciz "GetMessageA"
    .align 2
api_DispatchMessageA:
    .word 0
    .asciz "DispatchMessageA"
    .align 2
api_BeginPaint:
    .word 0
    .asciz "BeginPaint"
    .align 2
api_EndPaint:
    .word 0
    .asciz "EndPaint"
    .align 2
api_InvalidateRect:
    .word 0
    .asciz "InvalidateRect"
    .align 2
api_DestroyWindow:
    .word 0
    .asciz "DestroyWindow"
    .align 2
api_DefWindowProcA:
    .word 0
    .asciz "DefWindowProcA"
    .align 2
api_PostQuitMessage:
    .word 0
    .asciz "PostQuitMessage"
    .align 2
api_TextOutA:
    .word 0
    .asciz "TextOutA"
    .align 2
api_CreateSolidBrush:
    .word 0
    .asciz "CreateSolidBrush"
    .align 2
api_DeleteObject:
    .word 0
    .asciz "DeleteObject"
    .align 2
api_CreateCompatibleDC:
    .word 0
    .asciz "CreateCompatibleDC"
    .align 2
api_CreateCompatibleBitmap:
    .word 0
    .asciz "CreateCompatibleBitmap"
    .align 2
api_SelectObject:
    .word 0
    .asciz "SelectObject"
    .align 2
api_DeleteDC:
    .word 0
    .asciz "DeleteDC"
    .align 2
api_BitBlt:
    .word 0
    .asciz "BitBlt"
    .align 2
api_CreatePen:
    .word 0
    .asciz "CreatePen"
    .align 2
api_GetStockObject:
    .word 0
    .asciz "GetStockObject"
    .align 2
api_MoveToEx:
    .word 0
    .asciz "MoveToEx"
    .align 2
api_LineTo:
    .word 0
    .asciz "LineTo"
    .align 2
api_Rectangle:
    .word 0
    .asciz "Rectangle"
    .align 2
api_SetROP2:
    .word 0
    .asciz "SetROP2"
    .align 2
api_PatBlt:
    .word 0
    .asciz "PatBlt"
    .align 2
.section .idata$7,"aw"
dll_KERNEL32:
    .asciz "KERNEL32.DLL"
dll_USER32:
    .asciz "USER32.DLL"
dll_GDI32:
    .asciz "GDI32.DLL"
