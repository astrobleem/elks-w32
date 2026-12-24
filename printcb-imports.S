/* Original virtual printer lifecycle fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl _lcreat
_lcreat:
    jmp *iat__lcreat
.globl CreateDCA
CreateDCA:
    jmp *iat_CreateDCA
.globl StartDocA
StartDocA:
    jmp *iat_StartDocA
.globl StartPage
StartPage:
    jmp *iat_StartPage
.globl EndPage
EndPage:
    jmp *iat_EndPage
.globl EndDoc
EndDoc:
    jmp *iat_EndDoc
.globl SetAbortProc
SetAbortProc:
    jmp *iat_SetAbortProc
.globl AbortDoc
AbortDoc:
    jmp *iat_AbortDoc
.globl DeleteDC
DeleteDC:
    jmp *iat_DeleteDC
.globl TextOutA
TextOutA:
    jmp *iat_TextOutA
.globl GetDeviceCaps
GetDeviceCaps:
    jmp *iat_GetDeviceCaps
.globl SetBkMode
SetBkMode:
    jmp *iat_SetBkMode
#ifdef PRINT_CB_GUI
.globl RegisterClassA
RegisterClassA: jmp *iat_RegisterClassA
.globl CreateWindowExA
CreateWindowExA: jmp *iat_CreateWindowExA
.globl DestroyWindow
DestroyWindow: jmp *iat_DestroyWindow
.globl DefWindowProcA
DefWindowProcA: jmp *iat_DefWindowProcA
.globl GetModuleHandleA
GetModuleHandleA: jmp *iat_GetModuleHandleA
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
#ifdef PRINT_CB_GUI
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
#endif
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api__lcreat-0x400000
#ifdef PRINT_CB_GUI
    .long api_GetModuleHandleA-0x400000
#endif
    .long 0
ilt_GDI32:
    .long api_CreateDCA-0x400000
    .long api_StartDocA-0x400000
    .long api_StartPage-0x400000
    .long api_EndPage-0x400000
    .long api_EndDoc-0x400000
    .long api_SetAbortProc-0x400000
    .long api_AbortDoc-0x400000
    .long api_DeleteDC-0x400000
    .long api_TextOutA-0x400000
    .long api_GetDeviceCaps-0x400000
    .long api_SetBkMode-0x400000
    .long 0
#ifdef PRINT_CB_GUI
ilt_USER32:
    .long api_RegisterClassA-0x400000
    .long api_CreateWindowExA-0x400000
    .long api_DestroyWindow-0x400000
    .long api_DefWindowProcA-0x400000
    .long 0
#endif
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat__lcreat: .long api__lcreat-0x400000
#ifdef PRINT_CB_GUI
iat_GetModuleHandleA: .long api_GetModuleHandleA-0x400000
#endif
    .long 0
iat_GDI32:
iat_CreateDCA: .long api_CreateDCA-0x400000
iat_StartDocA: .long api_StartDocA-0x400000
iat_StartPage: .long api_StartPage-0x400000
iat_EndPage: .long api_EndPage-0x400000
iat_EndDoc: .long api_EndDoc-0x400000
iat_SetAbortProc: .long api_SetAbortProc-0x400000
iat_AbortDoc: .long api_AbortDoc-0x400000
iat_DeleteDC: .long api_DeleteDC-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
iat_GetDeviceCaps: .long api_GetDeviceCaps-0x400000
iat_SetBkMode: .long api_SetBkMode-0x400000
    .long 0
#ifdef PRINT_CB_GUI
iat_USER32:
iat_RegisterClassA: .long api_RegisterClassA-0x400000
iat_CreateWindowExA: .long api_CreateWindowExA-0x400000
iat_DestroyWindow: .long api_DestroyWindow-0x400000
iat_DefWindowProcA: .long api_DefWindowProcA-0x400000
    .long 0
#endif
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api__lcreat: .word 0
    .asciz "_lcreat"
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
api_AbortDoc: .word 0
    .asciz "AbortDoc"
api_DeleteDC: .word 0
    .asciz "DeleteDC"
api_TextOutA: .word 0
    .asciz "TextOutA"
api_GetDeviceCaps: .word 0
    .asciz "GetDeviceCaps"
api_SetBkMode: .word 0
    .asciz "SetBkMode"
#ifdef PRINT_CB_GUI
api_RegisterClassA: .word 0
    .asciz "RegisterClassA"
api_CreateWindowExA: .word 0
    .asciz "CreateWindowExA"
api_DestroyWindow: .word 0
    .asciz "DestroyWindow"
api_DefWindowProcA: .word 0
    .asciz "DefWindowProcA"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_GDI32: .asciz "GDI32.DLL"

#ifdef PRINT_CB_GUI
dll_USER32: .asciz "USER32.DLL"
#endif
