/* Original PE32: ordinary Win32 process-local movable memory test. */
.text
.globl entry
entry:
    push $4096
    push $66
    call *iat_LocalAlloc
    cmp $0,%eax
    je fail
    mov %eax,%ebx
    push %ebx
    call *iat_LocalLock
    cmp $0,%eax
    je fail
    cmp %ebx,%eax
    je fail
    mov %eax,%esi
#ifdef BAD_HEAP_HANDLE
    mov (%ebx),%eax
#elif defined(BAD_HEAP_FREE)
    push %ebx
    call *iat_LocalFree
    cmp $0,%eax
    jne fail
    mov (%esi),%eax
#elif defined(BAD_HEAP_SHRINK)
    push $66
    push $256
    push %ebx
    call *iat_LocalReAlloc
    cmp %ebx,%eax
    jne fail
    mov 256(%esi),%eax
#else
    push %ebx
    call *iat_LocalLock
    cmp %esi,%eax
    jne fail
    mov %esi,%edi
    mov $1024,%ecx
zero:
    cmpl $0,(%edi)
    jne fail
    add $4,%edi
    dec %ecx
    jne zero
    movl $0xcafecafe,(%esi)
    movl $0xaabbccdd,4092(%esi)
    push $66
    push $256
    push %ebx
    call *iat_LocalReAlloc
    cmp %ebx,%eax
    jne fail
    cmpl $0xcafecafe,(%esi)
    jne fail
    /* The same guest heap data must work as a bounded regular API buffer. */
    push $message
    lea 8(%esi),%eax
    push %eax
    call *iat_lstrcpyA
    lea 8(%esi),%edx
    cmp %edx,%eax
    jne fail
    push %edx
    call *iat_lstrlenA
    cmp $11,%eax
    jne fail
    cmpl $0xcafecafe,(%esi)
    jne fail
    push $66
    push $8193
    push %ebx
    call *iat_LocalReAlloc
    cmp $0,%eax
    jne fail
    call *iat_GetLastError
    cmp $8,%eax
    jne fail
    cmpl $0xcafecafe,(%esi)
    jne fail
    push $66
    push $4096
    push %ebx
    call *iat_LocalReAlloc
    cmp %ebx,%eax
    jne fail
    cmpl $0,4092(%esi)
    jne fail
    cmpl $0,256(%esi)
    jne fail
    cmpl $0xcafecafe,(%esi)
    jne fail
    push %ebx
    call *iat_LocalUnlock
    cmp $0,%eax
    je fail
    push %ebx
    call *iat_LocalUnlock
    cmp $0,%eax
    jne fail
    call *iat_GetLastError
    cmp $0,%eax
    jne fail
    push %ebx
    call *iat_LocalUnlock
    cmp $0,%eax
    jne fail
    call *iat_GetLastError
    cmp $158,%eax
    jne fail
    push %ebx
    call *iat_LocalLock
    cmp %esi,%eax
    jne fail
    push %ebx
    call *iat_LocalFree
    cmp $0,%eax
    jne fail
    push %ebx
    call *iat_LocalLock
    cmp $0,%eax
    jne fail
    call *iat_GetLastError
    cmp $6,%eax
    jne fail
    /* Four independent objects, fifth allocation fails without replacing
       the four owners. Deliberately leave these to process-exit cleanup. */
    mov $4,%edi
next:
    push $1
    push $66
    call *iat_LocalAlloc
    cmp $0,%eax
    je fail
    cmp %ebx,%eax
    je fail
    push %eax
    call *iat_LocalLock
    cmp $0,%eax
    je fail
    cmp %esi,%eax
    je fail
    cmpb $0,(%eax)
    jne fail
    dec %edi
    jne next
    push $1
    push $66
    call *iat_LocalAlloc
    cmp $0,%eax
    jne fail
    call *iat_GetLastError
    cmp $8,%eax
    jne fail
    push $72
    call *iat_ExitProcess
#endif
fail:
    push $20
    call *iat_ExitProcess
.data
message: .asciz "Local block"
.section .idata$2,"aw"
    .long ilt - 0x400000
    .long 0,0
    .long dll - 0x400000
    .long iat - 0x400000
.section .idata$4,"aw"
ilt:
.macro LOOKUP api
    .long api_\api - 0x400000
.endm
    LOOKUP LocalAlloc
    LOOKUP LocalLock
    LOOKUP LocalUnlock
    LOOKUP LocalReAlloc
    LOOKUP LocalFree
    LOOKUP GetLastError
    LOOKUP lstrcpyA
    LOOKUP lstrlenA
    LOOKUP ExitProcess
    .long 0
.section .idata$5,"aw"
iat:
.macro SLOT api
iat_\api: .long api_\api - 0x400000
.endm
    SLOT LocalAlloc
    SLOT LocalLock
    SLOT LocalUnlock
    SLOT LocalReAlloc
    SLOT LocalFree
    SLOT GetLastError
    SLOT lstrcpyA
    SLOT lstrlenA
    SLOT ExitProcess
    .long 0
.section .idata$6,"aw"
.macro NAME api
api_\api: .word 0
    .asciz "\api"
.endm
    NAME LocalAlloc
    NAME LocalLock
    NAME LocalUnlock
    NAME LocalReAlloc
    NAME LocalFree
    NAME GetLastError
    NAME lstrcpyA
    NAME lstrlenA
    NAME ExitProcess
.section .idata$7,"aw"
dll: .asciz "KERNEL32.DLL"
