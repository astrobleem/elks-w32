CC ?= cc
LD ?= ld
CFLAGS ?= -Os -Wall -Wextra -Werror
I386 = -m32 -march=i386 -Os -ffreestanding -fno-pic -fno-pie -fno-ident -fno-omit-frame-pointer -fno-asynchronous-unwind-tables -fno-stack-protector -mpreferred-stack-boundary=2
PEFLAGS = --image-base 0x400000 --section-alignment 4096 --file-alignment 512 --disable-dynamicbase --disable-reloc-section --no-insert-timestamp --strip-all -e entry
all: w32 arith.exe msgbox.exe window.exe rally.exe blit.exe geom.exe text.exe poly.exe rop.exe dc.exe events.exe mono.exe state.exe close.exe
w32: w32.c text-api.c mono-bitmap.c legacy-format.c $(wildcard *.h)
	$(CC) $(CFLAGS) -o $@ w32.c text-api.c mono-bitmap.c legacy-format.c
arith.o: arith.c
	$(CC) $(I386) -c -o $@ $<
imports.o: imports.S
	$(CC) -m32 -c -o $@ $<
arith.exe: arith.o imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
arith2.o: arith.c
	$(CC) $(I386) -DINPUT=19 -c -o $@ $<
arith2.exe: arith2.o imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console --section-start=.bss=0x424000 -o $@ $^
fixtures: all arith2.exe wide.exe widebss.exe widebounds.exe wideevents.exe startup.exe badout.exe badcall.exe badframe.exe heap.exe heapsize.exe heapfree.exe heaphndl.exe resource.exe resedge.exe reslen.exe resout.exe prefbase.exe reltype.exe relblock.exe reltarg.exe relstrip.exe oldbind.exe bindold.exe bindfwd.exe bindilt.exe bindsym.exe bindspan.exe bindterm.exe bindiat.exe bindord.exe cursor.exe badclass.exe keyhold.exe accel.exe accelend.exe accelflg.exe navkeys.exe menu.exe menuend.exe menunest.exe edit.exe editbad.exe editlong.exe editmenu.exe editmsg.exe editmsg-handle.exe editmsg-unknown.exe editmsg-buffer.exe editsel.exe editsel-pointer.exe editsel-boundary.exe editsel-undo.exe asciitest.exe asciilocal.exe ascii-high.exe ascii-prev.exe ascii-copy.exe ascii-overlap.exe ascii-large.exe globaltest.exe global-stale.exe global-unlocked.exe global-edge.exe editdlg.exe editdlg-output.exe editdlg-message.exe fontqry.exe fontqout.exe fontqtxt.exe title.exe titleloc.exe titleout.exe titleovr.exe titlelong.exe datefmt.exe datefmex.exe datefin.exe datefout.exe post.exe postmode.exe postout.exe coord.exe coordmenu.exe coordin.exe coordout.exe move.exe movemenu.exe enable.exe enablemenu.exe locale.exe locerr.exe locout.exe locro.exe tabtext.exe tabstr.exe tabstops.exe userdata.exe localclk.exe clkwest.exe clkeast.exe clkout.exe clkro.exe fileread.exe fileno.exe filebad.exe fileout.exe filesave.exe saveno.exe savefull.exe savebad.exe saveptr.exe filemeta.exe metatime.exe metaro.exe metano.exe metabad.exe metaout.exe metarop.exe foreground.exe fgraise.exe icon.exe iconbig.exe iconold.exe icbadcls.exe groupbad.exe linkbad.exe dibbad.exe fontnew.exe fontbad.exe cliptest.exe clipbad.exe clipempty.exe undotest.exe regmsg.exe sysmenu.exe profile.exe profnone.exe profbad.exe profabs.exe profout.exe profin.exe dialog.exe dlgstyle.exe dlgbound.exe dlgdata.exe dlgauto.exe dlgedit.exe finddemo.exe filedlg.exe about.exe modal.exe cfcreate.exe cfsolo.exe cfnone.exe cfbad.exe cfout.exe cffull.exe mapdemo.exe legtext.exe pointer.exe belltest.exe bellno.exe bellgui.exe dropdemo.exe dropnone.exe printdemo.exe printnone.exe printabort.exe printmetric.exe printmbad.exe printsizebad.exe printtbad.exe printmap.exe printmptr.exe printmsize.exe pagesetup.exe pagesno.exe pagesmeta.exe printcb.exe printcbno.exe printcbret.exe printcbnew.exe printcbgui.exe scratch.exe scrno.exe scrfresh.exe scrpath.exe scrwrite.exe scrread.exe regcall.exe regcb.exe regdata.exe regcode.exe regalign.exe regunbnd.exe regsent.exe regslot.exe regstale.exe regswap.exe regstack.exe regargs.exe regjump.exe regro.exe regbound.exe prtpump.exe prtblk.exe prtfltr.exe prtmode.exe prtpend.exe prtforge.exe prtlimit.exe prtnest.exe prtouter.exe prtreent.exe prtquit.exe ownerprn.exe ownerdrp.exe capmain.exe capicon.exe defboth.exe defpos.exe defsize.exe deffull.exe defmax.exe defthick.exe defvis.exe defpopup.exe defy.exe defh.exe defoff.exe defchild.exe ownsize.exe ownmenu.exe ownzoom.exe zoommenu.exe zoomfull.exe zoompar.exe zoombox.exe boxmenu.exe boxdrop.exe boxnone.exe
check: fixtures defaultwindowcheck keycheck acccheck editstatecheck globalstatecheck poststatecheck movestatecheck tabstatecheck clockstatecheck filestatecheck iconcheck fontcheck sysmenucheck profilecheck dialogcheck dlgeditcheck findcheck filepickcheck aboutcheck mapcheck
	python3 check.py
	./defaultwindowcheck
	./keycheck
	./acccheck
	./editstatecheck
	./globalstatecheck
	./poststatecheck
	./movestatecheck
	./tabstatecheck
	./clockstatecheck
	./filestatecheck
	./iconcheck
	./fontcheck
	./sysmenucheck
	./profilecheck
	./dialogcheck
	./dlgeditcheck
	./findcheck
	./filepickcheck
	./aboutcheck
	./mapcheck
	@./w32 legtext.exe; test $$? -eq 91
	python3 check-ascii.py ./w32
