#include <stdio.h>
#include <string.h>
int n; unsigned adj[32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int radS(unsigned S){ int best=99; for(int i=0;i<n;i++) if(S>>i&1){ unsigned seen=1u<<i,fr=seen; int L=0,e=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]&S; nf&=~seen; if(nf) e=L; seen|=nf; fr=nf;} if(e<best)best=e;} return best;}
int main(int argc,char**argv){ char buf[256]; long ncrit=0,nnear=0,fail=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); unsigned full=(1u<<n)-1; int r=radS(full);
  int nondrop[32],nd=0;
  for(int v=0;v<n;v++){ unsigned S=full&~(1u<<v); if(!conn(S)) continue; if(radS(S)>=r) nondrop[nd++]=v; }
  int degs[32]; for(int v=0;v<n;v++) degs[v]=__builtin_popcount(adj[v]);
  if(nd==0){ ncrit++; printf("CRIT %s r=%d degs:",buf,r); for(int v=0;v<n;v++)printf("%d",degs[v]); printf("\n"); }
  if(nd==1){ nnear++; int p=nondrop[0];
     int T=0; for(unsigned S=1;S<=full;S++){ if(!(S>>p&1)) continue; int cc=__builtin_popcount(S); if(cc<=T) continue; int e=0; for(int i=0;i<n;i++) if(S>>i&1) e+=__builtin_popcount(adj[i]&S); if(e/2!=cc-1||!conn(S)) continue; T=cc; }
     int tr=0; for(unsigned S=1;S<=full;S++){ int cc=__builtin_popcount(S); if(cc<=tr) continue; int e=0; for(int i=0;i<n;i++) if(S>>i&1) e+=__builtin_popcount(adj[i]&S); if(e/2!=cc-1||!conn(S)) continue; tr=cc;}
     if(argc>1) {printf("NEAR %s r=%d p=%d T(p)=%d tree=%d degs:",buf,r,p,T,tr); for(int v=0;v<n;v++)printf("%d",degs[v]); printf("\n");}
     if(T<2*r-1 && tr<2*r){ fail++; printf("LEMMA F FAIL %s\n",buf);} }
 }
 fprintf(stderr,"n=%d critical %ld near-critical %ld lemmaF fails %ld\n",n,ncrit,nnear,fail);}
