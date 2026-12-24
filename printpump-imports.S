/* Original owned-window print pump fixture imports. */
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
.globl PeekMessageA
PeekMessageA: jmp *iat_PeekMessageA
.globl IsDialogMessageA
IsDialogMessageA: jmp *iat_IsDialogMessageA
.globl TranslateMessage
TranslateMessage: jmp *iat_TranslateMessage
.globl DispatchMessageA
DispatchMessageA: jmp *iat_DispatchMessageA
.globl PostMessageA
PostMessageA: jmp *iat_PostMessageA
.globl CreateDialogParamA
CreateDialogParamA: jmp *iat_CreateDialogParamA
.globl SetDlgItemTextA
SetDlgItemTextA: jmp *iat_SetDlgItemTextA
.globl GetDlgCtrlID
GetDlgCtrlID: jmp *iat_GetDlgCtrlID
.globl GetLastActivePopup
GetLastActivePopup: jmp *iat_GetLastActivePopup
.globl InvalidateRect
InvalidateRect: jmp *iat_InvalidateRect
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
.globl CreateDCA
CreateDCA: jmp *iat_CreateDCA
.globl StartDocA
StartDocA: jmp *iat_StartDocA
.globl StartPage
StartPage: jmp *iat_StartPage
.globl EndPage
EndPage: jmp *iat_EndPage
.globl EndDoc
EndDoc: jmp *iat_EndDoc
.globl SetAbortProc
SetAbortProc: jmp *iat_SetAbortProc
.globl TextOutA
TextOutA: jmp *iat_TextOutA
.globl CreateSolidBrush
CreateSolidBrush: jmp *iat_CreateSolidBrush
.globl SelectObject
SelectObject: jmp *iat_SelectObject
.globl PatBlt
PatBlt: jmp *iat_PatBlt
.globl DeleteObject
DeleteObject: jmp *iat_DeleteObject
.globl DeleteDC
DeleteDC: jmp *iat_DeleteDC
#ifdef OWNER_ENABLE
.globl GetLastError
GetLastError: jmp *iat_GetLastError
.globl EnableWindow
EnableWindow: jmp *iat_EnableWindow
.globl GetFocus
GetFocus: jmp *iat_GetFocus
.globl SetFocus
SetFocus: jmp *iat_SetFocus
.globl SetForegroundWindow
SetForegroundWindow: jmp *iat_SetForegroundWindow
.globl SendMessageA
SendMessageA: jmp *iat_SendMessageA
.globl GetWindowTextA
GetWindowTextA: jmp *iat_GetWindowTextA
#endif
#ifdef OWNER_DROP
.globl DragAcceptFiles
DragAcceptFiles: jmp *iat_DragAcceptFiles
.globl DragQueryFileA
DragQueryFileA: jmp *iat_DragQueryFileA
.globl DragFinish
DragFinish: jmp *iat_DragFinish
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
#ifdef OWNER_DROP
    .long ilt_SHELL32-0x400000,0,0,dll_SHELL32-0x400000,iat_SHELL32-0x400000
#endif
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetModuleHandleA-0x400000
#ifdef OWNER_ENABLE
    .long api_GetLastError-0x400000
#endif
    .long 0
ilt_USER32:
    .long api_RegisterClassA-0x400000
    .long api_CreateWindowExA-0x400000
    .long api_ShowWindow-0x400000
    .long api_UpdateWindow-0x400000
    .long api_GetMessageA-0x400000
    .long api_PeekMessageA-0x400000
    .long api_IsDialogMessageA-0x400000
    .long api_TranslateMessage-0x400000
    .long api_DispatchMessageA-0x400000
    .long api_PostMessageA-0x400000
    .long api_CreateDialogParamA-0x400000
    .long api_SetDlgItemTextA-0x400000
    .long api_GetDlgCtrlID-0x400000
    .long api_GetLastActivePopup-0x400000
    .long api_InvalidateRect-0x400000
    .long api_BeginPaint-0x400000
    .long api_EndPaint-0x400000
    .long api_DestroyWindow-0x400000
    .long api_PostQuitMessage-0x400000
    .long api_DefWindowProcA-0x400000
#ifdef OWNER_ENABLE
    .long api_EnableWindow-0x400000
    .long api_GetFocus-0x400000
    .long api_SetFocus-0x400000
    .long api_SetForegroundWindow-0x400000
    .long api_SendMessageA-0x400000
    .long api_GetWindowTextA-0x400000
#endif
    .long 0
ilt_GDI32:
    .long api_CreateDCA-0x400000
    .long api_StartDocA-0x400000
    .long api_StartPage-0x400000
    .long api_EndPage-0x400000
    .long api_EndDoc-0x400000
    .long api_SetAbortProc-0x400000
    .long api_TextOutA-0x400000
    .long api_CreateSolidBrush-0x400000
    .long api_SelectObject-0x400000
    .long api_PatBlt-0x400000
    .long api_DeleteObject-0x400000
    .long api_DeleteDC-0x400000
    .long 0
#ifdef OWNER_DROP
ilt_SHELL32:
    .long api_DragAcceptFiles-0x400000
    .long api_DragQueryFileA-0x400000
    .long api_DragFinish-0x400000
    .long 0
#endif
.section .idata$5,"aw"
.globl iat_PeekMessageA
.globl iat_IsDialogMessageA
.globl iat_TranslateMessage
.globl iat_DispatchMessageA
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
#ifdef OWNER_ENABLE
iat_GetLastError: .long api_GetLastError-0x400000
#endif
    .long 0
