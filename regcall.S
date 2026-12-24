/* Original PE32 witnesses: register-held imported service tokens only. */
.text
.globl entry
entry:
#ifdef REG_DATA
    mov $sample,%eax
    call *%eax
#elif defined(REG_CODE)
    mov $entry,%eax
    call *%eax
#elif defined(REG_ALIGN)
    mov iat_ExitProcess,%eax
    inc %eax
    call *%eax
#elif defined(REG_UNBOUND)
    mov $0xffff0004,%eax /* known MessageBoxA index, not imported here */
    call *%eax
#elif defined(REG_SENTINEL)
    mov $0xfffff000,%eax /* internal callback return is never a service */
    call *%eax
#elif defined(REG_SLOT)
    mov $iat_ExitProcess,%eax /* IAT address itself is not its value */
    call *%eax
#elif defined(REG_STALE)
    /* Writable data is legitimate while its bound service remains intact. */
    mov iat_GetModuleHandleA,%esi
    push $0
    call *%esi
    cmp $0x400000,%eax
    jne fail
    movl $0,iat_GetModuleHandleA
    push $0
    call *%esi
#elif defined(REG_READONLY)
    mov iat_GetModuleHandleA,%eax
    movl $0,iat_GetModuleHandleA
    push $0
    call *%eax
#elif defined(REG_SWAP)
    mov iat_GetModuleHandleA,%eax
    mov iat_ExitProcess,%edi
    mov %edi,iat_GetModuleHandleA
    push $0
    call *%eax
#elif defined(REG_STACK)
    mov iat_ExitProcess,%esp
    call *%esp
#elif defined(REG_NOARGS)
    mov iat_lstrcmpA,%esi
    call *%esi
#elif defined(REG_JUMP)
    mov iat_ExitProcess,%eax
    jmp *%eax
#elif defined(REG_CALLBACK)
    mov iat_CreateDCA,%edi
    push $0
    push $0
    push $printer
    push $0
    call *%edi
    test %eax,%eax
    jz fail
    mov %eax,hdc
    mov iat_SetAbortProc,%esi
    push $abortfn
    push %eax
    call *%esi
    cmp $1,%eax
    jne fail
    call job
    cmp $-2,%eax
    jne fail
    cmpl $1,cb_count
    jne fail
    movl $1,allow
    call job
    cmp $1,%eax
    jne fail
    cmpl $2,cb_count
    jne fail
    mov iat_DeleteDC,%ebx
    push hdc
    call *%ebx
    cmp $1,%eax
    jne fail
    push $0
    mov iat_ExitProcess,%eax
    call *%eax
#else
    push $0x13579bdf
    mov %esp,%ebp
    mov iat_SetLastError,%ebx
    push $0x11223344
    call *%ebx
    cmp %ebp,%esp
    jne fail
    mov iat_GetLastError,%edi
    mov %edi,%esi
    call *%esi
    cmp $0x11223344,%eax
    jne fail
    cmp %ebp,%esp
    jne fail
    call *%esi
    cmp $0x11223344,%eax
    jne fail
    push %edi
    pop %edx
    call *%edx
    cmp $0x11223344,%eax
    jne fail
    mov iat_lstrlenA,%eax
    push $sample
    call *%eax
    cmp $5,%eax
    jne fail
    cmp %ebp,%esp
    jne fail
    mov iat_lstrcmpA,%ecx
    push $sample
    push $sample
    call *%ecx
    test %eax,%eax
    jne fail
    cmp %ebp,%esp
    jne fail
    mov iat_GetModuleHandleA,%edx
    push $0
    call *%edx
    cmp $0x400000,%eax
    jne fail
    cmp %ebp,%esp
    jne fail
    /* wsprintfA is cdecl; only the return address is popped by dispatch. */
    mov %esp,%ebx
    mov iat_wsprintfA,%ebp
    push $-7
    push $42
    push $format
    push $buffer
    call *%ebp
    cmp $5,%eax
    jne fail
    lea -16(%ebx),%edx
    cmp %edx,%esp
    jne fail
    add $16,%esp
    cmp %ebx,%esp
    jne fail
    mov iat_lstrcmpA,%esi
    push $expected
    push $buffer
    call *%esi
    test %eax,%eax
    jne fail
    cmp %ebx,%esp
    jne fail
    cmpl $0x13579bdf,(%esp)
    jne fail
    add $4,%esp
    push $92
    mov iat_ExitProcess,%edi
    call *%edi
#endif
fail:
    push $19
    call *iat_ExitProcess
#ifdef REG_CALLBACK
job:
    mov iat_StartDocA,%edi
    push $doc
    push hdc
    call *%edi
    test %eax,%eax
    jle fail
    mov iat_StartPage,%esi
    push hdc
    call *%esi
    cmp $1,%eax
    jne fail
    cmpl $0,allow
    jne accept_text
    push $9
    push $cancelled
    jmp emit_text
accept_text:
    push $8
    push $accepted
emit_text:
    push $72
    push $36
    push hdc
    mov iat_TextOutA,%ebp
    call *%ebp
    cmp $1,%eax
    jne fail
    mov iat_EndPage,%ebx
    push hdc
    call *%ebx
    cmp $1,%eax
    jne fail
    mov iat_EndDoc,%edi
    push hdc
    call *%edi
    ret
