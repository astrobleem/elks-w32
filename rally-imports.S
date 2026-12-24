/* Ordinary PE32 import descriptors for the original arcade game. */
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
.globl SetTimer
SetTimer:
    jmp *iat_SetTimer
.globl KillTimer
KillTimer:
    jmp *iat_KillTimer
.globl FillRect
FillRect:
    jmp *iat_FillRect
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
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
    .long api_SetTimer - 0x400000
    .long api_KillTimer - 0x400000
    .long api_FillRect - 0x400000
    .long 0
ilt_GDI32:
    .long api_TextOutA - 0x400000
    .long api_CreateSolidBrush - 0x400000
    .long api_DeleteObject - 0x400000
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
iat_SetTimer:
    .long api_SetTimer - 0x400000
iat_KillTimer:
    .long api_KillTimer - 0x400000
iat_FillRect:
    .long api_FillRect - 0x400000
    .long 0
iat_GDI32:
iat_TextOutA:
    .long api_TextOutA - 0x400000
iat_CreateSolidBrush:
    .long api_CreateSolidBrush - 0x400000
iat_DeleteObject:
    .long api_DeleteObject - 0x400000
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
api_SetTimer:
    .word 0
    .asciz "SetTimer"
    .align 2
api_KillTimer:
    .word 0
    .asciz "KillTimer"
    .align 2
api_FillRect:
    .word 0
    .asciz "FillRect"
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
.section .idata$7,"aw"
dll_KERNEL32:
    .asciz "KERNEL32.DLL"
dll_USER32:
    .asciz "USER32.DLL"
dll_GDI32:
    .asciz "GDI32.DLL"
