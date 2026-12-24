# W32 for ELKS (experimental)

W32 is a small compatibility experiment for running **selected 32-bit Windows PE executables** inside ELKS on a 386-class or newer PC. It interprets a restricted subset of i386 instructions and translates a small subset of Win32 calls into ordinary ELKS and Nano-X operations.

It is not a native Win32 kernel, Wine replacement, Windows installation, or general-purpose Windows application runner. Windows itself is not included.

![Paddle Rally running through W32 in protected-mode ELKS](rally.png)

*Actual 640×480 VGA output from the original PE32 Paddle Rally sample in an emulated 486 ELKS system.*

## Try it

The preview is source-only. Use a working protected-mode ELKS system with a compatible Nano-X server and client library. The current menu and EDIT examples run on the unchanged upstream protected-mode ELKS kernel at `da70efa` in a 4 MiB 486 emulator with 640×480, 16-color VGA. No physical 386 qualification is claimed.

Build the original sample programs on a development machine with GNU C and binutils containing i386 PE linker support:

```sh
make fixtures
```

Build the ELKS runner with the IA16 GNU toolchain, built ELKS libc and a matching Nano-X medium-model client library. This script expects the normal ELKS source/build layout and Nano-X build tree containing `src/include` and `libnano-X-medium.a`.

```sh
./build-elks.sh /path/to/elks /path/to/nanox w32elks
```

Set `IA16_CC` to the compiler path if `ia16-elf-gcc` is not on your PATH. Use the Nano-X server and client library from the same build; W32 does not bundle a server.

Copy the resulting `w32elks` into `/bin/w32` in your ELKS installation and put the sample executables in `/root`. Boot ELKS and configure the Nano-X server for your system. For example, on the tested VGA setup with Nano-X installed at `/bin/nano-x`:

```sh
export MODE=HWVGA
export NXSERVER=/bin/nano-x
export NXPERSIST=0
w32 /root/arith.exe
w32 /root/msgbox.exe
w32 /root/window.exe
w32 /root/rally.exe
```

The arithmetic sample deliberately exits with status 37. Press Enter to dismiss the message box. In the window sample, press a key to repaint and Esc to close. Paddle Rally is a tiny original game: Space serves, A and L move the paddle, and Esc exits. These are examples of the supported subset, not compatibility promises for unrelated Windows programs.

### Menus and text entry

The original PE32 `menu.exe`, `edit.exe`, `editlong.exe`, `editmenu.exe`, `editmsg.exe`, `editsel.exe` and `editdlg.exe` examples exercise resource-based menu bars, mouse selection and a bounded multiline EDIT child control. The menu example shows checkmarks, disabled commands and separators. The edit examples exercise typing, Backspace, Return, Home/End, arrow movement and caret scrolling. `editmsg.exe` additionally checks synchronous text and line queries through `SendMessageA`; press End, B, Down, then Esc for its input witness. `editsel.exe` demonstrates selection and replacement; press X, F1, F5, F11, F1, Left, then Esc. `editdlg.exe` exercises the child-ID equivalents; press X, F1, F5, F11, then Esc. These are compatibility witnesses with intentional input sequences, not general-purpose editors.

![Original PE32 menu example](menu.png)
![Original PE32 multiline EDIT and menu example](edit.png)
![Original PE32 reverse multiline selection example](selection.png)

*Actual VGA framebuffer captures from the current stock protected-mode ELKS run; the application creates and draws its own window through W32.*

The optional native read-only file witness uses an explicitly delegated guest file. Put the supplied original `note.txt` into an ordinary, private ELKS directory as `/w32files/NOTE.TXT`, with the directory owned by the running user (mode 0700) and the file owned by that user (mode 0600). Copy `fileread.exe` to /root as with the other samples, then run:

```sh
export W32FILE=NOTE.TXT
w32 /root/fileread.exe 3</w32files/NOTE.TXT
```

The shell supplies the single read-only regular file on descriptor 3. The witness exits with status 79 after reading and seeking exact bytes using independent guest handles. Without the explicit descriptor and name, file access is disabled.

The original metadata witness uses the same unchanged 535-byte file and read-only descriptor, with mode 0600:

```sh
w32 /root/filemeta.exe 3</w32files/NOTE.TXT
```

