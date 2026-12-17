#include <stdio.h>
#include <string.h>
int n; unsigned adj[32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int radS(unsigned S){ int best=99; for(int i=0;i<n;i++) if(S>>i&1){ unsigned seen=1u<<i,fr=seen; int L=0,e=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]&S; nf&=~seen; if(nf) e=L; seen|=nf; fr=nf;} if(e<best)best=e;} return best;}
int main(){ char buf[256];
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); unsigned full=(1u<<n)-1;
  int hasleaf=0; for(int v=0;v<n;v++) if(__builtin_popcount(adj[v])==1) hasleaf=1; if(!hasleaf) continue;
  int r=radS(full); if(r<2) continue;
  int nondrop[32],nnd=0;
  for(int v=0;v<n;v++){ unsigned S=full&~(1u<<v); if(!conn(S)) continue; if(radS(S)>=r){ nondrop[nnd++]=v; if(nnd>1) break; } }
  if(nnd==0){ printf("%s\n",buf); continue; }
  if(nnd==1 && __builtin_popcount(adj[nondrop[0]])==1) printf("%s\n",buf);
 }}
