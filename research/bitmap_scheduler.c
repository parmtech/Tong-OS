/* Freestanding-compatible ready queue index; single owner, no preemption yet. */
#include <stdint.h>
#define N 4096u
struct ready_queue { uint64_t groups; uint64_t words[64]; };
static void ready_set(struct ready_queue *q,unsigned id) {
 unsigned g=id/64; q->words[g]|=UINT64_C(1)<<(id%64); q->groups|=UINT64_C(1)<<g;
}
static void ready_clear(struct ready_queue *q,unsigned id) {
 unsigned g=id/64; q->words[g]&=~(UINT64_C(1)<<(id%64));
 if(!q->words[g])q->groups&=~(UINT64_C(1)<<g);
}
static unsigned ready_first(const struct ready_queue *q) {
 if(!q->groups)return N;
 unsigned g=__builtin_ctzll(q->groups);
 return g*64+__builtin_ctzll(q->words[g]);
}
#ifdef HOST_TEST
#include <stdio.h>
#include <time.h>
static unsigned char ref[N];
static unsigned scan(void){for(unsigned i=0;i<N;i++)if(ref[i])return i;return N;}
static uint64_t ns(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return (uint64_t)t.tv_sec*1000000000+t.tv_nsec;}
int main(void){
 struct ready_queue q={0}; unsigned seed=12345; uint64_t a=0,b=0;
 if(ready_first(&q)!=N)return 1;
 for(unsigned i=0;i<N;i++){ready_set(&q,i);ref[i]=1;}
 for(unsigned i=0;i<N;i++){if(ready_first(&q)!=i)return 2;ready_clear(&q,i);ref[i]=0;}
 if(ready_first(&q)!=N)return 3;
 for(unsigned i=0;i<200000;i++){
 seed=seed*1664525u+1013904223u; unsigned id=(seed>>10)%N;
 if(seed&1){ready_set(&q,id);ref[id]=1;}else{ready_clear(&q,id);ref[id]=0;}
 unsigned x,y;uint64_t t;
 if(i&1){t=ns();x=scan();a+=ns()-t;t=ns();y=ready_first(&q);b+=ns()-t;}
 else{t=ns();y=ready_first(&q);b+=ns()-t;t=ns();x=scan();a+=ns()-t;}
 if(x!=y)return 4;
 }
 printf("iterations=200000 scan_ns=%llu hierarchical_ns=%llu bitmap_bytes=%zu reference_bytes=%zu\n",(unsigned long long)a,(unsigned long long)b,sizeof q,sizeof ref);return 0;
}
#endif