It exits with status 81 after checking the file name, size, write time, attributes, bounded search handles and refusal of other names.

For the optional save witness, prepare a **different new empty regular file** named /w32files/OUT.TXT with the same private ownership and permissions. With the original sample NOTE.TXT still in place:

```sh
export W32FILE=NOTE.TXT
export W32OUT=OUT.TXT
w32 /root/filesave.exe 3</w32files/NOTE.TXT 4>>/w32files/OUT.TXT
```

Use append redirection (`>>`), not truncating redirection (`>`). W32 rejects a nonempty output and never creates or truncates a native file. The witness exits with status 80 after copying the original sample. A subsequent attempt to save to that now-nonempty output must fail; use a different explicitly prepared empty file for another save.

For the optional profile witness, copy the supplied original `profile.ini` to the same privately owned ELKS directory as `/w32files/WIN.INI` (mode 0600), and `profile.exe` to /root. Supply the explicit read-only profile descriptor:

```sh
export W32PROFILE=WIN.INI
w32 /root/profile.exe 5</w32files/WIN.INI
```

It exits with status 84 after checking actual values from different sections and missing-key defaults. The interpreter snapshots and closes this descriptor before executing the PE. With no profile selected, the guest profile is empty; it never reads a host Windows profile or registry.

For a keyboard demonstration, run `w32 /root/navkeys.exe` and press Backspace, Tab, Return, Left, Right, Up, Down, Home, End, F1, F5, F11, Alt+B, then Esc. Each accepted step extends the cyan bar.

The development-only host runner can validate the original sample admission, interpreter behavior and key/accelerator mapping without Nano-X:

```sh
make check
make wide-check
./w32wide wide.exe
```

The last program deliberately exits with status 93 after testing a large interpreted image. `asciitest.exe` is an original console utility witness; it deliberately exits with status 73 after checking ASCII character pointers and string copying. `asciilocal.exe` additionally checks the same operations within a locked guest-owned local-memory block on ELKS. `globaltest.exe` exits with status 74 after checking the separate global-memory interface and resource cleanup. `title.exe` exits with status 75 after checking display-only file titles and signed short returns. `datefmt.exe` exits with status 76 after checking explicit date and time formatting. `locale.exe` exits with status 77 after verifying all supported en-US date/time locale fields and consistent formatting. Python 3 is only used by the developer build/check tooling and malformed-fixture generation; the ELKS runner does not require Python.

## What works in this preview

