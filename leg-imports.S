/* Original bounded ANSI/decimal fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl lstrlenA
lstrlenA:
    jmp *iat_lstrlenA
.globl lstrcpyA
lstrcpyA:
    jmp *iat_lstrcpyA
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.globl wsprintfA
wsprintfA:
    jmp *iat_wsprintfA
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_lstrlenA-0x400000
    .long api_lstrcpyA-0x400000
    .long api_lstrcmpA-0x400000
    .long 0
ilt_USER32:
    .long api_wsprintfA-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_lstrlenA: .long api_lstrlenA-0x400000
iat_lstrcpyA: .long api_lstrcpyA-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
    .long 0
iat_USER32:
iat_wsprintfA: .long api_wsprintfA-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_lstrlenA: .word 0
    .asciz "lstrlenA"
api_lstrcpyA: .word 0
    .asciz "lstrcpyA"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_wsprintfA: .word 0
    .asciz "wsprintfA"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
