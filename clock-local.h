/* The ordinary ELKS libc localtime converter understands a fixed integral
   hour offset; reject DST suffixes, fractional and ambiguous zone names. */
static int fixed_clock_zone(const char *tz,int *west)
{
    unsigned letters=0,digits=0,value=0;
    int negative=0;
    *west=0;
    if(!tz||!*tz)return 1; /* ELKS libc uses zero offset. */
    while(letters<8u&&tz[letters]>='A'&&tz[letters]<='Z')++letters;
    if(letters<3u)return 0;
    if(!tz[letters])
        return letters==3u&&((tz[0]=='G'&&tz[1]=='M'&&tz[2]=='T')||
                            (tz[0]=='U'&&tz[1]=='T'&&tz[2]=='C'));
    tz+=letters;
    if(*tz=='-'){negative=1;++tz;}
    while(digits<2u&&*tz>='0'&&*tz<='9'){
        value=value*10u+(unsigned)(*tz-'0');++tz;++digits;
    }
    if(*tz||!digits||value>14u)return 0;
    *west=negative?-(int)value:(int)value;
    return 1;
}
