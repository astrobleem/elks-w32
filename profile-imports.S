/* Independent console profile fixture imports. */
.text
.globl ExitProcess
ExitProcess: jmp *iat_ExitProcess
.globl GetProfileStringA
GetProfileStringA: jmp *iat_GetProfileStringA
.globl GetLastError
GetLastError: jmp *iat_GetLastError
.globl lstrcmpA
lstrcmpA: jmp *iat_lstrcmpA
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GetProfileStringA-0x400000
    .long api_GetLastError-0x400000
    .long api_lstrcmpA-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GetProfileStringA: .long api_GetProfileStringA-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GetProfileStringA: .word 0
    .asciz "GetProfileStringA"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
dll_KERNEL32: .asciz "KERNEL32.dll"
