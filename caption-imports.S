/* Original numeric import table for the independent caption witness. */
.text
.globl ExitProcess
ExitProcess: jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA: jmp *iat_GetModuleHandleA
.globl GetLastError
GetLastError: jmp *iat_GetLastError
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
.globl SetWindowTextA
SetWindowTextA: jmp *iat_SetWindowTextA
.globl GetWindowTextA
GetWindowTextA: jmp *iat_GetWindowTextA
.globl SendMessageA
SendMessageA: jmp *iat_SendMessageA
.globl GetFocus
GetFocus: jmp *iat_GetFocus
.globl LoadIconA
LoadIconA: jmp *iat_LoadIconA
.globl PatBlt
PatBlt: jmp *iat_PatBlt
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetModuleHandleA-0x400000
    .long api_GetLastError-0x400000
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
    .long api_SetWindowTextA-0x400000
    .long api_GetWindowTextA-0x400000
    .long api_SendMessageA-0x400000
    .long api_GetFocus-0x400000
    .long api_LoadIconA-0x400000
    .long 0
ilt_GDI32:
    .long api_PatBlt-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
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
iat_SetWindowTextA: .long api_SetWindowTextA-0x400000
iat_GetWindowTextA: .long api_GetWindowTextA-0x400000
iat_SendMessageA: .long api_SendMessageA-0x400000
iat_GetFocus: .long api_GetFocus-0x400000
iat_LoadIconA: .long api_LoadIconA-0x400000
    .long 0
iat_GDI32:
iat_PatBlt: .long api_PatBlt-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_GetLastError: .word 0
    .asciz "GetLastError"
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
api_SetWindowTextA: .word 0
    .asciz "SetWindowTextA"
api_GetWindowTextA: .word 0
    .asciz "GetWindowTextA"
api_SendMessageA: .word 0
    .asciz "SendMessageA"
api_GetFocus: .word 0
    .asciz "GetFocus"
api_LoadIconA: .word 0
    .asciz "LoadIconA"
api_PatBlt: .word 0
    .asciz "PatBlt"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