clean:
	rm -f arith.o arith2.o imports.o arith.exe arith2.exe w32 msgbox.o gui-imports.o msgbox.exe window.o window-imports.o window.exe rally.o rally-imports.o rally.exe blit.o blit-imports.o blit.exe geom.o geom-imports.o geom.exe text.o text-imports.o text.exe poly.o poly-imports.o poly.exe rop.o rop-imports.o rop.exe dc.o dc-imports.o dc.exe events.o events-imports.o events.exe mono.o mono-imports.o mono.exe state.o state-imports.o state.exe close.o close-imports.o close.exe w32wide wide.o widebss.o wide-entry.o wide.exe widebss.exe w32wide-alloc wide-bounds.o widebounds.exe wideevents.o wideevents.exe startup.o startup.exe badout.o badout.exe badcall.o badcall.exe badframe.o badframe.exe heap.o heap.exe heapsize.o heapsize.exe heapfree.o heapfree.exe heaphndl.o heaphndl.exe resource.o resource.exe resedge.o resedge.exe reslen.o reslen.exe resout.o resout.exe prefbase.o prefbase.exe reltype.exe relblock.exe reltarg.exe relstrip.exe oldbind.o oldbind.exe bindold.exe bindfwd.exe bindilt.exe bindsym.exe bindspan.exe bindterm.exe bindiat.exe bindord.exe cursor.o badclass.o cursor-imports.o cursor.exe badclass.exe keycheck keyhold.o keyhold.exe accel.o accel-imports.o accel-resource.o accelend.o accelflg.o accel.exe accelend.exe accelflg.exe acccheck navkeys.o navkeys.exe menu.o menu-imports.o menu-resource.o menuend.o menunest.o menu.exe menuend.exe menunest.exe edit.o editbad.o edit-imports.o editlong.o editmenu.o edit.exe editbad.exe editlong.exe editmenu.exe editmsg.o editmsg-imports.o editmsg-handle.o editmsg-unknown.o editmsg-buffer.o editmsg.exe editmsg-handle.exe editmsg-unknown.exe editmsg-buffer.exe editstatecheck editsel.o editsel-pointer.o editsel-boundary.o editsel-undo.o editsel.exe editsel-pointer.exe editsel-boundary.exe editsel-undo.exe asciitest.exe asciilocal.exe ascii-high.exe ascii-prev.exe ascii-copy.exe ascii-overlap.exe ascii-large.exe asciitest.o asciilocal.o ascii-high.o ascii-prev.o ascii-copy.o ascii-overlap.o ascii-large.o ascii-imports.o ascii-local-imports.o globaltest.exe global-stale.exe global-unlocked.exe global-edge.exe globaltest.o global-stale.o global-unlocked.o global-edge.o global-imports.o globalstatecheck editdlg.exe editdlg-output.exe editdlg-message.exe editdlg.o editdlg-output.o editdlg-message.o editdlg-imports.o fontqry.exe fontqout.exe fontqtxt.exe fontqry.o fontqout.o fontqtxt.o fontq-imports.o title.exe titleloc.exe titleout.exe titleovr.exe titlelong.exe title.o titleloc.o titleout.o titleovr.o titlelong.o title-imports.o title-local-imports.o datefmt.exe datefmex.exe datefin.exe datefout.exe datefmt.o datefmex.o datefin.o datefout.o date-imports.o date-error-imports.o post.exe postmode.exe postout.exe post.o postmode.o postout.o post-imports.o poststatecheck coord.exe coordmenu.exe coordin.exe coordout.exe coord.o coordmenu.o coordin.o coordout.o coord-imports.o move.exe movemenu.exe move.o movemenu.o move-imports.o movestatecheck enable.exe enablemenu.exe enable.o enablemenu.o enable-imports.o locale.exe locerr.exe locout.exe locro.exe locale.o locerr.o locout.o locro.o locale-imports.o locale-error-imports.o tabtext.exe tabstr.exe tabstops.exe tabtext.o tabstr.o tabstops.o tab-imports.o tabstatecheck userdata.exe userdata.o userdata-imports.o localclk.exe clkwest.exe clkeast.exe clkout.exe clkro.exe localclk.o clkwest.o clkeast.o clkout.o clkro.o clock-imports.o clockstatecheck fileread.exe fileno.exe filebad.exe fileout.exe fileread.o fileno.o filebad.o fileout.o file-imports.o filestatecheck filesave.exe saveno.exe savefull.exe savebad.exe saveptr.exe filesave.o saveno.o savefull.o savebad.o saveptr.o save-imports.o filemeta.o filemeta.exe metatime.o metatime.exe metaro.o metaro.exe metano.o metano.exe metabad.o metabad.exe metaout.o metaout.exe metarop.o metarop.exe meta-imports.o foreground.exe fgraise.exe foreground.o fgraise.o foreground-imports.o iconcheck icon-imports.o icon-resource.o groupbad-resource.o linkbad-resource.o dibbad-resource.o icon.o iconbig.o iconold.o icbadcls.o iconbad.o icon.exe iconbig.exe iconold.exe icbadcls.exe groupbad.exe linkbad.exe dibbad.exe fontcheck fontnew.exe fontbad.exe fontnew.o fontbad.o fontnew-imports.o cliptest.exe clipbad.exe clipempty.exe cliptest.o clipbad.o clipempty.o clip-imports.o clip-menu.o undo-menu.o undotest.o undotest.exe regmsg.o regmsg-imports.o regmsg.exe sysmenucheck sysmenu.o sysmenu-imports.o sysmenu.exe profilecheck profile.o profnone.o profbad.o profabs.o profout.o profin.o profile-imports.o profile.exe profnone.exe profbad.exe profabs.exe profout.exe profin.exe dialogcheck dialog.o dialog-imports.o dialog-resource.o dlgstyle-resource.o dlgbound-resource.o dlgdata-resource.o dialog.exe dlgstyle.exe dlgbound.exe dlgdata.exe dlgauto.o dlgauto-resource.o dlgauto.exe dlgeditcheck dlgedit.o dlgedit-imports.o dlgedit-resource.o dlgedit.exe findcheck finddemo.o finddemo-imports.o finddemo.exe filepickcheck filedlg.o filedlg-imports.o filedlg.exe aboutcheck about.o about-imports.o about.exe modal.o modal-imports.o modal-resource.o modal.exe cfcreate.o cfsolo.o cfnone.o cfbad.o cfout.o cffull.o cf-imports.o cf-only-imports.o cfcreate.exe cfsolo.exe cfnone.exe cfbad.exe cfout.exe cffull.exe mapcheck mapdemo.o map-imports.o mapdemo.exe legtext.o leg-imports.o legtext.exe pointer.exe pointer.o ptr-imports.o belltest.exe bellno.exe bellgui.exe belltest.o bellno.o bellgui.o bell-imports.o bellgui-imports.o dropdemo.exe dropnone.exe dropdemo.o dropnone.o drop-imports.o printdemo.exe printnone.exe printabort.exe printdemo.o printnone.o printabort.o print-imports.o printmetric.o printmbad.o printsizebad.o printtbad.o printmetric-imports.o printmetric.exe printmbad.exe printsizebad.exe printtbad.exe printmap.exe printmptr.exe printmsize.exe printmap.o printmptr.o printmsize.o printmap-imports.o pagesetup.o pagesno.o pagesmeta.o pagesetup-imports.o pagesmeta-imports.o pagesetup.exe pagesno.exe pagesmeta.exe printcb.exe printcbno.exe printcbret.exe printcbnew.exe printcb.o printcbno.o printcbret.o printcbnew.o printcb-imports.o printcbgui.o printcbgui-imports.o printcbgui.exe scratch.exe scratch.o scrno.exe scrno.o scrfresh.exe scrfresh.o scrpath.exe scrpath.o scrwrite.exe scrwrite.o scrread.exe scrread.o scratch-imports.o regcall.exe regcall.o regcb.exe regcb.o regdata.exe regdata.o regcode.exe regcode.o regalign.exe regalign.o regunbnd.exe regunbnd.o regsent.exe regsent.o regslot.exe regslot.o regstale.exe regstale.o regswap.exe regswap.o regstack.exe regstack.o regargs.exe regargs.o regjump.exe regjump.o regro.exe regro.o regbound.exe regbound.o prtpump.exe prtpump.o prtblk.exe prtblk.o prtfltr.exe prtfltr.o prtmode.exe prtmode.o prtpend.exe prtpend.o prtforge.exe prtforge.o prtlimit.exe prtlimit.o prtnest.exe prtnest.o prtouter.exe prtouter.o prtreent.exe prtreent.o prtquit.exe prtquit.o printpump-imports.o ownerprn.exe ownerprn.o ownerprn-imports.o ownerdrp.exe ownerdrp.o ownerdrp-imports.o capmain.exe capmain.o capicon.exe capicon.o caption-imports.o defaultwindowcheck defboth.exe defboth.o defpos.exe defpos.o defsize.exe defsize.o deffull.exe deffull.o defmax.exe defmax.o defthick.exe defthick.o defvis.exe defvis.o defpopup.exe defpopup.o defy.exe defy.o defh.exe defh.o defoff.exe defoff.o defchild.exe defchild.o defwin-imports.o ownsize.o ownmenu.o ownsize.exe ownmenu.exe ownzoom.o zoommenu.o zoomfull.o zoom-imports.o ownzoom.exe zoommenu.exe zoomfull.exe zoompar.o zoompar.exe zoombox.o boxmenu.o zoombox.exe boxmenu.exe boxdrop.o boxnone.o boxdrop.exe boxnone.exe
