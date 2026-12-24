/* Original resource bundle and consumer. No third-party resource bytes. */
.text
.globl entry
entry:
    push $0
    call *iat_module
    mov %eax,%ebx
    push $4096
    push $66
    call *iat_alloc
    mov %eax,%edi
    cmp $0,%eax
    je fail
    push %edi
    call *iat_lock
    mov %eax,%esi
    cmp $0,%eax
    je fail
#ifdef BAD_RESOURCE_OUT
    push $4096
    push $root
#else
    push $4096
    push %esi
#endif
    push $1
    push %ebx
    call *iat_string
    cmp $11,%eax
    jne fail
    cmpl $0x6c6c6548,(%esi)
    jne fail
    cmpl $0x45202c6f,4(%esi)
    jne fail
    cmpl $0x00534b4c,8(%esi)
    jne fail
    /* Four printed characters + terminator; exact adjacent guard. */
    movb $0x5a,37(%esi)
    push $5
    lea 32(%esi),%eax
    push %eax
    push $2
    push %ebx
    call *iat_string
    cmp $4,%eax
    jne fail
    cmpl $0x6f636553,32(%esi)
    jne fail
    cmpb $0,36(%esi)
    jne fail
    cmpb $0x5a,37(%esi)
    jne fail
    /* Largest supported source-string class used by the compatibility
       target is tested with an independently invented 237-character string. */
    movb $0x7b,494(%esi)
    push $3840
    lea 256(%esi),%eax
    push %eax
    push $15
    push %ebx
    call *iat_string
    cmp $237,%eax
    jne fail
    lea 256(%esi),%edx
    mov $237,%ecx
xloop:
    cmpb $'X',(%edx)
    jne fail
    inc %edx
    dec %ecx
    jne xloop
    cmpb $0,(%edx)
    jne fail
    cmpb $0x7b,494(%esi)
    jne fail
    /* Language-neutral block #2 and an empty slot within that block. */
    push $16
    lea 64(%esi),%eax
    push %eax
    push $16
    push %ebx
    call *iat_string
    cmp $7,%eax
    jne fail
    cmpl $0x7475654e,64(%esi)
    jne fail
    cmpl $0x006c6172,68(%esi)
    jne fail
    movb $0x33,80(%esi)
    movb $0x44,81(%esi)
    push $8
    lea 80(%esi),%eax
    push %eax
    push $17
    push %ebx
    call *iat_string
    cmp $0,%eax
    jne fail
    cmpb $0,80(%esi)
    jne fail
    cmpb $0x44,81(%esi)
    jne fail
    /* A missing block and ANSI cch=0 return failure without touching data. */
    movb $0x22,90(%esi)
    push $8
    lea 90(%esi),%eax
    push %eax
    push $32
    push %ebx
    call *iat_string
    cmp $0,%eax
    jne fail
    cmpb $0x22,90(%esi)
    jne fail
    push $0
    lea 90(%esi),%eax
    push %eax
    push $1
    push %ebx
    call *iat_string
    cmp $0,%eax
    jne fail
    cmpb $0x22,90(%esi)
    jne fail
    push %edi
    call *iat_free
    cmp $0,%eax
    jne fail
    push $73
    call *iat_exit
fail:
    push $21
    call *iat_exit

.section .idata$2,"aw"
    .long ilt_k - 0x400000,0,0,dll_k - 0x400000,iat_k - 0x400000
    .long ilt_u - 0x400000,0,0,dll_u - 0x400000,iat_u - 0x400000
.section .idata$4,"aw"
ilt_k:
    .long api_module - 0x400000,api_alloc - 0x400000,api_lock - 0x400000,api_free - 0x400000,api_exit - 0x400000,0
ilt_u:
    .long api_string - 0x400000,0
.section .idata$5,"aw"
iat_k:
iat_module: .long api_module - 0x400000
iat_alloc: .long api_alloc - 0x400000
iat_lock: .long api_lock - 0x400000
iat_free: .long api_free - 0x400000
iat_exit: .long api_exit - 0x400000
    .long 0
iat_u:
iat_string: .long api_string - 0x400000
    .long 0
.section .idata$6,"aw"
api_module: .word 0
    .asciz "GetModuleHandleA"
api_alloc: .word 0
    .asciz "LocalAlloc"
api_lock: .word 0
    .asciz "LocalLock"
api_free: .word 0
    .asciz "LocalFree"
api_exit: .word 0
    .asciz "ExitProcess"
api_string: .word 0
    .asciz "LoadStringA"
.section .idata$7,"aw"
dll_k: .asciz "KERNEL32.DLL"
dll_u: .asciz "USER32.DLL"

/* Type -> block ID -> language -> resource data entry */
.section .rsrc,"a"
.balign 4
root:
    .long 0,0,0
    .word 0,1
    .long 6
#ifdef BAD_RESOURCE_EDGE
    .long 0x80007ffc
#else
    .long 0x80000000 + type_dir-root
#endif
type_dir:
    .long 0,0,0
    .word 0,2
    .long 1,0x80000000 + lang1-root
    .long 2,0x80000000 + lang2-root
lang1:
    .long 0,0,0
    .word 0,2
    .long 0,data1n-root
    .long 1033,data1e-root
lang2:
    .long 0,0,0
    .word 0,1
    .long 0,data2-root
data1n:
    .long string1n-0x400000,string1n_end-string1n,0,0
data1e:
    .long string1e-0x400000,string1e_end-string1e,0,0
data2:
    .long string2-0x400000,string2_end-string2,0,0
string1n:
    .word 0
    .word 5,'W','r','o','n','g'
    .fill 14,2,0
string1n_end:
.balign 4
string1e:
    .word 0
#ifdef BAD_RESOURCE_LENGTH
    .word 4096
#else
    .word 11
#endif
    .word 'H','e','l','l','o',',',' ','E','L','K','S'
    .word 11,'S','e','c','o','n','d',' ','l','i','n','e'
    .fill 12,2,0
    .word 237
    .fill 237,2,'X'
string1e_end:
.balign 4
string2:
    .word 7,'N','e','u','t','r','a','l'
    .fill 15,2,0
string2_end:
