/* DelayThread, interrupts, the EE heap and the SDK names (sdk_kernel.h). */
#define SOTC_SDK_NAMES
#include "arena.h"
#include "check.h"
#include "sdk_alloc.h"
#include "sdk_kernel.h"

#include <stdio.h>
#include <string.h>

static char trace[512];

static void log_fmt(const char *name, int value)
{
    size_t n = strlen(trace);
    snprintf(trace + n, sizeof(trace) - n, "%s%s%d", n ? " " : "", name, value);
}

#define CHECK_TRACE(expected)                                                    \
    do {                                                                         \
        if (strcmp(trace, expected) != 0)                                        \
            fprintf(stderr, "trace: \"%s\"\n  want: \"%s\"\n", trace, expected); \
        CHECK(strcmp(trace, expected) == 0);                                     \
    } while (0)

/* Threads are made with the SDK names, as Game code will. */
static int start(void (*entry)(void *), int priority, void *arg)
{
    EeThreadParam p;

    memset(&p, 0, sizeof p);
    p.entry = entry;
    p.initPriority = priority;
    return StartThread(CreateThread(&p), arg);
}

static void begin(void)
{
    trace[0] = '\0';
    CHECK_EQ(ee_kernel_init(64 * 1024), 0);
}

/* DelayThread */

static void delayer(void *arg)
{
    int usec = *(int *)arg;

    log_fmt("d", usec);
    CHECK_EQ(DelayThread((unsigned)usec), 0);
    log_fmt("w", usec);
}

static void test_delay(void)
{
    static int a = 3000, b = 1000, c = 3000, zero = 0;
    EeThreadParam info;
    int ta;

    begin();
    CHECK_EQ(ee_kernel_time(), 0u);
    ta = start(delayer, 10, &a);
    start(delayer, 10, &b);
    start(delayer, 11, &c);
    start(delayer, 12, &zero);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000 d1000 d3000 d0 w0");
    CHECK_EQ(ReferThreadStatus(ta, &info), EE_THS_WAIT);
    CHECK_EQ(info.waitType, EE_TSW_SLEEP);
    /* A wakeup doesn't end a delay early. */
    CHECK_EQ(WakeupThread(ta), ta);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000 d1000 d3000 d0 w0");

    ee_kernel_advance_time(999);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000 d1000 d3000 d0 w0");
    ee_kernel_advance_time(1);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000 d1000 d3000 d0 w0 w1000");
    /* Two due at once wake in the order they started waiting (priorities
     * then order the ready queue). */
    ee_kernel_advance_time(5000);
    CHECK_EQ(ee_kernel_time(), 6000u);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000 d1000 d3000 d0 w0 w1000 w3000 w3000");
    CHECK_EQ(DelayThread(5), -1); /* not from the host */
    ee_kernel_shutdown();

    /* Terminating a delayed thread ends its delay. */
    begin();
    ta = start(delayer, 10, &a);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_EQ(TerminateThread(ta), ta);
    ee_kernel_advance_time(10000);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d3000");
    ee_kernel_shutdown();
}

/* Interrupts */

static int sleeper_id;
static int vblank_handler(int cause)
{
    log_fmt("v", cause);
    iWakeupThread(sleeper_id);
    return 0;
}

static int gs_handler(int cause)
{
    log_fmt("g", cause);
    /* A cause raised inside a handler is delivered after it. */
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    log_fmt("G", cause);
    return 0;
}

static void sleeper(void *arg)
{
    (void)arg;
    for (int i = 0; i < 3; i++) {
        SleepThread();
        log_fmt("s", i);
    }
}

static void critical(void *arg)
{
    (void)arg;
    CHECK_EQ(DIntr(), 1);
    CHECK_EQ(DIntr(), 0);
    log_fmt("c", 0);
    /* An interrupt raised here (as Platform code might) is held... */
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    log_fmt("c", 1);
    /* ...and delivered when interrupts come back on. */
    CHECK_EQ(EIntr(), 0);
    log_fmt("c", 2);
    CHECK_EQ(EIntr(), 1);
}

