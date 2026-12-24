/* Original PE32 descriptors for the display-title witness. */
.text
.globl title_cwde
title_cwde:
    xor %ecx,%ecx
    mov $0x12348000,%eax
    cwde
    jnz 1f
    cmp $0xffff8000,%eax
    jne 1f
    test %eax,%eax
    mov $0x56787fff,%eax
    cwde
    jz 1f
    cmp $0x00007fff,%eax
    jne 1f
    mov $1,%eax
    ret
1:  xor %eax,%eax
    ret
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.globl GetFileTitleA
GetFileTitleA:
    jmp *iat_GetFileTitleA
#ifdef WITH_LOCAL
.globl LocalAlloc
LocalAlloc:
    jmp *iat_LocalAlloc
.globl LocalLock
LocalLock:
    jmp *iat_LocalLock
.globl LocalUnlock
LocalUnlock:
    jmp *iat_LocalUnlock
.globl LocalFree
LocalFree:
    jmp *iat_LocalFree
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_COMDLG32-0x400000,0,0,dll_COMDLG32-0x400000,iat_COMDLG32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_lstrcmpA-0x400000
#ifdef WITH_LOCAL
    .long api_LocalAlloc-0x400000
    .long api_LocalLock-0x400000
    .long api_LocalUnlock-0x400000
    .long api_LocalFree-0x400000
#endif
    .long 0
ilt_COMDLG32:
    .long api_GetFileTitleA-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
#ifdef WITH_LOCAL
iat_LocalAlloc: .long api_LocalAlloc-0x400000
iat_LocalLock: .long api_LocalLock-0x400000
iat_LocalUnlock: .long api_LocalUnlock-0x400000
iat_LocalFree: .long api_LocalFree-0x400000
#endif
    .long 0
iat_COMDLG32:
iat_GetFileTitleA: .long api_GetFileTitleA-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_GetFileTitleA: .word 0
    .asciz "GetFileTitleA"
#ifdef WITH_LOCAL
api_LocalAlloc: .word 0
    .asciz "LocalAlloc"
api_LocalLock: .word 0
    .asciz "LocalLock"
api_LocalUnlock: .word 0
    .asciz "LocalUnlock"
api_LocalFree: .word 0
    .asciz "LocalFree"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_COMDLG32: .asciz "COMDLG32.DLL"