iat_USER32:
iat_RegisterClassA: .long api_RegisterClassA-0x400000
iat_CreateWindowExA: .long api_CreateWindowExA-0x400000
iat_ShowWindow: .long api_ShowWindow-0x400000
iat_UpdateWindow: .long api_UpdateWindow-0x400000
iat_GetMessageA: .long api_GetMessageA-0x400000
iat_PeekMessageA: .long api_PeekMessageA-0x400000
iat_IsDialogMessageA: .long api_IsDialogMessageA-0x400000
iat_TranslateMessage: .long api_TranslateMessage-0x400000
iat_DispatchMessageA: .long api_DispatchMessageA-0x400000
iat_PostMessageA: .long api_PostMessageA-0x400000
iat_CreateDialogParamA: .long api_CreateDialogParamA-0x400000
iat_SetDlgItemTextA: .long api_SetDlgItemTextA-0x400000
iat_GetDlgCtrlID: .long api_GetDlgCtrlID-0x400000
iat_GetLastActivePopup: .long api_GetLastActivePopup-0x400000
iat_InvalidateRect: .long api_InvalidateRect-0x400000
iat_BeginPaint: .long api_BeginPaint-0x400000
iat_EndPaint: .long api_EndPaint-0x400000
iat_DestroyWindow: .long api_DestroyWindow-0x400000
iat_PostQuitMessage: .long api_PostQuitMessage-0x400000
iat_DefWindowProcA: .long api_DefWindowProcA-0x400000
#ifdef OWNER_ENABLE
iat_EnableWindow: .long api_EnableWindow-0x400000
iat_GetFocus: .long api_GetFocus-0x400000
iat_SetFocus: .long api_SetFocus-0x400000
iat_SetForegroundWindow: .long api_SetForegroundWindow-0x400000
iat_SendMessageA: .long api_SendMessageA-0x400000
iat_GetWindowTextA: .long api_GetWindowTextA-0x400000
#endif
    .long 0
iat_GDI32:
iat_CreateDCA: .long api_CreateDCA-0x400000
iat_StartDocA: .long api_StartDocA-0x400000
iat_StartPage: .long api_StartPage-0x400000
iat_EndPage: .long api_EndPage-0x400000
iat_EndDoc: .long api_EndDoc-0x400000
iat_SetAbortProc: .long api_SetAbortProc-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_SelectObject: .long api_SelectObject-0x400000
iat_PatBlt: .long api_PatBlt-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
iat_DeleteDC: .long api_DeleteDC-0x400000
    .long 0
#ifdef OWNER_DROP
iat_SHELL32:
iat_DragAcceptFiles: .long api_DragAcceptFiles-0x400000
iat_DragQueryFileA: .long api_DragQueryFileA-0x400000
iat_DragFinish: .long api_DragFinish-0x400000
    .long 0
#endif
.section .idata$6,"aw"
#ifdef OWNER_ENABLE
api_GetLastError: .word 0
    .asciz "GetLastError"
api_EnableWindow: .word 0
    .asciz "EnableWindow"
api_GetFocus: .word 0
    .asciz "GetFocus"
api_SetFocus: .word 0
    .asciz "SetFocus"
api_SetForegroundWindow: .word 0
    .asciz "SetForegroundWindow"
api_SendMessageA: .word 0
    .asciz "SendMessageA"
api_GetWindowTextA: .word 0
    .asciz "GetWindowTextA"
#endif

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
api_PeekMessageA: .word 0
    .asciz "PeekMessageA"
api_IsDialogMessageA: .word 0
    .asciz "IsDialogMessageA"
api_TranslateMessage: .word 0
    .asciz "TranslateMessage"
api_DispatchMessageA: .word 0
    .asciz "DispatchMessageA"
api_PostMessageA: .word 0
    .asciz "PostMessageA"
api_CreateDialogParamA: .word 0
    .asciz "CreateDialogParamA"
api_SetDlgItemTextA: .word 0
    .asciz "SetDlgItemTextA"
api_GetDlgCtrlID: .word 0
    .asciz "GetDlgCtrlID"
api_GetLastActivePopup: .word 0
    .asciz "GetLastActivePopup"
api_InvalidateRect: .word 0
    .asciz "InvalidateRect"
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
api_CreateDCA: .word 0
    .asciz "CreateDCA"
api_StartDocA: .word 0
    .asciz "StartDocA"
api_StartPage: .word 0
    .asciz "StartPage"
api_EndPage: .word 0
    .asciz "EndPage"
api_EndDoc: .word 0
    .asciz "EndDoc"
api_SetAbortProc: .word 0
    .asciz "SetAbortProc"
api_TextOutA: .word 0
    .asciz "TextOutA"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_SelectObject: .word 0
    .asciz "SelectObject"
api_PatBlt: .word 0
    .asciz "PatBlt"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_DeleteDC: .word 0
    .asciz "DeleteDC"
#ifdef OWNER_DROP
api_DragAcceptFiles: .word 0
    .asciz "DragAcceptFiles"
api_DragQueryFileA: .word 0
    .asciz "DragQueryFileA"
api_DragFinish: .word 0
    .asciz "DragFinish"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
#ifdef OWNER_DROP
dll_SHELL32: .asciz "SHELL32.DLL"
#endif
