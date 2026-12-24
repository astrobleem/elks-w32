/* Original PE32 ASCII witness imports. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl lstrcpynA
lstrcpynA:
    jmp *iat_lstrcpynA
.globl lstrcatA
lstrcatA:
    jmp *iat_lstrcatA
.globl lstrcmpiA
lstrcmpiA:
    jmp *iat_lstrcmpiA
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.globl lstrlenA
lstrlenA:
    jmp *iat_lstrlenA
.globl CharNextA
CharNextA:
    jmp *iat_CharNextA
.globl CharPrevA
CharPrevA:
    jmp *iat_CharPrevA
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
    .long ilt_USER32-0x400000,0,0,dll_USER32-0x400000,iat_USER32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_lstrcpynA-0x400000
    .long api_lstrcatA-0x400000
    .long api_lstrcmpiA-0x400000
    .long api_lstrcmpA-0x400000
    .long api_lstrlenA-0x400000
#ifdef WITH_LOCAL
    .long api_LocalAlloc-0x400000
    .long api_LocalLock-0x400000
    .long api_LocalUnlock-0x400000
    .long api_LocalFree-0x400000
#endif
    .long 0
ilt_USER32:
    .long api_CharNextA-0x400000
    .long api_CharPrevA-0x400000
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_lstrcpynA: .long api_lstrcpynA-0x400000
iat_lstrcatA: .long api_lstrcatA-0x400000
iat_lstrcmpiA: .long api_lstrcmpiA-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
iat_lstrlenA: .long api_lstrlenA-0x400000
#ifdef WITH_LOCAL
iat_LocalAlloc: .long api_LocalAlloc-0x400000
iat_LocalLock: .long api_LocalLock-0x400000
iat_LocalUnlock: .long api_LocalUnlock-0x400000
iat_LocalFree: .long api_LocalFree-0x400000
#endif
    .long 0
iat_USER32:
iat_CharNextA: .long api_CharNextA-0x400000
iat_CharPrevA: .long api_CharPrevA-0x400000
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_lstrcpynA: .word 0
    .asciz "lstrcpynA"
api_lstrcatA: .word 0
    .asciz "lstrcatA"
api_lstrcmpiA: .word 0
    .asciz "lstrcmpiA"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_lstrlenA: .word 0
    .asciz "lstrlenA"
api_CharNextA: .word 0
    .asciz "CharNextA"
api_CharPrevA: .word 0
    .asciz "CharPrevA"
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
dll_USER32: .asciz "USER32.DLL"
