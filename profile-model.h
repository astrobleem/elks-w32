/* A small read-only ASCII Win.ini profile. All spans are within the
 * independently checked owned snapshot, never guest/native addresses. */
#define PROFILE_CAP 1024u
#define PROFILE_FIELD 64u
#define PROFILE_VALUE 256u
#define PROFILE_SECTIONS 8u
#define PROFILE_KEYS 24u
struct profile_span { unsigned at,n; };
struct profile_key { unsigned section;struct profile_span name,value; };
struct profile_model {
    unsigned sections,keys;
    struct profile_span section[PROFILE_SECTIONS];
    struct profile_key key[PROFILE_KEYS];
};
static unsigned profile_fold(unsigned c){return c>='A'&&c<='Z'?c+('a'-'A'):c;}
static int profile_blank(unsigned c){return c==' '||c=='\t';}
static struct profile_span profile_trim(const unsigned char *s,unsigned a,unsigned end)
{
    struct profile_span p;
    while(a<end&&profile_blank(s[a]))++a;
    while(end>a&&profile_blank(s[end-1u]))--end;
    p.at=a;p.n=end-a;return p;
}
static int profile_name(const unsigned char *s,unsigned n)
{
    unsigned i,c;
    if(!n||n>=PROFILE_FIELD)return 0;
    for(i=0;i<n;++i){
        c=s[i];if(c<32u||c>126u||c=='['||c==']'||c=='=')return 0;
    }
    return 1;
}
static int profile_equal(const unsigned char *a,unsigned an,const unsigned char *b,unsigned bn)
{
    unsigned i;
    if(an!=bn)return 0;
    for(i=0;i<an;++i)if(profile_fold(a[i])!=profile_fold(b[i]))return 0;
    return 1;
}
/* Accept exactly bounded, unique ASCII sections and keys; LF or CRLF,
 * whole-line semicolon comments, trimmed surrounding blanks, and single
 * or double quoted values. A malformed snapshot is rejected as a whole. */
static int profile_parse(struct profile_model *m,const unsigned char *s,unsigned n)
{
    unsigned at=0,end,line_end,eq,i,section=PROFILE_SECTIONS;
    struct profile_span p,name,value;
    m->sections=m->keys=0;
    if(n>PROFILE_CAP)return 0;
    for(i=0;i<n;++i)
        if((s[i]<32u&&s[i]!='\r'&&s[i]!='\n'&&s[i]!='\t')||s[i]>126u||
           (s[i]=='\r'&&(i+1u>=n||s[i+1u]!='\n')))return 0;
    while(at<n){
        end=at;while(end<n&&s[end]!='\n')++end;
        line_end=end;if(line_end>at&&s[line_end-1u]=='\r')--line_end;
        p=profile_trim(s,at,line_end);at=end+(end<n);
        if(!p.n||s[p.at]==';')continue;
        if(s[p.at]=='['){
            if(p.n<3||s[p.at+p.n-1u]!=']'||m->sections==PROFILE_SECTIONS)return 0;
            name=profile_trim(s,p.at+1u,p.at+p.n-1u);
            if(!profile_name(s+name.at,name.n))return 0;
            for(i=0;i<m->sections;++i)
                if(profile_equal(s+name.at,name.n,s+m->section[i].at,m->section[i].n))return 0;
            section=m->sections;m->section[m->sections++]=name;continue;
        }
        if(section==PROFILE_SECTIONS||m->keys==PROFILE_KEYS)return 0;
        eq=p.at;while(eq<p.at+p.n&&s[eq]!='=')++eq;
        if(eq==p.at+p.n)return 0;
        name=profile_trim(s,p.at,eq);
        if(!profile_name(s+name.at,name.n))return 0;
        value=profile_trim(s,eq+1u,p.at+p.n);
        if(value.n>=2u&&(s[value.at]=='"'||s[value.at]=='\'')&&
           s[value.at]==s[value.at+value.n-1u]){++value.at;value.n-=2u;}
        if(value.n>=PROFILE_VALUE)return 0;
        for(i=0;i<m->keys;++i)
            if(m->key[i].section==section&&profile_equal(s+name.at,name.n,s+m->key[i].name.at,m->key[i].name.n))return 0;
        m->key[m->keys].section=section;m->key[m->keys].name=name;
        m->key[m->keys++].value=value;
    }
    return 1;
}
static const struct profile_span *profile_lookup(const struct profile_model *m,const unsigned char *s,
                                                    const unsigned char *section,unsigned sn,const unsigned char *key,unsigned kn)
{
    unsigned i,which;
    for(which=0;which<m->sections;++which)
        if(profile_equal(s+m->section[which].at,m->section[which].n,section,sn))break;
    if(which==m->sections)return 0;
    for(i=0;i<m->keys;++i)
        if(m->key[i].section==which&&profile_equal(s+m->key[i].name.at,m->key[i].name.n,key,kn))
            return &m->key[i].value;
    return 0;
}
