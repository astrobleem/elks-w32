/* Original delegated-drop witness imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl SetLastError
SetLastError:
    jmp *iat_SetLastError
.globl _lopen
_lopen:
    jmp *iat__lopen
.globl _lread
_lread:
    jmp *iat__lread
.globl _lclose
_lclose:
    jmp *iat__lclose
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
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
.globl DragAcceptFiles
DragAcceptFiles:
    jmp *iat_DragAcceptFiles
.globl DragQueryFileA
DragQueryFileA:
    jmp *iat_DragQueryFileA
.globl DragFinish
DragFinish:
    jmp *iat_DragFinish
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
    .long ilt_SHELL32-0x400000,0,0,dll_SHELL32-0x400000,iat_SHELL32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetModuleHandleA-0x400000
    .long api_GetLastError-0x400000
    .long api_SetLastError-0x400000
    .long api__lopen-0x400000
    .long api__lread-0x400000
    .long api__lclose-0x400000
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
    .long api_CreateSolidBrush-0x400000
    .long api_DeleteObject-0x400000
    .long api_TextOutA-0x400000
    .long 0
ilt_SHELL32:
    .long api_DragAcceptFiles-0x400000
    .long api_DragQueryFileA-0x400000
    .long api_DragFinish-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat_SetLastError: .long api_SetLastError-0x400000
iat__lopen: .long api__lopen-0x400000
iat__lread: .long api__lread-0x400000
iat__lclose: .long api__lclose-0x400000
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
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
    .long 0
iat_SHELL32:
iat_DragAcceptFiles: .long api_DragAcceptFiles-0x400000
iat_DragQueryFileA: .long api_DragQueryFileA-0x400000
iat_DragFinish: .long api_DragFinish-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_SetLastError: .word 0
    .asciz "SetLastError"
api__lopen: .word 0
    .asciz "_lopen"
api__lread: .word 0
    .asciz "_lread"
api__lclose: .word 0
    .asciz "_lclose"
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
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_TextOutA: .word 0
    .asciz "TextOutA"
api_DragAcceptFiles: .word 0
    .asciz "DragAcceptFiles"
api_DragQueryFileA: .word 0
    .asciz "DragQueryFileA"
api_DragFinish: .word 0
    .asciz "DragFinish"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
dll_SHELL32: .asciz "SHELL32.DLL"
