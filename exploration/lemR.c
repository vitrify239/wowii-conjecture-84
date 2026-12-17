#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(){ char buf[256]; long cnt=0; long f[4]={0};
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); cnt++;
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int ecc[32]; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; ecc[i]=e;}
  int T[32]={0},Pany[32]={0},Pend[32]={0};
  for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||!conn(S)) continue;
    for(int i=0;i<n;i++) if(S>>i&1){ if(cc>T[i])T[i]=cc; if(md<=2){ if(cc>Pany[i])Pany[i]=cc; if(__builtin_popcount(adj[i]&S)<=1 && cc>Pend[i])Pend[i]=cc; } } }
  for(int x=0;x<n;x++) for(int k=1;k<=ecc[x];k++){ int R=99; for(int y=0;y<n;y++){int m=ecc[y]; if(d[y][x]+k>m)m=d[y][x]+k; if(m<R)R=m;}
    if(T[x]<2*R-k){ if(!f[0]++) printf("tree fail %s x=%d k=%d R=%d T=%d\n",buf,x,k,R,T[x]);}
    if(Pany[x]<2*R-k){ if(!f[1]++) printf("path-any fail %s x=%d k=%d R=%d\n",buf,x,k,R);}
    if(Pend[x]<2*R-k){ if(!f[2]++) printf("path-end fail %s x=%d k=%d R=%d\n",buf,x,k,R);}
  }
 }
 printf("n=%d graphs %ld fails: tree %ld pathany %ld pathend %ld\n",n,cnt,f[0],f[1],f[2]);}