static void blocked_disabled(void *arg)
{
    (void)arg;
    DIntr();
    log_fmt("b", 0);
    SleepThread(); /* never woken */
}

static void test_interrupts(void)
{
    int v, g;

    begin();
    CHECK_EQ(ee_AddIntcHandler(16, vblank_handler, 0), -1);
    CHECK_EQ(AddIntcHandler(EE_INTC_VBLANK_START, NULL, 0), -1);
    v = AddIntcHandler(EE_INTC_VBLANK_START, vblank_handler, 0);
    g = AddIntcHandler(EE_INTC_GS, gs_handler, 0);
    CHECK(v > 0 && g > 0 && v != g);
    sleeper_id = start(sleeper, 5, NULL);
    CHECK_EQ(ee_kernel_run(), 0);

    /* Masked causes are dropped. */
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    CHECK_TRACE("");
    CHECK_EQ(EnableIntc(EE_INTC_VBLANK_START), 1);
    CHECK_EQ(EnableIntc(EE_INTC_VBLANK_START), 0);
    CHECK_EQ(EnableIntc(EE_INTC_GS), 1);
    CHECK_EQ(EnableIntc(-1), -1);

    /* From the host: the handler runs now, the thread it wakes at the next
     * run. */
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    CHECK_TRACE("v2");
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("v2 s0");
    ee_kernel_raise_intc(EE_INTC_GS);
    CHECK_TRACE("v2 s0 g0 G0 v2");

    /* Disabled in a thread: held until EIntr; a higher-priority thread the
     * handler readies runs as the interrupt returns. */
    trace[0] = '\0';
    start(critical, 10, NULL);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("s1 c0 c1 v2 s2 c2");

    /* A thread that blocks with interrupts disabled doesn't stop them for
     * the others: the state is per thread. */
    trace[0] = '\0';
    sleeper_id = start(sleeper, 5, NULL);
    start(blocked_disabled, 10, NULL);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("b0");
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("b0 v2 s0");

    /* The host's own flag. */
    CHECK_EQ(DIntr(), 1);
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    CHECK_TRACE("b0 v2 s0");
    CHECK_EQ(EIntr(), 0);
    CHECK_TRACE("b0 v2 s0 v2");

    /* Removal and masking. */
    CHECK_EQ(RemoveIntcHandler(EE_INTC_VBLANK_START, g), -1);
    CHECK_EQ(RemoveIntcHandler(EE_INTC_VBLANK_START, v), 0);
    CHECK_EQ(RemoveIntcHandler(EE_INTC_VBLANK_START, v), -1);
    ee_kernel_raise_intc(EE_INTC_VBLANK_START);
    CHECK_EQ(DisableIntc(EE_INTC_GS), 1);
    CHECK_EQ(DisableIntc(EE_INTC_GS), 0);
    ee_kernel_raise_intc(EE_INTC_GS);
    CHECK_TRACE("b0 v2 s0 v2");
    ee_kernel_shutdown();
}

/* Handlers in the order they were added; one may remove itself. */
static int first_id;
static int first(int cause)
{
    log_fmt("f", cause);
    ee_RemoveIntcHandler(cause, first_id);
    return 0;
}
static int second(int cause)
{
    log_fmt("n", cause);
    return 0;
}

static void test_chain(void)
{
    begin();
    first_id = ee_AddIntcHandler(3, first, 0);
    CHECK(ee_AddIntcHandler(3, second, 0) > 0);
    for (int i = 2; i < EE_MAX_INTC_HANDLERS; i++)
        CHECK(ee_AddIntcHandler(3, second, 0) > 0);
    CHECK_EQ(ee_AddIntcHandler(3, second, 0), -1);
    ee_iEnableIntc(3);
    ee_kernel_raise_intc(3);
    CHECK_TRACE("f3 n3 n3 n3 n3 n3 n3 n3");
    trace[0] = '\0';
    ee_kernel_raise_intc(3);
    CHECK_TRACE("n3 n3 n3 n3 n3 n3 n3");
    CHECK_EQ(ee_iDisableIntc(3), 1);
    ee_kernel_shutdown();
}

