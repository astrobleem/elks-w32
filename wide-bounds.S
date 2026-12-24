/* Original isolated memory-range witness. Check a legitimate dword write
 * crossing the owned 32KiB chunk boundary, then require a read extending
 * beyond the declared BSS region to stop safely. */
.bss
.balign 4
boundary:
.space 70000
.text
.globl entry
entry:
    movl $0x12345678,boundary+32766
    mov boundary+32766,%eax
    cmp $0x12345678,%eax
    jne mismatch
    mov boundary+69998,%eax
    push $5
    call ExitProcess
mismatch:
    push $6
    call ExitProcess
