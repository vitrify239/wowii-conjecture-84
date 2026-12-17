#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
unsigned pathsS[1<<14]; int npaths;
int main(){ char buf[256]; long cnt=0,f1=0,f2=0,inst=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf);
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int ecc[32],rad=99,diam=0; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; ecc[i]=e; if(e<rad)rad=e; if(e>diam)diam=e;}
  if(diam!=rad) continue; cnt++; int r=rad;
  npaths=0; for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); if(cc<2*r-1) continue; int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||md>2||!conn(S)) continue; pathsS[npaths++]=S; }
  for(int z=0;z<n;z++) for(int x=0;x<n;x++) if(d[x][z]==r){ inst++; int ok=0, okt=0;
     unsigned far=0; for(int y=0;y<n;y++) if(d[y][z]>=r) far|=1u<<y;
     for(int t=0;t<npaths&&!ok;t++){ unsigned S=pathsS[t]; if(!(S>>x&1)) continue; if(__builtin_popcount(adj[x]&S)!=1) continue; if((S&far)==(1u<<x)) ok=1; }
     if(!ok){ if(!f1++) printf("SC* fail %s x=%d z=%d r=%d\n",buf,x,z,r);} }
 }
 printf("n=%d selfcentered %ld instances %ld SC* fails %ld\n",n,cnt,inst,f1);}
