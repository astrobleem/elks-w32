/* Original PE32 witness: one process-private temporary file. */
#include "win32.h"
typedef int HFILE;
extern HFILE WINAPI _lopen(const char*,int);
extern HFILE WINAPI _lcreat(const char*,int);
extern UINT WINAPI _lread(HFILE,void*,UINT);
extern UINT WINAPI _lwrite(HFILE,const void*,UINT);
extern HFILE WINAPI _lclose(HFILE);
extern LONG WINAPI _llseek(HFILE,LONG,int);
extern BOOL WINAPI DeleteFileA(const char*);
extern DWORD WINAPI GetLastError(void);
static unsigned char buf[513];
static void need(int b,unsigned code){if(!b)ExitProcess(code);}
static const char tmp[]="scratch.tmp", input[]="NOTE.TXT", output[]="OUT.TXT";
static void deny(const char *name,unsigned err)
{
    need(!DeleteFileA(name)&&GetLastError()==err,2);
}
void entry(void)
{
#if defined(SCR_NO)
    deny("SCRATCH.TMP",5);deny("OUT.TMP",5);deny("../SCRATCH.TMP",123);deny("NUL.TMP",123);
    ExitProcess(90);
#elif defined(SCR_FRESH)
    deny(tmp,2);need(_lopen(tmp,2)==-1&&GetLastError()==2,3);ExitProcess(91);
#elif defined(SCR_PATH)
    DeleteFileA((const char*)1);ExitProcess(99);
#else
    HFILE h,old,other;unsigned j;
    deny(tmp,2);deny(input,5);deny(output,5);deny("OTHER.TMP",5);
    deny("../SCRATCH.TMP",123);deny("C:\\SCRATCH.TMP",123);
    deny("AUX.TMP",123);deny("SCRATCH.TMP ",123);
    need(_lopen(tmp,2)==-1&&GetLastError()==2,3);
    need(_lcreat(tmp,1)==-1&&GetLastError()==87,4);
    h=_lcreat("SCRATCH.TMP",0);need(h>0,5);
#if defined(SCR_WRITE)
    _lwrite(h,(void*)1,7);ExitProcess(99);
#elif defined(SCR_READ)
    need(_lwrite(h,"abc",3)==3&&_llseek(h,0,0)==0,6);
    _lread(h,(void*)1,3);ExitProcess(99);
#endif
    need(_lcreat(tmp,0)==-1&&GetLastError()==32,6);
    need(_lopen(tmp,0)==-1&&GetLastError()==32,7);
    deny(tmp,32);
    buf[0]='X';buf[511]='Y';
    for(j=0;j<4;j++)need(_lwrite(h,buf,512)==512,8);
    need(_llseek(h,0,2)==2048,9);
    /* Actual Notepad's new-file failure branch: close then delete. */
    need(_lwrite(h,"!",1)==(UINT)-1&&GetLastError()==112,10);
    need(_llseek(h,0,1)==2048,11);
    need(_lclose(h)==0,12);old=h;
    need(_lread(old,buf,1)==(UINT)-1&&GetLastError()==6,13);
    need(DeleteFileA(tmp),14);deny(tmp,2);
    need(_lopen(tmp,0)==-1&&GetLastError()==2,15);
    h=_lcreat(tmp,0);need(h>0&&h!=old,16);
    need(_llseek(h,0,2)==0&&_lread(h,buf,1)==0,17);
    need(_lwrite(h,"abcdef",6)==6,18);
    need(_llseek(h,-3,1)==3&&_lwrite(h,0,0)==0,19);
    need(_llseek(h,-4,2)==-1&&GetLastError()==87,20);
    need(_llseek(h,4,0)==-1&&GetLastError()==87,21);
    need(_llseek(h,0,0)==0,22);
    need(_lread(h,buf,6)==3&&buf[0]=='a'&&buf[1]=='b'&&buf[2]=='c',23);
    need(_lclose(h)==0,24);old=h;
    h=_lopen(tmp,0);need(h>0&&h!=old,25);
    need(_lwrite(h,"x",1)==(UINT)-1&&GetLastError()==5,26);
    need(_lread(h,buf,3)==3&&buf[2]=='c',27);deny(tmp,32);
    need(_lclose(h)==0,28);
    h=_lopen(tmp,2);need(h>0&&_lwrite(h,"XYZ",3)==3,29);
    need(_llseek(h,0,0)==0&&_lread(h,buf,3)==3&&buf[0]=='X'&&buf[2]=='Z',30);
    need(_lclose(h)==0,31);
    h=_lcreat(tmp,0);need(h>0&&_llseek(h,0,2)==0,32);
    need(_lclose(h)==0&&DeleteFileA(tmp),33);
    /* Repeated create/delete must recycle storage, not guest handles. */
    old=h;
    for(j=0;j<40;j++){
        h=_lcreat(tmp,0);need(h>0&&h!=old,40);
        need(_lwrite(h,"z",1)==1&&_lclose(h)==0&&DeleteFileA(tmp),41);
        old=h;
    }
    /* Native delegates retain the original, separate capability semantics. */
    other=_lopen(input,0);need(other>0,34);
    need(_lread(other,buf,1)==1&&buf[0]=='0',35);
    need(_lclose(other)==0,36);
    other=_lcreat(output,0);need(other>0,37);
    need(_lwrite(other,"native keep",11)==11&&_lclose(other)==0,38);
    deny(input,5);deny(output,5);
    /* Deliberately leave the temporary file open; next process starts absent. */
    h=_lcreat(tmp,0);need(h>0&&_lwrite(h,"ephemeral",9)==9,39);
    ExitProcess(0);
#endif
}
