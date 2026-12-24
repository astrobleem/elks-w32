/* Original independent child EDIT fixture imports. */
.text
#ifdef WITH_CLIPBOARD
.globl OpenClipboard
OpenClipboard:
    jmp *iat_OpenClipboard
.globl CloseClipboard
CloseClipboard:
    jmp *iat_CloseClipboard
.globl IsClipboardFormatAvailable
IsClipboardFormatAvailable:
    jmp *iat_IsClipboardFormatAvailable
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
#endif
#ifdef WITH_FOREGROUND
.globl SetForegroundWindow
SetForegroundWindow:
    jmp *iat_SetForegroundWindow
#endif
#ifdef WITH_POST
#ifdef WITH_REGMSG
.globl RegisterWindowMessageA
RegisterWindowMessageA:
    jmp *iat_RegisterWindowMessageA
#endif
.globl PostMessageA
PostMessageA:
    jmp *iat_PostMessageA
.globl PeekMessageA
PeekMessageA:
    jmp *iat_PeekMessageA
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl SetTimer
SetTimer:
    jmp *iat_SetTimer
.globl KillTimer
KillTimer:
    jmp *iat_KillTimer
#endif
#ifdef WITH_USERDATA
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl SetLastError
SetLastError:
    jmp *iat_SetLastError
.globl GetWindowLongA
GetWindowLongA:
    jmp *iat_GetWindowLongA
.globl SetWindowLongA
SetWindowLongA:
    jmp *iat_SetWindowLongA
#endif
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.globl RegisterClassA
RegisterClassA:
    jmp *iat_RegisterClassA
#ifdef WITH_EDITMSG
.globl SendMessageA
SendMessageA:
    jmp *iat_SendMessageA
#endif
#ifdef WITH_EDITDLG
.globl SetDlgItemTextA
SetDlgItemTextA:
    jmp *iat_SetDlgItemTextA
.globl GetDlgItemTextA
GetDlgItemTextA:
    jmp *iat_GetDlgItemTextA
.globl SendDlgItemMessageA
SendDlgItemMessageA:
    jmp *iat_SendDlgItemMessageA
#endif
#ifdef WITH_COORD
.globl ScreenToClient
ScreenToClient:
    jmp *iat_ScreenToClient
.globl ChildWindowFromPoint
ChildWindowFromPoint:
    jmp *iat_ChildWindowFromPoint
.globl GetLastActivePopup
GetLastActivePopup:
    jmp *iat_GetLastActivePopup
#endif
#ifdef WITH_MOVE
.globl MoveWindow
MoveWindow:
    jmp *iat_MoveWindow
#endif
#ifdef WITH_ZOOM
.globl IsIconic
IsIconic:
    jmp *iat_IsIconic
.globl IsZoomed
IsZoomed:
    jmp *iat_IsZoomed
#endif
#ifdef WITH_ENABLE
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl EnableWindow
EnableWindow:
    jmp *iat_EnableWindow
#endif
.globl GetWindowTextA
GetWindowTextA:
    jmp *iat_GetWindowTextA
.globl SetWindowTextA
SetWindowTextA:
    jmp *iat_SetWindowTextA
.globl GetFocus
GetFocus:
    jmp *iat_GetFocus
.globl SetFocus
SetFocus:
    jmp *iat_SetFocus
.globl GetDlgCtrlID
GetDlgCtrlID:
    jmp *iat_GetDlgCtrlID
.globl GetClientRect
GetClientRect:
    jmp *iat_GetClientRect
.globl BeginPaint
BeginPaint:
    jmp *iat_BeginPaint
.globl EndPaint
EndPaint:
    jmp *iat_EndPaint
.globl InvalidateRect
InvalidateRect:
    jmp *iat_InvalidateRect
.globl CreateWindowExA
CreateWindowExA:
    jmp *iat_CreateWindowExA
.globl ShowWindow
ShowWindow:
    jmp *iat_ShowWindow
.globl UpdateWindow
UpdateWindow:
    jmp *iat_UpdateWindow
.globl GetMessageA
GetMessageA:
    jmp *iat_GetMessageA
.globl TranslateMessage
TranslateMessage:
    jmp *iat_TranslateMessage
.globl DispatchMessageA
DispatchMessageA:
    jmp *iat_DispatchMessageA
.globl DestroyWindow
DestroyWindow:
    jmp *iat_DestroyWindow
