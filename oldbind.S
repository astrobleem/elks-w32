/* Original PE32 with five descriptor records, old bound thunk values
 * which must be discarded, and one ordinary unbound descriptor. */
.text
.globl entry
entry:
    push $0
    call *iat_module
    cmp $0x400000,%eax
    jne fail
    mov %eax,%ebx
    call *iat_line
    cmpb $'"',(%eax)
    jne fail
    mov %eax,%esi
    push %esi
    call *iat_length
    cmp $13,%eax
    jne fail
    push $string
    push $string
    call *iat_compare
    cmp $0,%eax
    jne fail
    push $1
    push $sentinel
    push $1
    push %ebx
    call *iat_string
    cmp $0,%eax
    jne fail
    cmpb $0x4d,sentinel
    jne fail
    push $75
    call *iat_exit
fail:
    push $23
    call *iat_exit
.data
string: .asciz "original"
sentinel: .byte 0x4d
.section .idata$2,"aw"
    .long ilt1 - 0x400000,0x12345678,0xffffffff,dll_k - 0x400000,iat1 - 0x400000
    .long ilt2 - 0x400000,0x12345678,0xffffffff,dll_u - 0x400000,iat2 - 0x400000
    .long ilt3 - 0x400000,0,0,dll_k - 0x400000,iat3 - 0x400000
    .long ilt4 - 0x400000,0x12345678,0xffffffff,dll_k - 0x400000,iat4 - 0x400000
    .long ilt5 - 0x400000,0x12345678,0xffffffff,dll_k - 0x400000,iat5 - 0x400000
.section .idata$4,"aw"
ilt1: .long api_module - 0x400000,api_line - 0x400000,0
ilt2: .long api_string - 0x400000,0
ilt3: .long api_length - 0x400000,0
ilt4: .long api_compare - 0x400000,0
ilt5: .long api_exit - 0x400000,0
.section .idata$5,"aw"
iat1:
iat_module: .long 0x11223344
iat_line: .long 0x22334455
    .long 0
iat2:
iat_string: .long 0x33445566,0
iat3:
iat_length: .long api_length - 0x400000,0
iat4:
iat_compare: .long 0x44556677,0
iat5:
iat_exit: .long 0x55667788,0
.section .idata$6,"aw"
api_module: .word 0
    .asciz "GetModuleHandleA"
api_line: .word 0
    .asciz "GetCommandLineA"
api_string: .word 0
    .asciz "LoadStringA"
api_length: .word 0
    .asciz "lstrlenA"
api_compare: .word 0
    .asciz "lstrcmpA"
api_exit: .word 0
    .asciz "ExitProcess"
.section .idata$7,"aw"
dll_k: .asciz "KERNEL32.DLL"
dll_u: .asciz "USER32.DLL"
