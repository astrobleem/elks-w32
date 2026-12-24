/* Original terminal alert fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl SetLastError
SetLastError:
    jmp *iat_SetLastError
.globl MessageBeep
MessageBeep:
    jmp *iat_MessageBeep
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetLastError-0x400000
    .long api_SetLastError-0x400000
    .long 0
ilt_USER32:
    .long api_MessageBeep-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat_SetLastError: .long api_SetLastError-0x400000
    .long 0
iat_USER32:
iat_MessageBeep: .long api_MessageBeep-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_SetLastError: .word 0
    .asciz "SetLastError"
api_MessageBeep: .word 0
    .asciz "MessageBeep"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
