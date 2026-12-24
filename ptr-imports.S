/* Original live cursor position fixture imports. */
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
.globl GetCursorPos
GetCursorPos:
    jmp *iat_GetCursorPos
.globl LoadCursorA
LoadCursorA:
    jmp *iat_LoadCursorA
.globl SetCursor
SetCursor:
    jmp *iat_SetCursor
.globl IsIconic
IsIconic:
    jmp *iat_IsIconic
.globl GetFocus
GetFocus:
    jmp *iat_GetFocus
.globl SetFocus
SetFocus:
    jmp *iat_SetFocus
.globl FillRect
FillRect:
    jmp *iat_FillRect
.globl SetTimer
SetTimer:
    jmp *iat_SetTimer
.globl KillTimer
KillTimer:
    jmp *iat_KillTimer
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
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
    .long api_GetCursorPos-0x400000
    .long api_LoadCursorA-0x400000
    .long api_SetCursor-0x400000
    .long api_IsIconic-0x400000
    .long api_GetFocus-0x400000
    .long api_SetFocus-0x400000
    .long api_FillRect-0x400000
    .long api_SetTimer-0x400000
    .long api_KillTimer-0x400000
    .long 0
ilt_GDI32:
    .long api_CreateSolidBrush-0x400000
    .long api_DeleteObject-0x400000
    .long api_TextOutA-0x400000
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
iat_GetCursorPos: .long api_GetCursorPos-0x400000
iat_LoadCursorA: .long api_LoadCursorA-0x400000
iat_SetCursor: .long api_SetCursor-0x400000
iat_IsIconic: .long api_IsIconic-0x400000
iat_GetFocus: .long api_GetFocus-0x400000
iat_SetFocus: .long api_SetFocus-0x400000
iat_FillRect: .long api_FillRect-0x400000
iat_SetTimer: .long api_SetTimer-0x400000
iat_KillTimer: .long api_KillTimer-0x400000
    .long 0
iat_GDI32:
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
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
api_GetCursorPos: .word 0
    .asciz "GetCursorPos"
api_LoadCursorA: .word 0
    .asciz "LoadCursorA"
api_SetCursor: .word 0
    .asciz "SetCursor"
api_IsIconic: .word 0
    .asciz "IsIconic"
api_GetFocus: .word 0
    .asciz "GetFocus"
api_SetFocus: .word 0
    .asciz "SetFocus"
api_FillRect: .word 0
    .asciz "FillRect"
api_SetTimer: .word 0
    .asciz "SetTimer"
api_KillTimer: .word 0
    .asciz "KillTimer"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_TextOutA: .word 0
    .asciz "TextOutA"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