.PHONY: all fixtures check clean
msgbox.o: msgbox.c
	$(CC) $(I386) -c -o $@ $<
gui-imports.o: gui-imports.S
	$(CC) -m32 -c -o $@ $<
msgbox.exe: msgbox.o gui-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
window.o: window.c
	$(CC) $(I386) -c -o $@ $<
window-imports.o: window-imports.S
	$(CC) -m32 -c -o $@ $<
window.exe: window.o window-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
rally.o: rally.c
	$(CC) $(I386) -c -o $@ $<
rally-imports.o: rally-imports.S
	$(CC) -m32 -c -o $@ $<
rally.exe: rally.o rally-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
blit.o: blit.c
	$(CC) $(I386) -c -o $@ $<
blit-imports.o: blit-imports.S
	$(CC) -m32 -c -o $@ $<
blit.exe: blit.o blit-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
geom.o: geom.c
	$(CC) $(I386) -c -o $@ $<
geom-imports.o: geom-imports.S
	$(CC) -m32 -c -o $@ $<
geom.exe: geom.o geom-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
text.o: text.c
	$(CC) $(I386) -c -o $@ $<
text-imports.o: text-imports.S
	$(CC) -m32 -c -o $@ $<
text.exe: text.o text-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
poly.o: poly.c
	$(CC) $(I386) -c -o $@ $<
poly-imports.o: poly-imports.S
	$(CC) -m32 -c -o $@ $<
poly.exe: poly.o poly-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
rop.o: rop.c
	$(CC) $(I386) -c -o $@ $<
rop-imports.o: rop-imports.S
	$(CC) -m32 -c -o $@ $<
rop.exe: rop.o rop-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
dc.o: dc.c win32.h
	$(CC) $(I386) -c -o $@ $<
dc-imports.o: dc-imports.S
	$(CC) -m32 -c -o $@ $<
dc.exe: dc.o dc-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
events.o: events.c win32.h
	$(CC) $(I386) -c -o $@ $<
events-imports.o: events-imports.S
	$(CC) -m32 -c -o $@ $<
events.exe: events.o events-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
mono.o: mono.c win32.h
	$(CC) $(I386) -c -o $@ $<
mono-imports.o: mono-imports.S
	$(CC) -m32 -c -o $@ $<
mono.exe: mono.o mono-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
state.o: state.c win32.h
	$(CC) $(I386) -c -o $@ $<
state-imports.o: state-imports.S
	$(CC) -m32 -c -o $@ $<
state.exe: state.o state-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
close.o: close.c win32.h
	$(CC) $(I386) -c -o $@ $<
close-imports.o: close-imports.S
	$(CC) -m32 -c -o $@ $<
close.exe: close.o close-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
# Deliberately host-only wide mapping experiment; native w32 is unchanged.
w32wide: w32.c text-api.c mono-bitmap.c legacy-format.c $(wildcard *.h)
	$(CC) $(CFLAGS) -DW32_HOST_WIDE -o $@ w32.c text-api.c mono-bitmap.c legacy-format.c
wide.o: wide.c
	$(CC) $(I386) -c -o $@ $<
widebss.o: wide.c
	$(CC) $(I386) -DWIDE_BSS=260000 -c -o $@ $<
wide-entry.o: wide-entry.S
	$(CC) -m32 -c -o $@ $<
wide.exe: wide-entry.o wide.o imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
widebss.exe: wide-entry.o widebss.o imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
wide-check: w32 w32wide w32wide-alloc legtext.exe wide.exe widebss.exe arith.exe arith2.exe asciitest.exe ascii-high.exe ascii-prev.exe ascii-copy.exe ascii-overlap.exe ascii-large.exe title.exe titleout.exe titleovr.exe titlelong.exe datefmt.exe datefin.exe datefout.exe locale.exe locout.exe locro.exe
	python3 check-wide.py
	python3 check-wide.py ./w32wide-alloc
	python3 check-ascii.py ./w32wide
	@./w32wide legtext.exe; test $$? -eq 91
	@./w32wide-alloc legtext.exe; test $$? -eq 91
.PHONY: wide-check
# Explicit application allocation accounting for environments where native
# LeakSanitizer tracing cannot run.
w32wide-alloc: w32.c text-api.c mono-bitmap.c legacy-format.c wide-alloc-check.c
	$(CC) $(CFLAGS) -DW32_HOST_WIDE -Wl,--wrap=calloc -Wl,--wrap=free -o $@ $^
wide-bounds.o: wide-bounds.S
	$(CC) -m32 -c -o $@ $<
widebounds.exe: wide-bounds.o imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
wideevents.o: events.c win32.h
	$(CC) $(I386) -DWIDE_EVENT_BUFFERS -c -o $@ $<
wideevents.exe: wideevents.o events-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
startup.o: startup.S
	$(CC) -m32 -c -o $@ $<
badout.o: startup.S
	$(CC) -m32 -DBAD_OUTPUT -c -o $@ $<
badcall.o: startup.S
	$(CC) -m32 -DBAD_INDIRECT -c -o $@ $<
badframe.o: startup.S
	$(CC) -m32 -DBAD_FRAME -c -o $@ $<
startup.exe: startup.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
badout.exe: badout.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
badcall.exe: badcall.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
badframe.exe: badframe.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
heap.o: heap.S
	$(CC) -m32 -c -o $@ $<
heapsize.o: heap.S
	$(CC) -m32 -DBAD_HEAP_SHRINK -c -o $@ $<
heapfree.o: heap.S
	$(CC) -m32 -DBAD_HEAP_FREE -c -o $@ $<
heaphndl.o: heap.S
	$(CC) -m32 -DBAD_HEAP_HANDLE -c -o $@ $<
heap.exe: heap.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
heapsize.exe: heapsize.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
heapfree.exe: heapfree.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
heaphndl.exe: heaphndl.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
resource.o: resource.S
	$(CC) -m32 -c -o $@ $<
resedge.o: resource.S
	$(CC) -m32 -DBAD_RESOURCE_EDGE -c -o $@ $<
reslen.o: resource.S
	$(CC) -m32 -DBAD_RESOURCE_LENGTH -c -o $@ $<
resout.o: resource.S
	$(CC) -m32 -DBAD_RESOURCE_OUT -c -o $@ $<
