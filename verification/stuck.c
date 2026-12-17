// Enumerate G = B (2-connected, from geng -C) + pendant paths of lengths k_x in [0,K].
// Keep G passing the minimal-counterexample filters:
//  (a) diam <= 2r-2  (b) k_x < e(x) for x with k_x>0  (c) every non-cut u with G-u having a leaf is a dropper.
// Report whether bare vertices (k=0) exist.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int nb, N; unsigned long long adj[64]; unsigned badj[32];
int K;
void parse(char*s){ nb=s[0]-63; int k=0,bit=5; memset(badj,0,sizeof badj); const char*p=s+1;
 for(int j=1;j<nb;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){badj[i]|=1u<<j;badj[j]|=1u<<i;}}}
int dist[64][64];
void apsp(unsigned long long S){ for(int i=0;i<N;i++){ for(int j=0;j<N;j++)dist[i][j]=99; if(!(S>>i&1))continue; unsigned long long seen=1ULL<<i,fr=seen; int L=0; dist[i][i]=0; while(fr){L++; unsigned long long nf=0,f=fr; while(f){int a=__builtin_ctzll(f); f&=f-1; nf|=adj[a]&S;} nf&=~seen; seen|=nf; fr=nf; unsigned long long g=nf; while(g){int a=__builtin_ctzll(g); g&=g-1; dist[i][a]=L;}}}}
int rad(unsigned long long S,int*diam){ apsp(S); int best=99,D=0; for(int i=0;i<N;i++) if(S>>i&1){ int e=0; for(int j=0;j<N;j++) if(S>>j&1){ if(dist[i][j]>e)e=dist[i][j]; } if(e<best)best=e; if(e>D)D=e;} if(diam)*diam=D; return best;}
int kk[32], tip[32];
long cnt=0, bare=0, total=0;
int main(int argc,char**argv){ K=atoi(argv[1]); int maxN=atoi(argv[2]); char buf[256];
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf);
  int tot=1; for(int i=0;i<nb;i++) tot*=(K+1);
  for(int code=1; code<tot; code++){ int c=code, sum=0; for(int i=0;i<nb;i++){kk[i]=c%(K+1); c/=(K+1); sum+=kk[i];}
   if(nb+sum>maxN || nb+sum>64) continue;
   // canonical-ish: skip nothing (duplicates fine)
   N=nb; memset(adj,0,sizeof adj); for(int i=0;i<nb;i++) adj[i]=badj[i];
   for(int i=0;i<nb;i++){ int prev=i; tip[i]=-1; for(int j=0;j<kk[i];j++){ int u=N++; adj[prev]|=1ULL<<u; adj[u]|=1ULL<<prev; prev=u;} if(kk[i]) tip[i]=prev; }
   total++;
   unsigned long long full=(N==64)?~0ULL:((1ULL<<N)-1); int D; int r=rad(full,&D);
   if(D>2*r-2) continue;
   // (b) k_x < e(x)
   int ok=1; for(int x=0;x<nb&&ok;x++) if(kk[x]){ int e=0; for(int z=0;z<nb;z++) if(z!=x){ int v=dist[x][z]+kk[z]; if(v>e)e=v;} if(kk[x]>=e) ok=0; }
   if(!ok) continue;
   int nX=0; for(int x=0;x<nb;x++) if(kk[x]) nX++;
   // (c) droppers
   for(int u=0;u<nb&&ok;u++) if(!kk[u]){ if(rad(full&~(1ULL<<u),0)>=r) ok=0; }
   for(int x=0;x<nb&&ok;x++) if(kk[x]){ if(kk[x]==1 && nX==1) continue; if(rad(full&~(1ULL<<tip[x]),0)>=r) ok=0; }
   if(!ok) continue;
   cnt++; printf("PASS %s r=%d k=",buf,r); for(int i=0;i<nb;i++)printf("%d",kk[i]); printf("\n");
   if(nX<nb){ bare++; if(bare<=20){ printf("BARE %s r=%d k=",buf,r); for(int i=0;i<nb;i++)printf("%d",kk[i]); printf("\n"); } }
  }
 }
 fprintf(stderr,"K=%d total=%ld passing=%ld with-bare=%ld\n",K,total,cnt,bare);
}
