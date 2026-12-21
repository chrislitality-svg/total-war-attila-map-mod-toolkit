/* Host test for mech132 names op: process_save + verify_save on a real save.
   usage: core_names IN.save OUT.save PLAYER TURN cqi:fam:fore:old[,...] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "esf_core.h"
void *reserve_bytes(Pool*p,U n){U*b=calloc(1,n+8);if(!b)return 0;*b=n;p->live+=n;if(p->peak<p->live)p->peak=p->live;return b+2;}
void release_bytes(Pool*p,void*q){if(q){U*b=(U*)q-2;p->live-=*b;free(b);}}
int main(int c,char**v){
 if(c<6)return 2;
 FILE*f=fopen(v[1],"rb");fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);
 Pool pool={0};Buf in={reserve_bytes(&pool,n),n};fread(in.p,1,n,f);fclose(f);
 Request r={0};r.player=r.faction=v[3];r.turn=atoi(v[4]);
 char*s=strdup(v[5]);
 for(char*t=strtok(s,",");t;t=strtok(0,",")){
    NameFix*x=r.fix+r.nfix++;
    if(sscanf(t,"%u:%u:%u:%u",&x->cqi,&x->fam,&x->fore,&x->old)!=4)return 3;
 }
 Buf file={0},exp={0};
 const char*why=process_save(&pool,in,&r,&file,&exp);
 printf("process: %s file=%u raw=%u peak=%u\n",why?why:"ok",file.n,exp.n,pool.peak);
 for(U i=0;i<r.nfix;i++)printf("  fix cqi=%u done=%u units=%u\n",r.fix[i].cqi,r.fix[i].done,r.fix[i].units);
 if(why)return 1;
 why=verify_save(&pool,file,&r,exp);
 printf("verify: %s\n",why?why:"ok");
 FILE*o=fopen(v[2],"wb");fwrite(file.p,1,file.n,o);fclose(o);
 release_bytes(&pool,in.p);release_bytes(&pool,file.p);release_bytes(&pool,exp.p);
 printf("live after free=%u\n",pool.live);
 return why?1:0;
}
