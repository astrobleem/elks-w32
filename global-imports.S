/* Original PE32 ordinary global-heap witness imports. */
.text
#ifdef WITH_FILEMETA
.globl FindFirstFileA
FindFirstFileA:
    jmp *iat_FindFirstFileA
.globl FindClose
FindClose:
    jmp *iat_FindClose
#endif
#ifdef WITH_FILESAVE
.globl _lcreat
_lcreat:
    jmp *iat_lcreat
.globl _lwrite
_lwrite:
    jmp *iat_lwrite
#endif
#ifdef WITH_FILEIO
.globl _lopen
_lopen:
    jmp *iat_lopen
.globl _lread
_lread:
    jmp *iat_lread
.globl _lclose
_lclose:
    jmp *iat_lclose
.globl _llseek
_llseek:
    jmp *iat_llseek
#endif
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl GlobalAlloc
GlobalAlloc:
    jmp *iat_GlobalAlloc
.globl GlobalLock
GlobalLock:
    jmp *iat_GlobalLock
.globl GlobalUnlock
GlobalUnlock:
    jmp *iat_GlobalUnlock
.globl GlobalFree
GlobalFree:
    jmp *iat_GlobalFree
.globl LocalAlloc
LocalAlloc:
    jmp *iat_LocalAlloc
.globl LocalFree
LocalFree:
    jmp *iat_LocalFree
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
.globl lstrlenA
lstrlenA:
    jmp *iat_lstrlenA
.globl lstrcpynA
lstrcpynA:
    jmp *iat_lstrcpynA
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_GlobalAlloc-0x400000
    .long api_GlobalLock-0x400000
    .long api_GlobalUnlock-0x400000
    .long api_GlobalFree-0x400000
    .long api_LocalAlloc-0x400000
    .long api_LocalFree-0x400000
    .long api_GetLastError-0x400000
    .long api_lstrlenA-0x400000
    .long api_lstrcpynA-0x400000
    .long api_lstrcmpA-0x400000
#ifdef WITH_FILEMETA
    .long api_FindFirstFileA-0x400000
    .long api_FindClose-0x400000
#endif
#ifdef WITH_FILESAVE
    .long api_lcreat-0x400000
    .long api_lwrite-0x400000
#endif
#ifdef WITH_FILEIO
    .long api_lopen-0x400000
    .long api_lread-0x400000
    .long api_lclose-0x400000
    .long api_llseek-0x400000
#endif
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_GlobalAlloc: .long api_GlobalAlloc-0x400000
iat_GlobalLock: .long api_GlobalLock-0x400000
iat_GlobalUnlock: .long api_GlobalUnlock-0x400000
iat_GlobalFree: .long api_GlobalFree-0x400000
iat_LocalAlloc: .long api_LocalAlloc-0x400000
iat_LocalFree: .long api_LocalFree-0x400000
iat_GetLastError: .long api_GetLastError-0x400000
iat_lstrlenA: .long api_lstrlenA-0x400000
iat_lstrcpynA: .long api_lstrcpynA-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
#ifdef WITH_FILEMETA
iat_FindFirstFileA: .long api_FindFirstFileA-0x400000
iat_FindClose: .long api_FindClose-0x400000
#endif
#ifdef WITH_FILESAVE
iat_lcreat: .long api_lcreat-0x400000
iat_lwrite: .long api_lwrite-0x400000
#endif
#ifdef WITH_FILEIO
iat_lopen: .long api_lopen-0x400000
iat_lread: .long api_lread-0x400000
iat_lclose: .long api_lclose-0x400000
iat_llseek: .long api_llseek-0x400000
#endif
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_GlobalAlloc: .word 0
    .asciz "GlobalAlloc"
api_GlobalLock: .word 0
    .asciz "GlobalLock"
api_GlobalUnlock: .word 0
    .asciz "GlobalUnlock"
api_GlobalFree: .word 0
    .asciz "GlobalFree"
api_LocalAlloc: .word 0
    .asciz "LocalAlloc"
api_LocalFree: .word 0
    .asciz "LocalFree"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_lstrlenA: .word 0
    .asciz "lstrlenA"
api_lstrcpynA: .word 0
    .asciz "lstrcpynA"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
#ifdef WITH_FILEMETA
api_FindFirstFileA: .word 0
    .asciz "FindFirstFileA"
api_FindClose: .word 0
    .asciz "FindClose"
#endif
#ifdef WITH_FILESAVE
api_lcreat: .word 0
    .asciz "_lcreat"
api_lwrite: .word 0
    .asciz "_lwrite"
#endif
#ifdef WITH_FILEIO
api_lopen: .word 0
    .asciz "_lopen"
api_lread: .word 0
    .asciz "_lread"
api_lclose: .word 0
    .asciz "_lclose"
api_llseek: .word 0
    .asciz "_llseek"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
