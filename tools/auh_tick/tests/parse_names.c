#include "../esfpatch.c"
#include <stdio.h>
#include <string.h>
void xlog(const char*f,...){(void)f;}
static char b[640];static int try(const char*s,Request*r){char*v[6];strcpy(b,s);memset(r,0,sizeof *r);return parse_names(b,v,r);}
int main(void){
 Request r;
 if(!try("m118_1797444864_9_1_233970 names att_fact_dongjin 9 900:2147450006:2147450175:2147472097,911:2147450079:0:2147472002",&r))return 1;
 if(r.nfix!=2||r.turn!=9||strcmp(r.player,"att_fact_dongjin")||r.fix[0].cqi!=900||r.fix[0].fam!=2147450006u||r.fix[0].fore!=2147450175u||r.fix[0].old!=2147472097u)return 2;
 if(r.fix[1].cqi!=911||r.fix[1].fore!=0||r.fix[1].old!=2147472002u)return 3;
 if(!try("m151_1 names att_fact_dongjin 9 900:0:2147103084:2147472097",&r))return 6; /* MECH-151: empty family slot */
 if(r.nfix!=1||r.fix[0].fam!=0||r.fix[0].fore!=2147103084u)return 7;
 const char*bad[]={
  "id names att_fact_x 9 900:1:0",                 /* 3 fields */
  "id names att_fact_x 9 900:1:0:5,",              /* trailing comma */
  "id names att_fact_x 9 0:1:0:5",                 /* cqi 0 */
  "id names att_fact_x 9 9:0:0:5",                 /* fam 0 and fore 0 */
  "id names att_fact_x 0 9:1:0:5",                 /* turn 0 */
  "id names att_fact_x 9 9:1:0:99999999999",       /* overflow */
  "id move att_reg_a att_fact_x att_fact_x 9",     /* not names */
  "id names att_fact_x 9 9:1:0:5 ",                /* trailing space */
 };
 for(unsigned i=0;i<sizeof bad/sizeof*bad;i++)if(try(bad[i],&r)){printf("accepted bad %u\n",i);return 4;}
 char big[640]="id names att_fact_x 9 ";
 for(int i=1;i<=17;i++){char t[40];sprintf(t,"%s%d:1:0:5",i>1?",":"",i);strcat(big,t);}
 if(try(big,&r))return 5; /* 17 > MAX_FIX */
 puts("parse_names OK: 2 good lines (one with an empty family slot), 9 bad lines refused");
 return 0;
}
