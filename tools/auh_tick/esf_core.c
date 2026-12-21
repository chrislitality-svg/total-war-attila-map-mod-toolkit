/* Bounded CAAB views. All offsets are relative to one document. */
#include "esf_core.h"
#define NEED(x) do{if(!(x))return 0;}while(0)
typedef struct {U off,t,v,id,h,q,a,end,count;} Node;
typedef struct {U at,len;Byte bytes[1032];} Edit;
typedef struct {
 Byte *d; U size,foot,*names,*tab[2],nn,nt[2],ne;
 Node root;Edit edits[128];
 U acount,nadd,addn;Byte add[4096]; /* mech132: ascii strings appended to the footer */
} Doc;
static void copy(Byte*d,const Byte*s,U n){while(n--)*d++=*s++;}
static int equal(Byte*a,Byte*b,U n){while(n--)if(*a++!=*b++)return 0;return 1;}
static U le(Byte*p,U n){U x=0;while(n)x=x*256+p[--n];return x;}
static void put(Byte*p,U x,U n){while(n--){*p++=(Byte)x;x>>=8;}}
static int leb(Byte*d,U*p,U end,U*x){
 U v=0;
 for(U i=0;i<5;i++){
    NEED(*p<end && v<=0x1ffffff);
    U b=d[(*p)++];v=v*128+(b&127);
    if(b<128){*x=v;return 1;}
 }
 return 0;
}
static U pack(Byte*d,U x,U w){
 U n=1;for(U y=x>>7;y;y>>=7)n++;
 if(n<w)n=w;
 for(U j=n;j;j--){d[j-1]=(x&127)|(j<n?128:0);x>>=7;}
 return n;
}
static int node(Doc*s,U p,U end,Node*k){
 Byte*d=s->d;NEED(p<end);k->off=p;U t=k->t=d[p++],n;
 k->count=1;
 if(t>=128){
    if(t&32||k->off==16){
        NEED(end-p>=3);k->id=le(d+p,2);k->v=d[p+2];p+=3;
    }else{
        NEED(p<end);k->id=(t&1)*256+d[p++];k->v=(t>>1)&15;
    }
    NEED(k->id<s->nn);k->h=p;NEED(leb(d,&p,end,&n));k->q=p;
    if(t&64){NEED(leb(d,&p,end,&k->count)&&k->count<=n);}
 }else if(t>=64){
    NEED((t>=65&&t<=80)||(t>=82&&t<=93));
    k->h=p;NEED(leb(d,&p,end,&n));k->q=p;
    static const Byte width[]={1,1,2,4,8,1,2,4,8,4,8,8,12,4,4,2,1,1,1,1,1,1,2,3,1,1,2,3,4};
    NEED(n%width[t-65]==0);
 }else{
    static const Byte widths[]={99,1,1,2,4,8,1,2,4,8,4,8,8,12,4,4,2,99,0,0,0,0,1,2,3,0,1,2,3,0,99,99,99,4,99,1,2,4};
    NEED(t<sizeof widths && (n=widths[t])!=99);
 }
 NEED(n<=end-p);k->a=p;k->end=p+n;
 if(t==14||t==15||t==78||t==79){
    for(U j=p;j<k->end;j+=4)NEED(le(d+j,4)<s->nt[t&1]);
 }
 return 1;
}
static int group(Doc*s,Node k,U*p,U*end){
 if(k.t&64){U n;NEED(leb(s->d,p,k.end,&n)&&n<=k.end-*p);*end=*p+n;}
 else *end=k.end;
 return 1;
}
static int validate(Doc*s,Node k,U depth){
 NEED(depth<96);
 U p=k.a,end;
 for(U i=0;i<k.count;i++){
    NEED(group(s,k,&p,&end));
    while(p<end){
        Node c;NEED(node(s,p,end,&c));
        if(c.t>=128)NEED(validate(s,c,depth+1));
        p=c.end;
    }
 }
 return p==k.end;
}
static int tables(Pool*pool,Doc*s,Buf b){
 Byte*d=s->d=b.p;U n=s->size=b.n;
 NEED(n>=20&&le(d,4)==0xabca);
 U p=s->foot=le(d+12,4);NEED(p>=20&&p<=n-2);
 s->nn=le(d+p,2);p+=2;
 s->names=reserve_bytes(pool,4*s->nn);NEED(s->names);
 for(U i=0;i<s->nn;i++){
    NEED(n-p>=2);s->names[i]=p;U z=le(d+p,2);p+=2;NEED(z<=n-p);p+=z;
 }
 for(U j=0;j<2;j++){
    NEED(n-p>=4);if(j)s->acount=p;U m=s->nt[j]=le(d+p,4);p+=4;
    NEED(m<=1000000 && m<=(n-p)/6);
    U*a=s->tab[j]=reserve_bytes(pool,4*m);NEED(a);
    for(U i=0;i<m;i++){
        NEED(n-p>=6);U start=p,z=le(d+p,2)*(2-j);p+=2;
        NEED(z<=n-p-4);p+=z;U id=le(d+p,4);p+=4;
        NEED(id<m&&!a[id]);a[id]=start;
    }
 }
 NEED(p==n&&node(s,16,s->foot,&s->root)&&s->root.end==s->foot&&s->root.t==128);
 return validate(s,s->root,0);
}
static void drop(Pool*p,Doc*s){
 if(s){release_bytes(p,s->names);release_bytes(p,s->tab[0]);release_bytes(p,s->tab[1]);release_bytes(p,s);}
}
int validate_inner(Pool*p,Buf b){
 Doc*s=reserve_bytes(p,sizeof(Doc));int ok=s&&tables(p,s,b);drop(p,s);return ok;
}
static int str(Byte*p,const char*a){
 U n=le(p,2);for(U j=0;j<n;j++)if(!a[j]||p[2+j]!=(Byte)a[j])return 0;
 return !a[n];
}
static int named(Doc*s,Node k,const char*a){return k.t>=128&&str(s->d+s->names[k.id],a);}
static int key(Doc*s,Node k,const char*a){return k.t==15&&str(s->d+s->tab[1][le(s->d+k.a,4)],a);}
static int child(Doc*s,Node k,const char*name,Node*out){
 NEED(k.t>=128&&!(k.t&64));U found=0;
 for(U p=k.a;p<k.end;){
    Node c;NEED(node(s,p,k.end,&c));p=c.end;
    if(named(s,c,name)){*out=c;found++;}
 }
 return found==1;
}
static U fields(Doc*s,U p,U end,Node*k,U max){
 U n=0;while(p<end){NEED(n<max&&node(s,p,end,k+n));p=k[n++].end;}return n;
}
#define KIDS(k,arr) fields(s,(k).a,(k).end,arr,sizeof(arr)/sizeof(Node))
static int isnum(Node k){return k.t==8||(k.t>=20&&k.t<=24);}
static U num(Doc*s,Node k){
 if(!isnum(k))return ~0u;
 if(k.t<=21&&k.t>=20)return k.t-20;
 Byte*d=s->d+k.a;return k.t==24?d[0]*65536u+d[1]*256u+d[2]:le(d,k.end-k.a);
}
static U encode(Byte*b,U x){
 if(x<=1){b[0]=20+x;return 1;}
 U w=x<256?1:x<65536?2:x<16777216?3:4;
 b[0]=w==4?8:21+w;
 if(w==3){b[1]=x>>16;b[2]=x>>8;b[3]=x;}else put(b+1,x,w);
 return w+1;
}
static Edit*edit(Doc*s,Node k){
 if(s->ne>=128)return 0;
 Edit*e=s->edits+s->ne++;e->at=k.off;return e;
}
static int change(Doc*s,Node k,U n){
 Edit*e=edit(s,k);NEED(e&&isnum(k));e->len=encode(e->bytes,n);return 1;
}
static U vector(Doc*s,Node k,U*v,U max){
 U w=k.t==86?1:k.t==87?2:k.t==72?4:0;
 NEED(w&&(k.end-k.a)/w<=max);U n=0;
 for(U j=k.a;j<k.end;j+=w)v[n++]=le(s->d+j,w);
 return n;
}
static int header(Doc*s,Request*r){
 Node h,k[20];NEED(named(s,s->root,"CAMPAIGN_SAVE_GAME")&&s->root.v==13&&child(s,s->root,"SAVE_GAME_HEADER",&h)&&h.v==5);
 NEED(KIDS(h,k)==12&&k[0].t==15&&k[1].t==15&&isnum(k[2])&&named(s,k[6],"DATE"));
 return !r||!r->player||(key(s,k[0],r->player)&&num(s,k[2])==r->turn);
}
typedef struct {U fid,rid,old,handle,prev,fkeys[1024],owner[1024],keys[1024],idx[1024],parent[1024],u[4096],v[4096],edges;} Map;
static int lookup(Doc*s,Node world,Node ai,Request*r,Map*m,int verify){
 Node a,b,k[128],g[12],cap={0};U p,end;
 NEED(world.v==18&&child(s,world,"FACTION_ARRAY",&a)&&a.t&64);
 p=a.a;
 for(U j=0;j<a.count;j++,p=end){
    NEED(group(s,a,&p,&end)&&node(s,p,end,&b)&&b.end==end&&named(s,b,"FACTION")&&b.v==76);
    U n=KIDS(b,k);NEED(n>4&&isnum(k[0])&&k[1].t==15);
    U fnum=num(s,k[0]);NEED(fnum&&fnum<1024&&!m->fkeys[fnum]);
    m->fkeys[fnum]=s->tab[1][le(s->d+k[1].a,4)];
    if(!key(s,k[1],r->faction))continue;
    NEED(!m->fid);m->fid=num(s,k[0]);
    for(U i=2;i+3<n;i++)if(named(s,k[i+3],"PRESTIGE")){
        NEED(!cap.off&&k[i+3].v==3&&(named(s,k[i-2],"CAMPAIGN_SHROUD")||k[i-2].t==19));
        NEED(k[i-1].t==79&&isnum(k[i])&&isnum(k[i+1])&&k[i+2].t==72);
        cap=k[i];m->old=num(s,cap);
    }
 }
 NEED(m->fid&&m->old&&m->old<1024&&child(s,world,"REGION_MANAGER",&b)&&child(s,b,"REGIONS_ARRAY",&a)&&(a.t&64));
 p=a.a;
 for(U j=0;j<a.count;j++,p=end){
    NEED(group(s,a,&p,&end)&&node(s,p,end,&b)&&b.end==end&&named(s,b,"REGION")&&b.v==21);
    NEED(KIDS(b,k)>18&&isnum(k[0])&&k[1].t==15&&isnum(k[14]));
    U x=num(s,k[0]);NEED(x&&x<1024&&!m->keys[x]);
    m->keys[x]=s->tab[1][le(s->d+k[1].a,4)];m->owner[x]=num(s,k[14]);
    if(key(s,k[1],r->region)){
        NEED(!m->rid&&named(s,k[5],"SETTLEMENT")&&named(s,k[15],"LINE_OF_SIGHT")&&k[16].t==15&&k[17].t==14&&k[18].t==15);
        m->rid=x;
    }
 }
 NEED(m->rid&&m->owner[m->rid]==m->fid&&m->owner[m->old]==m->fid);
 NEED((m->rid==m->old)==verify);
 NEED(child(s,ai,"CAI_WORLD_REGIONS",&a)&&(a.t&64));p=a.a;
 for(U j=0;j<a.count;j++,p=end){
    NEED(group(s,a,&p,&end)&&fields(s,p,end,g,12)==4&&named(s,g[3],"CAI_REGION")&&g[3].v==3);
    NEED(KIDS(g[3],k)>11&&k[10].t==15&&isnum(k[11]));
    U x=num(s,k[11]);if(x!=m->old&&x!=m->rid)continue;
    if(m->keys[x]!=s->tab[1][le(s->d+k[10].a,4)])continue;
    NEED(named(s,g[2],"CAI_BDI_COMPONENT")&&KIDS(g[2],k)>0&&isnum(k[0]));
    U h=num(s,k[0]);NEED(h);
    if(x==m->rid){NEED(!m->handle);m->handle=h;}
    if(x==m->old){NEED(!m->prev);m->prev=h;}
 }
 NEED(m->handle&&m->prev&&((m->handle==m->prev)==verify)&&child(s,ai,"CAI_WORLD_FACTIONS",&a)&&(a.t&64));
 p=a.a;U found=0;
 for(U j=0;j<a.count;j++,p=end){
    NEED(group(s,a,&p,&end)&&fields(s,p,end,g,12)==4&&named(s,g[3],"CAI_FACTION")&&g[3].v==1);
    NEED(KIDS(g[3],k)>13&&isnum(k[6]));
    if(num(s,k[6])!=m->fid)continue;
    NEED(!found++&&num(s,k[5])==m->prev&&named(s,k[12],"CAI_BDI_NEW_TURN")&&isnum(k[13]));
    U v[1024],n=vector(s,k[0],v,1024),hits=0;
    for(U i=0;i<n;i++)hits+=v[i]==m->handle;
    NEED(hits==1);
    if(!verify)NEED(change(s,cap,m->rid)&&change(s,k[5],m->handle));
 }
 return found==1;
}
static int reroute(Doc*s,Map*m,Node r,int out){
 Node k[12];U n=KIDS(r,k),v[512],b[512];
 NEED(named(s,r,"INTERNATIONAL_TRADE_ROUTE")&&r.v==3&&n>=8);
 U z=vector(s,k[1],v,512);NEED(z>=2);
 if(!out&&v[z-1]!=m->old)return 1;
 /* mech152b: real saves carry two more shapes.
    - cost 0.0f is written as CAAB FLOAT_ZERO (tag 29, no bytes). Most sea routes
      carry it (22 of 32 in the player's 12-18 T2 save, valued or not); it is kept
      as is and the length formula below is not applied to it.
    - COMMERCE_RAIDS holds one record per raiding army: (army id, constant float
      FLT_MAX, raid share in 1/1000); see empire.retail.dll 1081e440/1081a060.
      Nothing in it indexes the path k[1] or the ports k[3]/k[4], so a raided
      route keeps the raids record byte for byte. */
 NEED(z>=2&&(k[2].t==18||k[2].t==19)&&named(s,k[n-2],"COMMERCE_RAIDS")&&(k[n-3].t==10||k[n-3].t==29));
 U sea=k[2].t==18,j=0,zero=k[n-3].t==29;
 NEED(n==8+2*sea&&isnum(k[n-4]));
 if(!out)for(U i=0;i<z/2;i++){U x=v[i];v[i]=v[z-1-i];v[z-1-i]=x;}
 for(U i=0;i<z;i++)NEED(v[i]<1024&&m->keys[v[i]]);
 NEED(v[0]==m->old&&m->owner[v[z-1]]!=m->fid);
 if(sea){
    U a=num(s,k[3]),c=num(s,k[4]);NEED(a<z&&a+1==c&&c<z);
    j=out?a:z-1-c;
 }else while(j+1<z&&m->owner[v[j+1]]==m->fid)j++;
 for(U i=0;i<=j;i++)NEED(m->owner[v[i]]==m->fid);
 U len=0;
 for(U x=v[j];;x=m->parent[x]){
    NEED(x&&len<512);b[len++]=x;if(x==m->rid)break;
 }
 for(U i=0;i<len/2;i++){U x=b[i];b[i]=b[len-1-i];b[len-1-i]=x;}
 for(U i=j+1;i<z;i++){NEED(len<512);b[len++]=v[i];}
 U width=1;
 for(U i=0;i<len;i++){
    if(b[i]>255)width=2;
    for(U l=0;l<i;l++)NEED(b[l]!=b[i]);
 }
 union {U u;float f;} cost;cost.u=zero?0:le(s->d+k[n-3].a,4);
 if(!zero){
    NEED(cost.f>=1&&cost.f<=516&&cost.f==(U)cost.f);
    NEED(cost.f==z-1||(sea&&cost.f>=z&&cost.f<=z+4));
 }
 Edit*e=edit(s,k[1]);NEED(e);e->bytes[0]=85+width;
 U off=1+pack(e->bytes+1,len*width,k[1].q-k[1].h);
 for(U i=0;i<len;i++)put(e->bytes+off+i*width,b[out?i:len-1-i],width);
 e->len=off+len*width;
 if(len!=z){
    if(sea&&out)for(U i=3;i<=4;i++)NEED(change(s,k[i],num(s,k[i])+len-z));
    if(!zero){ /* a 0.0f cost (tag 29) stays 0.0f */
        cost.f+=(int)len-(int)z;e=edit(s,k[n-3]);NEED(e);
        e->len=5;e->bytes[0]=10;put(e->bytes+1,cost.u,4);
    }
 }
 return 1;
}
static int trade(Doc*s,Node t,Map*m){
 Node a,k[5],b;U p,end,q[1024],tail=1;
 NEED(t.v==6&&node(s,t.a,t.end,&b)&&b.t==78);
 U count=(b.end-b.a)/4;NEED(count<=1024);
 for(U i=0;i<count;i++){
    Byte*w=s->d+s->tab[0][le(s->d+b.a+4*i,4)];U n=le(w,2);
    for(U x=1;x<1024;x++)if(m->keys[x]){
        Byte*d=s->d+m->keys[x];if(le(d,2)!=n)continue;
        U j=0;while(j<n&&w[2+j*2]==d[2+j]&&!w[3+j*2])j++;
        if(j==n){NEED(!m->idx[i]);m->idx[i]=x;}
    }
 }
 NEED(child(s,t,"REGION_ROUTES",&a)&&(a.t&64)&&a.count<=4096);p=a.a;
 for(U i=0;i<a.count;i++,p=end){
    NEED(group(s,a,&p,&end)&&fields(s,p,end,k,5)==4);
    U x=num(s,k[0]),y=num(s,k[1]);NEED(x<count&&y<count);
    x=m->idx[x];y=m->idx[y];
    if(m->owner[x]==m->fid&&m->owner[y]==m->fid&&k[3].t==10&&le(s->d+k[3].a,4)==0x3f800000){
        m->u[m->edges]=x;m->v[m->edges++]=y;
    }
 }
 q[0]=m->rid;m->parent[m->rid]=m->rid;
 for(U i=0;i<tail;i++)for(U j=0;j<m->edges;j++){
    U u=m->u[j],v=m->v[j],x=u==q[i]?v:v==q[i]?u:0;
    if(x&&!m->parent[x]){m->parent[x]=q[i];q[tail++]=x;}
 }
 for(U pass=0;pass<2;pass++){
    NEED(child(s,t,pass?"INTERNATIONAL_TRADE_ROUTES":"DOMESTIC_TRADE_ROUTES",&a)&&(a.t&64));p=a.a;
    U hits=0;
    for(U i=0;i<a.count;i++,p=end){
        NEED(group(s,a,&p,&end)&&fields(s,p,end,k,5)==2&&isnum(k[0])&&k[1].t>=192);
        int out=num(s,k[0])==m->fid;hits+=out;
        NEED(named(s,k[1],pass?"FACTION_INTERNATIONAL_TRADE_ROUTES_ARRAY":"FACTION_DOMESTIC_TRADE_ROUTES_ARRAY"));
        if(!pass){NEED(!out||!k[1].count);continue;}
        b=k[1];U j=b.a,stop;
        for(U l=0;l<b.count;l++,j=stop){
            Node r;NEED(group(s,b,&j,&stop)&&node(s,j,stop,&r)&&r.end==stop&&reroute(s,m,r,out));
        }
    }
    NEED(hits==1);
 }
 return 1;
}
static int inspect(Doc*s,Map*m,Request*r,int verify){
 Node e,model,w,i,ai,t;
 NEED(header(s,r)&&child(s,s->root,"CAMPAIGN_ENV",&e)&&child(s,e,"CAMPAIGN_MODEL",&model)&&child(s,model,"WORLD",&w));
 if(!r||!r->region)return 1;
 Node headerNode,mapNode,mapKey;
 NEED(child(s,s->root,"SAVE_GAME_HEADER",&headerNode)&&child(s,headerNode,"MAPS",&mapNode));
 U start=mapNode.a,stop;NEED(mapNode.count==1&&group(s,mapNode,&start,&stop)&&node(s,start,stop,&mapKey)&&key(s,mapKey,"xiyu_attila_map"));
 NEED(child(s,model,"CAI_INTERFACE",&i)&&child(s,i,"CAI_WORLD",&ai)&&lookup(s,w,ai,r,m,verify));
 return verify||(child(s,model,"CAMPAIGN_TRADE_MANAGER",&t)&&trade(s,t,m));
}

