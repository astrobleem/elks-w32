/* Original freestanding Win32 fixture; no Windows SDK or CRT required. */
extern void __attribute__((stdcall, noreturn)) ExitProcess(unsigned);
#ifndef INPUT
#define INPUT 9
#endif
static volatile unsigned input = INPUT;
static volatile unsigned result;
void entry(void)
{
    unsigned value = input;
    result = value * 3u + 10u;
    ExitProcess(result);
}
