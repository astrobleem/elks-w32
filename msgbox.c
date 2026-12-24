/* Original freestanding Win32 GUI fixture. */
extern int __attribute__((stdcall)) MessageBoxA(void *, const char *,
                                              const char *, unsigned);
extern void __attribute__((stdcall, noreturn)) ExitProcess(unsigned);

void entry(void)
{
    unsigned answer = (unsigned)MessageBoxA(0, "Hello from a Win32 executable!",
                                           "W32 on ELKS", 0);
    ExitProcess(answer);
}
