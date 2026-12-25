// Erdős #864 symmetric witness search: A symmetric about sigma/2, sigma=N+1.
// s=2k: k pairs {x,sigma-x}; s=2k+1 (sigma even): k pairs + center sigma/2.
// Annealing over x_i in [1,floor((sigma-1)/2)], objective as in search864.c.
// Usage: search864sym s N seconds seed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>
static uint64_t rngstate;
static uint64_t rnd(void){ rngstate^=rngstate<<13; rngstate^=rngstate>>7; rngstate^=rngstate<<17; return rngstate; }
static double rndd(void){ return (rnd()>>11)*(1.0/9007199254740992.0); }
static int s,N,sigma,k,M;
static int *A,*X; static unsigned char *inX;
static int *rcnt; static long *rfreq; static long E; static int rmax;
static void add_sum(int sum,int delta){
    int r=rcnt[sum]; rfreq[r]--;
    if(delta>0){ E+=r; rcnt[sum]=r+1; rfreq[r+1]++; if(r+1>rmax)rmax=r+1; }
    else { E-=(r-1); rcnt[sum]=r-1; rfreq[r-1]++; if(r==rmax&&rfreq[r]==0)rmax--; }
}
static long objective(void){ return E-(long)rmax*(rmax-1)/2; }
static void swap_pos(int i,int z){
    int x=A[i];
    for(int j=0;j<s;j++) if(j!=i) add_sum(x+A[j],-1);
    add_sum(2*x,-1); A[i]=z;
    for(int j=0;j<s;j++) if(j!=i) add_sum(z+A[j],+1);
    add_sum(2*z,+1);
}
static void build(void){
    for(int i=0;i<k;i++){ A[2*i]=X[i]; A[2*i+1]=sigma-X[i]; }
    if(s%2) A[s-1]=sigma/2;
    memset(rcnt,0,sizeof(int)*(2*N+1)); memset(rfreq,0,sizeof(long)*(s+2));
    E=0;rmax=0;
    for(int i=0;i<s;i++)for(int j=i;j<s;j++)add_sum(A[i]+A[j],+1);
}
int main(int argc,char**argv){
    s=atoi(argv[1]); N=atoi(argv[2]); double seconds=atof(argv[3]);
    rngstate=strtoull(argv[4],NULL,10)|1;
    sigma=N+1; k=s/2; M=(sigma-1)/2;
    if(s%2 && sigma%2){ fprintf(stderr,"odd s needs even sigma\n"); return 1; }
    A=malloc(sizeof(int)*s); X=malloc(sizeof(int)*k); inX=calloc(M+1,1);
    rcnt=malloc(sizeof(int)*(2*N+1)); rfreq=malloc(sizeof(long)*(s+2));
    int *bestX=malloc(sizeof(int)*k);
    struct timespec t0; clock_gettime(CLOCK_MONOTONIC,&t0);
    long globalbest=1L<<60,restarts=0,moves=0;
    while(1){
        struct timespec tn; clock_gettime(CLOCK_MONOTONIC,&tn);
        if((tn.tv_sec-t0.tv_sec)+(tn.tv_nsec-t0.tv_nsec)/1e9>seconds) break;
        memset(inX,0,M+1);
        if(restarts>0 && globalbest<(1L<<59) && restarts%2==0){
            memcpy(X,bestX,sizeof(int)*k);
            for(int i=0;i<k;i++)inX[X[i]]=1;
            int pert=1+rnd()%3;
            for(int q=0;q<pert;q++){int i=rnd()%k,z;do{z=1+rnd()%M;}while(inX[z]);inX[X[i]]=0;X[i]=z;inX[z]=1;}
        }else{
            for(int i=0;i<k;i++){int z;do{z=1+rnd()%M;}while(inX[z]);X[i]=z;inX[z]=1;}
        }
        build(); long cur=objective();
        if(cur<globalbest){globalbest=cur;memcpy(bestX,X,sizeof(int)*k);}
        long iters=3000000;
        for(long it=0;it<iters;it++){
            double T=1.5*pow(0.01/1.5,(double)it/iters);
            int i=rnd()%k; int z;
            if(rndd()<0.4){ z=X[i]+(int)(rnd()%31)-15; if(z<1||z>M||inX[z])continue; }
            else { z=1+rnd()%M; if(inX[z])continue; }
            int x=X[i];
            swap_pos(2*i,z); swap_pos(2*i+1,sigma-z);
            X[i]=z; inX[x]=0; inX[z]=1; moves++;
            long nw=objective();
            if(nw<=cur||rndd()<exp(-(nw-cur)/T)){
                cur=nw;
                if(cur<globalbest){globalbest=cur;memcpy(bestX,X,sizeof(int)*k);
                    fprintf(stderr,"best obj=%ld E=%ld rmax=%d restarts=%ld moves=%ld\n",cur,E,rmax,restarts,moves);
                    if(cur==0)goto done;}
            }else{
                swap_pos(2*i,x); swap_pos(2*i+1,sigma-x);
                X[i]=x; inX[z]=0; inX[x]=1;
            }
            if((it&0x3FFFF)==0){ struct timespec tn2;clock_gettime(CLOCK_MONOTONIC,&tn2);
                if((tn2.tv_sec-t0.tv_sec)+(tn2.tv_nsec-t0.tv_nsec)/1e9>seconds)goto done; }
        }
        restarts++;
    }
done:;
    memcpy(X,bestX,sizeof(int)*k); build();
    int *sorted=malloc(sizeof(int)*s); memcpy(sorted,A,sizeof(int)*s);
    for(int i=0;i<s;i++)for(int j=i+1;j<s;j++)if(sorted[j]<sorted[i]){int t=sorted[i];sorted[i]=sorted[j];sorted[j]=t;}
    printf("s=%d N=%d sigma=%d BESTOBJ=%ld E=%ld rmax=%d restarts=%ld moves=%ld\n",s,N,sigma,globalbest,E,rmax,restarts,moves);
    printf("A={");for(int i=0;i<s;i++)printf("%s%d",i?",":"",sorted[i]);printf("}\n");
    return globalbest==0?0:3;
}
