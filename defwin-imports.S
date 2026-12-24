/* Original ordinary PE imports for default-owner witnesses. */
.text
.globl ExitProcess
ExitProcess: jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA: jmp *iat_GetModuleHandleA
.globl RegisterClassA
RegisterClassA: jmp *iat_RegisterClassA
.globl CreateWindowExA
CreateWindowExA: jmp *iat_CreateWindowExA
.globl ShowWindow
ShowWindow: jmp *iat_ShowWindow
.globl UpdateWindow
UpdateWindow: jmp *iat_UpdateWindow
.globl GetMessageA
GetMessageA: jmp *iat_GetMessageA
.globl DispatchMessageA
DispatchMessageA: jmp *iat_DispatchMessageA
.globl BeginPaint
BeginPaint: jmp *iat_BeginPaint
.globl EndPaint
EndPaint: jmp *iat_EndPaint
.globl DestroyWindow
DestroyWindow: jmp *iat_DestroyWindow
.globl PostQuitMessage
PostQuitMessage: jmp *iat_PostQuitMessage
.globl DefWindowProcA
DefWindowProcA: jmp *iat_DefWindowProcA
.globl GetSystemMetrics
GetSystemMetrics: jmp *iat_GetSystemMetrics
.globl GetClientRect
GetClientRect: jmp *iat_GetClientRect
.globl ScreenToClient
ScreenToClient: jmp *iat_ScreenToClient
.globl IsIconic
IsIconic: jmp *iat_IsIconic
.globl SetTimer
SetTimer: jmp *iat_SetTimer
.globl KillTimer
KillTimer: jmp *iat_KillTimer
.globl CreateSolidBrush
CreateSolidBrush: jmp *iat_CreateSolidBrush
.globl SelectObject
SelectObject: jmp *iat_SelectObject
.globl PatBlt
PatBlt: jmp *iat_PatBlt
.globl DeleteObject
DeleteObject: jmp *iat_DeleteObject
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
    .long api_UpdateWindow-0x400000
    .long api_GetMessageA-0x400000
    .long api_DispatchMessageA-0x400000
    .long api_BeginPaint-0x400000
    .long api_EndPaint-0x400000
    .long api_DestroyWindow-0x400000
    .long api_PostQuitMessage-0x400000
    .long api_DefWindowProcA-0x400000
    .long api_GetSystemMetrics-0x400000
    .long api_GetClientRect-0x400000
    .long api_ScreenToClient-0x400000
    .long api_IsIconic-0x400000
    .long api_SetTimer-0x400000
    .long api_KillTimer-0x400000
    .long 0
ilt_GDI32:
    .long api_CreateSolidBrush-0x400000
    .long api_SelectObject-0x400000
    .long api_PatBlt-0x400000
    .long api_DeleteObject-0x400000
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
iat_UpdateWindow: .long api_UpdateWindow-0x400000
iat_GetMessageA: .long api_GetMessageA-0x400000
iat_DispatchMessageA: .long api_DispatchMessageA-0x400000
iat_BeginPaint: .long api_BeginPaint-0x400000
iat_EndPaint: .long api_EndPaint-0x400000
iat_DestroyWindow: .long api_DestroyWindow-0x400000
iat_PostQuitMessage: .long api_PostQuitMessage-0x400000
iat_DefWindowProcA: .long api_DefWindowProcA-0x400000
iat_GetSystemMetrics: .long api_GetSystemMetrics-0x400000
iat_GetClientRect: .long api_GetClientRect-0x400000
iat_ScreenToClient: .long api_ScreenToClient-0x400000
iat_IsIconic: .long api_IsIconic-0x400000
iat_SetTimer: .long api_SetTimer-0x400000
iat_KillTimer: .long api_KillTimer-0x400000
    .long 0
iat_GDI32:
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_SelectObject: .long api_SelectObject-0x400000
iat_PatBlt: .long api_PatBlt-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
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
api_UpdateWindow: .word 0
    .asciz "UpdateWindow"
api_GetMessageA: .word 0
    .asciz "GetMessageA"
api_DispatchMessageA: .word 0
    .asciz "DispatchMessageA"
api_BeginPaint: .word 0
    .asciz "BeginPaint"
api_EndPaint: .word 0
    .asciz "EndPaint"
api_DestroyWindow: .word 0
    .asciz "DestroyWindow"
api_PostQuitMessage: .word 0
    .asciz "PostQuitMessage"
api_DefWindowProcA: .word 0
    .asciz "DefWindowProcA"
api_GetSystemMetrics: .word 0
    .asciz "GetSystemMetrics"
api_GetClientRect: .word 0
    .asciz "GetClientRect"
api_ScreenToClient: .word 0
    .asciz "ScreenToClient"
api_IsIconic: .word 0
    .asciz "IsIconic"
api_SetTimer: .word 0
    .asciz "SetTimer"
api_KillTimer: .word 0
    .asciz "KillTimer"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_SelectObject: .word 0
    .asciz "SelectObject"
api_PatBlt: .word 0
    .asciz "PatBlt"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
