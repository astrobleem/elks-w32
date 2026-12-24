/* PE32 descriptors for the original scoreboard fixture. */
.text
#ifdef WITH_CREATEFONT
.globl CreateFontA
CreateFontA:
    jmp *iat_CreateFontA
.globl GetDC
GetDC:
    jmp *iat_GetDC
.globl ReleaseDC
ReleaseDC:
    jmp *iat_ReleaseDC
#endif
#ifdef WITH_TABTEXT
.globl TabbedTextOutA
TabbedTextOutA:
    jmp *iat_TabbedTextOutA
#endif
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
.globl FillRect
FillRect:
    jmp *iat_FillRect
.globl GetClientRect
GetClientRect:
    jmp *iat_GetClientRect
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
.globl GetStockObject
GetStockObject:
    jmp *iat_GetStockObject
.globl SetTextColor
SetTextColor:
    jmp *iat_SetTextColor
.globl SetBkColor
SetBkColor:
    jmp *iat_SetBkColor
.globl SetBkMode
SetBkMode:
    jmp *iat_SetBkMode
.globl GetTextMetricsA
GetTextMetricsA:
    jmp *iat_GetTextMetricsA
#ifdef WITH_FONTQUERY
.globl GetTextExtentPointA
GetTextExtentPointA:
    jmp *iat_GetTextExtentPointA
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl GetTextCharset
GetTextCharset:
    jmp *iat_GetTextCharset
#endif
.globl GetTextExtentPoint32A
GetTextExtentPoint32A:
    jmp *iat_GetTextExtentPoint32A
.globl GetDeviceCaps
GetDeviceCaps:
    jmp *iat_GetDeviceCaps
.globl ExtTextOutA
ExtTextOutA:
    jmp *iat_ExtTextOutA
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
#ifdef WITH_CREATEFONT
    .long api_GetDC-0x400000
    .long api_ReleaseDC-0x400000
#endif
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
    .long api_FillRect - 0x400000
    .long api_GetClientRect - 0x400000
#ifdef WITH_TABTEXT
    .long api_TabbedTextOutA - 0x400000
#endif
    .long 0
ilt_GDI32:
#ifdef WITH_CREATEFONT
    .long api_CreateFontA-0x400000
#endif
    .long api_TextOutA - 0x400000
    .long api_CreateSolidBrush - 0x400000
    .long api_DeleteObject - 0x400000
    .long api_CreateCompatibleDC - 0x400000
    .long api_CreateCompatibleBitmap - 0x400000
    .long api_SelectObject - 0x400000
    .long api_DeleteDC - 0x400000
    .long api_BitBlt - 0x400000
    .long api_GetStockObject - 0x400000
    .long api_SetTextColor - 0x400000
    .long api_SetBkColor - 0x400000
    .long api_SetBkMode - 0x400000
    .long api_GetTextMetricsA - 0x400000
#ifdef WITH_FONTQUERY
    .long api_GetTextExtentPointA - 0x400000
    .long api_GetTextCharset - 0x400000
    .long api_PatBlt - 0x400000
#endif
    .long api_GetTextExtentPoint32A - 0x400000
    .long api_GetDeviceCaps - 0x400000
    .long api_ExtTextOutA - 0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_GetModuleHandleA:
    .long api_GetModuleHandleA - 0x400000
iat_ExitProcess:
    .long api_ExitProcess - 0x400000
    .long 0
iat_USER32:
#ifdef WITH_CREATEFONT
iat_GetDC: .long api_GetDC-0x400000
iat_ReleaseDC: .long api_ReleaseDC-0x400000
#endif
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
iat_FillRect:
    .long api_FillRect - 0x400000
iat_GetClientRect:
    .long api_GetClientRect - 0x400000
#ifdef WITH_TABTEXT
iat_TabbedTextOutA:
    .long api_TabbedTextOutA - 0x400000
#endif
    .long 0
iat_GDI32:
#ifdef WITH_CREATEFONT
iat_CreateFontA: .long api_CreateFontA-0x400000
#endif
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
iat_GetStockObject:
    .long api_GetStockObject - 0x400000
iat_SetTextColor:
    .long api_SetTextColor - 0x400000
iat_SetBkColor:
    .long api_SetBkColor - 0x400000
iat_SetBkMode:
    .long api_SetBkMode - 0x400000
iat_GetTextMetricsA:
    .long api_GetTextMetricsA - 0x400000
#ifdef WITH_FONTQUERY
iat_GetTextExtentPointA:
    .long api_GetTextExtentPointA - 0x400000
iat_GetTextCharset:
    .long api_GetTextCharset - 0x400000
iat_PatBlt:
    .long api_PatBlt - 0x400000
#endif
iat_GetTextExtentPoint32A:
    .long api_GetTextExtentPoint32A - 0x400000
iat_GetDeviceCaps:
    .long api_GetDeviceCaps - 0x400000
iat_ExtTextOutA:
    .long api_ExtTextOutA - 0x400000
    .long 0
.section .idata$6,"aw"
#ifdef WITH_CREATEFONT
api_GetDC: .word 0
    .asciz "GetDC"
    .align 2
api_ReleaseDC: .word 0
    .asciz "ReleaseDC"
    .align 2
api_CreateFontA: .word 0
    .asciz "CreateFontA"
    .align 2
#endif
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
api_FillRect:
    .word 0
    .asciz "FillRect"
    .align 2
api_GetClientRect:
    .word 0
    .asciz "GetClientRect"
    .align 2
#ifdef WITH_TABTEXT
api_TabbedTextOutA:
    .word 0
    .asciz "TabbedTextOutA"
    .align 2
#endif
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
api_GetStockObject:
    .word 0
    .asciz "GetStockObject"
    .align 2
api_SetTextColor:
    .word 0
    .asciz "SetTextColor"
    .align 2
api_SetBkColor:
    .word 0
    .asciz "SetBkColor"
    .align 2
api_SetBkMode:
    .word 0
    .asciz "SetBkMode"
    .align 2
api_GetTextMetricsA:
    .word 0
    .asciz "GetTextMetricsA"
    .align 2
#ifdef WITH_FONTQUERY
api_GetTextExtentPointA:
    .word 0
    .asciz "GetTextExtentPointA"
    .align 2
api_GetTextCharset:
    .word 0
    .asciz "GetTextCharset"
    .align 2
api_PatBlt:
    .word 0
    .asciz "PatBlt"
    .align 2
#endif
api_GetTextExtentPoint32A:
    .word 0
    .asciz "GetTextExtentPoint32A"
    .align 2
api_GetDeviceCaps:
    .word 0
    .asciz "GetDeviceCaps"
    .align 2
api_ExtTextOutA:
    .word 0
    .asciz "ExtTextOutA"
    .align 2
.section .idata$7,"aw"
dll_KERNEL32:
    .asciz "KERNEL32.DLL"
dll_USER32:
    .asciz "USER32.DLL"
dll_GDI32:
    .asciz "GDI32.DLL"