.globl PostQuitMessage
PostQuitMessage:
    jmp *iat_PostQuitMessage
.globl DefWindowProcA
DefWindowProcA:
    jmp *iat_DefWindowProcA
.globl CreateSolidBrush
CreateSolidBrush:
    jmp *iat_CreateSolidBrush
.globl SelectObject
SelectObject:
    jmp *iat_SelectObject
.globl PatBlt
PatBlt:
    jmp *iat_PatBlt
.globl DeleteObject
DeleteObject:
    jmp *iat_DeleteObject
.globl GetMenu
GetMenu:
    jmp *iat_GetMenu
.globl GetSubMenu
GetSubMenu:
    jmp *iat_GetSubMenu
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
#ifdef WITH_CLIPBOARD
    .long api_GetLastError-0x400000
#endif
    .long api_ExitProcess-0x400000
    .long api_GetModuleHandleA-0x400000
#ifdef WITH_POST
    .long api_GetLastError-0x400000
#endif
#ifdef WITH_ENABLE
    .long api_GetLastError-0x400000
#endif
#ifdef WITH_USERDATA
    .long api_GetLastError-0x400000
    .long api_SetLastError-0x400000
#endif
    .long api_lstrcmpA-0x400000
    .long 0
ilt_USER32:
#ifdef WITH_CLIPBOARD
    .long api_OpenClipboard-0x400000
    .long api_CloseClipboard-0x400000
    .long api_IsClipboardFormatAvailable-0x400000
#endif
#ifdef WITH_FOREGROUND
    .long api_SetForegroundWindow-0x400000
#endif
#ifdef WITH_EDITMSG
    .long api_SendMessageA-0x400000
#endif
#ifdef WITH_EDITDLG
    .long api_SetDlgItemTextA-0x400000
    .long api_GetDlgItemTextA-0x400000
    .long api_SendDlgItemMessageA-0x400000
#endif
#ifdef WITH_POST
#ifdef WITH_REGMSG
    .long api_RegisterWindowMessageA-0x400000
#endif
    .long api_PostMessageA-0x400000
    .long api_PeekMessageA-0x400000
    .long api_SetTimer-0x400000
    .long api_KillTimer-0x400000
#endif
#ifdef WITH_COORD
    .long api_ScreenToClient-0x400000
    .long api_ChildWindowFromPoint-0x400000
    .long api_GetLastActivePopup-0x400000
#endif
#ifdef WITH_MOVE
    .long api_MoveWindow-0x400000
#endif
#ifdef WITH_ZOOM
    .long api_IsIconic-0x400000
    .long api_IsZoomed-0x400000
#endif
#ifdef WITH_ENABLE
    .long api_EnableWindow-0x400000
#endif
#ifdef WITH_USERDATA
    .long api_GetWindowLongA-0x400000
    .long api_SetWindowLongA-0x400000
#endif
    .long api_GetMenu-0x400000
    .long api_GetSubMenu-0x400000
    .long api_RegisterClassA-0x400000
    .long api_GetWindowTextA-0x400000
    .long api_SetWindowTextA-0x400000
    .long api_GetFocus-0x400000
    .long api_SetFocus-0x400000
    .long api_GetDlgCtrlID-0x400000
    .long api_GetClientRect-0x400000
    .long api_BeginPaint-0x400000
    .long api_EndPaint-0x400000
    .long api_InvalidateRect-0x400000
    .long api_CreateWindowExA-0x400000
    .long api_ShowWindow-0x400000
    .long api_UpdateWindow-0x400000
    .long api_GetMessageA-0x400000
    .long api_TranslateMessage-0x400000
    .long api_DispatchMessageA-0x400000
    .long api_DestroyWindow-0x400000
    .long api_PostQuitMessage-0x400000
    .long api_DefWindowProcA-0x400000
    .long 0
ilt_GDI32:
    .long api_CreateSolidBrush-0x400000
    .long api_SelectObject-0x400000
    .long api_PatBlt-0x400000
    .long api_DeleteObject-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
#ifdef WITH_CLIPBOARD
iat_GetLastError: .long api_GetLastError-0x400000
#endif
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
#ifdef WITH_POST
iat_GetLastError: .long api_GetLastError-0x400000
#endif
#ifdef WITH_ENABLE
iat_GetLastError: .long api_GetLastError-0x400000
#endif
#ifdef WITH_USERDATA
iat_GetLastError: .long api_GetLastError-0x400000
iat_SetLastError: .long api_SetLastError-0x400000
#endif
iat_lstrcmpA: .long api_lstrcmpA-0x400000
    .long 0
