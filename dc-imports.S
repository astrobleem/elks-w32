/* PE32 imports used by the original common-DC fixture. */
.text
.globl BeginPaint
BeginPaint:
    jmp *iat_BeginPaint
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl CreateWindowExA
CreateWindowExA:
    jmp *iat_CreateWindowExA
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl DestroyWindow
DestroyWindow:
    jmp *iat_DestroyWindow
.globl DispatchMessageA
DispatchMessageA:
    jmp *iat_DispatchMessageA
.globl EndPaint
EndPaint:
    jmp *iat_EndPaint
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetDC
GetDC:
    jmp *iat_GetDC
.globl GetDeviceCaps
GetDeviceCaps:
    jmp *iat_GetDeviceCaps
.globl GetMessageA
GetMessageA:
    jmp *iat_GetMessageA
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl GetStockObject
GetStockObject:
    jmp *iat_GetStockObject
.globl GetSystemMetrics
GetSystemMetrics:
    jmp *iat_GetSystemMetrics
.globl GetTextMetricsA
GetTextMetricsA:
    jmp *iat_GetTextMetricsA
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl RegisterClassA
RegisterClassA:
    jmp *iat_RegisterClassA
.globl ReleaseDC
ReleaseDC:
    jmp *iat_ReleaseDC
.globl SelectObject
SelectObject:
    jmp *iat_SelectObject
.globl ShowWindow
ShowWindow:
    jmp *iat_ShowWindow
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
    .long api_ExitProcess - 0x400000
    .long api_GetModuleHandleA - 0x400000
    .long 0
ilt_USER32:
    .long api_BeginPaint - 0x400000
    .long api_CreateWindowExA - 0x400000
    .long api_DefWindowProcA - 0x400000
    .long api_DestroyWindow - 0x400000
    .long api_DispatchMessageA - 0x400000
    .long api_EndPaint - 0x400000
    .long api_GetDC - 0x400000
    .long api_GetMessageA - 0x400000
    .long api_GetSystemMetrics - 0x400000
    .long api_PostQuitMessage - 0x400000
    .long api_RegisterClassA - 0x400000
    .long api_ReleaseDC - 0x400000
    .long api_ShowWindow - 0x400000
    .long 0
ilt_GDI32:
    .long api_CreateSolidBrush - 0x400000
    .long api_DeleteObject - 0x400000
    .long api_GetDeviceCaps - 0x400000
    .long api_GetStockObject - 0x400000
    .long api_GetTextMetricsA - 0x400000
    .long api_PatBlt - 0x400000
    .long api_SelectObject - 0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess:
    .long api_ExitProcess - 0x400000
iat_GetModuleHandleA:
    .long api_GetModuleHandleA - 0x400000
    .long 0
iat_USER32:
iat_BeginPaint:
    .long api_BeginPaint - 0x400000
iat_CreateWindowExA:
    .long api_CreateWindowExA - 0x400000
iat_DefWindowProcA:
    .long api_DefWindowProcA - 0x400000
iat_DestroyWindow:
    .long api_DestroyWindow - 0x400000
iat_DispatchMessageA:
    .long api_DispatchMessageA - 0x400000
iat_EndPaint:
    .long api_EndPaint - 0x400000
iat_GetDC:
    .long api_GetDC - 0x400000
iat_GetMessageA:
    .long api_GetMessageA - 0x400000
iat_GetSystemMetrics:
    .long api_GetSystemMetrics - 0x400000
iat_PostQuitMessage:
    .long api_PostQuitMessage - 0x400000
iat_RegisterClassA:
    .long api_RegisterClassA - 0x400000
iat_ReleaseDC:
    .long api_ReleaseDC - 0x400000
iat_ShowWindow:
    .long api_ShowWindow - 0x400000
    .long 0
iat_GDI32:
iat_CreateSolidBrush:
    .long api_CreateSolidBrush - 0x400000
iat_DeleteObject:
    .long api_DeleteObject - 0x400000
iat_GetDeviceCaps:
    .long api_GetDeviceCaps - 0x400000
iat_GetStockObject:
    .long api_GetStockObject - 0x400000
iat_GetTextMetricsA:
    .long api_GetTextMetricsA - 0x400000
iat_PatBlt:
    .long api_PatBlt - 0x400000
iat_SelectObject:
    .long api_SelectObject - 0x400000
    .long 0
.section .idata$6,"aw"
api_BeginPaint:
    .short 0
    .asciz "BeginPaint"
api_CreateSolidBrush:
    .short 0
    .asciz "CreateSolidBrush"
api_CreateWindowExA:
    .short 0
    .asciz "CreateWindowExA"
api_DefWindowProcA:
    .short 0
    .asciz "DefWindowProcA"
api_DeleteObject:
    .short 0
    .asciz "DeleteObject"
api_DestroyWindow:
    .short 0
    .asciz "DestroyWindow"
api_DispatchMessageA:
    .short 0
    .asciz "DispatchMessageA"
api_EndPaint:
    .short 0
    .asciz "EndPaint"
api_ExitProcess:
    .short 0
    .asciz "ExitProcess"
api_GetDC:
    .short 0
    .asciz "GetDC"
api_GetDeviceCaps:
    .short 0
    .asciz "GetDeviceCaps"
api_GetMessageA:
    .short 0
    .asciz "GetMessageA"
api_GetModuleHandleA:
    .short 0
    .asciz "GetModuleHandleA"
api_GetStockObject:
    .short 0
    .asciz "GetStockObject"
api_GetSystemMetrics:
    .short 0
    .asciz "GetSystemMetrics"
api_GetTextMetricsA:
    .short 0
    .asciz "GetTextMetricsA"
api_PatBlt:
    .short 0
    .asciz "PatBlt"
api_PostQuitMessage:
    .short 0
    .asciz "PostQuitMessage"
api_RegisterClassA:
    .short 0
    .asciz "RegisterClassA"
api_ReleaseDC:
    .short 0
    .asciz "ReleaseDC"
api_SelectObject:
    .short 0
    .asciz "SelectObject"
api_ShowWindow:
    .short 0
    .asciz "ShowWindow"
dll_KERNEL32:
    .asciz "KERNEL32.DLL"
dll_USER32:
    .asciz "USER32.DLL"
dll_GDI32:
    .asciz "GDI32.DLL"
