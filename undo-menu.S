/* Original EDIT undo menu, standard numeric RT_MENU 1 / English-US. */
.section .rsrc,"a"
.balign 4
root:
    .long 0,0,0
    .word 0,1
    .long 4,0x80000000+types-root
types:
    .long 0,0,0
    .word 0,1
    .long 1,0x80000000+lang-root
lang:
    .long 0,0,0
    .word 0,1
    .long 1033,data-root
data:
    .long template-0x400000,end-template,0,0
template:
    .word 0,0
    .word 0x90,'&','E','d','i','t',0
    .word 0,401,'&','U','n','d','o',0
    .word 0,402,'&','R','e','d','o',0
    .word 0,403,'R','e','&','p','l','a','c','e',0
    .word 0x80,404,'C','l','e','a','r',' ','H','i','s','t','o','r','y',0
end:
.balign 4
