#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int radS(unsigned S){ int best=99; for(int i=0;i<n;i++) if(S>>i&1){ int dd[32]; for(int j=0;j<n;j++) dd[j]=99; dd[i]=0; unsigned seen=1u<<i,fr=seen; int L=0,e=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]&S; nf&=~seen; if(nf) e=L; seen|=nf; fr=nf;} if(e<best)best=e;} return best;}
int main(){ char buf[256]; long c1=0,f1=0,f2=0,f2p=0,c2=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); unsigned full=(1u<<n)-1;
  int r=radS(full);
  int T[32]={0},Pa[32]={0};
  for(unsigned S=1;S<=full;S++){ int cc=__builtin_popcount(S); int e=0,md=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>md)md=x;} if(e/2!=cc-1||!conn(S)) continue;
    for(int i=0;i<n;i++) if(S>>i&1){ if(cc>T[i])T[i]=cc; if(md<=2&&cc>Pa[i])Pa[i]=cc; } }
  // L1
  for(int l=0;l<n;l++) if(__builtin_popcount(adj[l])==1 && n>=3){ if(radS(full&~(1u<<l))<r){ c1++; if(T[l]<2*r){ if(!f1++) printf("L1 fail %s l=%d\n",buf,l);} } }
  // L2: 2-connected?
  int twoc= n>=3; for(int v=0;v<n&&twoc;v++) if(!conn(full&~(1u<<v))) twoc=0;
  if(twoc){ c2++; for(int v=0;v<n;v++){ if(T[v]<2*r-1){ if(!f2++) printf("L2 tree fail %s v=%d\n",buf,v);} if(Pa[v]<2*r-1){ if(!f2p++) printf("L2 path fail %s v=%d\n",buf,v);} } }
 }
 printf("n=%d L1 instances %ld fails %ld | 2conn graphs %ld L2tree fails %ld L2path fails %ld\n",n,c1,f1,c2,f2,f2p);}
