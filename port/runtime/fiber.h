/*
 * Fibers: cooperative execution contexts on one OS thread (ADR 0014).
 *
 * Win32 fibers on Windows, ucontext elsewhere. With AddressSanitizer on, the
 * ucontext path tells ASan about every stack switch.
 *
 * A fiber's entry function must never return: it ends by switching away with
 * fiber_exit_to. Only one OS thread may use fibers.
 */
#ifndef SOTC_PORT_FIBER_H
#define SOTC_PORT_FIBER_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Fiber Fiber;
typedef void (*FiberEntry)(void *arg);

/* Turns the calling OS thread into a fiber so it can switch to others, and
 * returns it. Call once before any other fiber function. */
Fiber *fiber_init_thread(void);

/* Undoes fiber_init_thread. Every other fiber must be destroyed first. */
void fiber_exit_thread(Fiber *thread_fiber);

/* Creates a fiber that will run entry(arg) on a stack_size-byte stack the
 * first time it is switched to. Returns NULL if out of memory. */
Fiber *fiber_create(size_t stack_size, FiberEntry entry, void *arg);

/* Makes a fiber that is not running start over at entry(arg) the next time
 * it is switched to, abandoning whatever it was doing. Returns 0 if out of
 * memory, in which case the fiber is destroyed. */
int fiber_reset(Fiber *fiber, FiberEntry entry, void *arg);

/* Frees a fiber. It must not be the running fiber. */
void fiber_destroy(Fiber *fiber);

/* Suspends from (the running fiber) and resumes to. Returns when something
 * switches back to from. */
void fiber_switch(Fiber *from, Fiber *to);

/* Like fiber_switch, but from will not be resumed until it is reset. */
void fiber_exit_to(Fiber *from, Fiber *to);

#ifdef __cplusplus
}
#endif

#endif
