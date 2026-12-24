/* Original accelerator fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl BeginPaint
BeginPaint:
    jmp *iat_BeginPaint
.globl CreateWindowExA
CreateWindowExA:
    jmp *iat_CreateWindowExA
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl DestroyWindow
DestroyWindow:
    jmp *iat_DestroyWindow
.globl DispatchMessageA
DispatchMessageA:
    jmp *iat_DispatchMessageA
.globl EndPaint
EndPaint:
    jmp *iat_EndPaint
.globl GetMessageA
GetMessageA:
    jmp *iat_GetMessageA
.globl InvalidateRect
InvalidateRect:
    jmp *iat_InvalidateRect
.globl LoadAcceleratorsA
LoadAcceleratorsA:
    jmp *iat_LoadAcceleratorsA
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl RegisterClassA
RegisterClassA:
    jmp *iat_RegisterClassA
.globl ShowWindow
ShowWindow:
    jmp *iat_ShowWindow
.globl TranslateAcceleratorA
TranslateAcceleratorA:
    jmp *iat_TranslateAcceleratorA
.globl TranslateMessage
TranslateMessage:
    jmp *iat_TranslateMessage
.globl UpdateWindow
UpdateWindow:
    jmp *iat_UpdateWindow
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl SelectObject
SelectObject:
    jmp *iat_SelectObject
.section .idata$2,"aw"
    .long ilt_KERNEL32 - 0x400000,0,0,dll_KERNEL32 - 0x400000,iat_KERNEL32 - 0x400000
    .long ilt_USER32 - 0x400000,0,0,dll_USER32 - 0x400000,iat_USER32 - 0x400000
    .long ilt_GDI32 - 0x400000,0,0,dll_GDI32 - 0x400000,iat_GDI32 - 0x400000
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
    .long api_GetMessageA - 0x400000
    .long api_InvalidateRect - 0x400000
    .long api_LoadAcceleratorsA - 0x400000
    .long api_PostQuitMessage - 0x400000
    .long api_RegisterClassA - 0x400000
    .long api_ShowWindow - 0x400000
    .long api_TranslateAcceleratorA - 0x400000
    .long api_TranslateMessage - 0x400000
    .long api_UpdateWindow - 0x400000
    .long 0
ilt_GDI32:
    .long api_CreateSolidBrush - 0x400000
    .long api_DeleteObject - 0x400000
    .long api_PatBlt - 0x400000
    .long api_SelectObject - 0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess - 0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA - 0x400000
    .long 0
iat_USER32:
iat_BeginPaint: .long api_BeginPaint - 0x400000
iat_CreateWindowExA: .long api_CreateWindowExA - 0x400000
iat_DefWindowProcA: .long api_DefWindowProcA - 0x400000
iat_DestroyWindow: .long api_DestroyWindow - 0x400000
iat_DispatchMessageA: .long api_DispatchMessageA - 0x400000
iat_EndPaint: .long api_EndPaint - 0x400000
iat_GetMessageA: .long api_GetMessageA - 0x400000
iat_InvalidateRect: .long api_InvalidateRect - 0x400000
iat_LoadAcceleratorsA: .long api_LoadAcceleratorsA - 0x400000
iat_PostQuitMessage: .long api_PostQuitMessage - 0x400000
iat_RegisterClassA: .long api_RegisterClassA - 0x400000
iat_ShowWindow: .long api_ShowWindow - 0x400000
iat_TranslateAcceleratorA: .long api_TranslateAcceleratorA - 0x400000
iat_TranslateMessage: .long api_TranslateMessage - 0x400000
iat_UpdateWindow: .long api_UpdateWindow - 0x400000
    .long 0
iat_GDI32:
iat_CreateSolidBrush: .long api_CreateSolidBrush - 0x400000
iat_DeleteObject: .long api_DeleteObject - 0x400000
iat_PatBlt: .long api_PatBlt - 0x400000
iat_SelectObject: .long api_SelectObject - 0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_BeginPaint: .word 0
    .asciz "BeginPaint"
api_CreateWindowExA: .word 0
    .asciz "CreateWindowExA"
api_DefWindowProcA: .word 0
    .asciz "DefWindowProcA"
api_DestroyWindow: .word 0
    .asciz "DestroyWindow"
api_DispatchMessageA: .word 0
    .asciz "DispatchMessageA"
api_EndPaint: .word 0
    .asciz "EndPaint"
api_GetMessageA: .word 0
    .asciz "GetMessageA"
api_InvalidateRect: .word 0
    .asciz "InvalidateRect"
api_LoadAcceleratorsA: .word 0
    .asciz "LoadAcceleratorsA"
api_PostQuitMessage: .word 0
    .asciz "PostQuitMessage"
api_RegisterClassA: .word 0
    .asciz "RegisterClassA"
api_ShowWindow: .word 0
    .asciz "ShowWindow"
api_TranslateAcceleratorA: .word 0
    .asciz "TranslateAcceleratorA"
api_TranslateMessage: .word 0
    .asciz "TranslateMessage"
api_UpdateWindow: .word 0
    .asciz "UpdateWindow"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_PatBlt: .word 0
    .asciz "PatBlt"
api_SelectObject: .word 0
    .asciz "SelectObject"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
