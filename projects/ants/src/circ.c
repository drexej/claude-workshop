/*
 * circ.c - mean tangential velocity of the ant around the visit-weighted centre
 * (radius 3..12, after the first 10% of steps). Nonzero = the ant orbits.
 * Usage: circ RULE STEPS. Quick tool from session 3.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 2048
static const int DX[4]={0,1,0,-1},DY[4]={-1,0,1,0};
int main(int c,char**v){const char*r=v[1];int n=strlen(r);long long T=atoll(v[2]);int tu[16];for(int i=0;i<n;i++)tu[i]=r[i]=='L'?3:1;
uint8_t*g=calloc((size_t)S*S,1);int x=S/2,y=S/2,d=0;
double sx=0,sy=0;{int X=x,Y=y,D=0;for(long long t=0;t<T;t++){size_t i=(size_t)Y*S+X;int k=g[i];D=(D+tu[k])&3;g[i]=(k+1)%n;X+=DX[D];Y+=DY[D];sx+=X;sy+=Y;}}
double cx=sx/T,cy=sy/T;memset(g,0,(size_t)S*S);
double L=0;long long m=0;static double Lc[16];static long long mc[16];
for(long long t=0;t<T;t++){size_t i=(size_t)y*S+x;int k=g[i];d=(d+tu[k])&3;g[i]=(k+1)%n;
 double rx=x-cx,ry=y-cy,rr=hypot(rx,ry);
 if(t>T/10&&rr>=3&&rr<12){double q=(rx*DY[d]-ry*DX[d])/rr;L+=q;m++;Lc[k]+=q;mc[k]++;}
 x+=DX[d];y+=DY[d];}
printf("%s mean tangential velocity (screen coords, +=clockwise on screen) r in [3,12): %+.4f  (%lld steps)\n",r,L/m,m);
for(int k=0;k<n;k++)printf("   exit after reading c%d (%c): %+.4f\n",k,r[k],mc[k]?Lc[k]/mc[k]:0);}
