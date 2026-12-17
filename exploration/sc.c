#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(){ char buf[256]; long cnt=0,f1=0,f2=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf);
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int ecc[32],rad=99,diam=0; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; ecc[i]=e; if(e<rad)rad=e; if(e>diam)diam=e;}
  if(diam!=rad) continue; cnt++;
  int PE[32]={0},TL[32]={0};
  for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||!conn(S)) continue;
    for(int i=0;i<n;i++) if((S>>i&1) && __builtin_popcount(adj[i]&S)<=1){ if(cc>TL[i])TL[i]=cc; if(md<=2&&cc>PE[i])PE[i]=cc; } }
  for(int v=0;v<n;v++){ if(PE[v]<2*rad-1){ if(!f1++) printf("SC1 path-end fail %s v=%d r=%d\n",buf,v,rad);} if(TL[v]<2*rad-1){ if(!f2++) printf("SC tree-leaf fail %s v=%d\n",buf,v);} }
 }
 printf("n=%d selfcentered %ld SC1 fails %ld treeleaf fails %ld\n",n,cnt,f1,f2);}