resource.exe: resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
resedge.exe: resedge.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
reslen.exe: reslen.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
resout.exe: resout.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
prefbase.o: prefbase.S
	$(CC) -m32 -c -o $@ $<
prefbase.exe: prefbase.o
	$(LD) -mi386pe $(filter-out --image-base 0x400000 --disable-reloc-section,$(PEFLAGS)) --image-base 0x600000 --enable-reloc-section --section-start=.data=0x602000 --subsystem console -o $@ $^
reltype.exe: prefbase.exe reloc-fixture.py
	python3 reloc-fixture.py $@ type
relblock.exe: prefbase.exe reloc-fixture.py
	python3 reloc-fixture.py $@ block
reltarg.exe: prefbase.exe reloc-fixture.py
	python3 reloc-fixture.py $@ target
relstrip.exe: prefbase.exe reloc-fixture.py
	python3 reloc-fixture.py $@ stripped
oldbind.o: oldbind.S
	$(CC) -m32 -c -o $@ $<
oldbind.exe: oldbind.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
bindold.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ positive
bindfwd.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ forwarder
bindilt.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ ilt
bindsym.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ symbol
bindspan.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ overlap
bindterm.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ terminator
bindiat.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ iat
bindord.exe: oldbind.exe bound-fixture.py
	python3 bound-fixture.py $@ ordinal
cursor.o: cursor.c win32.h
	$(CC) $(I386) -c -o $@ $<
badclass.o: cursor.c win32.h
	$(CC) $(I386) -DBAD_CLASS_SIZE -c -o $@ $<
cursor-imports.o: cursor-imports.S
	$(CC) -m32 -c -o $@ $<
cursor.exe: cursor.o cursor-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
badclass.exe: badclass.o cursor-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
keycheck: key-event-check.c key-event.h key-param.h
	$(CC) $(CFLAGS) -o $@ key-event-check.c
keyhold.o: keyhold.c win32.h
	$(CC) $(I386) -c -o $@ $<
keyhold.exe: keyhold.o events-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
accel.o: accel.c win32.h
	$(CC) $(I386) -c -o $@ $<
accel-imports.o: accel-imports.S
	$(CC) -m32 -c -o $@ $<
accel-resource.o: accel-resource.S
	$(CC) -m32 -c -o $@ $<
accelend.o: accel-resource.S
	$(CC) -m32 -DBAD_ACCEL_END -c -o $@ $<
accelflg.o: accel-resource.S
	$(CC) -m32 -DBAD_ACCEL_FLAGS -c -o $@ $<
accel.exe: accel.o accel-imports.o accel-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
accelend.exe: accel.o accel-imports.o accelend.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
accelflg.exe: accel.o accel-imports.o accelflg.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
acccheck: accel-match-check.c wide-accel.h
	$(CC) $(CFLAGS) -o $@ accel-match-check.c
navkeys.o: navkeys.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
navkeys.exe: navkeys.o events-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

menu.o: menu.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
menu-imports.o: menu-imports.S
	$(CC) -m32 -c -o $@ $<
menu-resource.o: menu-resource.S
	$(CC) -m32 -c -o $@ $<
menuend.o: menu-resource.S
	$(CC) -m32 -DBAD_MENU_END -c -o $@ $<
menunest.o: menu-resource.S
	$(CC) -m32 -DBAD_MENU_NEST -c -o $@ $<
menu.exe: menu.o menu-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
menuend.exe: menu.o menu-imports.o menuend.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
menunest.exe: menu.o menu-imports.o menunest.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

edit.o: edit.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
editbad.o: edit.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_EDIT_STYLE -c -o $@ $<
edit-imports.o: edit-imports.S
	$(CC) -m32 -c -o $@ $<
edit.exe: edit.o edit-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editbad.exe: editbad.o edit-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editlong.o: editlong.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
editlong.exe: editlong.o edit-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editmenu.o: edit.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
editmenu.exe: editmenu.o edit-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

editstatecheck: edit-state-check.c wide-edit.c wide-edit.h wide-clipboard.h edit-nx.h
	$(CC) $(CFLAGS) -o $@ $<
editmsg-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_EDITMSG -c -o $@ $<
editmsg.o: editmsg.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
editmsg-handle.o: editmsg.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_HANDLE -c -o $@ $<
editmsg-unknown.o: editmsg.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_MESSAGE -c -o $@ $<
editmsg-buffer.o: editmsg.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_BUFFER -c -o $@ $<
editmsg.exe: editmsg.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editmsg-handle.exe: editmsg-handle.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editmsg-unknown.exe: editmsg-unknown.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editmsg-buffer.exe: editmsg-buffer.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

editsel.o: editsel.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
editsel-pointer.o: editsel.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_SEL_POINTER -c -o $@ $<
editsel-boundary.o: editsel.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_SEL_BOUNDARY -c -o $@ $<
editsel-undo.o: editsel.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_SEL_UNDO -c -o $@ $<
editsel.exe: editsel.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editsel-pointer.exe: editsel-pointer.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editsel-boundary.exe: editsel-boundary.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editsel-undo.exe: editsel-undo.o editmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

ascii-imports.o: ascii-imports.S
	$(CC) -m32 -c -o $@ $<
ascii-local-imports.o: ascii-imports.S
	$(CC) -m32 -DWITH_LOCAL -c -o $@ $<
asciitest.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables  -c -o $@ $<
asciitest.exe: asciitest.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
asciilocal.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_LOCAL -c -o $@ $<
asciilocal.exe: asciilocal.o ascii-local-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
ascii-high.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_NONASCII -c -o $@ $<
ascii-high.exe: ascii-high.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
ascii-prev.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_PREV -c -o $@ $<
ascii-prev.exe: ascii-prev.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
ascii-copy.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_COPY -c -o $@ $<
ascii-copy.exe: ascii-copy.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
ascii-overlap.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_OVERLAP -c -o $@ $<
ascii-overlap.exe: ascii-overlap.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
ascii-large.o: asciitest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_LARGE -c -o $@ $<
ascii-large.exe: ascii-large.o ascii-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

globalstatecheck: global-state-check.c wide-global-heap.h wide-copy.h
	$(CC) $(CFLAGS) -o $@ $<
global-imports.o: global-imports.S
	$(CC) -m32 -c -o $@ $<
globaltest.o: globaltest.c win32.h
	$(CC) $(I386) -fno-jump-tables  -c -o $@ $<
globaltest.exe: globaltest.o global-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
global-stale.o: globaltest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_STALE -c -o $@ $<
global-stale.exe: global-stale.o global-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
global-unlocked.o: globaltest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_UNLOCKED -c -o $@ $<
global-unlocked.exe: global-unlocked.o global-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
global-edge.o: globaltest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_GLOBAL_EDGE -c -o $@ $<
global-edge.exe: global-edge.o global-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

editdlg-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_EDITDLG -c -o $@ $<
editdlg.o: editdlg.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
editdlg-output.o: editdlg.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_OUTPUT -c -o $@ $<
editdlg-message.o: editdlg.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_MESSAGE -c -o $@ $<
editdlg.exe: editdlg.o editdlg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editdlg-output.exe: editdlg-output.o editdlg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
editdlg-message.exe: editdlg-message.o editdlg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

fontq-imports.o: text-imports.S
	$(CC) -m32 -DWITH_FONTQUERY -c -o $@ $<
