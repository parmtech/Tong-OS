#ifndef TONG_BITMAP_READY_H
#define TONG_BITMAP_READY_H
#include <stdint.h>

/* One owner, IDs in [0, N). N indicates that no task is ready. */
#define N 4096u
struct ready_queue {
    uint64_t groups;
    uint64_t words[64];
};

static inline void ready_set(struct ready_queue *q, unsigned id) {
    unsigned g = id / 64;
    q->words[g] |= UINT64_C(1) << (id % 64);
    q->groups |= UINT64_C(1) << g;
}

static inline void ready_clear(struct ready_queue *q, unsigned id) {
    unsigned g = id / 64;
    q->words[g] &= ~(UINT64_C(1) << (id % 64));
    if (!q->words[g])
        q->groups &= ~(UINT64_C(1) << g);
}

static inline unsigned ready_first(const struct ready_queue *q) {
    if (!q->groups)
        return N;
    unsigned g = __builtin_ctzll(q->groups);
    return g * 64 + __builtin_ctzll(q->words[g]);
}
#endif