/* ---- mech132: lossless royal surname fix ------------------------------------------------
   For each requested CHARACTER (by cqi, guarded by its current forename key) set the
   family_name slot (slot 1) to names_name_<fam> and optionally the forename (slot 0) to
   names_name_<fore>. The general's own bodyguard UNIT (UNIT[7]==cqi) carries a copy of the
   name in COMMANDER_DETAILS; it changes only when it still equals the old name.
   Nothing else is touched: cqi, age, family links, art set, traits, heir state stay. */
static U ival(Doc*s,Node k){
 if(k.t==25)return 0;
 if(k.t==26)return s->d[k.a];
 if(k.t==4)return le(s->d+k.a,4);
 return ~0u;
}
static U number_key(char*b,U id){
 const char*pre="names_name_";U n=0;while(pre[n]){b[n]=pre[n];n++;}
 char t[12];U z=0;do{t[z++]='0'+id%10;id/=10;}while(id);
 while(z)b[n++]=t[--z];
 b[n]=0;return n;
}
static int find_ascii(Doc*s,const char*a,U*idx){
 for(U i=0;i<s->nt[1];i++)if(str(s->d+s->tab[1][i],a)){*idx=i;return 1;}
 U p=0;
 for(U i=0;i<s->nadd;i++){
    if(str(s->add+p,a)){*idx=s->nt[1]+i;return 1;}
    p+=2+le(s->add+p,2)+4;
 }
 return 0;
}
static int intern(Doc*s,const char*a,U*idx){
 if(find_ascii(s,a,idx))return 1;
 U n=0;while(a[n])n++;
 NEED(n&&n<64&&s->addn+n+6<=sizeof s->add&&s->nadd<64);
 Byte*b=s->add+s->addn;put(b,n,2);copy(b+2,(const Byte*)a,n);
 *idx=s->nt[1]+s->nadd;put(b+2+n,*idx,4);
 s->addn+=n+6;s->nadd++;return 1;
}
/* Slots of a NAMES_BLOCK (array record, 4 groups of CAMPAIGN_LOCALISATION + slot). */
static int slots(Doc*s,Node nb,Node*cl){
 NEED(named(s,nb,"NAMES_BLOCK")&&(nb.t&64)&&nb.count==4);
 U p=nb.a,end,seen=0;
 for(U i=0;i<4;i++,p=end){
    Node g[3];
    NEED(group(s,nb,&p,&end)&&fields(s,p,end,g,3)==2&&named(s,g[0],"CAMPAIGN_LOCALISATION")&&!(g[0].t&64));
    U x=ival(s,g[1]);NEED(x<4&&!(seen&(1u<<x)));seen|=1u<<x;cl[x]=g[0];
 }
 return seen==15;
}
/* 1: filled, *idx = ascii index. 2: empty ('' + u''). 0: unknown shape. */
static int slot_value(Doc*s,Node cl,U*idx){
 Node k[3];U n=KIDS(cl,k);
 if(n==1&&k[0].t==15){*idx=le(s->d+k[0].a,4);return 1;}
 if(n==2&&k[0].t==15&&k[1].t==14){
    U a=le(s->d+k[0].a,4),b=le(s->d+k[1].a,4);
    if(!le(s->d+s->tab[1][a],2)&&!le(s->d+s->tab[0][b],2))return 2;
 }
 return 0;
}
typedef struct {U fam,fore,old;} Keys; /* ascii indexes; fore==~0 keeps, fam==~0 leaves the family slot empty */
static int set_slot(Doc*s,Node cl,U idx){
 Edit*e=edit(s,cl);NEED(e);
 U hn=cl.h-cl.off;NEED(hn<=4);copy(e->bytes,s->d+cl.off,hn);
 U z=pack(e->bytes+hn,5,cl.q-cl.h);
 e->bytes[hn+z]=15;put(e->bytes+hn+z+1,idx,4);e->len=hn+z+5;return 1;
}
static int set_string(Doc*s,Node cl,U idx){
 Node k[2];NEED(KIDS(cl,k)==1&&k[0].t==15);
 Edit*e=edit(s,k[0]);NEED(e);e->bytes[0]=15;put(e->bytes+1,idx,4);e->len=5;return 1;
}
/* mode 0: apply (old name required), 1: verify (new name required). Returns 1 changed/ok, 2 skipped, 0 error. */
static int rename_block(Doc*s,Node nb,Keys*k,int mode){
 Node cl[4];U f,g;NEED(slots(s,nb,cl));
 int a=slot_value(s,cl[1],&f),b=slot_value(s,cl[0],&g);
 if(mode){return (k->fam==~0u?a==2:(a==1&&f==k->fam))&&b==1&&g==(k->fore==~0u?k->old:k->fore);}
 if(a!=2||b!=1||g!=k->old)return 2;
 if(k->fam!=~0u)NEED(set_slot(s,cl[1],k->fam));
 if(k->fore!=~0u)NEED(set_string(s,cl[0],k->fore));
 return 1;
}
typedef struct {Request*r;Keys keys[MAX_FIX];U found[MAX_FIX];int verify,bad;} Fix;
static Node names_of(Doc*s,Node parent,int*ok){
 Node cn,nb={0};*ok=child(s,parent,"CHARACTER_NAME",&cn)&&child(s,cn,"NAMES_BLOCK",&nb);return nb;
}
static int visit(Doc*s,Node k,Fix*x,U depth){
 NEED(depth<96&&!x->bad);
 if(k.t<128)return 1;
 if(!(k.t&64)&&named(s,k,"CHARACTER")){
    Node a[64];U n=KIDS(k,a);
    if(n>=3&&isnum(a[1])&&named(s,a[2],"CHARACTER_DETAILS")){
        U cqi=num(s,a[1]);
        for(U i=0;i<x->r->nfix;i++)if(x->r->fix[i].cqi==cqi){
            Node d[64];U m=KIDS(a[2],d);int ok;
            if(m<7||!isnum(d[6])||num(s,d[6])!=cqi)continue;
            Node nb=names_of(s,a[2],&ok);if(!ok){x->bad=1;return 0;}
            x->found[i]++;
            NameFix*f=x->r->fix+i;
            if(x->verify){if(f->done&&rename_block(s,nb,x->keys+i,1)!=1)x->bad=1;}
            else{int rc=rename_block(s,nb,x->keys+i,0);if(!rc)x->bad=1;f->done=rc==1;}
        }
    }
 }
 if(!(k.t&64)&&named(s,k,"UNIT")){
    Node a[32];U n=KIDS(k,a);
    if(n>7&&named(s,a[3],"COMMANDER_DETAILS")&&isnum(a[7])){
        U cqi=num(s,a[7]);
        for(U i=0;i<x->r->nfix;i++)if(x->r->fix[i].cqi==cqi&&!x->verify){
            int ok;Node nb=names_of(s,a[3],&ok);
            if(ok&&rename_block(s,nb,x->keys+i,0)==1)x->r->fix[i].units++;
        }
    }
 }
 U p=k.a,end;
 for(U i=0;i<k.count;i++){
    NEED(group(s,k,&p,&end));
    while(p<end){Node c;NEED(node(s,p,end,&c));if(c.t>=128)NEED(visit(s,c,x,depth+1));p=c.end;}
 }
 return 1;
}
static int names_apply(Doc*s,Request*r,int verify){
 Node e,model,hn,mn,mk;
 NEED(header(s,r)&&child(s,s->root,"CAMPAIGN_ENV",&e)&&child(s,e,"CAMPAIGN_MODEL",&model));
 NEED(child(s,s->root,"SAVE_GAME_HEADER",&hn)&&child(s,hn,"MAPS",&mn));
 U start=mn.a,stop;NEED(mn.count==1&&group(s,mn,&start,&stop)&&node(s,start,stop,&mk)&&key(s,mk,"xiyu_attila_map"));
 NEED(r->nfix>=1&&r->nfix<=MAX_FIX);
 Fix x;for(U i=0;i<sizeof x;i++)((Byte*)&x)[i]=0;
 x.r=r;x.verify=verify;
 char b[40];
 for(U i=0;i<r->nfix;i++){
    NameFix*f=r->fix+i;
    for(U j=0;j<i;j++)NEED(r->fix[j].cqi!=f->cqi);
    if(!verify){f->done=0;f->units=0;}
    number_key(b,f->old);
    if(!find_ascii(s,b,&x.keys[i].old)){x.keys[i].old=~0u;continue;} /* nobody holds it */
    x.keys[i].fam=~0u;
    if(f->fam){number_key(b,f->fam);if(verify){NEED(find_ascii(s,b,&x.keys[i].fam));}else NEED(intern(s,b,&x.keys[i].fam));}
    x.keys[i].fore=~0u;
    if(f->fore){number_key(b,f->fore);if(verify){NEED(find_ascii(s,b,&x.keys[i].fore));}else NEED(intern(s,b,&x.keys[i].fore));}
 }
 NEED(visit(s,model,&x,0)&&!x.bad);
 U done=0;
 for(U i=0;i<r->nfix;i++){NEED(x.found[i]<=1);done+=r->fix[i].done;}
 if(verify)return s->ne==0&&s->nadd==0;
 return done>0;
}
/* Rebuild length fields bottom up. Grow the original padded width only as needed. */
typedef struct {Byte*d;U p,cap,used;Node blob;Buf z;} Writer;
static int append(Writer*w,Byte*p,U n){
 NEED(n<=w->cap-w->p);copy(w->d+w->p,p,n);w->p+=n;return 1;
}
static int fix(Writer*w,U offset,U width,U start){
 Byte b[5];U n=pack(b,w->p-start,width),extra=n-width;
 NEED(extra<=w->cap-w->p);
 if(extra)for(U j=w->p;j>offset+width;j--)w->d[j+extra-1]=w->d[j-1];
 w->p+=extra;copy(w->d+offset,b,n);return 1;
}
static int emit(Doc*s,Writer*w,Node k){
 int touched=0;
 for(U i=0;i<s->ne;i++){
    Edit*e=s->edits+i;
    if(e->at==k.off){w->used++;return append(w,e->bytes,e->len);}
    if(e->at>k.off&&e->at<k.end)touched=1;
 }
 if(w->blob.off==k.off){
    Byte h[6];h[0]=70;U n=pack(h+1,w->z.n,k.q-k.h);
    return append(w,h,1+n)&&append(w,w->z.p,w->z.n);
 }
 if(!touched&&!(w->blob.off>k.off&&w->blob.off<k.end)&&s->ne)
    return append(w,s->d+k.off,k.end-k.off);
 if(k.t<128)return append(w,s->d+k.off,k.end-k.off);
 U at=w->p+k.h-k.off;NEED(append(w,s->d+k.off,k.a-k.off));
 U start=w->p,p=k.a;
 for(U i=0;i<k.count;i++){
    U before=p,end,j=w->p;NEED(group(s,k,&p,&end));
    NEED(append(w,s->d+before,p-before));
    U body=w->p;
    while(p<end){Node c;NEED(node(s,p,end,&c)&&emit(s,w,c));p=c.end;}
    if(k.t&64)NEED(fix(w,j,body-j,body));
 }
 return fix(w,at,k.q-k.h,start);
}
static int build(Pool*pool,Doc*s,Node blob,Buf z,Buf*result){
 Writer w={0};w.blob=blob;w.z=z;
 w.cap=s->size+MIB+z.n-(blob.end-blob.off);
 result->p=w.d=reserve_bytes(pool,w.cap);NEED(w.d);
 NEED(append(&w,s->d,16)&&emit(s,&w,s->root)&&w.used==s->ne);
 put(w.d+12,w.p,4);
 if(!s->nadd)NEED(append(&w,s->d+s->foot,s->size-s->foot));
 else{
    Byte c[4];put(c,s->nt[1]+s->nadd,4);
    NEED(s->acount>s->foot&&append(&w,s->d+s->foot,s->acount-s->foot)&&append(&w,c,4));
    NEED(append(&w,s->d+s->acount+4,s->size-s->acount-4)&&append(&w,s->add,s->addn));
 }
 result->n=w.p;return 1;
}
static int envelope(Doc*s,Request*r,Node*blob,Node*size){
 Node a[2],b[2],c[2];Byte props[]={93,0,0,4,0};
 NEED(header(s,r)&&KIDS(s->root,a)==2&&named(s,a[1],"COMPRESSED_DATA")&&KIDS(a[1],b)==2&&b[0].t==70);
 NEED(named(s,b[1],"COMPRESSED_DATA_INFO")&&KIDS(b[1],c)==2&&c[0].t==8&&c[1].t==70&&c[1].end-c[1].a==5&&equal(s->d+c[1].a,props,5));
 *blob=b[0];*size=c[0];return num(s,*size)>0&&num(s,*size)<=MAX_RAW;
}
#define STEP(x,why) do{if(!(x)){err=why;goto done;}}while(0)
static const char*run(Pool*p,Buf in,Request*r,Buf*file,Buf*expected){
 Doc*o=reserve_bytes(p,sizeof(Doc)),*s=reserve_bytes(p,sizeof(Doc));Map*m=reserve_bytes(p,sizeof(Map));
 Buf raw={0},z={0},edited={0},out={0};Node blob,size;
 const char*err=0;
 STEP(o&&s&&m,"memory");
 STEP(in.n<=MAX_SAVE&&tables(p,o,in)&&envelope(o,r,&blob,&size),"outer/header");
 raw.n=num(o,size);raw.p=reserve_bytes(p,raw.n);
 Buf payload={in.p+blob.a,blob.end-blob.a};
 STEP(raw.p&&lzstream(p,0,raw.p,raw.n,&payload),"decode");
 STEP(tables(p,s,raw),"inner");
 if(r->nfix){STEP(names_apply(s,r,!file),"names");}
 else STEP(inspect(s,m,r,!file),"layout/ownership/trade");
 if(!file){STEP(raw.n==expected->n&&equal(raw.p,expected->p,raw.n),"readback");goto done;}
 STEP(build(p,s,(Node){0},(Buf){0},&edited)&&edited.n<=MAX_RAW,"serialize");
 release_bytes(p,raw.p);raw.p=0;
 z.n=MAX_SAVE;z.p=reserve_bytes(p,z.n);
 STEP(z.p&&lzstream(p,1,edited.p,edited.n,&z),"encode");
 Edit*e=edit(o,size);STEP(e,"size");e->len=5;e->bytes[0]=8;put(e->bytes+1,edited.n,4);
 STEP(build(p,o,blob,z,&out)&&out.n<=MAX_SAVE,"envelope");
 *file=out;out.p=0;*expected=edited;edited.p=0;
done:
 release_bytes(p,out.p);release_bytes(p,edited.p);release_bytes(p,z.p);release_bytes(p,raw.p);
 drop(p,s);drop(p,o);release_bytes(p,m);return err;
}
const char*process_save(Pool*p,Buf in,Request*r,Buf*f,Buf*e){return run(p,in,r,f,e);}
const char*verify_save(Pool*p,Buf in,Request*r,Buf e){return run(p,in,r,0,&e);}
