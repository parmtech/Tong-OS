/* Host-side algorithm probe, not a kernel benchmark. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 1024
#define R 20000
static volatile uint64_t sink;
static unsigned char ready[N];
static uint64_t bits[N/64];
static unsigned scan(void){for(unsigned i=0;i<N;i++)if(ready[i])return i;return N;}
static unsigned bitmap(void){for(unsigned i=0;i<N/64;i++)if(bits[i])return i*64+__builtin_ctzll(bits[i]);return N;}
static uint64_t ns(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
int main(void){unsigned seed=12345;for(unsigned density=1;density<=64;density*=4){uint64_t a=0,b=0;for(unsigned r=0;r<R;r++){for(unsigned i=0;i<N;i++)ready[i]=0;for(unsigned i=0;i<N/64;i++)bits[i]=0;for(unsigned j=0;j<density;j++){seed=seed*1664525u+1013904223u;unsigned i=(seed>>10)%N;ready[i]=1;bits[i/64]|=UINT64_C(1)<<(i%64);}unsigned x,y;uint64_t t=ns();if(r%2){x=scan();a+=ns()-t;t=ns();y=bitmap();b+=ns()-t;}else{y=bitmap();b+=ns()-t;t=ns();x=scan();a+=ns()-t;}if(x!=y)return 1;sink+=x+y;}printf("ready=%u trials=%u scan_ns=%llu bitmap_ns=%llu\n",density,R,(unsigned long long)a,(unsigned long long)b);}return 0;}