fontqry.o: fontqry.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
fontqout.o: fontqry.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_METRIC_OUTPUT -c -o $@ $<
fontqtxt.o: fontqry.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_METRIC_TEXT -c -o $@ $<
fontqry.exe: fontqry.o fontq-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
fontqout.exe: fontqout.o fontq-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
fontqtxt.exe: fontqtxt.o fontq-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

title-imports.o: title-imports.S
	$(CC) -m32 -c -o $@ $<
title-local-imports.o: title-imports.S
	$(CC) -m32 -DWITH_LOCAL -c -o $@ $<
title.o: title.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
titleloc.o: title.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_LOCAL -c -o $@ $<
titleout.o: title.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_OUTPUT -c -o $@ $<
titleovr.o: title.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_OVERLAP -c -o $@ $<
titlelong.o: title.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_LONG -c -o $@ $<
title.exe: title.o title-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
titleloc.exe: titleloc.o title-local-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
titleout.exe: titleout.o title-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
titleovr.exe: titleovr.o title-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
titlelong.exe: titlelong.o title-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

date-imports.o: date-imports.S
	$(CC) -m32 -c -o $@ $<
date-error-imports.o: date-imports.S
	$(CC) -m32 -DWITH_ERROR -c -o $@ $<
datefmt.o: datefmt.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
datefmex.o: datefmt.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_ERROR -c -o $@ $<
datefin.o: datefmt.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_DATE_INPUT -c -o $@ $<
datefout.o: datefmt.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_DATE_OUTPUT -c -o $@ $<
datefmt.exe: datefmt.o date-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
datefmex.exe: datefmex.o date-error-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
datefin.exe: datefin.o date-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
datefout.exe: datefout.o date-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

poststatecheck: post-state-check.c owned-state.c wide-post.h wide-sysmenu.h
	$(CC) $(CFLAGS) -o $@ $<
post-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_POST -c -o $@ $<
post.o: post.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
postmode.o: post.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_PEEK_MODE -c -o $@ $<
postout.o: post.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_PEEK_BUFFER -c -o $@ $<
post.exe: post.o post-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
postmode.exe: postmode.o post-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
postout.exe: postout.o post-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

coord-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_COORD -c -o $@ $<
coord.o: coord.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
coordmenu.o: coord.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
coordin.o: coord.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_COORD_INPUT -c -o $@ $<
coordout.o: coord.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_COORD_OUTPUT -c -o $@ $<
coord.exe: coord.o coord-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
coordmenu.exe: coordmenu.o coord-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
coordin.exe: coordin.o coord-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
coordout.exe: coordout.o coord-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

movestatecheck: move-state-check.c edit-geometry.h
	$(CC) $(CFLAGS) -o $@ $<
move-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_MOVE -DWITH_EDITMSG -DWITH_COORD -c -o $@ $<
move.o: move.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
movemenu.o: move.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
move.exe: move.o move-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
movemenu.exe: movemenu.o move-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

enable-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_ENABLE -DWITH_EDITMSG -DWITH_COORD -c -o $@ $<
enable.o: enable.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
enablemenu.o: enable.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
enable.exe: enable.o enable-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
enablemenu.exe: enablemenu.o enable-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

locale-imports.o: date-imports.S
	$(CC) -m32 -DWITH_LOCALE -c -o $@ $<
locale-error-imports.o: date-imports.S
	$(CC) -m32 -DWITH_LOCALE -DWITH_ERROR -c -o $@ $<
locale.o: locale.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
locerr.o: locale.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_ERROR -c -o $@ $<
locout.o: locale.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_LOCALE_OUTPUT -c -o $@ $<
locro.o: locale.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_LOCALE_READONLY -c -o $@ $<
locale.exe: locale.o locale-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
locerr.exe: locerr.o locale-error-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
locout.exe: locout.o locale-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
locro.exe: locro.o locale-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

tabstatecheck: tab-state-check.c tab-layout.c tab-layout.h
	$(CC) $(CFLAGS) -o $@ tab-state-check.c tab-layout.c
tab-imports.o: text-imports.S
	$(CC) -m32 -DWITH_FONTQUERY -DWITH_TABTEXT -c -o $@ $<
tabtext.o: tabtext.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
tabstr.o: tabtext.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_TAB_STRING -c -o $@ $<
tabstops.o: tabtext.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_TAB_STOPS -c -o $@ $<
tabtext.exe: tabtext.o tab-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
tabstr.exe: tabstr.o tab-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
tabstops.exe: tabstops.o tab-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

userdata-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_USERDATA -c -o $@ $<
userdata.o: userdata.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
userdata.exe: userdata.o userdata-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

clockstatecheck: clock-state-check.c clock-local.h
	$(CC) $(CFLAGS) -o $@ $<
clock-imports.o: date-imports.S
	$(CC) -m32 -DWITH_CLOCK -c -o $@ $<
localclk.o: localclk.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
clkwest.o: localclk.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCLOCK_WEST -c -o $@ $<
clkeast.o: localclk.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCLOCK_EAST -c -o $@ $<
clkout.o: localclk.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_CLOCK_OUTPUT -c -o $@ $<
clkro.o: localclk.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_CLOCK_READONLY -c -o $@ $<
localclk.exe: localclk.o clock-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
clkwest.exe: clkwest.o clock-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
clkeast.exe: clkeast.o clock-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
clkout.exe: clkout.o clock-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
clkro.exe: clkro.o clock-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

filestatecheck: file-state-check.c file-model.h wire-store.h
	$(CC) $(CFLAGS) -o $@ $<
file-imports.o: global-imports.S
	$(CC) -m32 -DWITH_FILEIO -c -o $@ $<
fileread.o: fileread.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
fileno.o: fileread.c win32.h
	$(CC) $(I386) -fno-jump-tables -DNO_CAPABILITY -c -o $@ $<
filebad.o: fileread.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_NAME_POINTER -c -o $@ $<
fileout.o: fileread.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_READ_OUTPUT -c -o $@ $<
fileread.exe: fileread.o file-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
fileno.exe: fileno.o file-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
filebad.exe: filebad.o file-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
fileout.exe: fileout.o file-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

save-imports.o: global-imports.S
	$(CC) -m32 -DWITH_FILEIO -DWITH_FILESAVE -c -o $@ $<
filesave.o: filesave.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
saveno.o: filesave.c win32.h
	$(CC) $(I386) -fno-jump-tables -DNO_OUTPUT -c -o $@ $<
savefull.o: filesave.c win32.h
	$(CC) $(I386) -fno-jump-tables -DNONEMPTY_OUTPUT -c -o $@ $<
savebad.o: filesave.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_CREATE_POINTER -c -o $@ $<
saveptr.o: filesave.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_WRITE_SOURCE -c -o $@ $<
filesave.exe: filesave.o save-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
saveno.exe: saveno.o save-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
savefull.exe: savefull.o save-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
savebad.exe: savebad.o save-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
saveptr.exe: saveptr.o save-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

meta-imports.o: global-imports.S
	$(CC) -m32 -DWITH_FILEMETA -c -o $@ $<
filemeta.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables  -c -o $@ $<
filemeta.exe: filemeta.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metatime.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DFIXED_TIME -c -o $@ $<
metatime.exe: metatime.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metaro.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DFIXED_TIME -DREADONLY_FILE -c -o $@ $<
metaro.exe: metaro.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metano.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DNO_CAPABILITY -c -o $@ $<
metano.exe: metano.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metabad.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_NAME -c -o $@ $<
metabad.exe: metabad.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metaout.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_DEST -c -o $@ $<
metaout.exe: metaout.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
metarop.o: filemeta.c win32.h
	$(CC) $(I386) -fno-jump-tables -DREADONLY_DEST -c -o $@ $<
