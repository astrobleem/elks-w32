/* Original, standard numeric RT_MENU id 1, English-US. */
.section .rsrc,"a"
.balign 4
root:
    .long 0,0,0
    .word 0,2
    .long 4,0x80000000+typ-root
    .long 9,0x80000000+acceltyp-root
acceltyp:
    .long 0,0,0
    .word 0,1
    .long 2,0x80000000+accellang-root
accellang:
    .long 0,0,0
    .word 0,1
    .long 1033,acceldata-root
acceldata:
    .long accel-0x400000,8,0,0
typ:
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
    .word 0x10,'&','A','c','t','i','o','n','s',0
    .word 8,401,'&','F','i','r','s','t',0
    .word 1,402,'S','e','c','o','n','d',0
    .word 0,0,0
#ifdef BAD_MENU_NEST
    .word 0x90,'N','e','s','t',0
#else
    .word 0x80,403,'N','e','v','e','r',0
#endif
#ifdef BAD_MENU_END
    .word 0x10,'&','O','p','t','i','o','n','s',0
#else
    .word 0x90,'&','O','p','t','i','o','n','s',0
#endif
    .word 0x80,501,'&','E','n','a','b','l','e',0
end:
.balign 4
accel:
    .word 0x81,0x74,402,0
