/*
 * KERNEL's subthreads (isyssubthread.c): coroutines that run on the EE thread
 * that wakes them until they sleep or return. The Original switches stacks by
 * hand; the port runs each on a fiber.
 */
#include "ee_kernel.h"
#include "fiber.h"

#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>

#define COROUTINES 256
#define COROUTINE_STACK (256 * 1024)

struct coroutine {
    const void *owner; /* the game's subthread object */
    Fiber *fiber;      /* NULL until it first runs */
    Fiber *parent;     /* whoever woke it */
    void (*entry)(unsigned int arg);
    unsigned int arg;
    int done;
    jmp_buf top;
};

static struct coroutine coroutines[COROUTINES];
static struct coroutine *running;

static void stop(const char *why)
{
    fprintf(stderr, "port: subthread: %s\n", why);
    __builtin_trap();
}

static struct coroutine *find(const void *owner)
{
    for (int i = 0; i < COROUTINES; i++)
        if (coroutines[i].owner == owner)
            return &coroutines[i];
    return NULL;
}

/* A subthread deleted while the sheet manager still has its request queued gets
 * "done" written into its stack later. The PS2 keeps that memory mapped, so the
 * stack of a finished coroutine stays until 16 more have finished. */
static void retire(Fiber *fiber)
{
    static Fiber *retired[16];
    static unsigned next;
    Fiber **slot = &retired[next++ % 16];

    if (*slot)
        fiber_destroy(*slot);
    *slot = fiber;
}

/* The next wake-up starts the object's entry over, with `arg`. */
void port_subthread_reset(const void *owner, unsigned int arg)
{
    struct coroutine *c = find(owner);

    if (!c && !(c = find(NULL)))
        stop("too many");
    if (c == running)
        stop("restarted itself");
    if (c->fiber)
        retire(c->fiber);
    c->fiber = NULL;
    c->owner = owner;
    c->arg = arg;
}

/* Frees the object's coroutine; its memory is about to be reused. */
void port_subthread_delete(const void *owner)
{
    struct coroutine *c = find(owner);

    if (c && c == running)
        stop("deleted itself");
    if (!c)
        return;
    if (c->fiber)
        retire(c->fiber);
    c->fiber = NULL;
    c->owner = NULL;
}

static void coroutine_main(void *p)
{
    struct coroutine *c = p;

    setjmp(c->top); /* port_subthread_jump returns here */
    c->entry(c->arg);
    c->done = 1;
    ee_kernel_switch_fiber(c->parent);
}

/* Runs the subthread until it sleeps (returns 0) or returns (1). */
int port_subthread_wakeup(const void *owner, void (*entry)(unsigned int))
{
    struct coroutine *c = find(owner), *previous = running;

    if (!c) {
        port_subthread_reset(owner, 0);
        c = find(owner);
    }
    if (!c->fiber) {
        c->entry = entry;
        c->done = 0;
        c->fiber = fiber_create(COROUTINE_STACK, coroutine_main, c);
        if (!c->fiber)
            stop("out of memory");
    }
    c->parent = ee_kernel_current_fiber();
    if (!c->parent)
        stop("woken outside a thread");
    running = c;
    ee_kernel_switch_fiber(c->fiber);
    running = previous;
    if (!c->done)
        return 0;
    retire(c->fiber);
    c->fiber = NULL;
    return 1;
}

void port_subthread_sleep(void)
{
    if (!running)
        stop("slept outside one");
    ee_kernel_switch_fiber(running->parent);
}

/* Leaves the running subthread's stack and calls fn(arg) from its start. */
void port_subthread_jump(void (*fn)(unsigned int), unsigned int arg)
{
    if (!running)
        stop("jumped outside one");
    running->entry = fn;
    running->arg = arg;
    longjmp(running->top, 1);
}