iat_USER32:
#ifdef WITH_CLIPBOARD
iat_OpenClipboard: .long api_OpenClipboard-0x400000
iat_CloseClipboard: .long api_CloseClipboard-0x400000
iat_IsClipboardFormatAvailable: .long api_IsClipboardFormatAvailable-0x400000
#endif
#ifdef WITH_FOREGROUND
iat_SetForegroundWindow: .long api_SetForegroundWindow-0x400000
#endif
#ifdef WITH_EDITMSG
iat_SendMessageA: .long api_SendMessageA-0x400000
#endif
#ifdef WITH_EDITDLG
iat_SetDlgItemTextA: .long api_SetDlgItemTextA-0x400000
iat_GetDlgItemTextA: .long api_GetDlgItemTextA-0x400000
iat_SendDlgItemMessageA: .long api_SendDlgItemMessageA-0x400000
#endif
#ifdef WITH_POST
#ifdef WITH_REGMSG
iat_RegisterWindowMessageA: .long api_RegisterWindowMessageA-0x400000
#endif
iat_PostMessageA: .long api_PostMessageA-0x400000
iat_PeekMessageA: .long api_PeekMessageA-0x400000
iat_SetTimer: .long api_SetTimer-0x400000
iat_KillTimer: .long api_KillTimer-0x400000
#endif
#ifdef WITH_COORD
iat_ScreenToClient: .long api_ScreenToClient-0x400000
iat_ChildWindowFromPoint: .long api_ChildWindowFromPoint-0x400000
iat_GetLastActivePopup: .long api_GetLastActivePopup-0x400000
#endif
#ifdef WITH_MOVE
iat_MoveWindow: .long api_MoveWindow-0x400000
#endif
#ifdef WITH_ZOOM
iat_IsIconic: .long api_IsIconic-0x400000
iat_IsZoomed: .long api_IsZoomed-0x400000
#endif
#ifdef WITH_ENABLE
iat_EnableWindow: .long api_EnableWindow-0x400000
#endif
#ifdef WITH_USERDATA
iat_GetWindowLongA: .long api_GetWindowLongA-0x400000
iat_SetWindowLongA: .long api_SetWindowLongA-0x400000
#endif
iat_GetMenu: .long api_GetMenu-0x400000
iat_GetSubMenu: .long api_GetSubMenu-0x400000
iat_RegisterClassA: .long api_RegisterClassA-0x400000
iat_GetWindowTextA: .long api_GetWindowTextA-0x400000
iat_SetWindowTextA: .long api_SetWindowTextA-0x400000
iat_GetFocus: .long api_GetFocus-0x400000
iat_SetFocus: .long api_SetFocus-0x400000
iat_GetDlgCtrlID: .long api_GetDlgCtrlID-0x400000
iat_GetClientRect: .long api_GetClientRect-0x400000
iat_BeginPaint: .long api_BeginPaint-0x400000
iat_EndPaint: .long api_EndPaint-0x400000
iat_InvalidateRect: .long api_InvalidateRect-0x400000
iat_CreateWindowExA: .long api_CreateWindowExA-0x400000
iat_ShowWindow: .long api_ShowWindow-0x400000
iat_UpdateWindow: .long api_UpdateWindow-0x400000
iat_GetMessageA: .long api_GetMessageA-0x400000
iat_TranslateMessage: .long api_TranslateMessage-0x400000
iat_DispatchMessageA: .long api_DispatchMessageA-0x400000
iat_DestroyWindow: .long api_DestroyWindow-0x400000
iat_PostQuitMessage: .long api_PostQuitMessage-0x400000
iat_DefWindowProcA: .long api_DefWindowProcA-0x400000
    .long 0
iat_GDI32:
iat_CreateSolidBrush: .long api_CreateSolidBrush-0x400000
iat_SelectObject: .long api_SelectObject-0x400000
iat_PatBlt: .long api_PatBlt-0x400000
iat_DeleteObject: .long api_DeleteObject-0x400000
    .long 0
.section .idata$6,"aw"
#ifdef WITH_CLIPBOARD
api_GetLastError: .word 0
    .asciz "GetLastError"
