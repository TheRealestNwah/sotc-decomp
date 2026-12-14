#include "check.h"
#include "fiber.h"

#include <string.h>

static Fiber *host;
static Fiber *fibers[2];
static char trace[64];

static void mark(char c)
{
    size_t n = strlen(trace);
    if (n + 1 < sizeof(trace))
        trace[n] = c;
}

/* Bounces between the host and the other fiber, with locals that must
 * survive each switch. */
static void ping(void *arg)
{
    int self = (int)(size_t)arg;
    volatile int locals[64];

    for (int i = 0; i < 64; i++)
        locals[i] = self * 100 + i;
    mark(self ? 'b' : 'a');
    fiber_switch(fibers[self], self ? host : fibers[1]);
    for (int i = 0; i < 64; i++)
        CHECK_EQ(locals[i], self * 100 + i);
    mark(self ? 'B' : 'A');
    fiber_exit_to(fibers[self], host);
}

static void restart(void *arg)
{
    mark((char)(size_t)arg);
    fiber_exit_to(fibers[0], host);
}

int main(void)
{
    host = fiber_init_thread();
    CHECK(host != NULL);
    fibers[0] = fiber_create(64 * 1024, ping, (void *)0);
    fibers[1] = fiber_create(64 * 1024, ping, (void *)1);
    CHECK(fibers[0] && fibers[1]);

    /* host -> a -> b -> host -> a (ends) -> host -> b (ends) -> host */
    fiber_switch(host, fibers[0]);
    CHECK_EQ(strcmp(trace, "ab"), 0);
    fiber_switch(host, fibers[0]);
    CHECK_EQ(strcmp(trace, "abA"), 0);
    fiber_switch(host, fibers[1]);
    CHECK_EQ(strcmp(trace, "abAB"), 0);

    /* A finished fiber starts over after a reset, more than once. */
    CHECK(fiber_reset(fibers[0], restart, (void *)(size_t)'x'));
    fiber_switch(host, fibers[0]);
    CHECK(fiber_reset(fibers[0], restart, (void *)(size_t)'y'));
    fiber_switch(host, fibers[0]);
    CHECK_EQ(strcmp(trace, "abABxy"), 0);

    fiber_destroy(fibers[0]);
    fiber_destroy(fibers[1]);
    fiber_exit_thread(host);

    /* The thread can become a fiber again. */
    host = fiber_init_thread();
    CHECK(host != NULL);
    fiber_exit_thread(host);
    return check_finish("test_fiber");
}
