/* A real PE32 entry point beyond 64 KiB within its own code section,
 * and a bounded dword load straddling a 64 KiB data offset. */
.text
.space 70000,0
.globl entry
entry:
    mov markers+65534,%eax
    cmp $0x37363534,%eax
    jne mismatch
    call wide_check
    push %eax
    call ExitProcess
mismatch:
    push $4
    call ExitProcess
