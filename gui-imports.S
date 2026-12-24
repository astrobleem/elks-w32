/* Two ordinary imported API calls in the GUI fixture. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat_exit
.globl MessageBoxA
MessageBoxA:
    jmp *iat_message

.section .idata$2,"aw"
    .long ilt_exit - 0x400000
    .long 0, 0
    .long dll_exit - 0x400000
    .long iat_exit - 0x400000
    .long ilt_message - 0x400000
    .long 0, 0
    .long dll_message - 0x400000
    .long iat_message - 0x400000

.section .idata$4,"aw"
ilt_exit:
    .long api_exit - 0x400000
    .long 0
ilt_message:
    .long api_message - 0x400000
    .long 0

.section .idata$5,"aw"
iat_exit:
    .long api_exit - 0x400000
    .long 0
iat_message:
    .long api_message - 0x400000
    .long 0

.section .idata$6,"aw"
api_exit:
    .word 0
    .asciz "ExitProcess"
    .align 2
api_message:
    .word 0
    .asciz "MessageBoxA"
    .align 2

.section .idata$7,"aw"
dll_exit:
    .asciz "KERNEL32.DLL"
dll_message:
    .asciz "USER32.DLL"