- Checked i386 PE32 section mapping at the declared virtual image base, bounded guest memory, known-name import resolution, and a limited instruction interpreter. The alternate wide ELKS runner uses ordinary process-owned far memory, with a 512 KiB image backing cap.
- Limited preferred-base relocation metadata validation; no actual rebasing. Historical bound imports are resolved only by their original known names; stored addresses are never executed.
- Basic window creation, painting, timers, and normal mouse-driven window closing through Nano-X.
- Eight-entry guest-only `PostMessageA` FIFO for the owned parent, private WM_USER/WM_APP messages, registered names, scalar WM_COMMAND and WM_CLOSE. Nonblocking `PeekMessageA` supports the existing single-message dispatch loop with unfiltered PM_REMOVE, genuine Nano-X event polling and WM_QUIT. PM_NOREMOVE, arbitrary filters, thread/broadcast messages and fabricated keyboard events are not supported. `post.exe` demonstrates FIFO delivery, a timer, and real keyboard input; press A, then Esc. A limited extended window class and standard arrow, text and wait cursors are available.
- `GetSystemMenu` exposes a restricted owned top-level copy for the implemented SC_CLOSE command. `EnableMenuItem` on this copy supports command-based enabled, disabled and grayed states, returns the previous flags, and changes the actual caption close button. While disabled, clicking the button cannot dispatch a system close; enabling restores its normal behavior. Reverting with `GetSystemMenu(hwnd, TRUE)` resets the default and invalidates the old copy handle. Programmatic WM_CLOSE and DestroyWindow remain available. Other system-menu commands, a full system-menu popup, unrelated HWNDs and position-based changes on this restricted copy are unsupported. Run `sysmenu.exe`: click the gray close button (ignored), press F1 and click again, F5 enables, F6 grays again, F7 reverts, then click the enabled close button.
- `RegisterWindowMessageA` assigns up to eight distinct process-private identifiers starting at 0xC000 for 1–255 printable ASCII characters; matching is ASCII case-insensitive, and a name is copied independently of its guest buffer. Registration remains valid for the process lifetime. Registered messages go through the same owned parent FIFO with opaque 32-bit parameters and normal interpreted dispatch results. Invalid or unterminated names, integer-atom syntax, unregistered identifiers, full tables and unrelated/broadcast targets are rejected. No session-global atom table or inter-process messages are implemented. Run `regmsg.exe`, press A then Esc to verify actual registration and posted delivery.
- Keyboard presses and ASCII characters, Backspace/Tab/Return, arrows, Home/End, and tested F1/F5/F11. The server's reported Alt modifier drives system key/character messages. Limited numeric accelerator resources generate ordinary window commands.
- Limited GDI brushes, pens, text, geometric shapes, bitmaps, raster operations, and common device contexts. The legacy `GetTextExtentPointA` and `GetTextCharset` queries use the same real Nano-X stock-font metrics as the existing text paths. The accepted subset is horizontal printable ASCII; the ANSI charset identifier is the compatibility mapping, not wider code-page support. `fontqry.exe` shows measured fixed-font cells; press A, then Esc. The restricted `TabbedTextOutA` uses the actual selected raster font, default eight-average-character spacing, a positive repeat interval, or up to 16 ascending explicit stops. Counted ASCII with tabs is limited to 120 bytes, and the entire result must fit inside the owned color DC. Opaque mode fills the full measured span including tab gaps; transparent mode preserves the background. The finite explicit stop list is not extrapolated; other coordinate mappings and text alignment changes are not supported. `tabtext.exe` demonstrates both fixed and proportional text and memory-DC drawing ([actual ELKS screenshot](tabtext.png)); press A, then Esc.
- Initial command-line and startup-info APIs, a small movable local-memory subset, and bounded ASCII string resources.
- Process-owned `GlobalAlloc`, `GlobalLock`, `GlobalUnlock`, and `GlobalFree`: up to four objects, 8 KiB each, fixed or movable, and zero-length discarded movable handles. These are isolated guest allocations, distinct from local-memory handles; the legacy DDESHARE flag never shares memory outside the process. Global reallocation and other global-memory APIs are not implemented.
- `GetDateFormatA` and `GetTimeFormatA` accept explicit guest SYSTEMTIME and the en-US LCID 0409 only. Dates are Gregorian (1601–9999); supported date/time tokens, quoted literals and bounded fixed defaults use at most 64 format characters and 127 output characters. The fixed defaults are M/d/yyyy, dddd, MMMM d, yyyy, and h:mm:ss tt, with supported default-only flags. The associated text-only `GetLocaleInfoA` subset exposes the same fixed en-US patterns, separators, AM/PM, date/time ordering, leading-zero and century fields, and full/abbreviated weekday and month names. It supports size queries and NOUSEROVERRIDE, but not numeric return mode or other fields. These formatting calls do not consult the current clock or external locale preferences, and other locale identifiers are unsupported.
- Native ELKS `GetLocalTime` fills the guest's 16-byte SYSTEMTIME from the ordinary ELKS process clock and libc localtime conversion. Use the normal ELKS boot RTC initialization; the interpreter neither sets a clock nor reads host time. An unset/empty TZ, GMT/UTC, or fixed integral-hour TZ such as GMT0, CST6 or JST-9 is supported (3–8 uppercase prefix letters and a bounded offset up to 14 hours). DST suffixes, fractional offsets and named timezone databases are explicitly unsupported, rather than silently inferred. The supported guest epoch is the nonnegative signed 32-bit timeval seconds range; milliseconds reflect the guest timer granularity. `localclk.exe`, `clkwest.exe`, and `clkeast.exe` are developer witnesses for a controlled isolated RTC date, not general date-printing applications.
- Native read-only legacy file APIs `_lopen`, `_lread`, `_llseek`, and `_lclose` use a single explicitly supplied, verified guest file capability as above. The interpreter never opens a PE-supplied pathname. Only the authorized bare 8.3 basename is accepted (case-insensitive); traversal, other names, links and non-regular objects are rejected. Up to four independent virtual HFILEs, 32 KiB file size, and 512 bytes per read are supported, with bounded seek within the file and actual EOF. Only read/default or read/deny-none modes are accepted; Windows share locking is not implemented. The already-opened descriptor is validated against the trusted private directory and regular single-link file and released on exit. Use an unchanged, privately managed guest file; this is not a general filesystem sandbox or concurrent-editing service. General paths, device/network I/O, arbitrary file creation, truncation and deletion are not provided.
- Native `FindFirstFileA` and `FindClose` describe only the exact already-delegated read-only descriptor 3, with one independent live search token. The 320-byte ANSI result has the actual basename, byte length, Unix modification time converted to UTC FILETIME, and normal/read-only attribute according to the file's owner-write mode. Minix v1 does not separately persist creation and last-access time; those fields are left zero, as are alternate names and reserved fields. No traversal, wildcard enumeration, other file metadata, FindNextFile or native path opening is provided. Unknown and closed search handles are rejected, and an outstanding search is released on exit.
- Native `_lcreat` and `_lwrite` support only a separate explicitly delegated empty, owned regular file on append-only descriptor 4 with W32OUT naming its bare 8.3 basename. One normal-attribute logical `_lcreat` acquisition is permitted per process. The output handle is write-only; up to 512 bytes per call and 32 KiB total, with actual positive short counts reported and remaining-capacity checks. Zero-byte truncation requests, rewinds, reading the output, and repeat creation are rejected. `_llseek` can query the current end only. Explicit close releases the native output descriptor; process cleanup also closes an outstanding one. Failed or unverifiable native writes do not trigger rewrites or truncation. This is not an atomic overwrite/save or a power-loss durability guarantee.
- Native `GetProfileStringA` supports scalar ASCII section/key lookup in the explicit guest-only Win.ini snapshot above: up to 1024 bytes, eight distinct sections and 24 unique keys, section/key names up to 63 bytes, values and output capacity up to 255/256 bytes respectively. Case-insensitive lookup, surrounding whitespace, LF/CRLF, whole-line semicolon comments, quoted values, empty values, missing-key defaults (including NULL), trailing default spaces and exact terminating/truncated output are supported. Duplicate/malformed/oversize profiles and invalid explicitly delegated descriptors are rejected. NULL section/key enumeration, profile writes, registry mapping, host configuration and arbitrary profile path access are unsupported.
- Display-only `GetFileTitleA` for bounded 255-character ASCII drive-relative, rooted and relative paths. Extensions are always shown. It neither opens nor checks files, resolves paths, supports UNC/device namespaces, nor provides file dialogs.
- Bounded ASCII character navigation (`CharNextA`, `CharPrevA`) and string operations (`lstrcpynA`, `lstrcmpiA`, `lstrcatA`), up to 255 characters plus the terminator. Case-insensitive comparison is ASCII ordinal, not general locale collation; multibyte code pages, invalid spans and undefined overlapping copies are not supported.
- One owned menu bar loaded from a standard numeric `RT_MENU` resource, with one level of dropdowns, mouse selection, checked/disabled state and menu commands.
- One owned ASCII multiline EDIT child (up to 255 characters) with text APIs, keyboard editing, caret and focus, notifications, scrolling and menu-focus restoration. `ScreenToClient` and `ChildWindowFromPoint` use the actual Nano-X geometry of the owned parent and EDIT; `GetLastActivePopup` returns the visible owned modeless dialog when present, otherwise the owner; menu popups are not guest HWNDs. `coord.exe` and `coordmenu.exe` demonstrate the coordinates without and with a menu; press A, then Esc. A general cursor-position query, other processes and unrelated windows are not supported. The existing EDIT supports `MoveWindow` with repaint enabled, minimum 48×22 pixels and a rectangle fully within its parent. Server geometry is checked before committing the layout, with rollback on mismatch. Text, selection and caret are retained. `move.exe` and `movemenu.exe` demonstrate shrink, grow and editing; press F1, F5, X, then Esc. Parent resizing, repaint-disabled movement and general window-position notifications are not supported. `EnableWindow` supports the existing EDIT only: it transfers focus away when disabling, prevents user input, and restores normal input on reenable without taking focus. Explicit programmatic text messages remain permitted. `enable.exe` and `enablemenu.exe` show the disabled state; press F1 to disable, click the EDIT and type X, press F5 to reenable, then click the EDIT, type B and press Esc. In the menu version, also choose Actions → First while disabled. Parent-window disabling and arbitrary controls remain unsupported.
- `CreateFontA` and `SelectObject` support up to four independently owned normal, unrotated logical fonts, mapped only to actual measured resident Nano-X System and SystemFixed rasters (the Fixedsys spelling maps to SystemFixed, not Microsoft glyph artwork). An empty face selects the corresponding supported pitch/family or default System. Height/width zero or the actual measured cell/character height and average width are accepted; bold, italic, underline, rotation, unsupported sizes/faces/charsets and external fonts are not. Text metrics, extent, normal text output, tabbed output and memory-DC blits use the selected physical profile. Deleting a selected font is refused; retired handles are not reused and remaining logical handles are released at exit. Run original `fontnew.exe`, press A and Esc to check real fixed/proportional raster output and object lifetimes.
- `SetForegroundWindow` supports only the existing visible, non-minimized owned top-level. It raises that window through Nano-X and verifies the actual root stacking order and keyboard focus, preserving focus on its enabled EDIT if that already owns focus; otherwise it focuses the parent. Hidden, minimized, closed and unrelated handles, the EDIT handle itself, and active menu popups are refused. No other-process window control, global Windows focus policy, or general activation notifications are supplied. Run `foreground.exe`, press A then B then Esc; the original fixture confirms parent input, child focus preservation, text editing and clean close. A separate native two-client witness also confirmed the owned app moves above an overlapping window that remains live and is never controlled by W32.
- `LoadIconA` loads a numeric icon group from the current PE's checked, read-only resources: up to eight group entries, four shared owned icon handles, classic 16×16 or 32×32 1-bit or 4-bit uncompressed DIBs with palette and AND mask. A 32px image is preferred to a 16px image, then 4-bit within that size. The icon is drawn at 16px in the owned Nano-X titlebar (nearest-neighbor reduction for 32px, logical AND/XOR over its solid blue background). `RegisterClassExA` prefers a supplied valid small icon handle, then its normal icon; `RegisterClassA` accepts the valid normal resource icon. Named/system/external-module icons, other bit depths, PNG, arbitrary surfaces and general icon drawing are unsupported. Run `icon.exe`, `iconbig.exe` or `iconold.exe`, press A to repaint and Esc to close; the independently authored samples demonstrate each class-icon selection path.
- Owned `GetWindowLongA` / `SetWindowLongA` support GWL_USERDATA only: distinct opaque 32-bit data on the parent and EDIT, initially zero, cleared when their lifetimes end. The guest's single-thread `SetLastError` / `GetLastError` stores a full 32-bit error value; successful userdata access preserves that value. Other indices, subclassing, style changes and unrelated windows are unsupported. `userdata.exe` demonstrates the original data, change and clean window recreation; press A, F5, then Esc.
- Restricted synchronous `SendMessageA` for that EDIT control: text get/set/length, line count/index/length/copy, line-from-character and modified-state get/set. Selection get/set uses bounded character indices, and selection replacement sends normal update/change notifications. Selected text is highlighted while the EDIT owns focus. The child-ID helpers `SetDlgItemTextA`, `GetDlgItemTextA`, and `SendDlgItemMessageA` resolve the same existing owned parent and EDIT control; unknown child IDs return failure. No general message dispatch outside the implemented owned controls is provided.
- `CreateDialogParamA` and `IsDialogMessageA` support one owned modeless dialog alongside its live parent, using a standard numeric RT_DIALOG template from the current executable. Up to six nonoverlapping, visible static labels and pushbuttons, plus one bordered, auto-horizontally-scrolling single-line EDIT, actual resident dialog-font units, WS_VISIBLE at creation or later ShowWindow, a genuine WM_INITDIALOG callback with the original parameter, and ordinary WM_COMMAND, caption WM_CLOSE, and lifetime notifications are supported. Tab navigates actual controls; a focused pushbutton is the temporary default, and Enter activates it (or the template default while the EDIT owns focus). Escape sends IDCANCEL, identifying the actual Cancel child if present without changing focus or closing the dialog on its own. The single-line EDIT has an isolated 48-character printable ASCII buffer, measured text/selection/caret and horizontal scrolling, keyboard input, Backspace, Left/Right, Home/End, and ordinary mouse caret placement. Its existing child-ID and direct text APIs support bounded set/get/length and EM_GETSEL/EM_SETSEL; user and programmatic edits notify EN_UPDATE before redraw and EN_CHANGE afterward, and full-buffer typing reports EN_MAXTEXT without changing text. Closing clears its state and retires the handles. The parent remains usable. Full WM_GETDLGCODE/mnemonics, modal/common dialogs, custom fonts/classes, extra control types, multiline dialog EDIT, owner minimization integration and general multiple dialogs are not implemented. Run `dialog.exe`: use Actions → Count to hide/show the visible dialog, Esc while OK owns focus sends Cancel, Tab then Enter activates the second button, click OK then Close, and reopen then click the caption close. Esc closes the owner. The `dlgauto.exe` variant opens visibly at creation and closes automatically on destruction of its owner (Actions → Count). The original `dlgedit.exe` starts with selected Seed; type lowercase a, b, c, Left, Backspace, click near the first character, type d, Enter, then z to test the full-buffer refusal. Esc cancels; Actions → Count reopens the fresh dialog, click the caption close then Esc to exit. These are actual guest-rendered modeless witnesses, not Microsoft Notepad or a FindTextA implementation.
- The owned EDIT supports `WM_COPY`, `WM_CUT`, `WM_PASTE` and `WM_CLEAR` using an isolated, initially empty, in-process CF_TEXT clipboard. `OpenClipboard` accepts NULL or a live owned window and locks this local clipboard until `CloseClipboard`; `IsClipboardFormatAvailable` reports only this process's available text. Copy leaves text, selection and modified state unchanged; cut/paste/clear use the existing CRLF-aware selection and update/change notifications, without exceeding the 255-byte EDIT capacity. Copy/cut/paste do nothing while explicitly opened, and a full-buffer paste gives EN_MAXTEXT without modifying text or clipboard. No host, Nano-X or other-process clipboard access, external clipboard data, other formats, or automatic keyboard shortcuts are implemented. The original `cliptest.exe` demonstrates genuine Edit menu clicks: Copy, Cut, Paste, Clear, Paste again, then Esc.
- `EM_CANUNDO`, `EM_UNDO`, `WM_UNDO` and `EM_EMPTYUNDOBUFFER` implement one reversible owned EDIT operation. A successful inverse splice selects restored text or collapses at the removed insertion, sends update/change notifications and returns TRUE; repeated undo reverses the same operation until a new edit. Keyboard text, Backspace and clipboard mutations record the last individual operation, as does `EM_REPLACESEL` with a nonzero undo flag. A successful non-undoable replacement or `WM_SETTEXT` clears the record; a rejected or no-op edit leaves it unchanged. No multi-operation history, typing coalescing or automatic undo keystroke is provided. Run the original `undotest.exe`: Backspace, click Edit → Undo, Redo, Replace, Undo, Redo, Clear History, type x, Undo, Replace, then Esc.


The protected-mode ELKS prototype has executed an independently generated 460,467-byte mapped console image, independent GUI and cross-bank buffer fixtures, and basic GDI and input examples. It rejects unknown instructions or imports rather than pretending they succeeded.

## What does not work yet

- Many Win32 APIs and instruction forms, modern or large applications, DLL loading, general Windows multitasking or Windows system components.
- Real Win95 Notepad and other stock Windows applications are not currently supported. General multi-window/control support, nested menus, word wrap, drag selection, undoable replacement, DLL loading and many additional APIs remain incomplete. The tested keyboard backend does not report Shift, so Shift-selection is not qualified on it.
- The runner translates key-up events if the server supplies them, but the tested keyboard backend does not report releases. On that backend, Insert, Page Up/Down, Delete and F12 are not reliably distinguishable; W32 does not guess the missing key state. General game controls are therefore incomplete.
- Other video modes, sound, networking, physical hardware, and release packaging are not qualified.

Treat W32 as a compatibility experiment intended for known test executables. It is not a security sandbox for untrusted software.
