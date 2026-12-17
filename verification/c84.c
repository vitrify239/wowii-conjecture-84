#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int n; unsigned adj[32];
int parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}} return n;}
int istree(unsigned S){ // induced subgraph on S connected and acyclic
 int cnt=__builtin_popcount(S); if(!cnt) return 0; int e=0; for(int i=0;i<n;i++) if(S>>i&1) e+=__builtin_popcount(adj[i]&S); e/=2; if(e!=cnt-1) return 0;
 unsigned seen=S&-S, fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(){ char buf[256]; long cnt=0,bad=0,bad2=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); cnt++;
  int d[32][32]; for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int rad=99; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; if(e<rad)rad=e;}
  int mind=99; for(int i=0;i<n;i++){int x=__builtin_popcount(adj[i]); if(x<mind)mind=x;}
  int best=0; for(unsigned S=1;S<(1u<<n);S++){int c=__builtin_popcount(S); if(c>best && istree(S)) best=c;}
  if(best*mind < 2*rad){bad++; printf("CE84 %s tree=%d rad=%d delta=%d\n",buf,best,rad,mind);}
  if(best < 2*rad-1){bad2++; if(bad2<5) printf("tree<2rad-1 %s tree=%d rad=%d\n",buf,best,rad);}
 }
 fprintf(stderr,"graphs=%ld ce84=%ld ce2r-1=%ld\n",cnt,bad,bad2);}
