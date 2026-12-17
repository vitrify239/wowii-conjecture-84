#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){ if(!S) return 1; unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(){ char buf[256];
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf);
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int rad=99,diam=0; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; if(e<rad)rad=e; if(e>diam)diam=e;}
  int best=0; for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); if(cc<=best) continue; int e=0; for(int i=0;i<n;i++) if(S>>i&1) e+=__builtin_popcount(adj[i]&S); if(e/2!=cc-1||!conn(S)) continue; best=cc;}
  if(best<=2*rad-1){ int m=0; for(int i=0;i<n;i++) m+=__builtin_popcount(adj[i]); printf("%s n=%d m=%d rad=%d diam=%d tree=%d degs:",buf,n,m/2,rad,diam,best); for(int i=0;i<n;i++) printf(" %d",__builtin_popcount(adj[i])); printf("\n");}
 }}
