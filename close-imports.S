/* PE32 imports used by the original close fixture. */
.text
.globl BeginPaint
BeginPaint:
    jmp *iat_BeginPaint
.globl CreateWindowExA
CreateWindowExA:
    jmp *iat_CreateWindowExA
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl DispatchMessageA
DispatchMessageA:
    jmp *iat_DispatchMessageA
.globl EndPaint
EndPaint:
    jmp *iat_EndPaint
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetMessageA
GetMessageA:
    jmp *iat_GetMessageA
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl RegisterClassA
RegisterClassA:
    jmp *iat_RegisterClassA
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
    .long api_DispatchMessageA - 0x400000
    .long api_EndPaint - 0x400000
    .long api_GetMessageA - 0x400000
    .long api_PostQuitMessage - 0x400000
    .long api_RegisterClassA - 0x400000
    .long api_ShowWindow - 0x400000
    .long 0
ilt_GDI32:
    .long api_PatBlt - 0x400000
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
iat_DispatchMessageA:
    .long api_DispatchMessageA - 0x400000
iat_EndPaint:
    .long api_EndPaint - 0x400000
iat_GetMessageA:
    .long api_GetMessageA - 0x400000
iat_PostQuitMessage:
    .long api_PostQuitMessage - 0x400000
iat_RegisterClassA:
    .long api_RegisterClassA - 0x400000
iat_ShowWindow:
    .long api_ShowWindow - 0x400000
    .long 0
iat_GDI32:
iat_PatBlt:
    .long api_PatBlt - 0x400000
    .long 0
.section .idata$6,"aw"
api_BeginPaint:
    .short 0
    .asciz "BeginPaint"
api_CreateWindowExA:
    .short 0
    .asciz "CreateWindowExA"
api_DefWindowProcA:
    .short 0
    .asciz "DefWindowProcA"
api_DispatchMessageA:
    .short 0
    .asciz "DispatchMessageA"
api_EndPaint:
    .short 0
    .asciz "EndPaint"
api_ExitProcess:
    .short 0
    .asciz "ExitProcess"
api_GetMessageA:
    .short 0
    .asciz "GetMessageA"
api_GetModuleHandleA:
    .short 0
    .asciz "GetModuleHandleA"
api_PatBlt:
    .short 0
    .asciz "PatBlt"
api_PostQuitMessage:
    .short 0
    .asciz "PostQuitMessage"
api_RegisterClassA:
    .short 0
    .asciz "RegisterClassA"
api_ShowWindow:
    .short 0
    .asciz "ShowWindow"
dll_KERNEL32:
    .asciz "KERNEL32.DLL"
dll_USER32:
    .asciz "USER32.DLL"
dll_GDI32:
    .asciz "GDI32.DLL"
