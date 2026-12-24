/* Original CreateFileA compatibility fixture imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl CreateFileA
CreateFileA:
    jmp *iat_CreateFileA
.globl _lread
_lread:
    jmp *iat__lread
.globl _lwrite
_lwrite:
    jmp *iat__lwrite
.globl _llseek
_llseek:
    jmp *iat__llseek
.globl _lclose
_lclose:
    jmp *iat__lclose
#ifndef CF_ONLY
.globl _lopen
_lopen:
    jmp *iat__lopen
#endif
.section .idata$2,"aw"
    .long ilt_K32-0x400000,0,0,dll_K32-0x400000,iat_K32-0x400000
.section .idata$4,"aw"
ilt_K32:
    .long api_ExitProcess-0x400000
    .long api_GetLastError-0x400000
    .long api_CreateFileA-0x400000
    .long api__lread-0x400000
    .long api__lwrite-0x400000
    .long api__llseek-0x400000
    .long api__lclose-0x400000
#ifndef CF_ONLY
    .long api__lopen-0x400000
#endif
    .long 0
.section .idata$5,"aw"
iat_K32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat_CreateFileA: .long api_CreateFileA-0x400000
iat__lread: .long api__lread-0x400000
iat__lwrite: .long api__lwrite-0x400000
iat__llseek: .long api__llseek-0x400000
iat__lclose: .long api__lclose-0x400000
#ifndef CF_ONLY
iat__lopen: .long api__lopen-0x400000
#endif
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_CreateFileA: .word 0
    .asciz "CreateFileA"
api__lread: .word 0
    .asciz "_lread"
api__lwrite: .word 0
    .asciz "_lwrite"
api__llseek: .word 0
    .asciz "_llseek"
api__lclose: .word 0
    .asciz "_lclose"
#ifndef CF_ONLY
api__lopen: .word 0
    .asciz "_lopen"
#endif
.section .idata$7,"aw"
dll_K32: .asciz "KERNEL32.DLL"