metarop.exe: metarop.o meta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

foreground-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_FOREGROUND -DWITH_POST -c -o $@ $<
foreground.o: foreground.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
fgraise.o: foreground.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCOVER_WITNESS -c -o $@ $<
foreground.exe: foreground.o foreground-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
fgraise.exe: fgraise.o foreground-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

iconcheck: icon-check.c icon-io.c icon-io.h wire-store.h
	$(CC) $(CFLAGS) -o $@ icon-check.c icon-io.c
icon-imports.o: cursor-imports.S
	$(CC) -m32 -DWITH_ICON -c -o $@ $<
icon-resource.o: icon-resource.S
	$(CC) -m32 -c -o $@ $<
groupbad-resource.o: icon-resource.S
	$(CC) -m32 -DBAD_ICON_GROUP -c -o $@ $<
linkbad-resource.o: icon-resource.S
	$(CC) -m32 -DBAD_ICON_LINK -c -o $@ $<
dibbad-resource.o: icon-resource.S
	$(CC) -m32 -DBAD_ICON_DIB -c -o $@ $<
icon.o: icon.c win32.h
	$(CC) $(I386) -fno-jump-tables  -c -o $@ $<
iconbig.o: icon.c win32.h
	$(CC) $(I386) -fno-jump-tables -DLARGE_ONLY -c -o $@ $<
iconold.o: icon.c win32.h
	$(CC) $(I386) -fno-jump-tables -DOLD_CLASS -c -o $@ $<
icbadcls.o: icon.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_CLASS_ICON -c -o $@ $<
iconbad.o: icon.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_RESOURCE -c -o $@ $<
icon.exe: icon.o icon-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
iconbig.exe: iconbig.o icon-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
iconold.exe: iconold.o icon-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
icbadcls.exe: icbadcls.o icon-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
groupbad.exe: iconbad.o icon-imports.o groupbad-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
linkbad.exe: iconbad.o icon-imports.o linkbad-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
dibbad.exe: iconbad.o icon-imports.o dibbad-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

fontcheck: font-check.c font-model.h
	$(CC) $(CFLAGS) -o $@ font-check.c
fontnew-imports.o: text-imports.S
	$(CC) -m32 -DWITH_CREATEFONT -DWITH_FONTQUERY -DWITH_TABTEXT -c -o $@ $<
fontnew.o: fontnew.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
fontbad.o: fontnew.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_FACE -c -o $@ $<
fontnew.exe: fontnew.o fontnew-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
fontbad.exe: fontbad.o fontnew-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

clip-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_CLIPBOARD -DWITH_EDITMSG -c -o $@ $<
clip-menu.o: clip-menu.S
	$(CC) -m32 -c -o $@ $<
cliptest.o: cliptest.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
clipbad.o: cliptest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBAD_CLIP_MESSAGE -c -o $@ $<
clipempty.o: cliptest.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCLIP_EMPTY -c -o $@ $<
cliptest.exe: cliptest.o clip-imports.o clip-menu.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
clipbad.exe: clipbad.o clip-imports.o clip-menu.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
clipempty.exe: clipempty.o clip-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

undo-menu.o: undo-menu.S
	$(CC) -m32 -c -o $@ $<
undotest.o: undotest.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
undotest.exe: undotest.o clip-imports.o undo-menu.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

regmsg-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_POST -DWITH_REGMSG -c -o $@ $<
regmsg.o: regmsg.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
regmsg.exe: regmsg.o regmsg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

sysmenucheck: sysmenu-check.c owned-state.c wide-sysmenu.h wide-post.h
	$(CC) $(CFLAGS) -o $@ $<
sysmenu-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_SYSMENU -c -o $@ $<
sysmenu.o: sysmenu.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
sysmenu.exe: sysmenu.o sysmenu-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

profilecheck: profile-check.c profile-model.h
	$(CC) $(CFLAGS) -o $@ $<
profile-imports.o: profile-imports.S
	$(CC) -m32 -c -o $@ $<
profile.o: profile.c win32.h
	$(CC) $(I386) -c -o $@ $<
profnone.o: profile.c win32.h
	$(CC) $(I386) -DPROFILE_NO -c -o $@ $<
profbad.o: profile.c win32.h
	$(CC) $(I386) -DPROFILE_INVALID -c -o $@ $<
profabs.o: profile.c win32.h
	$(CC) $(I386) -DPROFILE_ABSENT -c -o $@ $<
profout.o: profile.c win32.h
	$(CC) $(I386) -DPROFILE_BADOUT -c -o $@ $<
profin.o: profile.c win32.h
	$(CC) $(I386) -DPROFILE_BADIN -c -o $@ $<
profile.exe profnone.exe profbad.exe profabs.exe profout.exe profin.exe: %.exe: %.o profile-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

dialogcheck: dialog-check.c dialog-model.h wire-store.h
	$(CC) $(CFLAGS) -o $@ $<
dialog.o: dialog.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
dialog-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_DIALOG -c -o $@ $<
dialog-resource.o: dialog-resource.S
	$(CC) -m32 -c -o $@ $<
dlgstyle-resource.o: dialog-resource.S
	$(CC) -m32 -DBAD_DLG_STYLE -c -o $@ $<
dlgbound-resource.o: dialog-resource.S
	$(CC) -m32 -DBAD_DLG_BOUND -c -o $@ $<
dlgdata-resource.o: dialog-resource.S
	$(CC) -m32 -DBAD_DLG_CREATION -c -o $@ $<
dialog.exe: dialog.o dialog-imports.o dialog-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
dlgstyle.exe: dialog.o dialog-imports.o dlgstyle-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
dlgbound.exe: dialog.o dialog-imports.o dlgbound-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
dlgdata.exe: dialog.o dialog-imports.o dlgdata-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

dlgauto.o: dialog.c win32.h
	$(CC) $(I386) -fno-jump-tables -DAUTO_DIALOG -c -o $@ $<
dlgauto-resource.o: dialog-resource.S
	$(CC) -m32 -DAUTO_VISIBLE_DIALOG -c -o $@ $<
dlgauto.exe: dlgauto.o dialog-imports.o dlgauto-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

dlgeditcheck: dialog-edit-check.c dialog-edit.h
	$(CC) $(CFLAGS) -o $@ $<
dlgedit.o: dlgedit.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
dlgedit-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_DIALOG -DWITH_DIALOG_EDIT -c -o $@ $<
dlgedit-resource.o: dialog-resource.S
	$(CC) -m32 -DDIALOG_EDIT -c -o $@ $<
dlgedit.exe: dlgedit.o dlgedit-imports.o dlgedit-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

findcheck: find-check.c find-io.c find-io.h text-api.h wire-store.h
	$(CC) $(CFLAGS) -o $@ find-check.c find-io.c
finddemo.o: finddemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
finddemo-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_DIALOG -DWITH_FIND -c -o $@ $<
finddemo.exe: finddemo.o finddemo-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

filepickcheck: filepick-check.c filepick-io.c filepick-io.h wire-store.h
	$(CC) $(CFLAGS) -o $@ filepick-check.c filepick-io.c
