/* Original independent menu fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetModuleHandleA
GetModuleHandleA:
    jmp *iat_GetModuleHandleA
.globl RegisterClassExA
RegisterClassExA:
    jmp *iat_RegisterClassExA
.globl LoadCursorA
LoadCursorA:
    jmp *iat_LoadCursorA
#ifdef WITH_ABOUT
.globl LoadIconA
LoadIconA:
    jmp *iat_LoadIconA
.globl ShellAboutA
ShellAboutA:
    jmp *iat_ShellAboutA
#endif
#ifdef WITH_SYSMENU
.globl GetSystemMenu
GetSystemMenu:
    jmp *iat_GetSystemMenu
#endif
#ifdef WITH_DIALOG
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
#ifdef WITH_FILEPICK
.globl _lopen
_lopen:
    jmp *iat__lopen
.globl _lread
_lread:
    jmp *iat__lread
.globl _lclose
_lclose:
    jmp *iat__lclose
.globl _lcreat
_lcreat:
    jmp *iat__lcreat
.globl _lwrite
_lwrite:
    jmp *iat__lwrite
#endif
#endif
#ifdef WITH_MODAL
.globl DialogBoxParamA
DialogBoxParamA:
    jmp *iat_DialogBoxParamA
.globl EndDialog
EndDialog:
    jmp *iat_EndDialog
.globl GetDlgItem
GetDlgItem:
    jmp *iat_GetDlgItem
#endif
#ifdef WITH_DIALOG
.globl CreateDialogParamA
CreateDialogParamA:
    jmp *iat_CreateDialogParamA
.globl IsDialogMessageA
IsDialogMessageA:
    jmp *iat_IsDialogMessageA
.globl GetDlgCtrlID
GetDlgCtrlID:
    jmp *iat_GetDlgCtrlID
.globl GetDlgItemTextA
GetDlgItemTextA:
    jmp *iat_GetDlgItemTextA
.globl SetDlgItemTextA
SetDlgItemTextA:
    jmp *iat_SetDlgItemTextA
.globl GetFocus
GetFocus:
    jmp *iat_GetFocus
.globl GetLastActivePopup
GetLastActivePopup:
    jmp *iat_GetLastActivePopup
#ifdef WITH_FIND
.globl RegisterWindowMessageA
RegisterWindowMessageA:
    jmp *iat_RegisterWindowMessageA
.globl FindTextA
FindTextA:
    jmp *iat_FindTextA
.globl CommDlgExtendedError
CommDlgExtendedError:
    jmp *iat_CommDlgExtendedError
#ifdef WITH_FILEPICK
.globl GetOpenFileNameA
GetOpenFileNameA:
    jmp *iat_GetOpenFileNameA
.globl GetSaveFileNameA
GetSaveFileNameA:
    jmp *iat_GetSaveFileNameA
#endif
#endif
#ifdef WITH_DIALOG_EDIT
.globl SendDlgItemMessageA
SendDlgItemMessageA:
    jmp *iat_SendDlgItemMessageA
.globl SendMessageA
SendMessageA:
    jmp *iat_SendMessageA
.globl SetFocus
SetFocus:
    jmp *iat_SetFocus
.globl GetWindowTextA
GetWindowTextA:
    jmp *iat_GetWindowTextA
.globl SetWindowTextA
SetWindowTextA:
    jmp *iat_SetWindowTextA
#endif
#endif
.globl GetMenu
GetMenu:
    jmp *iat_GetMenu
.globl GetSubMenu
GetSubMenu:
    jmp *iat_GetSubMenu
.globl EnableMenuItem
EnableMenuItem:
    jmp *iat_EnableMenuItem
.globl CheckMenuItem
CheckMenuItem:
    jmp *iat_CheckMenuItem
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
.globl LoadAcceleratorsA
LoadAcceleratorsA:
    jmp *iat_LoadAcceleratorsA
.globl TranslateAcceleratorA
TranslateAcceleratorA:
    jmp *iat_TranslateAcceleratorA
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
#ifdef WITH_FIND
    .long ilt_COMDLG32-0x400000,0,0,dll_COMDLG32-0x400000,iat_COMDLG32-0x400000
#endif
#ifdef WITH_ABOUT
    .long ilt_SHELL32-0x400000,0,0,dll_SHELL32-0x400000,iat_SHELL32-0x400000
#endif
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
#ifdef WITH_DIALOG
    .long api_lstrcmpA-0x400000
#ifdef WITH_FILEPICK
    .long api__lopen-0x400000
    .long api__lread-0x400000
    .long api__lclose-0x400000
    .long api__lcreat-0x400000
    .long api__lwrite-0x400000
#endif
#endif
    .long api_GetModuleHandleA-0x400000
    .long 0
ilt_USER32:
    .long api_LoadAcceleratorsA-0x400000
    .long api_TranslateAcceleratorA-0x400000
    .long api_RegisterClassExA-0x400000
    .long api_LoadCursorA-0x400000
#ifdef WITH_ABOUT
    .long api_LoadIconA-0x400000
#endif
#ifdef WITH_SYSMENU
    .long api_GetSystemMenu-0x400000
#endif
#ifdef WITH_DIALOG
#ifdef WITH_MODAL
    .long api_DialogBoxParamA-0x400000
    .long api_EndDialog-0x400000
    .long api_GetDlgItem-0x400000
#endif
    .long api_CreateDialogParamA-0x400000
    .long api_IsDialogMessageA-0x400000
    .long api_GetDlgCtrlID-0x400000
    .long api_GetDlgItemTextA-0x400000
    .long api_SetDlgItemTextA-0x400000
    .long api_GetFocus-0x400000
    .long api_GetLastActivePopup-0x400000
#ifdef WITH_FIND
    .long api_RegisterWindowMessageA-0x400000
#endif
#ifdef WITH_DIALOG_EDIT
    .long api_SendDlgItemMessageA-0x400000
    .long api_SendMessageA-0x400000
    .long api_SetFocus-0x400000
    .long api_GetWindowTextA-0x400000
    .long api_SetWindowTextA-0x400000
#endif
#endif
    .long api_GetMenu-0x400000
    .long api_GetSubMenu-0x400000
    .long api_EnableMenuItem-0x400000
    .long api_CheckMenuItem-0x400000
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
#ifdef WITH_FIND
ilt_COMDLG32:
    .long api_FindTextA-0x400000
    .long api_CommDlgExtendedError-0x400000
#ifdef WITH_FILEPICK
    .long api_GetOpenFileNameA-0x400000
    .long api_GetSaveFileNameA-0x400000
#endif
    .long 0
#endif
#ifdef WITH_ABOUT
ilt_SHELL32:
    .long api_ShellAboutA-0x400000
    .long 0
#endif
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
#ifdef WITH_DIALOG
iat_lstrcmpA: .long api_lstrcmpA-0x400000
#ifdef WITH_FILEPICK
iat__lopen: .long api__lopen-0x400000
iat__lread: .long api__lread-0x400000
iat__lclose: .long api__lclose-0x400000
iat__lcreat: .long api__lcreat-0x400000
iat__lwrite: .long api__lwrite-0x400000
#endif
#endif
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
    .long 0
iat_USER32:
iat_LoadAcceleratorsA: .long api_LoadAcceleratorsA-0x400000
iat_TranslateAcceleratorA: .long api_TranslateAcceleratorA-0x400000
iat_RegisterClassExA: .long api_RegisterClassExA-0x400000
iat_LoadCursorA: .long api_LoadCursorA-0x400000
#ifdef WITH_ABOUT
iat_LoadIconA: .long api_LoadIconA-0x400000
#endif
#ifdef WITH_SYSMENU
iat_GetSystemMenu: .long api_GetSystemMenu-0x400000
#endif
#ifdef WITH_DIALOG
#ifdef WITH_MODAL
iat_DialogBoxParamA: .long api_DialogBoxParamA-0x400000
iat_EndDialog: .long api_EndDialog-0x400000
iat_GetDlgItem: .long api_GetDlgItem-0x400000
#endif
iat_CreateDialogParamA: .long api_CreateDialogParamA-0x400000
iat_IsDialogMessageA: .long api_IsDialogMessageA-0x400000
iat_GetDlgCtrlID: .long api_GetDlgCtrlID-0x400000
iat_GetDlgItemTextA: .long api_GetDlgItemTextA-0x400000
iat_SetDlgItemTextA: .long api_SetDlgItemTextA-0x400000
iat_GetFocus: .long api_GetFocus-0x400000
iat_GetLastActivePopup: .long api_GetLastActivePopup-0x400000
#ifdef WITH_FIND
iat_RegisterWindowMessageA: .long api_RegisterWindowMessageA-0x400000
#endif
#ifdef WITH_DIALOG_EDIT
iat_SendDlgItemMessageA: .long api_SendDlgItemMessageA-0x400000
iat_SendMessageA: .long api_SendMessageA-0x400000
iat_SetFocus: .long api_SetFocus-0x400000
iat_GetWindowTextA: .long api_GetWindowTextA-0x400000
iat_SetWindowTextA: .long api_SetWindowTextA-0x400000
#endif
#endif
iat_GetMenu: .long api_GetMenu-0x400000
iat_GetSubMenu: .long api_GetSubMenu-0x400000
iat_EnableMenuItem: .long api_EnableMenuItem-0x400000
iat_CheckMenuItem: .long api_CheckMenuItem-0x400000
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
#ifdef WITH_FIND
iat_COMDLG32:
iat_FindTextA: .long api_FindTextA-0x400000
iat_CommDlgExtendedError: .long api_CommDlgExtendedError-0x400000
#ifdef WITH_FILEPICK
iat_GetOpenFileNameA: .long api_GetOpenFileNameA-0x400000
iat_GetSaveFileNameA: .long api_GetSaveFileNameA-0x400000
#endif
    .long 0
#endif
#ifdef WITH_ABOUT
iat_SHELL32:
iat_ShellAboutA: .long api_ShellAboutA-0x400000
    .long 0
#endif
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
#ifdef WITH_DIALOG
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
#ifdef WITH_FILEPICK
api__lopen: .word 0
    .asciz "_lopen"
api__lread: .word 0
    .asciz "_lread"
api__lclose: .word 0
    .asciz "_lclose"
api__lcreat: .word 0
    .asciz "_lcreat"
api__lwrite: .word 0
    .asciz "_lwrite"
#endif
#endif
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_RegisterClassExA: .word 0
    .asciz "RegisterClassExA"
api_LoadCursorA: .word 0
    .asciz "LoadCursorA"
#ifdef WITH_SYSMENU
api_GetSystemMenu: .word 0
    .asciz "GetSystemMenu"
#endif
#ifdef WITH_DIALOG
#ifdef WITH_MODAL
api_DialogBoxParamA: .word 0
    .asciz "DialogBoxParamA"
api_EndDialog: .word 0
    .asciz "EndDialog"
api_GetDlgItem: .word 0
    .asciz "GetDlgItem"
#endif
api_CreateDialogParamA: .word 0
    .asciz "CreateDialogParamA"
api_IsDialogMessageA: .word 0
    .asciz "IsDialogMessageA"
api_GetDlgCtrlID: .word 0
    .asciz "GetDlgCtrlID"
api_GetDlgItemTextA: .word 0
    .asciz "GetDlgItemTextA"
api_SetDlgItemTextA: .word 0
    .asciz "SetDlgItemTextA"
api_GetFocus: .word 0
    .asciz "GetFocus"
api_GetLastActivePopup: .word 0
    .asciz "GetLastActivePopup"
#ifdef WITH_FIND
api_RegisterWindowMessageA: .word 0
    .asciz "RegisterWindowMessageA"
api_FindTextA: .word 0
    .asciz "FindTextA"
api_CommDlgExtendedError: .word 0
    .asciz "CommDlgExtendedError"
#ifdef WITH_FILEPICK
api_GetOpenFileNameA: .word 0
    .asciz "GetOpenFileNameA"
api_GetSaveFileNameA: .word 0
    .asciz "GetSaveFileNameA"
#endif
#endif
#ifdef WITH_DIALOG_EDIT
api_SendDlgItemMessageA: .word 0
    .asciz "SendDlgItemMessageA"
api_SendMessageA: .word 0
    .asciz "SendMessageA"
api_SetFocus: .word 0
    .asciz "SetFocus"
api_GetWindowTextA: .word 0
    .asciz "GetWindowTextA"
api_SetWindowTextA: .word 0
    .asciz "SetWindowTextA"
#endif
#endif
api_GetMenu: .word 0
    .asciz "GetMenu"
api_GetSubMenu: .word 0
    .asciz "GetSubMenu"
api_EnableMenuItem: .word 0
    .asciz "EnableMenuItem"
api_CheckMenuItem: .word 0
    .asciz "CheckMenuItem"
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
api_LoadAcceleratorsA: .word 0
    .asciz "LoadAcceleratorsA"
api_TranslateAcceleratorA: .word 0
    .asciz "TranslateAcceleratorA"
#ifdef WITH_ABOUT
api_LoadIconA: .word 0
    .asciz "LoadIconA"
api_ShellAboutA: .word 0
    .asciz "ShellAboutA"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
#ifdef WITH_FIND
dll_COMDLG32: .asciz "COMDLG32.DLL"
#endif

#ifdef WITH_ABOUT
dll_SHELL32: .asciz "SHELL32.DLL"
#endif
