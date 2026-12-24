/* Bounded Gregorian en-US date/time formatting. No host clock or locale. */
#define DATE_PATTERN_CAP 65u
#define DATE_TEXT_CAP 128u
struct date_fields { unsigned year,month,day,hour,minute,second,millis,weekday; };
static int date_leap(unsigned year)
{
    return year%4u==0&&(year%100u!=0||year%400u==0);
}
static int date_validate(struct date_fields *f)
{
    static const U8 days[12]={31,28,31,30,31,30,31,31,30,31,30,31};
    static const U8 offsets[12]={0,3,2,5,0,3,5,1,4,6,2,4};
    unsigned year=f->year,month=f->month,max;
    if(year<1601u||year>9999u||!month||month>12u)return 0;
    max=days[month-1u]+(month==2u&&date_leap(year));
    if(!f->day||f->day>max)return 0;
    /* Gregorian weekday; supplied day-of-week is deliberately not trusted. */
    year-=month<3u;
    f->weekday=(year+year/4u-year/100u+year/400u+offsets[month-1u]+f->day)%7u;
    return 1;
}
static int time_validate(const struct date_fields *f)
{
    return f->hour<24u&&f->minute<60u&&f->second<60u&&f->millis<1000u;
}
static int date_put(char *out,unsigned *n,char ch)
{
    if(*n>=DATE_TEXT_CAP-1u)return 0;
    out[(*n)++]=ch;return 1;
}
static int date_word(char *out,unsigned *n,const char *s,unsigned max)
{
    while(*s&&max--){if(!date_put(out,n,*s++))return 0;}
    return 1;
}
static int date_digits(char *out,unsigned *n,unsigned num,unsigned width)
{
    char digits[4];unsigned used=0;
    do {
        if(used==sizeof digits)return 0;
        digits[used++]=(char)('0'+num%10u);num/=10u;
    } while(num);
    while(used<width)digits[used++]='0';
    while(used)if(!date_put(out,n,digits[--used]))return 0;
    return 1;
}
/* Explicit documented token lengths and quoted literals only. Unknown token
   runs fail rather than inventing a locale, calendar or formatting rule. */
static unsigned date_render(int is_time,const struct date_fields *f,
                            const char *pattern,char *out)
{
    static const char *const months[]={"January","February","March","April","May","June",
        "July","August","September","October","November","December"};
    static const char *const weekdays[]={"Sunday","Monday","Tuesday","Wednesday","Thursday","Friday","Saturday"};
    unsigned i=0,n=0,len,k,num,width;char ch;
    while((ch=pattern[i])!=0) {
        if(ch=='\'') {
            ++i;
            for(;;) {
                ch=pattern[i++];
                if(!ch)return 0;
                if(ch=='\'') {
                    if(pattern[i]!='\'')break;
                    ++i;
                }
                if(ch<32||ch>126||!date_put(out,&n,ch))return 0;
            }
            continue;
        }
        if(ch<32||ch>126)return 0;
        if((ch>='A'&&ch<='Z')||(ch>='a'&&ch<='z')){
            len=1;while(pattern[i+len]==ch)++len;
            i+=len;num=0;width=len;
            if(is_time) {
                if(len>2)return 0;
                switch(ch){
                case 'h':num=f->hour%12u;if(!num)num=12;break;
                case 'H':num=f->hour;break;
                case 'm':num=f->minute;break;
                case 's':num=f->second;break;
                case 't':if(!date_word(out,&n,f->hour<12u?"AM":"PM",len))return 0;continue;
                default:return 0;
                }
            } else {
                switch(ch) {
                case 'd':
                    if(len>4)return 0;
                    if(len>2){if(!date_word(out,&n,weekdays[f->weekday],len==3?3u:9u))return 0;continue;}
                    num=f->day;break;
                case 'M':
                    if(len>4)return 0;
                    if(len>2){if(!date_word(out,&n,months[f->month-1u],len==3?3u:9u))return 0;continue;}
                    num=f->month;break;
                case 'y':
                    if(len!=2&&len!=4)return 0;
                    num=len==2?f->year%100u:f->year;break;
                default:return 0;
                }
            }
            if(!date_digits(out,&n,num,width))return 0;
            continue;
        }
        k=(unsigned)ch;++i;
        if(!date_put(out,&n,(char)k))return 0;
    }
    out[n]=0;return n+1u;
}
