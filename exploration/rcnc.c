#include <stdio.h>
#include <string.h>
int n; unsigned adj[32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
static inline int conn(unsigned S){ unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; unsigned f=fr; while(f){int i=__builtin_ctz(f); f&=f-1; nf|=adj[i]&S;} nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int radS(unsigned S){ int best=99; unsigned f0=S; while(f0){ int i=__builtin_ctz(f0); f0&=f0-1; unsigned seen=1u<<i,fr=seen; int L=0,e=0; while(fr){L++; unsigned nf=0; unsigned f=fr; while(f){int k=__builtin_ctz(f); f&=f-1; nf|=adj[k]&S;} nf&=~seen; if(nf) e=L; seen|=nf; fr=nf; if(e>=best) break;} if(e<best)best=e;} return best;}
int main(){ char buf[256]; long rc=0,nc2=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); unsigned full=(1u<<n)-1; int r=radS(full); if(r<2) continue;
  int nnd=0,p=-1,ncut=0;
  for(int v=0;v<n;v++){ unsigned S=full&~(1u<<v); if(!conn(S)){ncut++; continue;} if(radS(S)>=r){ nnd++; p=v; if(nnd>1) break; } }
  if(nnd==0 && ncut>0){ rc++; printf("RC-with-cut %s r=%d\n",buf,r); }
  if(nnd==1 && ncut==0){ nc2++; printf("NEAR-2conn %s r=%d p=%d\n",buf,r,p); }
 }
 fprintf(stderr,"n=%d radius-critical with cut vertex: %ld ; 2-connected near-critical: %ld\n",n,rc,nc2);}
