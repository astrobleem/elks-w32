/* Original fixture imports, only fixed known Kernel32 operations. */
.text
.globl ExitProcess
ExitProcess: jmp *iat_ExitProcess
.globl GetLastError
GetLastError: jmp *iat_GetLastError
.globl _lopen
_lopen: jmp *iat__lopen
.globl _lcreat
_lcreat: jmp *iat__lcreat
.globl _lread
_lread: jmp *iat__lread
.globl _lwrite
_lwrite: jmp *iat__lwrite
.globl _lclose
_lclose: jmp *iat__lclose
.globl _llseek
_llseek: jmp *iat__llseek
.globl DeleteFileA
DeleteFileA: jmp *iat_DeleteFileA
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetLastError-0x400000
    .long api__lopen-0x400000
    .long api__lcreat-0x400000
    .long api__lread-0x400000
    .long api__lwrite-0x400000
    .long api__lclose-0x400000
    .long api__llseek-0x400000
    .long api_DeleteFileA-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat__lopen: .long api__lopen-0x400000
iat__lcreat: .long api__lcreat-0x400000
iat__lread: .long api__lread-0x400000
iat__lwrite: .long api__lwrite-0x400000
iat__lclose: .long api__lclose-0x400000
iat__llseek: .long api__llseek-0x400000
iat_DeleteFileA: .long api_DeleteFileA-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetLastError: .word 0
    .asciz "GetLastError"
api__lopen: .word 0
    .asciz "_lopen"
api__lcreat: .word 0
    .asciz "_lcreat"
api__lread: .word 0
    .asciz "_lread"
api__lwrite: .word 0
    .asciz "_lwrite"
api__lclose: .word 0
    .asciz "_lclose"
api__llseek: .word 0
    .asciz "_llseek"
api_DeleteFileA: .word 0
    .asciz "DeleteFileA"
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