/* Range allocator and EE heap */

static void test_alloc(void)
{
    SdkBlock blocks[4];
    SdkAlloc a;

    sdk_alloc_init(&a, 0x1000, 0x2000, 0x10, blocks, 4);
    CHECK_EQ(sdk_alloc(&a, 1, 0, 0), 0x1000u);
    CHECK_EQ(sdk_block_size(&a, 0x1000), 0x10u);
    CHECK_EQ(sdk_alloc(&a, 0x10, 0x100, 0), 0x1100u); /* aligned */
    CHECK_EQ(sdk_alloc(&a, 0x20, 0x100, 1), 0x1F00u); /* from the top, aligned down */
    CHECK_EQ(sdk_alloc(&a, 0x10, 0x30, 0), 0u);       /* not a power of two */
    CHECK_EQ(sdk_alloc_at(&a, 0x1008, 0x10), 0u);     /* not on a granule */
    CHECK_EQ(sdk_alloc_at(&a, 0x1010, 0x10), 0x1010u);
    CHECK_EQ(sdk_alloc(&a, 0x10, 0, 0), 0u); /* table full */
    CHECK_EQ(sdk_alloc_free_total(&a), 0x1000u - 0x50u);
    CHECK_EQ(sdk_free(&a, 0x1100), 0x10u);
    CHECK_EQ(sdk_free(&a, 0x1100), 0u);
    CHECK_EQ(sdk_alloc(&a, 0x2000, 0, 0), 0u);
    CHECK_EQ(sdk_alloc(&a, 0, 0, 0), 0u);
    sdk_alloc_reset(&a);
    CHECK_EQ(sdk_alloc_free_total(&a), 0x1000u);
}

static void test_heap(void)
{
    unsigned char *p, *q, *r;
    uint32_t total;

    CHECK(ee_malloc(16) == NULL); /* no heap yet */
    CHECK_EQ(ee_heap_init(0x10000), -1); /* no arena yet */
    if (arena_init() != ARENA_OK) {
        fprintf(stderr, "test_sdk_kernel: arena unavailable, heap checks skipped\n");
        return;
    }
    CHECK_EQ(ee_heap_init(0x10000), 0);
    CHECK_EQ(ee_heap_init(0x10000), -1);
    total = ee_heap_free_total();
    CHECK_EQ(total, 0x10000u);

    p = ee_malloc(100);
    q = ee_memalign(64, 10);
    CHECK(p != NULL && q != NULL);
    CHECK(arena_contains(p));
    CHECK_EQ(arena_offset(p), EE_HEAP_BASE);
    CHECK_EQ(arena_offset(q) % 64, 0u);
    CHECK(arena_offset(q) >= EE_HEAP_BASE + 112);
    memset(p, 0xAB, 100);
    memset(q, 0xCD, 10);
    CHECK_EQ(p[99], 0xAB);
    CHECK(ee_malloc(0) != NULL);
    CHECK(ee_malloc(0x10000) == NULL); /* fragmented: no room for it whole */
    ee_free(p);
    r = ee_malloc(50);
    CHECK(r == p); /* first fit reuses the hole */
    ee_free(NULL);
    ee_free(r);
    ee_free(q);
    CHECK(ee_heap_free_total() < total); /* the malloc(0) block */
    ee_heap_shutdown();
    CHECK(ee_malloc(1) == NULL);
    arena_shutdown();
}

static void test_misc(void)
{
    FlushCache(0);
    iFlushCache(2);
    CHECK(SetDebugHandler(4, NULL) == NULL);
    CHECK_EQ(iGetCop0(12), 0u);
}

int main(void)
{
    test_delay();
    test_interrupts();
    test_chain();
    test_alloc();
    test_heap();
    test_misc();
    return check_finish("test_sdk_kernel");
}
