#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifndef N
#define N 4096
#endif
#define W ((N+63)/64)
#define G ((W+63)/64)
static uint8_t ref[N];
static uint64_t words[W],groups[G],top;
static volatile unsigned sink;
static unsigned scan(void){for(unsigned i=0;i<N;i++)if(ref[i])return i;return N;}
static unsigned flat(void){for(unsigned i=0;i<W;i++)if(words[i])return i*64+__builtin_ctzll(words[i]);return N;}
static unsigned hier(void){if(!top)return N;unsigned g=__builtin_ctzll(top),w=g*64+__builtin_ctzll(groups[g]);return w*64+__builtin_ctzll(words[w]);}
static void set(unsigned i,int on){unsigned w=i/64,g=w/64;uint64_t bit=UINT64_C(1)<<(i%64);ref[i]=on;if(on)words[w]|=bit;else words[w]&=~bit;if(words[w])groups[g]|=UINT64_C(1)<<(w%64);else groups[g]&=~(UINT64_C(1)<<(w%64));if(groups[g])top|=UINT64_C(1)<<g;else top&=~(UINT64_C(1)<<g);}
static uint64_t ns(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
int main(void){_Static_assert(G<=64,"top capacity");unsigned seed=12345;for(unsigned mode=0;mode<5;mode++){for(unsigned i=0;i<N;i++)set(i,0);uint64_t s=0,f=0,h=0,u=0;unsigned prev=0;for(unsigned k=0;k<20000;k++){seed=1664525u*seed+1013904223u;unsigned i=(seed>>8)%N;if(mode==1)i=N-1-i/16;if(mode==2)i/=16;uint64_t t=ns();if(mode<3){set(prev,0);set(i,1);prev=i;}else if(mode==3)set(i,(seed>>7)&1);else set(i,0);u+=ns()-t;
    /* Distinct out-of-range sentinels expose an omitted measurement. */
    unsigned a=N+1, b=N+2, c=N+3;
    for(unsigned z=0;z<3;z++){unsigned order=(z+k)%3;t=ns();if(order==0){a=scan();s+=ns()-t;}else if(order==1){b=flat();f+=ns()-t;}else{c=hier();h+=ns()-t;}}if(a!=b||a!=c)return 1;sink+=a+b+c;}printf("slots=%u mode=%u trials=20000 scan_ns=%llu flat_ns=%llu hier_ns=%llu combined_update_ns=%llu scan_bytes=%zu flat_bytes=%zu hier_bytes=%zu\n",N,mode,(unsigned long long)s,(unsigned long long)f,(unsigned long long)h,(unsigned long long)u,sizeof ref,sizeof words,sizeof words+sizeof groups+sizeof top);}return 0;}
