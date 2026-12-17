#include <stdio.h>
#include <string.h>
int n; unsigned adj[32]; int d[32][32];
void parse(char*s){ n=s[0]-63; int k=0,bit=5; memset(adj,0,sizeof adj); const char*p=s+1;
 for(int j=1;j<n;j++)for(int i=0;i<j;i++){ int v=(p[k]-63)>>bit&1; if(--bit<0){bit=5;k++;} if(v){adj[i]|=1u<<j;adj[j]|=1u<<i;}}}
int conn(unsigned S){unsigned seen=S&-S,fr=seen; while(fr){unsigned nf=0; for(int i=0;i<n;i++) if(fr>>i&1) nf|=adj[i]&S; nf&=~seen; seen|=nf; fr=nf;} return seen==S;}
int main(int argc,char**argv){ char buf[256]; long c[8]={0}; long cnt=0;
 while(fgets(buf,256,stdin)){ buf[strcspn(buf,"\n")]=0; parse(buf); cnt++;
  for(int i=0;i<n;i++){ for(int j=0;j<n;j++) d[i][j]=99; d[i][i]=0; unsigned seen=1u<<i,fr=seen; int L=0; while(fr){L++; unsigned nf=0; for(int k=0;k<n;k++) if(fr>>k&1) nf|=adj[k]; nf&=~seen; for(int k=0;k<n;k++) if(nf>>k&1) d[i][k]=L; seen|=nf; fr=nf;} }
  int rad=99; for(int i=0;i<n;i++){int e=0; for(int j=0;j<n;j++) if(d[i][j]>e)e=d[i][j]; if(e<rad)rad=e;}
  int leaf[32],nl=0; for(int i=0;i<n;i++) if(__builtin_popcount(adj[i])==1) leaf[nl++]=i;
  int bestpath=0, besttree=0; int treeWith[32]={0}, pathEnd[32]={0};
  for(unsigned S=1;S<(1u<<n);S++){ int cc=__builtin_popcount(S); int e=0,maxd=0; for(int i=0;i<n;i++) if(S>>i&1){int x=__builtin_popcount(adj[i]&S); e+=x; if(x>maxd)maxd=x;} e/=2; if(e!=cc-1||!conn(S)) continue;
    if(cc>besttree)besttree=cc; int ispath=maxd<=2; if(ispath&&cc>bestpath)bestpath=cc;
    for(int i=0;i<n;i++) if(S>>i&1){ if(cc>treeWith[i])treeWith[i]=cc; if(ispath && __builtin_popcount(adj[i]&S)<=1 && cc>pathEnd[i]) pathEnd[i]=cc; } }
  if(bestpath<2*rad-1){ if(!c[0]++) printf("H1 fail %s\n",buf);}
  if(nl){ if(bestpath<2*rad){ if(!c[1]++) printf("H2 fail %s\n",buf);}
    int ok3=0, ok3all=1, ok4=0; for(int t=0;t<nl;t++){ if(treeWith[leaf[t]]>=2*rad) ok3=1; else ok3all=0; if(pathEnd[leaf[t]]>=2*rad) ok4=1;}
    if(!ok3 && !c[2]++) printf("H3 fail %s\n",buf); if(!ok3all && !c[3]++) printf("H3all fail %s\n",buf); if(!ok4 && !c[4]++) printf("H4 fail %s\n",buf);}
  // H5: every vertex v: exists induced path with v as endpoint, size >= 2rad-1 ?
  for(int i=0;i<n;i++) if(pathEnd[i]<2*rad-1){ if(!c[5]++) printf("H5 fail %s v=%d\n",buf,i); break;}
  for(int i=0;i<n;i++) if(treeWith[i]<2*rad-1){ if(!c[6]++) printf("H6 fail %s v=%d\n",buf,i); break;}
 }
 printf("n graphs %ld : H1 %ld H2 %ld H3 %ld H3all %ld H4 %ld H5 %ld H6 %ld\n",cnt,c[0],c[1],c[2],c[3],c[4],c[5],c[6]);}
