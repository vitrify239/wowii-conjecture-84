// mode 0: check all input graphs: if has leaf -> need tree>=2r (conj84 leaf form); if diam>rad -> need tree>=2r (Thm S)
// mode 1: input graphs on m vertices; for each vertex v append leaf -> check conj84
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int n; unsigned adj[32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
static inline int conn(unsigned S){ unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; unsigned f=fr; while(f){int i=__builtin_ctz(f); f&=f-1; nf|=adj[i]&S;} nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int radiam(int *diam){ int rad=99,D=0; for(int i=0;i<n;i++){ unsigned seen=1u<<i,fr=seen; int L=0,e=0; while(fr){L++; unsigned nf=0; unsigned f=fr; while(f){int k=__builtin_ctz(f); f&=f-1; nf|=adj[k];} nf&=~seen; if(nf) e=L; seen|=nf; fr=nf;} if(e<rad)rad=e; if(e>D)D=e;} *diam=D; return rad;}
int hasTree(int m){ // induced tree on exactly m vertices?
 if(m<=1) return 1; if(m>n) return 0;
 unsigned S=(1u<<m)-1, lim=1u<<n;
 while(S<lim){ int e=0; unsigned f=S; while(f){int i=__builtin_ctz(f); f&=f-1; e+=__builtin_popcount(adj[i]&S);} if(e==2*(m-1) && conn(S)) return 1;
   unsigned c=S&-S, r=S+c; S=(((r^S)>>2)/c)|r; }
 return 0;}
long checked=0,bad=0,hard=0;
void check(const char*tag){ int D; int r=radiam(&D); int leaf=0; for(int i=0;i<n;i++) if(__builtin_popcount(adj[i])==1) leaf=1;
 if(!(leaf || D>r)) return; checked++;
 if(D>=2*r-1) return; hard++;
 if(!hasTree(2*r+1)){ bad++; printf("COUNTEREXAMPLE %s n=%d r=%d D=%d leaf=%d\n",tag,n,r,D,leaf); fflush(stdout);} }
int main(int argc,char**argv){ int mode=atoi(argv[1]); char buf[256];
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf);
  if(mode==0) check(buf);
  else { int m=n; unsigned save[32]; memcpy(save,adj,sizeof adj);
    for(int v=0;v<m;v++){ memcpy(adj,save,sizeof adj); n=m+1; adj[m]=1u<<v; adj[v]|=1u<<m; char tag[300]; snprintf(tag,300,"%s+leaf@%d",buf,v); check(tag); n=m; } }
 }
 fprintf(stderr,"mode %d: checked %ld (nontrivial %ld) counterexamples %ld\n",mode,checked,hard,bad);}
