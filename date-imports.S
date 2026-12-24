/* Original date/time-formatting witness imports. */
.text
#ifdef WITH_CLOCK
.globl GetLocalTime
GetLocalTime:
    jmp *iat_GetLocalTime
#endif
.globl ExitProcess
ExitProcess:
    jmp *iat_ExitProcess
.globl lstrcmpA
lstrcmpA:
    jmp *iat_lstrcmpA
.globl GetDateFormatA
GetDateFormatA:
    jmp *iat_GetDateFormatA
.globl GetTimeFormatA
GetTimeFormatA:
    jmp *iat_GetTimeFormatA
#ifdef WITH_LOCALE
.globl GetLocaleInfoA
GetLocaleInfoA:
    jmp *iat_GetLocaleInfoA
#endif
#ifdef WITH_ERROR
.globl GetLastError
GetLastError:
    jmp *iat_GetLastError
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,0,0,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_lstrcmpA-0x400000
    .long api_GetDateFormatA-0x400000
    .long api_GetTimeFormatA-0x400000
#ifdef WITH_CLOCK
    .long api_GetLocalTime-0x400000
#endif
#ifdef WITH_LOCALE
    .long api_GetLocaleInfoA-0x400000
#endif
#ifdef WITH_ERROR
    .long api_GetLastError-0x400000
#endif
    .long 0
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long api_ExitProcess-0x400000
iat_lstrcmpA: .long api_lstrcmpA-0x400000
iat_GetDateFormatA: .long api_GetDateFormatA-0x400000
iat_GetTimeFormatA: .long api_GetTimeFormatA-0x400000
#ifdef WITH_CLOCK
iat_GetLocalTime: .long api_GetLocalTime-0x400000
#endif
#ifdef WITH_LOCALE
iat_GetLocaleInfoA: .long api_GetLocaleInfoA-0x400000
#endif
#ifdef WITH_ERROR
iat_GetLastError: .long api_GetLastError-0x400000
#endif
    .long 0
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_GetDateFormatA: .word 0
    .asciz "GetDateFormatA"
api_GetTimeFormatA: .word 0
    .asciz "GetTimeFormatA"
#ifdef WITH_CLOCK
api_GetLocalTime: .word 0
    .asciz "GetLocalTime"
#endif
#ifdef WITH_LOCALE
api_GetLocaleInfoA: .word 0
    .asciz "GetLocaleInfoA"
#endif
#ifdef WITH_ERROR
api_GetLastError: .word 0
    .asciz "GetLastError"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
