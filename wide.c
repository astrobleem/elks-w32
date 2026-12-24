/* Original, benign large-image witness: actual initialized bytes and
 * zero-fill above 64KiB are distinct, with no operating system access
 * except the existing ExitProcess import used by wide-entry.S. */
typedef unsigned char U8;
typedef unsigned int U32;
#ifndef WIDE_BSS
#define WIDE_BSS 90000
#endif
volatile U8 markers[300000]={
    [0]=0x11,[65534]=0x34,[65535]=0x35,[65536]=0x36,[65537]=0x37,
    [131071]=0x41,[131072]=0x42,[262143]=0x53,[262144]=0x54,[299999]=0x7a
};
volatile U32 zeros[WIDE_BSS/4];
unsigned wide_check(void)
{
    if(markers[0]!=0x11||markers[65535]!=0x35||markers[65536]!=0x36||
       markers[131071]!=0x41||markers[131072]!=0x42||markers[262143]!=0x53||
       markers[262144]!=0x54||markers[299999]!=0x7a)return 1;
    if(zeros[0]||zeros[16383]||zeros[16384]||zeros[WIDE_BSS/4-1])return 2;
    zeros[0]=0x22;zeros[16383]=0x33;zeros[16384]=0x44;zeros[WIDE_BSS/4-1]=0x55;
    markers[65536]=0xa6;
    if(zeros[0]!=0x22||zeros[16383]!=0x33||zeros[16384]!=0x44||
       zeros[WIDE_BSS/4-1]!=0x55||markers[0]!=0x11||markers[65535]!=0x35||
       markers[65536]!=0xa6||markers[299999]!=0x7a)return 3;
    return 93;
}
