/* Linker fixture: one PE32 import and an IA-32 stdcall jump thunk. */
.text
.globl ExitProcess
ExitProcess:
    jmp *iat

.section .idata$2,"aw"
.global import_desc
import_desc:
    .long ilt - 0x400000
    .long 0, 0
    .long name_dll - 0x400000
    .long iat - 0x400000

.section .idata$4,"aw"
ilt:
    .long api - 0x400000
    .long 0

.section .idata$5,"aw"
iat:
    .long api - 0x400000
    .long 0

.section .idata$6,"aw"
api:
    .word 0
    .asciz "ExitProcess"

.section .idata$7,"aw"
name_dll:
    .asciz "KERNEL32.DLL"
