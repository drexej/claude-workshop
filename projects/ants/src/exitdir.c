/*
 * exitdir.c - per colour, the ant's arrival and exit heading relative to the
 * radial direction (out / tangential / in, |cos| threshold 0.38), for cells at
 * radius 3..12 from the start cell (+0.5), after the first 10% of steps.
 * Usage: exitdir RULE STEPS. Quick tool from session 3; output in results/mechanism/.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
#define S 2048
static const int DX[4]={0,1,0,-1},DY[4]={-1,0,1,0};
int main(int c,char**v){const char*r=v[1];int n=strlen(r);long long T=atoll(v[2]);int tu[16];for(int i=0;i<n;i++)tu[i]=r[i]=='L'?3:1;
uint8_t*g=calloc((size_t)S*S,1);int x=S/2,y=S/2,d=0;double cx=S/2+0.5,cy=S/2+0.5;
/* class: exit direction vs radial: 0 out (cos>0.7),1 tangential,2 in; also relative to entry: turn taken is fixed by colour, so tabulate ENTRY class too */
static long long ex[16][3],en[16][3];
for(long long t=0;t<T;t++){size_t i=(size_t)y*S+x;int k=g[i];double rx=x-cx,ry=y-cy,rr=hypot(rx,ry);
 int e=(d+tu[k])&3;
 if(t>T/10&&rr>=3&&rr<12){double ce=(DX[e]*rx+DY[e]*ry)/rr,ci=(DX[d]*rx+DY[d]*ry)/rr;
  ex[k][ce>0.38?0:ce<-0.38?2:1]++; en[k][ci>0.38?0:ci<-0.38?2:1]++;}
 d=e;g[i]=(k+1)%n;x+=DX[d];y+=DY[d];}
printf("%s r in [3,12): per colour, ENTRY heading (out/tan/in)  | EXIT heading (out/tan/in)\n",r);
for(int k=0;k<n;k++){long long a=en[k][0]+en[k][1]+en[k][2],b=ex[k][0]+ex[k][1]+ex[k][2];
printf("c%d %c  entry %.4f %.4f %.4f | exit %.4f %.4f %.4f\n",k,r[k],(double)en[k][0]/a,(double)en[k][1]/a,(double)en[k][2]/a,(double)ex[k][0]/b,(double)ex[k][1]/b,(double)ex[k][2]/b);}}
