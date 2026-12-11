/* Correctness check in the booted, single-CPU research kernel. */
#include "bitmap_ready.h"

static struct ready_queue queue;
static uint8_t expected[N];

static unsigned first_linear(void) {
    for (unsigned id = 0; id < N; ++id)
        if (expected[id])
            return id;
    return N;
}

static unsigned first_flat(void) {
    for (unsigned w = 0; w < N / 64; ++w)
        if (queue.words[w])
            return w * 64 + __builtin_ctzll(queue.words[w]);
    return N;
}

static int check_first(void) {
    unsigned want = first_linear();
    return ready_first(&queue) == want && first_flat() == want;
}

static int update(unsigned id, int wake) {
    if (id >= N)
        return 0;
    expected[id] = wake != 0;
    if (wake)
        ready_set(&queue, id);
    else
        ready_clear(&queue, id);
    return check_first();
}

/* Call once after boot, with zeroed BSS. No timers, locks or libc. */
const char *scheduler_selftest(void) {
    static const unsigned edges[] = {N - 1, 4032, 127, 64, 63, 1, 0};
    if (!check_first() || ready_first(&queue) != N)
        return "SCHED_EMPTY_FAIL";
    for (unsigned i = 0; i < sizeof edges / sizeof edges[0]; ++i) {
        unsigned id = edges[i];
        if (!update(id, 1) || !update(id, 1) || !update(id, 0) ||
            !update(id, 0) || !update(id, 1) || !update(id, 0))
            return "SCHED_BOUNDARY_FAIL";
    }

    for (unsigned i = N; i > 0; --i)
        if (!update(i - 1, 1))
            return "SCHED_FILL_FAIL";
    for (unsigned i = 0; i < N; ++i)
        if (ready_first(&queue) != i || !update(i, 0))
            return "SCHED_DRAIN_FAIL";
    if (ready_first(&queue) != N)
        return "SCHED_IDLE_FAIL";

    /* Mix repeated wake/block, then remove every task to expose stale bits. */
    uint32_t seed = 12345;
    for (unsigned i = 0; i < 20000; ++i) {
        seed = seed * 1664525u + 1013904223u;
        if (!update((seed >> 8) % N, (seed >> 31) != 0))
            return "SCHED_MIXED_FAIL";
    }
    for (unsigned i = 0; i < N; ++i)
        if (!update(i, 0))
            return "SCHED_CLEANUP_FAIL";
    if (ready_first(&queue) != N || queue.groups != 0)
        return "SCHED_FINAL_FAIL";
    return 0;
}