filedlg.o: filedlg.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
filedlg-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_DIALOG -DWITH_FIND -DWITH_FILEPICK -c -o $@ $<
filedlg.exe: filedlg.o filedlg-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

aboutcheck: about-check.c shell-about-io.c about-io.h text-api.h
	$(CC) $(CFLAGS) -o $@ about-check.c shell-about-io.c
about.o: about.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
about-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_ABOUT -DWITH_DIALOG -c -o $@ $<
about.exe: about.o about-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

modal.o: modal.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
modal-imports.o: menu-imports.S
	$(CC) -m32 -DWITH_MODAL -DWITH_DIALOG -DWITH_DIALOG_EDIT -c -o $@ $<
modal-resource.o: dialog-resource.S
	$(CC) -m32 -DDIALOG_EDIT -DMODAL_DIALOG -c -o $@ $<
modal.exe: modal.o modal-imports.o modal-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

cf-imports.o: cf-imports.S
	$(CC) -m32 -c -o $@ $<
cf-only-imports.o: cf-imports.S
	$(CC) -m32 -DCF_ONLY -c -o $@ $<
cfcreate.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
cfsolo.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCF_ONLY -c -o $@ $<
cfnone.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCF_ONLY -DCF_NONE -c -o $@ $<
cfbad.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCF_ONLY -DCF_BAD -c -o $@ $<
cfout.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCF_ONLY -DCF_BAD_OUT -c -o $@ $<
cffull.o: cfcreate.c win32.h
	$(CC) $(I386) -fno-jump-tables -DCF_ONLY -DCF_FULL -c -o $@ $<
cfcreate.exe: cfcreate.o cf-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
cfsolo.exe cfnone.exe cfbad.exe cfout.exe cffull.exe: %.exe: %.o cf-only-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

mapcheck: gdi-map-check.c gdi-map.c gdi-map.h text-api.h wire-store.h
	$(CC) $(CFLAGS) -o $@ gdi-map-check.c gdi-map.c
mapdemo.o: mapdemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
map-imports.o: map-imports.S
	$(CC) -m32 -c -o $@ $<
mapdemo.exe: mapdemo.o map-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
legtext.o: legtext.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
leg-imports.o: leg-imports.S
	$(CC) -m32 -c -o $@ $<
legtext.exe: legtext.o leg-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

pointer.o: pointer.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
ptr-imports.o: ptr-imports.S
	$(CC) -m32 -c -o $@ $<
pointer.exe: pointer.o ptr-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

belltest.o: belltest.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
bellno.o: belltest.c win32.h
	$(CC) $(I386) -DNO_TERMINAL -fno-jump-tables -c -o $@ $<
bell-imports.o: bell-imports.S
	$(CC) -m32 -c -o $@ $<
belltest.exe: belltest.o bell-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
bellno.exe: bellno.o bell-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
bellgui.o: bellgui.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
bellgui-imports.o: bellgui-imports.S
	$(CC) -m32 -c -o $@ $<
bellgui.exe: bellgui.o bellgui-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

dropdemo.o: dropdemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
dropnone.o: dropdemo.c win32.h
	$(CC) $(I386) -DNO_CAP -fno-jump-tables -c -o $@ $<
drop-imports.o: drop-imports.S
	$(CC) -m32 -c -o $@ $<
dropdemo.exe dropnone.exe: %.exe: %.o drop-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

printdemo.o: printdemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
printnone.o: printdemo.c win32.h
	$(CC) $(I386) -DPRINT_NOCAP -fno-jump-tables -c -o $@ $<
printabort.o: printdemo.c win32.h
	$(CC) $(I386) -DPRINT_ABORT -fno-jump-tables -c -o $@ $<
print-imports.o: print-imports.S
	$(CC) -m32 -c -o $@ $<
printdemo.exe printnone.exe printabort.exe: %.exe: %.o print-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

printmetric.o: printmetric.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
printmbad.o: printmetric.c win32.h
	$(CC) $(I386) -DMETRIC_BAD -fno-jump-tables -c -o $@ $<
printsizebad.o: printmetric.c win32.h
	$(CC) $(I386) -DSIZE_BAD -fno-jump-tables -c -o $@ $<
printtbad.o: printmetric.c win32.h
	$(CC) $(I386) -DTAB_BAD -fno-jump-tables -c -o $@ $<
printmetric-imports.o: printmetric-imports.S
	$(CC) -m32 -c -o $@ $<
printmetric.exe printmbad.exe printsizebad.exe printtbad.exe: %.exe: %.o printmetric-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

printmap.o: printmap.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
printmptr.o: printmap.c win32.h
	$(CC) $(I386) -DMAP_BADPOINT -fno-jump-tables -c -o $@ $<
printmsize.o: printmap.c win32.h
	$(CC) $(I386) -DMAP_BADSIZE -fno-jump-tables -c -o $@ $<
printmap-imports.o: printmap-imports.S
	$(CC) -m32 -c -o $@ $<
printmap.exe printmptr.exe printmsize.exe: %.exe: %.o printmap-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

pagesetup.o: pagesetup.c win32.h
	$(CC) $(I386) -c -o $@ $<
pagesno.o: pagesetup.c win32.h
	$(CC) $(I386) -DSETUP_NO_CAP -c -o $@ $<
pagesmeta.o: pagesetup.c win32.h
	$(CC) $(I386) -DSETUP_META_ONLY -c -o $@ $<
pagesetup-imports.o: pagesetup-imports.S
	$(CC) -m32 -c -o $@ $<
pagesmeta-imports.o: pagesetup-imports.S
	$(CC) -m32 -DSETUP_NOGDI -c -o $@ $<
pagesetup.exe: pagesetup.o pagesetup-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
pagesno.exe pagesmeta.exe: %.exe: %.o pagesmeta-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^


printcb.o: printcb.c win32.h
	$(CC) $(I386) -c -o $@ $<
printcbno.o: printcb.c win32.h
	$(CC) $(I386) -DPRINT_CB_NOCAP -c -o $@ $<
printcbret.o: printcb.c win32.h
	$(CC) $(I386) -DPRINT_CB_BADRETURN -c -o $@ $<
printcbnew.o: printcb.c win32.h
	$(CC) $(I386) -DPRINT_CB_NEWDC -c -o $@ $<
printcb-imports.o: printcb-imports.S
	$(CC) -m32 -c -o $@ $<
printcb.exe printcbno.exe printcbret.exe printcbnew.exe: %.exe: %.o printcb-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

printcbgui.o: printcb.c win32.h
	$(CC) $(I386) -DPRINT_CB_GUI -c -o $@ $<
printcbgui-imports.o: printcb-imports.S
	$(CC) -m32 -DPRINT_CB_GUI -c -o $@ $<
printcbgui.exe: printcbgui.o printcbgui-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

scratch.o: scratch.c win32.h
	$(CC) $(I386) -c -o $@ $<
scrno.o: scratch.c win32.h
	$(CC) $(I386) -DSCR_NO -c -o $@ $<
scrfresh.o: scratch.c win32.h
	$(CC) $(I386) -DSCR_FRESH -c -o $@ $<
scrpath.o: scratch.c win32.h
	$(CC) $(I386) -DSCR_PATH -c -o $@ $<
scrwrite.o: scratch.c win32.h
	$(CC) $(I386) -DSCR_WRITE -c -o $@ $<
scrread.o: scratch.c win32.h
	$(CC) $(I386) -DSCR_READ -c -o $@ $<
