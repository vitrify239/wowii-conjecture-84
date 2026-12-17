#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
unsigned trees[1<<12]; int ntr; unsigned paths[1<<12]; int np;
int main(int argc,char**argv){ int W=atoi(argv[1]); char buf[256]; long cnt=0,ftree=0,fpath=0,checks=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); cnt++;
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  ntr=np=0;
  for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||!conn(S)) continue; trees[ntr++]=S; if(md<=2) paths[np++]=S; }
  int k[32]; long tot=1; for(int i=0;i<n;i++) tot*= (W+1);
  for(long code=1; code<tot; code++){ long c=code; int nz=0; for(int i=0;i<n;i++){k[i]=c%(W+1); c/=(W+1); if(k[i]) nz=1;}
    int R=999; for(int y=0;y<n;y++){int m=0; for(int x=0;x<n;x++){int t=d[y][x]+k[x]; if(t>m)m=t;} if(m<R)R=m;}
    int need=2*R-1+nz; checks++;
    int bt=0,bp=0; for(int t=0;t<ntr;t++){int s=0; for(int i=0;i<n;i++) if(trees[t]>>i&1) s+=1+k[i]; if(s>bt)bt=s;}
    for(int t=0;t<np;t++){int s=0; for(int i=0;i<n;i++) if(paths[t]>>i&1) s+=1+k[i]; if(s>bp)bp=s;}
    // also pure pendant path alone: k_x+1
    for(int i=0;i<n;i++){ if(k[i]+1>bt)bt=k[i]+1; }
    if(bt<need){ if(!ftree++) {printf("TREE fail %s R=%d bt=%d k=",buf,R,bt); for(int i=0;i<n;i++)printf("%d",k[i]); printf("\n");}}
    if(bp<need){ if(!fpath++) {printf("PATH fail %s R=%d bp=%d k=",buf,R,bp); for(int i=0;i<n;i++)printf("%d",k[i]); printf("\n");}}
  }
 }
 printf("n=%d graphs=%ld weightings=%ld treefail=%ld pathfail=%ld\n",n,cnt,checks,ftree,fpath);}
