/* Original printer default-query fixture imports. */
.text
.irp api,ExitProcess,GlobalAlloc,GlobalLock,GlobalUnlock,GlobalFree
.globl \api
\api:
    jmp *iat_\api
.endr
.irp api,PageSetupDlgA,CommDlgExtendedError
.globl \api
\api:
    jmp *iat_\api
.endr
#ifndef SETUP_NOGDI
.irp api,CreateDCA,StartDocA,StartPage,EndPage,EndDoc,DeleteDC,GetDeviceCaps,SetMapMode,SetWindowExtEx,SetViewportExtEx,LPtoDP,TextOutA
.globl \api
\api:
    jmp *iat_\api
.endr
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_COMDLG32-0x400000,0,0,dll_COMDLG32-0x400000,iat_COMDLG32-0x400000
#ifndef SETUP_NOGDI
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
#endif
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GlobalAlloc-0x400000
    .long api_GlobalLock-0x400000
    .long api_GlobalUnlock-0x400000
    .long api_GlobalFree-0x400000
    .long 0
ilt_COMDLG32:
    .long api_PageSetupDlgA-0x400000
    .long api_CommDlgExtendedError-0x400000
    .long 0
#ifndef SETUP_NOGDI
ilt_GDI32:
    .long api_CreateDCA-0x400000
    .long api_StartDocA-0x400000
    .long api_StartPage-0x400000
    .long api_EndPage-0x400000
    .long api_EndDoc-0x400000
    .long api_DeleteDC-0x400000
    .long api_GetDeviceCaps-0x400000
    .long api_SetMapMode-0x400000
    .long api_SetWindowExtEx-0x400000
    .long api_SetViewportExtEx-0x400000
    .long api_LPtoDP-0x400000
    .long api_TextOutA-0x400000
    .long 0
#endif
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess:    .long api_ExitProcess-0x400000
iat_GlobalAlloc:    .long api_GlobalAlloc-0x400000
iat_GlobalLock:    .long api_GlobalLock-0x400000
iat_GlobalUnlock:    .long api_GlobalUnlock-0x400000
iat_GlobalFree:    .long api_GlobalFree-0x400000
    .long 0
iat_COMDLG32:
iat_PageSetupDlgA:    .long api_PageSetupDlgA-0x400000
iat_CommDlgExtendedError:    .long api_CommDlgExtendedError-0x400000
    .long 0
#ifndef SETUP_NOGDI
iat_GDI32:
iat_CreateDCA:    .long api_CreateDCA-0x400000
iat_StartDocA:    .long api_StartDocA-0x400000
iat_StartPage:    .long api_StartPage-0x400000
iat_EndPage:    .long api_EndPage-0x400000
iat_EndDoc:    .long api_EndDoc-0x400000
iat_DeleteDC:    .long api_DeleteDC-0x400000
iat_GetDeviceCaps:    .long api_GetDeviceCaps-0x400000
iat_SetMapMode:    .long api_SetMapMode-0x400000
iat_SetWindowExtEx:    .long api_SetWindowExtEx-0x400000
iat_SetViewportExtEx:    .long api_SetViewportExtEx-0x400000
iat_LPtoDP:    .long api_LPtoDP-0x400000
iat_TextOutA:    .long api_TextOutA-0x400000
    .long 0
#endif
.section .idata$6,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
    .balign 2
api_ExitProcess: .short 0
    .asciz "ExitProcess"
    .balign 2
api_GlobalAlloc: .short 0
    .asciz "GlobalAlloc"
    .balign 2
api_GlobalLock: .short 0
    .asciz "GlobalLock"
    .balign 2
api_GlobalUnlock: .short 0
    .asciz "GlobalUnlock"
    .balign 2
api_GlobalFree: .short 0
    .asciz "GlobalFree"

dll_COMDLG32: .asciz "COMDLG32.DLL"
    .balign 2
api_PageSetupDlgA: .short 0
    .asciz "PageSetupDlgA"
    .balign 2
api_CommDlgExtendedError: .short 0
    .asciz "CommDlgExtendedError"

#ifndef SETUP_NOGDI
dll_GDI32: .asciz "GDI32.DLL"
    .balign 2
api_CreateDCA: .short 0
    .asciz "CreateDCA"
    .balign 2
api_StartDocA: .short 0
    .asciz "StartDocA"
    .balign 2
api_StartPage: .short 0
    .asciz "StartPage"
    .balign 2
api_EndPage: .short 0
    .asciz "EndPage"
    .balign 2
api_EndDoc: .short 0
    .asciz "EndDoc"
    .balign 2
api_DeleteDC: .short 0
    .asciz "DeleteDC"
    .balign 2
api_GetDeviceCaps: .short 0
    .asciz "GetDeviceCaps"
    .balign 2
api_SetMapMode: .short 0
    .asciz "SetMapMode"
    .balign 2
api_SetWindowExtEx: .short 0
    .asciz "SetWindowExtEx"
    .balign 2
api_SetViewportExtEx: .short 0
    .asciz "SetViewportExtEx"
    .balign 2
api_LPtoDP: .short 0
    .asciz "LPtoDP"
    .balign 2
api_TextOutA: .short 0
    .asciz "TextOutA"

#endif
