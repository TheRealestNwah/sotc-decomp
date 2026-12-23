/* ucontext and MAP_32BIT on glibc need these before any system header. */
#if !defined(_WIN32) && !defined(_XOPEN_SOURCE)
#define _XOPEN_SOURCE 700
#define _DEFAULT_SOURCE
#endif

#include "fiber.h"

#include <stdio.h>
#include <stdlib.h>

static void fiber_entry_returned(void)
{
    fprintf(stderr, "fiber: an entry function returned\n");
    abort();
}

#ifdef _WIN32

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct Fiber {
    void *handle;
    int owns_thread; /* made by fiber_init_thread */
    size_t stack_size;
    FiberEntry entry;
    void *arg;
};

static void CALLBACK fiber_start(void *param)
{
    Fiber *fiber = param;
    fiber->entry(fiber->arg);
    fiber_entry_returned();
}

Fiber *fiber_init_thread(void)
{
    Fiber *fiber = calloc(1, sizeof(*fiber));
    if (!fiber)
        return NULL;
    fiber->handle = ConvertThreadToFiber(NULL);
    if (!fiber->handle) {
        free(fiber);
        return NULL;
    }
    fiber->owns_thread = 1;
    return fiber;
}

void fiber_exit_thread(Fiber *thread_fiber)
{
    if (!thread_fiber)
        return;
    ConvertFiberToThread();
    free(thread_fiber);
}

static int fiber_make(Fiber *fiber)
{
    fiber->handle = CreateFiber(fiber->stack_size, fiber_start, fiber);
    return fiber->handle != NULL;
}

Fiber *fiber_create(size_t stack_size, FiberEntry entry, void *arg)
{
    Fiber *fiber = calloc(1, sizeof(*fiber));
    if (!fiber)
        return NULL;
    fiber->stack_size = stack_size;
    fiber->entry = entry;
    fiber->arg = arg;
    if (!fiber_make(fiber)) {
        free(fiber);
        return NULL;
    }
    return fiber;
}

int fiber_reset(Fiber *fiber, FiberEntry entry, void *arg)
{
    /* A Win32 fiber can't be rewound: replace it with a fresh one. */
    DeleteFiber(fiber->handle);
    fiber->entry = entry;
    fiber->arg = arg;
    if (!fiber_make(fiber)) {
        free(fiber);
        return 0;
    }
    return 1;
}

void fiber_destroy(Fiber *fiber)
{
    if (!fiber)
        return;
    if (!fiber->owns_thread)
        DeleteFiber(fiber->handle);
    free(fiber);
}

void fiber_switch(Fiber *from, Fiber *to)
{
    (void)from;
    SwitchToFiber(to->handle);
}

void fiber_exit_to(Fiber *from, Fiber *to)
{
    (void)from;
    SwitchToFiber(to->handle);
    fiber_entry_returned(); /* resumed without a reset */
}

#else /* ucontext */

#include <sys/mman.h>
#include <ucontext.h>

#if defined(__has_feature)
#if __has_feature(address_sanitizer)
#define FIBER_ASAN 1
#endif
#endif
#if !defined(FIBER_ASAN) && defined(__SANITIZE_ADDRESS__)
#define FIBER_ASAN 1
#endif

#ifdef FIBER_ASAN
#include <sanitizer/asan_interface.h>
#include <sanitizer/common_interface_defs.h>
#endif

/* Game code keeps the addresses of locals in 4-byte fields, so stacks go
 * below 2 GB (ADR 0020). Windows fiber stacks follow the program there. */
static void *stack_alloc(size_t size)
{
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
    void *p;
#ifdef MAP_32BIT
    flags |= MAP_32BIT;
#endif
    p = mmap(NULL, size, PROT_READ | PROT_WRITE, flags, -1, 0);
    return p == MAP_FAILED ? NULL : p;
}

static void stack_free(void *stack, size_t size)
{
    if (stack)
        munmap(stack, size);
}