/* The application-level ABORTPROC itself calls register-held imports. */
abortfn:
    push %ebp
    push %esi
    push %ebx
    mov 16(%esp),%eax
    cmp hdc,%eax
    jne fail
    cmpl $0,20(%esp)
    jne fail
    mov %esp,%ebx
    mov iat_SetLastError,%ebp
    push $0x10203040
    call *%ebp
    cmp %ebx,%esp
    jne fail
    mov iat_GetLastError,%esi
    call *%esi
    cmp $0x10203040,%eax
    jne fail
    cmp %ebx,%esp
    jne fail
    incl cb_count
    mov allow,%eax
    pop %ebx
    pop %esi
    pop %ebp
    ret $8
#endif
.data
sample: .asciz "token"
format: .asciz "%u %d"
expected: .asciz "42 -7"
buffer: .fill 32,1,0
#ifdef REG_CALLBACK
.align 4
printer: .asciz "W32PS"
title: .asciz "Callback witness"
cancelled: .asciz "CANCELLED"
accepted: .asciz "ACCEPTED"
.align 4
doc: .long 20,title,0,0,0
hdc: .long 0
allow: .long 0
cb_count: .long 0
#endif

#ifdef REG_BOUND
/* Original old-style bound input; these are dummy wire words, not addresses. */
#define STAMP 0x12345678
#define CHAIN 0xffffffff
#define INITIAL_IAT(name) 0x11223344
#else
#define STAMP 0
#define CHAIN 0
#define INITIAL_IAT(name) name-0x400000
#endif
.section .idata$2,"aw"
    .long ilt_KERNEL32-0x400000,STAMP,CHAIN,dll_KERNEL32-0x400000,iat_KERNEL32-0x400000
    .long ilt_USER32-0x400000,STAMP,CHAIN,dll_USER32-0x400000,iat_USER32-0x400000
#ifdef REG_CALLBACK
    .long ilt_GDI32-0x400000,STAMP,CHAIN,dll_GDI32-0x400000,iat_GDI32-0x400000
#endif
.section .idata$4,"aw"
ilt_KERNEL32:
    .long api_ExitProcess-0x400000
    .long api_SetLastError-0x400000
    .long api_GetLastError-0x400000
    .long api_GetModuleHandleA-0x400000
    .long api_lstrlenA-0x400000
    .long api_lstrcmpA-0x400000
    .long 0
ilt_USER32:
    .long api_wsprintfA-0x400000
    .long 0
#ifdef REG_CALLBACK
ilt_GDI32:
    .long api_CreateDCA-0x400000
    .long api_SetAbortProc-0x400000
    .long api_StartDocA-0x400000
    .long api_StartPage-0x400000
    .long api_TextOutA-0x400000
    .long api_EndPage-0x400000
    .long api_EndDoc-0x400000
    .long api_DeleteDC-0x400000
    .long 0
#endif
.section .idata$5,"aw"
iat_KERNEL32:
iat_ExitProcess: .long INITIAL_IAT(api_ExitProcess)
iat_SetLastError: .long INITIAL_IAT(api_SetLastError)
iat_GetLastError: .long INITIAL_IAT(api_GetLastError)
iat_GetModuleHandleA: .long INITIAL_IAT(api_GetModuleHandleA)
iat_lstrlenA: .long INITIAL_IAT(api_lstrlenA)
iat_lstrcmpA: .long INITIAL_IAT(api_lstrcmpA)
    .long 0
iat_USER32:
iat_wsprintfA: .long INITIAL_IAT(api_wsprintfA)
    .long 0
#ifdef REG_CALLBACK
iat_GDI32:
iat_CreateDCA: .long INITIAL_IAT(api_CreateDCA)
iat_SetAbortProc: .long INITIAL_IAT(api_SetAbortProc)
iat_StartDocA: .long INITIAL_IAT(api_StartDocA)
iat_StartPage: .long INITIAL_IAT(api_StartPage)
iat_TextOutA: .long INITIAL_IAT(api_TextOutA)
iat_EndPage: .long INITIAL_IAT(api_EndPage)
iat_EndDoc: .long INITIAL_IAT(api_EndDoc)
iat_DeleteDC: .long INITIAL_IAT(api_DeleteDC)
    .long 0
#endif
.section .idata$6,"aw"
api_ExitProcess: .word 0
    .asciz "ExitProcess"
api_SetLastError: .word 0
    .asciz "SetLastError"
api_GetLastError: .word 0
    .asciz "GetLastError"
api_GetModuleHandleA: .word 0
    .asciz "GetModuleHandleA"
api_lstrlenA: .word 0
    .asciz "lstrlenA"
api_lstrcmpA: .word 0
    .asciz "lstrcmpA"
api_wsprintfA: .word 0
    .asciz "wsprintfA"
#ifdef REG_CALLBACK
api_CreateDCA: .word 0
    .asciz "CreateDCA"
api_SetAbortProc: .word 0
    .asciz "SetAbortProc"
api_StartDocA: .word 0
    .asciz "StartDocA"
api_StartPage: .word 0
    .asciz "StartPage"
api_TextOutA: .word 0
    .asciz "TextOutA"
api_EndPage: .word 0
    .asciz "EndPage"
api_EndDoc: .word 0
    .asciz "EndDoc"
api_DeleteDC: .word 0
    .asciz "DeleteDC"
#endif
.section .idata$7,"aw"
dll_KERNEL32: .asciz "KERNEL32.DLL"
dll_USER32: .asciz "USER32.DLL"
#ifdef REG_CALLBACK
dll_GDI32: .asciz "GDI32.DLL"
#endif
