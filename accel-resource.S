/* Independently authored RT_ACCELERATOR tree, with two numeric IDs. */
.section .rsrc,"a"
.balign 4
root:
    .long 0,0,0
    .word 0,1
    .long 9,0x80000000+typ-root
typ:
    .long 0,0,0
    .word 0,2
    .long 1,0x80000000+lang1-root
    .long 2,0x80000000+lang2-root
lang1:
    .long 0,0,0
    .word 0,1
    .long 1033,data1-root
lang2:
    .long 0,0,0
    .word 0,1
    .long 0,data2-root
data1:
    .long table1-0x400000,table1end-table1,0,0
data2:
    .long table2-0x400000,table2end-table2,0,0
table1:
#ifdef BAD_ACCEL_FLAGS
    .word 0x21,'A',101,0
#else
    .word 1,'A',101,0
#endif
    .word 0,'b',102,0
    .word 0x11,'A',105,0
#ifdef BAD_ACCEL_END
    .word 9,'C',103,0
#else
    .word 0x89,'C',103,0
#endif
table1end:
table2:
    .word 0x81,'D',104,0
table2end:
