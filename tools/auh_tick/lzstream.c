/* Original, narrow LZMA1 codec. Not the 7-Zip SDK.
 * Only props 5d 00 00 04 00. Known output size, optional final end marker.
 * Shared probability traversal: enc supplies a bit, dec returns a bit.
 */
#include "esf_core.h"
#define DICT 262144u
typedef unsigned short Prob;
typedef struct {
 Prob match[12][4],rep[12],which[3][12],shortrep[12][4];
 Prob len[2][322],slot[4][64],dist[128],align[16],lit[8][768];
} Model;
typedef struct {
 U enc,range,code,cache,pending,pos,bad;
 unsigned long long low;
 Buf stream;
 Model m;
} RC;
static void shift(RC *r){
 U lo=(U)r->low,carry=(U)(r->low>>32);
 if(lo<0xff000000u || carry){
    do{
        if(r->pos>=r->stream.n){r->bad=1;return;}
        r->stream.p[r->pos++]=(Byte)(r->cache+carry);r->cache=255;
    }while(--r->pending);
    r->cache=lo>>24;
 }
 r->pending++;r->low=lo<<8;
}
static U input(RC *r){
 if(r->pos>=r->stream.n){r->bad=1;return 0;}
 return r->stream.p[r->pos++];
}
static inline U bit(RC *r,Prob *p,U b){
 U split=p?(r->range>>11)*(*p):(r->range>>1);
 if(!r->enc)b=r->code>=split;
 if(b){
    if(r->enc)r->low+=split;else r->code-=split;
    r->range=p?r->range-split:split;
    if(p)*p-=*p>>5;
 }else{
    r->range=split;
    if(p)*p+=(2048-*p)>>5;
 }
 if(r->range<1u<<24){
    r->range<<=8;
    if(r->enc)shift(r);else r->code=(r->code<<8)|input(r);
 }
 return b;
}
static U tree(RC*r,Prob*p,U n,U rev,U x){
 U a=1,y=0;
 for(U i=0;i<n;i++){
    U j=rev?i:n-1-i,b=bit(r,p?p+a:0,(x>>j)&1);
    a=a*2+b;y|=b<<j;
 }
 return y;
}
static U length(RC*r,Prob*p,U ps,U n){
 if(!bit(r,p,n>=10))return 2+tree(r,p+2+ps*8,3,0,n-2);
 if(!bit(r,p+1,n>=18))return 10+tree(r,p+34+ps*8,3,0,n-10);
 return 18+tree(r,p+66,8,0,n-18);
}
static U distance(RC*r,U n,U d){
 U slot=d;
 if(d>=4){
    U k=31-__builtin_clz(d);slot=k*2+((d>>(k-1))&1);
 }
 slot=tree(r,r->m.slot[n<6?n-2:3],6,0,slot);
 if(slot<4)return slot;
 U bits=(slot>>1)-1,base=(2+(slot&1))<<bits;
 if(slot<14)return base+tree(r,r->m.dist+(base-slot),bits,1,d);
 U hi=tree(r,0,bits-4,0,d>>4);
 return base+(hi<<4)+tree(r,r->m.align,4,1,d);
}
static U hash3(Byte*p){return ((p[0]*65537u+p[1]*257u+p[2])*0x9e3779b1u)>>14;}
static U matchlen(Byte*p,U back,U lim){
 U n=0;Byte*q=p-back;while(n<lim && p[n]==q[n])n++;return n;
}
int lzstream(Pool*pool,int enc,Byte *raw,U size,Buf *z){
 RC*r=reserve_bytes(pool,sizeof(RC));U*head=enc?reserve_bytes(pool,2*DICT*sizeof(U)):0;
 int ok=0;
 if(!r || (enc&&!head))goto done;
 r->range=~0u;r->pending=1;r->enc=enc;r->stream=*z;
 for(U k=0;k<sizeof(Model);k+=2)((Prob*)((Byte*)&r->m+k))[0]=1024;
 if(!enc){
    if(input(r))goto done;
    for(int k=0;k<4;k++)r->code=r->code*256+input(r);
    if(r->code==~0u)goto done;
 }
 U rep[4]={1,1,1,1},state=0,i=0;
 while(!r->bad){
    if(i==size){
        if(enc){for(int j=0;j<5;j++)shift(r);z->n=r->pos;ok=!r->bad;break;}
        if(!r->code && r->pos==z->n){ok=1;break;}
    }
    U n=0,which=4,back=0,ps=i&3;
    if(enc){
        U lim=size-i<273?size-i:273;
        for(U j=0;j<4;j++)if(rep[j]<=i){
            U l=matchlen(raw+i,rep[j],lim);
            if(l>n && (l>=2||!j)){n=l;which=j;}
        }
        if(lim>=3){
            U a=head[hash3(raw+i)];
            for(U j=0;j<16 && a && i+1-a<=DICT && n<lim;j++){
                U l=matchlen(raw+i,i+1-a,lim);
                if(l>=3 && l>n+(which<4 && n>=2)){n=l;which=4;back=i+1-a;}
                a=head[DICT+((a-1)&(DICT-1))];
            }
        }
    }
    Model*m=&r->m;
    if(!bit(r,m->match[state]+ps,n!=0)){
        if(i==size)goto done;
        Prob*p=m->lit[i?raw[i-1]>>5:0];
        U a=1,ctx=state>=7?raw[i-rep[0]]:0,same=state>=7;
        for(int k=7;k>=0;k--){
            U hint=(ctx>>k)&1;
            U b=bit(r,p+a+(same?(1+hint)*256:0),(raw[i]>>k)&1);
            a=a*2+b;same&=(hint==b);
        }
        if(!enc)raw[i]=(Byte)a;
        state=state<4?0:state<10?state-3:state-6;n=1;
    }else{
        if(bit(r,m->rep+state,which<4)){
            U j=0;
            while(j<3 && bit(r,m->which[j]+state,which>j))j++;
            if(!j&&!bit(r,m->shortrep[state]+ps,n!=1)){
                n=1;state=state<7?9:11;
            }else{
                U v=rep[j];while(j){rep[j]=rep[j-1];j--;}rep[0]=v;
                n=length(r,m->len[1],ps,n);state=state<7?8:11;
            }
        }else{
            n=length(r,m->len[0],ps,n);
            back=distance(r,n,back-1)+1;
            if(!back){ok=!enc&&!r->bad&&i==size&&n==2&&!r->code&&r->pos==z->n;break;}
            rep[3]=rep[2];rep[2]=rep[1];rep[1]=rep[0];rep[0]=back;
            state=state<7?7:10;
        }
        if(rep[0]>i||rep[0]>DICT||n>size-i)goto done;
        if(!enc)for(U j=i;j<i+n;j++)raw[j]=raw[j-rep[0]];
    }
    if(enc)for(U j=i;j<i+n && j+2<size;j++){
        U hash=hash3(raw+j);
        head[DICT+(j&(DICT-1))]=head[hash];head[hash]=j+1;
    }
    i+=n;
 }
done:
 release_bytes(pool,head);release_bytes(pool,r);return ok;
}
