#include <assert.h>
#include <stdio.h>
#include "clock-local.h"
int main(void)
{
    int west;
    assert(fixed_clock_zone(NULL,&west)&&west==0);
    assert(fixed_clock_zone("",&west)&&west==0);
    assert(fixed_clock_zone("GMT",&west)&&west==0);
    assert(fixed_clock_zone("UTC",&west)&&west==0);
    assert(fixed_clock_zone("GMT0",&west)&&west==0);
    assert(fixed_clock_zone("CST6",&west)&&west==6);
    assert(fixed_clock_zone("JST-9",&west)&&west==-9);
    assert(fixed_clock_zone("NZST-12",&west)&&west==-12);
    assert(fixed_clock_zone("TZONE14",&west)&&west==14);
    assert(!fixed_clock_zone("CST6CDT",&west));
    assert(!fixed_clock_zone("EST5EDT,M3.2.0/2,M11.1.0/2",&west));
    assert(!fixed_clock_zone("GMT0:30",&west));
    assert(!fixed_clock_zone("Asia/Tokyo",&west));
    assert(!fixed_clock_zone("GMT+2",&west));
    assert(!fixed_clock_zone("CST",&west));
    assert(!fixed_clock_zone("GMT15",&west));
    assert(!fixed_clock_zone("GMT-",&west));
    assert(!fixed_clock_zone("GMT000",&west));
    assert(!fixed_clock_zone("ABCDEFGHIJKLMNOP0",&west));
    puts("Fixed ELKS timezone parser accepts explicitly bounded hour offsets and rejects DST/fractional/unknown syntax");
}
