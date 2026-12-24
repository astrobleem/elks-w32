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
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_GDI32-0x400000,0,0,dll_GDI32-0x400000,iat_GDI32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api__lcreat-0x400000
    .long 0
ilt_GDI32:
    .long api_CreateDCA-0x400000
    .long api_StartDocA-0x400000
    .long api_StartPage-0x400000
    .long api_EndPage-0x400000
    .long api_EndDoc-0x400000
    .long api_AbortDoc-0x400000
    .long api_DeleteDC-0x400000
    .long api_TextOutA-0x400000
    .long api_GetDeviceCaps-0x400000
    .long api_SetBkMode-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat__lcreat: .long api__lcreat-0x400000
    .long 0
iat_GDI32:
iat_CreateDCA: .long api_CreateDCA-0x400000
iat_StartDocA: .long api_StartDocA-0x400000
iat_StartPage: .long api_StartPage-0x400000
iat_EndPage: .long api_EndPage-0x400000
iat_EndDoc: .long api_EndDoc-0x400000
iat_AbortDoc: .long api_AbortDoc-0x400000
iat_DeleteDC: .long api_DeleteDC-0x400000
iat_TextOutA: .long api_TextOutA-0x400000
iat_GetDeviceCaps: .long api_GetDeviceCaps-0x400000
iat_SetBkMode: .long api_SetBkMode-0x400000
    .long 0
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
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_GDI32: .asciz "GDI32.DLL"
