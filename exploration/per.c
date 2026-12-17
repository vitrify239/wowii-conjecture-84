#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(){ char buf[256]; long f[8]={0},cnt=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); cnt++;
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int ecc[32],rad=99,diam=0; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; ecc[i]=e; if(e<rad)rad=e; if(e>diam)diam=e;}
  if(diam==rad) continue;
  int T[32]={0},TL[32]={0},PL[32]={0},best=0;
  for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||!conn(S)) continue; if(cc>best)best=cc;
    for(int i=0;i<n;i++) if(S>>i&1){ if(cc>T[i])T[i]=cc; if(__builtin_popcount(adj[i]&S)<=1){ if(cc>TL[i])TL[i]=cc; if(md<=2&&cc>PL[i])PL[i]=cc;} } }
  if(best<2*rad){ if(!f[0]++) printf("THM S FAIL %s\n",buf);}
  int okany=0; for(int b=0;b<n;b++) if(ecc[b]==diam){ if(T[b]<2*rad && !f[1]++) printf("periph-in-tree fail %s b=%d\n",buf,b); if(TL[b]<2*rad && !f[2]++) printf("periph-leaf fail %s b=%d\n",buf,b); if(PL[b]<2*rad && !f[3]++) printf("periph-pathend fail %s b=%d\n",buf,b); }
  for(int b=0;b<n;b++) if(ecc[b]>rad){ if(T[b]<2*rad && !f[4]++) printf("noncentral-in-tree fail %s b=%d\n",buf,b);}
  // exists noncentral b adjacent to center with tree containing b as leaf
  int ex=0; for(int b=0;b<n;b++) if(ecc[b]==rad+1){ int adjc=0; for(int c=0;c<n;c++) if((adj[b]>>c&1)&&ecc[c]==rad) adjc=1; if(adjc && TL[b]>=2*rad) ex=1;} if(!ex && !f[5]++) printf("exists-boundary-leaf fail %s\n",buf);
  for(int b=0;b<n;b++) if(ecc[b]==rad+1){ int adjc=0; for(int c=0;c<n;c++) if((adj[b]>>c&1)&&ecc[c]==rad) adjc=1; if(adjc && TL[b]<2*rad && !f[6]++) printf("all-boundary-leaf fail %s b=%d\n",buf,b);}
 }
 printf("n=%d noncentered graphs %ld: S %ld perT %ld perLeaf %ld perPath %ld noncentralT %ld existsBoundaryLeaf %ld allBoundaryLeaf %ld\n",n,cnt,f[0],f[1],f[2],f[3],f[4],f[5],f[6]);}
