/* Independently authored ordinary Win32 RT_MENU and RT_DIALOG resources. */
.section .rsrc,"a"
.balign 4
root:
    .long 0,0,0
    .word 0,2
    .long 4,0x80000000+menu_types-root
    .long 5,0x80000000+dlg_types-root
menu_types:
    .long 0,0,0
    .word 0,1
    .long 1,0x80000000+menu_lang-root
menu_lang:
    .long 0,0,0
    .word 0,1
    .long 1033,menu_data-root
dlg_types:
    .long 0,0,0
    .word 0,1
    .long 2,0x80000000+dlg_lang-root
dlg_lang:
    .long 0,0,0
    .word 0,1
    .long 1033,dlg_data-root
menu_data:
    .long menu_template-0x400000,menu_end-menu_template,0,0
dlg_data:
    .long dlg_template-0x400000,dlg_end-dlg_template,0,0
menu_template:
    .word 0,0
    .word 0x90,'&','A','c','t','i','o','n','s',0
    .word 0x80,401,'&','C','o','u','n','t',0
menu_end:
.balign 4
dlg_template:
#ifdef BAD_DLG_STYLE
    .long 0x80c80041,0
#elif defined(AUTO_VISIBLE_DIALOG)
    .long 0x90c80001,0
#else
    .long 0x80c80001,0
#endif
#ifdef DIALOG_EDIT
    .word 4,184,50,132,70
#else
    .word 3,184,50,132,66
#endif
#ifdef MODAL_DIALOG
    .word 0,0,'M','o','d','a','l',' ','i','n','p','u','t',0
#else
    .word 0,0,'F','i','n','d',' ','d','e','m','o',0
#endif
.balign 4
    .long 0x50000000,0
#ifdef BAD_DLG_BOUND
    .word 6,6,255,10,101
#else
    .word 6,6,108,10,101
#endif
    .word 0xffff,0x82
#ifdef MODAL_DIALOG
    .word 'E','n','t','e','r',' ','v','a','l','u','e',0
#elif defined(DIALOG_EDIT)
    .word 'F','i','n','d',' ','w','h','a','t',0
#else
    .word 'A','c','t','u','a','l',' ','l','a','b','e','l',0
#endif
    .word 0
#ifdef DIALOG_EDIT
.balign 4
    .long 0x50810080,0
    .word 6,20,120,14,102
    .word 0xffff,0x81,'S','e','e','d',0,0
#endif
.balign 4
    .long 0x50010001,0
#ifdef DIALOG_EDIT
    .word 68,46,52,16,1
#ifdef MODAL_DIALOG
    .word 0xffff,0x80,'O','K',0
#else
    .word 0xffff,0x80,'F','i','n','d',' ','N','e','x','t',0
#endif
#else
    .word 68,42,52,16,1
    .word 0xffff,0x80,'O','K',0
#endif
#ifdef BAD_DLG_CREATION
    .word 2
#else
    .word 0
#endif
    .balign 4
    .long 0x50010000,0
#ifdef DIALOG_EDIT
    .word 8,46,52,16,2
#else
    .word 8,42,52,16,2
#endif
    .word 0xffff,0x80
    .word 'C','a','n','c','e','l',0
    .word 0
dlg_end:
.balign 4