api_OpenClipboard: .word 0
    .asciz "OpenClipboard"
api_CloseClipboard: .word 0
    .asciz "CloseClipboard"
api_IsClipboardFormatAvailable: .word 0
    .asciz "IsClipboardFormatAvailable"
#endif
#ifdef WITH_FOREGROUND
api_SetForegroundWindow: .word 0
    .asciz "SetForegroundWindow"
#endif
#ifdef WITH_EDITMSG
api_SendMessageA: .word 0
    .asciz "SendMessageA"
#endif
#ifdef WITH_EDITDLG
api_SetDlgItemTextA: .word 0
    .asciz "SetDlgItemTextA"
api_GetDlgItemTextA: .word 0
    .asciz "GetDlgItemTextA"
api_SendDlgItemMessageA: .word 0
    .asciz "SendDlgItemMessageA"
#endif
#ifdef WITH_POST
#ifdef WITH_REGMSG
api_RegisterWindowMessageA: .word 0
    .asciz "RegisterWindowMessageA"
#endif
api_PostMessageA: .word 0
    .asciz "PostMessageA"
api_PeekMessageA: .word 0
    .asciz "PeekMessageA"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_SetTimer: .word 0
    .asciz "SetTimer"
api_KillTimer: .word 0
    .asciz "KillTimer"
#endif
#ifdef WITH_COORD
api_ScreenToClient: .word 0
    .asciz "ScreenToClient"
api_ChildWindowFromPoint: .word 0
    .asciz "ChildWindowFromPoint"
api_GetLastActivePopup: .word 0
    .asciz "GetLastActivePopup"
#endif
#ifdef WITH_MOVE
api_MoveWindow: .word 0
    .asciz "MoveWindow"
#endif
#ifdef WITH_ZOOM
api_IsIconic: .word 0
    .asciz "IsIconic"
api_IsZoomed: .word 0
    .asciz "IsZoomed"
#endif
#ifdef WITH_ENABLE
api_EnableWindow: .word 0
    .asciz "EnableWindow"
api_GetLastError: .word 0
    .asciz "GetLastError"
#endif
#ifdef WITH_USERDATA
api_GetLastError: .word 0
    .asciz "GetLastError"
api_SetLastError: .word 0
    .asciz "SetLastError"
api_GetWindowLongA: .word 0
    .asciz "GetWindowLongA"
api_SetWindowLongA: .word 0
    .asciz "SetWindowLongA"
#endif
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_RegisterClassA: .word 0
    .asciz "RegisterClassA"
api_GetWindowTextA: .word 0
    .asciz "GetWindowTextA"
api_SetWindowTextA: .word 0
    .asciz "SetWindowTextA"
api_GetFocus: .word 0
    .asciz "GetFocus"
api_SetFocus: .word 0
    .asciz "SetFocus"
api_GetDlgCtrlID: .word 0
    .asciz "GetDlgCtrlID"
api_GetClientRect: .word 0
    .asciz "GetClientRect"
api_BeginPaint: .word 0
    .asciz "BeginPaint"
api_EndPaint: .word 0
    .asciz "EndPaint"
api_InvalidateRect: .word 0
    .asciz "InvalidateRect"
api_CreateWindowExA: .word 0
    .asciz "CreateWindowExA"
api_ShowWindow: .word 0
    .asciz "ShowWindow"
api_UpdateWindow: .word 0
    .asciz "UpdateWindow"
api_GetMessageA: .word 0
    .asciz "GetMessageA"
api_TranslateMessage: .word 0
    .asciz "TranslateMessage"
api_DispatchMessageA: .word 0
    .asciz "DispatchMessageA"
api_DestroyWindow: .word 0
    .asciz "DestroyWindow"
api_PostQuitMessage: .word 0
    .asciz "PostQuitMessage"
api_DefWindowProcA: .word 0
    .asciz "DefWindowProcA"
api_CreateSolidBrush: .word 0
    .asciz "CreateSolidBrush"
api_SelectObject: .word 0
    .asciz "SelectObject"
api_PatBlt: .word 0
    .asciz "PatBlt"
api_DeleteObject: .word 0
    .asciz "DeleteObject"
api_GetMenu: .word 0
    .asciz "GetMenu"
api_GetSubMenu: .word 0
    .asciz "GetSubMenu"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
