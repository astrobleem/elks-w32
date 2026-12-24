/* Original independent i386 PE32 fixture using MSVC-style FF /2 IAT
 * calls. Check guest-owned command-line data and exact startup fields. */
.text
.globl entry
entry:
#ifdef BAD_OUTPUT
    call *iat_line
    push %eax
    call *iat_info
#elif defined(BAD_INDIRECT)
    call *ordinary_data
#elif defined(BAD_FRAME)
    call *iat_info
#else
    mov %esp,%ebx
    call *iat_line
    cmp %ebx,%esp
    jne fail
    mov %eax,%esi
    mov $expected,%edi
check_name:
    movb (%esi),%al
    cmpb (%edi),%al
    jne fail
    cmpb $0,%al
    je name_done
    inc %esi
    inc %edi
    jmp check_name
name_done:
    call *iat_line
    cmp $0,%eax
    je fail
    /* Re-read exact same pointer: ESI is now at the terminating NUL. */
    sub $expected_end-expected-1,%esi
    cmp %esi,%eax
    jne fail
    push $info
    call *iat_info
    cmp %ebx,%esp
    jne fail
    cmpl $0x12345678,info-4
    jne fail
    cmpl $0x9abcdef0,info+68
    jne fail
    mov $info,%edx
    call check_info
    sub $76,%esp
    movl $0x10203040,(%esp)
    movl $0x50607080,72(%esp)
    lea 4(%esp),%eax
    push %eax
    call *iat_info
    cmpl $0x10203040,(%esp)
    jne fail
    cmpl $0x50607080,72(%esp)
    jne fail
    lea 4(%esp),%edx
    call check_info
    add $76,%esp
    cmp %ebx,%esp
    jne fail
    push $0
    call *iat_module
    cmp $0x400000,%eax
    jne fail
    cmp %ebx,%esp
    jne fail
    push $71
    call *iat_exit
check_info:
    cmpl $68,(%edx)
    jne fail
    add $4,%edx
    mov $16,%ecx
zero_loop:
    cmpl $0,(%edx)
    jne fail
    add $4,%edx
    dec %ecx
    jne zero_loop
    ret
#endif
fail:
    push $19
    call *iat_exit
.data
expected:
    .asciz "\"startup.exe\""
expected_end:
    .align 4
    .long 0x12345678
info:
    .fill 68,1,0xa5
    .long 0x9abcdef0
ordinary_data:
    .long 0
.section .idata$2,"aw"
    .long ilt - 0x400000
    .long 0,0
    .long dll - 0x400000
    .long iat - 0x400000
.section .idata$4,"aw"
ilt:
    .long api_line - 0x400000
    .long api_info - 0x400000
    .long api_module - 0x400000
    .long api_exit - 0x400000
    .long 0
.section .idata$5,"aw"
iat:
iat_line: .long api_line - 0x400000
iat_info: .long api_info - 0x400000
iat_module: .long api_module - 0x400000
iat_exit: .long api_exit - 0x400000
    .long 0
.section .idata$6,"aw"
api_line:
    .word 0
    .asciz "GetCommandLineA"
api_info:
    .word 0
    .asciz "GetStartupInfoA"
api_module:
    .word 0
    .asciz "GetModuleHandleA"
api_exit:
    .word 0
    .asciz "ExitProcess"
.section .idata$7,"aw"
dll:
    .asciz "KERNEL32.DLL"