scratch-imports.o: scratch-imports.S
	$(CC) -m32 -c -o $@ $<
scratch.exe scrno.exe scrfresh.exe scrpath.exe scrwrite.exe scrread.exe: %.exe: %.o scratch-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^

regcall.o: regcall.S
	$(CC) -m32 -c -o $@ $<
regcb.o: regcall.S
	$(CC) -m32 -DREG_CALLBACK -c -o $@ $<
regdata.o: regcall.S
	$(CC) -m32 -DREG_DATA -c -o $@ $<
regcode.o: regcall.S
	$(CC) -m32 -DREG_CODE -c -o $@ $<
regalign.o: regcall.S
	$(CC) -m32 -DREG_ALIGN -c -o $@ $<
regunbnd.o: regcall.S
	$(CC) -m32 -DREG_UNBOUND -c -o $@ $<
regsent.o: regcall.S
	$(CC) -m32 -DREG_SENTINEL -c -o $@ $<
regslot.o: regcall.S
	$(CC) -m32 -DREG_SLOT -c -o $@ $<
regstale.o: regcall.S
	$(CC) -m32 -DREG_STALE -c -o $@ $<
regswap.o: regcall.S
	$(CC) -m32 -DREG_SWAP -c -o $@ $<
regstack.o: regcall.S
	$(CC) -m32 -DREG_STACK -c -o $@ $<
regargs.o: regcall.S
	$(CC) -m32 -DREG_NOARGS -c -o $@ $<
regjump.o: regcall.S
	$(CC) -m32 -DREG_JUMP -c -o $@ $<
regro.o: regcall.S
	$(CC) -m32 -DREG_READONLY -c -o $@ $<
regcall.exe regcb.exe regdata.exe regcode.exe regalign.exe regunbnd.exe regsent.exe regslot.exe regstack.exe regargs.exe regjump.exe regro.exe: %.exe: %.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $^
# These two independent original negative witnesses deliberately declare the
# non-executable import section writable, to reach stale-token revalidation.
regstale.exe regswap.exe: %.exe: %.o regslot-fixture.py Makefile
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $<
	python3 regslot-fixture.py $@

regbound.o: regcall.S
	$(CC) -m32 -DREG_BOUND -c -o $@ $<
regbound.exe: regbound.o regslot-fixture.py
	$(LD) -mi386pe $(PEFLAGS) --subsystem console -o $@ $<
	python3 regslot-fixture.py $@

prtpump.o: printpump.c win32.h
	$(CC) $(I386) -c -o $@ $<
prtblk.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_BLOCK -c -o $@ $<
prtfltr.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_FILTER -c -o $@ $<
prtmode.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_MODE -c -o $@ $<
prtpend.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_PENDING -c -o $@ $<
prtforge.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_FORGED -c -o $@ $<
prtlimit.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_LIMIT -c -o $@ $<
prtnest.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_NEST -c -o $@ $<
prtouter.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_OUTER -c -o $@ $<
prtreent.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_REENTER -c -o $@ $<
prtquit.o: printpump.c win32.h
	$(CC) $(I386) -DPUMP_QUIT -c -o $@ $<
printpump-imports.o: printpump-imports.S
	$(CC) -m32 -c -o $@ $<
prtpump.exe prtblk.exe prtfltr.exe prtmode.exe prtpend.exe prtforge.exe prtlimit.exe prtnest.exe prtouter.exe prtreent.exe prtquit.exe: %.exe: %.o printpump-imports.o dialog-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

ownerprn.o: ownerprn.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -c -o $@ $<
ownerprn-imports.o: printpump-imports.S
	$(CC) -m32 -DOWNER_ENABLE -c -o $@ $<
ownerprn.exe: ownerprn.o ownerprn-imports.o dialog-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

ownerdrp.o: ownerprn.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DOWNER_DROP -c -o $@ $<
ownerdrp-imports.o: printpump-imports.S
	$(CC) -m32 -DOWNER_ENABLE -DOWNER_DROP -c -o $@ $<
ownerdrp.exe: ownerdrp.o ownerdrp-imports.o dialog-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

capmain.o: capmain.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -c -o $@ $<
capicon.o: capmain.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DCAP_ICON -c -o $@ $<
caption-imports.o: caption-imports.S
	$(CC) -m32 -c -o $@ $<
capmain.exe: capmain.o caption-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
capicon.exe: capicon.o caption-imports.o icon-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

defaultwindowcheck: default-window-check.c default-window.h
	$(CC) $(CFLAGS) -o $@ $<

defwin-imports.o: defwin-imports.S
	$(CC) -m32 -c -o $@ $<
defboth.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2  -c -o $@ $<
defpos.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DDEF_POS -c -o $@ $<
defsize.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DDEF_SIZE -c -o $@ $<
deffull.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_STYLE=0x00cf0000u -c -o $@ $<
defmax.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_STYLE=0x00cb0000u -c -o $@ $<
defthick.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_STYLE=0x00cc0000u -c -o $@ $<
defvis.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_STYLE=0x10c80000u -c -o $@ $<
defpopup.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_STYLE=0x80c80000u -c -o $@ $<
defy.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_Y -c -o $@ $<
defh.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_H -c -o $@ $<
defoff.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_OFF -c -o $@ $<
defchild.o: defwin.c win32.h
	$(CC) $(I386) -fno-jump-tables -fno-if-conversion -fno-if-conversion2 -DBAD_CHILD -c -o $@ $<
defboth.exe defpos.exe defsize.exe deffull.exe defmax.exe defthick.exe defvis.exe defpopup.exe defy.exe defh.exe defoff.exe defchild.exe: %.exe: %.o defwin-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

ownsize.o: ownerresize.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
ownmenu.o: ownerresize.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
ownsize.exe: ownsize.o move-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
ownmenu.exe: ownmenu.o move-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

zoom-imports.o: edit-imports.S
	$(CC) -m32 -DWITH_MOVE -DWITH_EDITMSG -DWITH_COORD -DWITH_ZOOM -c -o $@ $<
ownzoom.o: ownerzoom.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
zoommenu.o: ownerzoom.c win32.h
	$(CC) $(I386) -fno-jump-tables -DWITH_MENU -c -o $@ $<
zoomfull.o: ownerzoom.c win32.h
	$(CC) $(I386) -fno-jump-tables -DFULL_OWNER -c -o $@ $<
ownzoom.exe: ownzoom.o zoom-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
zoommenu.exe: zoommenu.o zoom-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
zoomfull.exe: zoomfull.o zoom-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

zoompar.o: zoomparent.c win32.h
	$(CC) $(I386) -fno-jump-tables -c -o $@ $<
zoompar.exe: zoompar.o defwin-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

zoombox.o: ownerzoom.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBOX_OWNER -c -o $@ $<
boxmenu.o: ownerzoom.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBOX_OWNER -DWITH_MENU -c -o $@ $<
zoombox.exe: zoombox.o zoom-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
boxmenu.exe: boxmenu.o zoom-imports.o menu-resource.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^

boxdrop.o: dropdemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBOX_OWNER -c -o $@ $<
boxnone.o: dropdemo.c win32.h
	$(CC) $(I386) -fno-jump-tables -DBOX_OWNER -DNO_CAP -c -o $@ $<
boxdrop.exe boxnone.exe: %.exe: %.o drop-imports.o
	$(LD) -mi386pe $(PEFLAGS) --subsystem windows -o $@ $^