struct Fiber {
    ucontext_t context;
    void *stack;
    size_t stack_size;
    FiberEntry entry;
    void *arg;
    /* ASan's view of the stack: for the thread fiber it is learned on the
     * first switch away from it. */
    const void *asan_bottom;
    size_t asan_size;
    void *asan_fake_stack;
};

/* The fiber that made the last switch, read by whoever it switched to. */
static Fiber *switch_source;
static Fiber *switch_target;

static void fiber_switch_done(void)
{
#ifdef FIBER_ASAN
    Fiber *self = switch_target;
    __sanitizer_finish_switch_fiber(self->asan_fake_stack, &switch_source->asan_bottom, &switch_source->asan_size);
#endif
}

static void fiber_start(void)
{
    Fiber *self;
#ifdef FIBER_ASAN
    __sanitizer_finish_switch_fiber(NULL, &switch_source->asan_bottom, &switch_source->asan_size);
#endif
    self = switch_target;
    self->entry(self->arg);
    fiber_entry_returned();
}

Fiber *fiber_init_thread(void)
{
    return calloc(1, sizeof(Fiber));
}

void fiber_exit_thread(Fiber *thread_fiber)
{
    free(thread_fiber);
}

static int fiber_make(Fiber *fiber)
{
    if (getcontext(&fiber->context) != 0)
        return 0;
    fiber->context.uc_stack.ss_sp = fiber->stack;
    fiber->context.uc_stack.ss_size = fiber->stack_size;
    fiber->context.uc_link = NULL;
    makecontext(&fiber->context, fiber_start, 0);
    fiber->asan_bottom = fiber->stack;
    fiber->asan_size = fiber->stack_size;
    fiber->asan_fake_stack = NULL;
#ifdef FIBER_ASAN
    /* Frames abandoned on the old stack may still be poisoned. */
    __asan_unpoison_memory_region(fiber->stack, fiber->stack_size);
#endif
    return 1;
}

Fiber *fiber_create(size_t stack_size, FiberEntry entry, void *arg)
{
    Fiber *fiber = calloc(1, sizeof(*fiber));
    if (!fiber)
        return NULL;
    fiber->stack = stack_alloc(stack_size);
    fiber->stack_size = stack_size;
    fiber->entry = entry;
    fiber->arg = arg;
    if (!fiber->stack || !fiber_make(fiber)) {
        stack_free(fiber->stack, stack_size);
        free(fiber);
        return NULL;
    }
    return fiber;
}

int fiber_reset(Fiber *fiber, FiberEntry entry, void *arg)
{
    fiber->entry = entry;
    fiber->arg = arg;
    if (!fiber_make(fiber)) {
        fiber_destroy(fiber);
        return 0;
    }
    return 1;
}

void fiber_destroy(Fiber *fiber)
{
    if (!fiber)
        return;
#ifdef FIBER_ASAN
    if (fiber->stack)
        __asan_unpoison_memory_region(fiber->stack, fiber->stack_size);
#endif
    stack_free(fiber->stack, fiber->stack_size);
    free(fiber);
}

void fiber_switch(Fiber *from, Fiber *to)
{
#ifdef FIBER_ASAN
    __sanitizer_start_switch_fiber(&from->asan_fake_stack, to->asan_bottom, to->asan_size);
#endif
    switch_source = from;
    switch_target = to;
    swapcontext(&from->context, &to->context);
    fiber_switch_done();
}

void fiber_exit_to(Fiber *from, Fiber *to)
{
#ifdef FIBER_ASAN
    /* NULL: this stack's frames are dead. */
    __sanitizer_start_switch_fiber(NULL, to->asan_bottom, to->asan_size);
#endif
    switch_source = from;
    switch_target = to;
    swapcontext(&from->context, &to->context);
    fiber_entry_returned(); /* resumed without a reset */
}

#endif
