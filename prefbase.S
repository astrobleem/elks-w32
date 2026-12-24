/* Original PE32 fixed guest-base witness; real linker-generated HIGHLOW
 * relocations describe absolute references that must not be moved. */
.text
.globl entry
entry:
    mov $data_ptr,%eax
    cmp $0x602000,%eax
    jne fail
    mov (%eax),%edx
    cmp $0x601000,%edx
    jne fail
    mov 4(%eax),%edx
    cmp $0x602000,%edx
    jne fail
    push $74
    call *iat
fail:
    push $22
    call *iat
.data
data_ptr:
    .long entry
    .long data_ptr
.section .idata$2,"aw"
    /* Fixed section layout for this test: PE import fields are RVAs,
       not base-relocatable virtual addresses. */
    .long 0x4028,0,0,0x4046,0x4030
.section .idata$4,"aw"
ilt:
    .long 0x4038,0
.section .idata$5,"aw"
iat:
    .long 0x4038,0
.section .idata$6,"aw"
api: .word 0
    .asciz "ExitProcess"
.section .idata$7,"aw"
dll: .asciz "KERNEL32.DLL"
