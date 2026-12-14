#include "check.h"
#include "ee_kernel.h"

#include <stdio.h>
#include <string.h>

/* Every scenario appends tokens to a trace and compares it whole. */
static char trace[512];

static void log_str(const char *s)
{
    size_t n = strlen(trace);
    snprintf(trace + n, sizeof(trace) - n, "%s%s", n ? " " : "", s);
}

static void log_fmt(const char *name, int value)
{
    char buf[32];
    snprintf(buf, sizeof(buf), "%s%d", name, value);
    log_str(buf);
}

#define CHECK_TRACE(expected)                                                         \
    do {                                                                              \
        if (strcmp(trace, expected) != 0)                                             \
            fprintf(stderr, "trace: \"%s\"\n  want: \"%s\"\n", trace, expected);      \
        CHECK(strcmp(trace, expected) == 0);                                          \
    } while (0)

static void begin(void)
{
    trace[0] = '\0';
    CHECK_EQ(ee_kernel_init(64 * 1024), 0);
}

static void end(void)
{
    ee_kernel_shutdown();
}

static int make_thread(void (*entry)(void *), int priority)
{
    EeThreadParam p;
    memset(&p, 0, sizeof(p));
    p.entry = entry;
    p.initPriority = priority;
    p.stackSize = 0x1000;
    return ee_CreateThread(&p);
}

static int make_sema(int init, int max)
{
    EeSemaParam p;
    memset(&p, 0, sizeof(p));
    p.initCount = init;
    p.maxCount = max;
    return ee_CreateSema(&p);
}

/* --- priority order --- */

static void say(void *arg)
{
    log_str(arg);
}

static void test_priority_order(void)
{
    begin();
    CHECK_EQ(ee_StartThread(make_thread(say, 10), "a10"), 1);
    CHECK_EQ(ee_StartThread(make_thread(say, 5), "b5"), 2);
    CHECK_EQ(ee_StartThread(make_thread(say, 10), "c10"), 3);
    CHECK_EQ(ee_StartThread(make_thread(say, 0), "d0"), 4);
    CHECK_TRACE(""); /* the host never switches */
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("d0 b5 a10 c10");
    CHECK_EQ(ee_ReferThreadStatus(1, NULL), EE_THS_DORMANT);
    end();
}

/* --- preemption on start --- */

static int low_id, high_id;

static void starter(void *arg)
{
    (void)arg;
    log_str("s1");
    ee_StartThread(high_id, "high"); /* outranks us: runs now */
    log_str("s2");
    ee_StartThread(low_id, "low"); /* waits for us */
    log_str("s3");
}

static void test_preempt_on_start(void)
{
    begin();
    low_id = make_thread(say, 30);
    high_id = make_thread(say, 5);
    ee_StartThread(make_thread(starter, 20), NULL);
    ee_kernel_run();
    CHECK_TRACE("s1 high s2 s3 low");
    end();
}

/* --- sleep and wakeup --- */

static void sleeper(void *arg)
{
    (void)arg;
    log_fmt("z", ee_SleepThread());
    log_str("woke");
    log_fmt("z", ee_SleepThread()); /* a wakeup is already pending */
    log_str("again");
}

static void test_sleep_wakeup(void)
{
    EeThreadParam info;
    int id;

    begin();
    id = make_thread(sleeper, 10);
    ee_StartThread(id, NULL);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("");
    CHECK_EQ(ee_ReferThreadStatus(id, &info), EE_THS_WAIT);
    CHECK_EQ(info.waitType, EE_TSW_SLEEP);

    CHECK_EQ(ee_iWakeupThread(id), id);
    CHECK_EQ(ee_ReferThreadStatus(id, NULL), EE_THS_READY);
    /* Counted while it is ready, and consumed by its second sleep. */
    CHECK_EQ(ee_WakeupThread(id), id);
    CHECK_EQ(ee_WakeupThread(id), id);
    CHECK_EQ(ee_ReferThreadStatus(id, &info), EE_THS_READY);
    CHECK_EQ(info.wakeupCount, 2);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("z1 woke z1 again");
    /* A dormant thread can't be woken. */
    CHECK_EQ(ee_WakeupThread(id), -1);
    end();

    /* CancelWakeupThread clears the count and returns it. */
    begin();
    id = make_thread(sleeper, 10);
    ee_StartThread(id, NULL);
    ee_WakeupThread(id);
    ee_WakeupThread(id);
    CHECK_EQ(ee_CancelWakeupThread(id), 2);
    CHECK_EQ(ee_CancelWakeupThread(id), 0);
    ee_kernel_run();
    CHECK_TRACE("");
    end();
}

/* --- semaphores --- */

static int sema;

static void waiter(void *arg)
{
    log_str(arg);
    log_fmt(arg, ee_WaitSema(sema));
}

static void signaller(void *arg)
{
    (void)arg;
    log_str("sig");
    ee_SignalSema(sema); /* wakes the high waiter: it runs before we go on */
    log_str("sig2");
    ee_SignalSema(sema); /* nobody waits yet: the count goes up */
    log_str("sig3");
}

static void test_semaphores(void)
{
    EeSemaParam info;
    int s;

    begin();
    sema = make_sema(0, 1);
    CHECK_EQ(sema, 1);
    ee_StartThread(make_thread(waiter, 5), "hi");
    ee_StartThread(make_thread(waiter, 30), "lo");
    ee_StartThread(make_thread(signaller, 20), NULL);
    ee_kernel_run();
    CHECK_TRACE("hi sig hi1 sig2 sig3 lo lo1");
    end();

    /* Waiters of one priority wake first come, first served, and counts
     * build up without waiters. */
    begin();
    sema = make_sema(0, 4);
    ee_StartThread(make_thread(waiter, 10), "a");
    ee_StartThread(make_thread(waiter, 10), "b");
    ee_StartThread(make_thread(waiter, 10), "c");
    ee_kernel_run();
    CHECK_EQ(ee_ReferSemaStatus(sema, &info), sema);
    CHECK_EQ(info.numWaitThreads, 3);
    CHECK_EQ(info.currentCount, 0);
    CHECK_EQ(info.maxCount, 4);
    ee_iSignalSema(sema);
    ee_iSignalSema(sema);
    ee_kernel_run();
    CHECK_TRACE("a b c a1 b1");
    ee_iSignalSema(sema);
    ee_iSignalSema(sema);
    ee_iSignalSema(sema);
    ee_kernel_run();
    CHECK_TRACE("a b c a1 b1 c1");
    CHECK_EQ(ee_ReferSemaStatus(sema, &info), sema);
    CHECK_EQ(info.currentCount, 2);
    CHECK_EQ(info.numWaitThreads, 0);

    /* Polling and waiting from the host never block. */
    CHECK_EQ(ee_PollSema(sema), sema);
    CHECK_EQ(ee_WaitSema(sema), sema);
    CHECK_EQ(ee_PollSema(sema), -1);
    CHECK_EQ(ee_iPollSema(sema), -1);
    CHECK_EQ(ee_WaitSema(sema), -1);
    end();

    /* Deleting a semaphore wakes its waiters with an error. */
    begin();
    sema = make_sema(0, 1);
    ee_StartThread(make_thread(waiter, 10), "w");
    ee_kernel_run();
    CHECK_EQ(ee_DeleteSema(sema), sema);
    ee_kernel_run();
    CHECK_TRACE("w w-1");
    CHECK_EQ(ee_SignalSema(sema), -1);
    CHECK_EQ(ee_ReferSemaStatus(sema, NULL), -1);
    s = make_sema(0, 1);
    CHECK_EQ(s, sema); /* the id is free again */
    CHECK_EQ(make_sema(-1, 1), -1);
    end();
}

/* --- rotating the ready queue --- */

static void rotator(void *arg)
{
    for (int i = 0; i < 3; i++) {
        log_fmt(arg, i);
        CHECK_EQ(ee_RotateThreadReadyQueue(10), 10);
    }
}

static void test_rotate(void)
{
    begin();
    ee_StartThread(make_thread(rotator, 10), "a");
    ee_StartThread(make_thread(rotator, 10), "b");
    ee_StartThread(make_thread(rotator, 10), "c");
    ee_kernel_run();
    CHECK_TRACE("a0 b0 c0 a1 b1 c1 a2 b2 c2");
    CHECK_EQ(ee_RotateThreadReadyQueue(128), -1);
    end();

    /* From the host it just reorders. */
    begin();
    ee_StartThread(make_thread(say, 10), "x");
    ee_StartThread(make_thread(say, 10), "y");
    ee_iRotateThreadReadyQueue(10);
    ee_kernel_run();
    CHECK_TRACE("y x");
    end();
}

/* --- changing priority --- */

static int other_id;

static void demoter(void *arg)
{
    (void)arg;
    log_str("d1");
    CHECK_EQ(ee_ChangeThreadPriority(EE_TH_SELF, 40), 10); /* below "other": it runs now */
    log_str("d2");
}

static void promoter(void *arg)
{
    (void)arg;
    log_str("p1");
    CHECK_EQ(ee_ChangeThreadPriority(other_id, 1), 30); /* above us: it runs now */
    log_str("p2");
}

static void test_change_priority(void)
{
    EeThreadParam info;
    int id;

    begin();
    ee_StartThread(make_thread(demoter, 10), NULL);
    ee_StartThread(make_thread(say, 20), "other");
    ee_kernel_run();
    CHECK_TRACE("d1 other d2");
    end();

    begin();
    other_id = make_thread(say, 30);
    ee_StartThread(other_id, "other");
    ee_StartThread(make_thread(promoter, 10), NULL);
    ee_kernel_run();
    CHECK_TRACE("p1 other p2");
    /* A restart goes back to the initial priority. */
    CHECK_EQ(ee_ReferThreadStatus(other_id, &info), EE_THS_DORMANT);
    CHECK_EQ(info.initPriority, 30);
    end();

    begin();
    id = make_thread(say, 10);
    CHECK_EQ(ee_ChangeThreadPriority(id, 5), -1); /* dormant */
    CHECK_EQ(ee_ChangeThreadPriority(EE_TH_SELF, 5), -1); /* the host isn't a thread */
    ee_StartThread(id, "x");
    CHECK_EQ(ee_ChangeThreadPriority(id, 128), -1);
    CHECK_EQ(ee_ChangeThreadPriority(id, 5), 10);
    CHECK_EQ(ee_ReferThreadStatus(id, &info), EE_THS_READY);
    CHECK_EQ(info.currentPriority, 5);
    end();
}

/* --- interrupts: a vsync-driven frame loop --- */

static int vsync_sema;
static int frames;

static void vsync_handler(void *arg)
{
    (void)arg;
    CHECK_EQ(ee_iSignalSema(vsync_sema), vsync_sema);
}

static void game_main(void *arg)
{
    (void)arg;
    for (;;) {
        log_fmt("f", frames++);
        ee_WaitSema(vsync_sema);
    }
}

static void game_sub(void *arg)
{
    (void)arg;
    for (;;) {
        log_str("sub");
        ee_SleepThread();
    }
}

static int sub_id;

static void wake_sub(void *arg)
{
    (void)arg;
    ee_iWakeupThread(sub_id);
}

static void main_with_irq(void *arg)
{
    (void)arg;
    log_str("m1");
    ee_kernel_interrupt(wake_sub, NULL); /* the switch waits for the handler */
    log_str("m2");
}

static void test_interrupts(void)
{
    begin();
    frames = 0;
    vsync_sema = make_sema(0, 1);
    ee_StartThread(make_thread(game_main, 10), NULL);
    for (int i = 0; i < 3; i++) {
        CHECK_EQ(ee_kernel_run(), 0);
        ee_kernel_interrupt(vsync_handler, NULL);
    }
    ee_kernel_run();
    CHECK_TRACE("f0 f1 f2 f3");
    CHECK_EQ(ee_GetThreadId(), -1);
    end();

    begin();
    sub_id = make_thread(game_sub, 5);
    ee_StartThread(sub_id, NULL);
    ee_StartThread(make_thread(main_with_irq, 10), NULL);
    ee_kernel_run();
    CHECK_TRACE("sub m1 sub m2");
    end();
}

/* --- interrupt points --- */

static volatile int flag;

static void spinner(void *arg)
{
    (void)arg;
    while (!flag)
        ee_kernel_interrupt_point();
    log_str("spun");
}

static void test_interrupt_point(void)
{
    begin();
    flag = 0;
    ee_StartThread(make_thread(spinner, 100), NULL);
    CHECK_EQ(ee_kernel_run(), 1);
    CHECK_EQ(ee_kernel_run(), 1);
    flag = 1;
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_TRACE("spun");
    ee_kernel_interrupt_point(); /* no-op from the host */
    end();
}

/* --- exit, restart, terminate, delete --- */

static void exits_early(void *arg)
{
    log_str(arg);
    ee_ExitThread();
    log_str("unreachable");
}

static void deletes_self(void *arg)
{
    (void)arg;
    log_fmt("id", ee_GetThreadId());
    ee_ExitDeleteThread();
    log_str("unreachable");
}

static void test_lifecycle(void)
{
    int id, sleeper_id;

    begin();
    id = make_thread(exits_early, 10);
    CHECK_EQ(ee_StartThread(id, "first"), id);
    CHECK_EQ(ee_StartThread(id, "twice"), -1); /* already started */
    ee_kernel_run();
    CHECK_EQ(ee_StartThread(id, "second"), id); /* restarts from the top */
    ee_kernel_run();
    CHECK_TRACE("first second");

    /* A thread deleting itself frees its id. */
    trace[0] = '\0';
    CHECK_EQ(ee_StartThread(make_thread(deletes_self, 10), NULL), 2);
    ee_kernel_run();
    CHECK_TRACE("id2");
    CHECK_EQ(ee_ReferThreadStatus(2, NULL), -1);
    CHECK_EQ(make_thread(say, 10), 2);

    /* Terminating a sleeping thread abandons it; a restart begins anew. */
    trace[0] = '\0';
    sleeper_id = make_thread(sleeper, 10);
    ee_StartThread(sleeper_id, NULL);
    ee_kernel_run();
    CHECK_EQ(ee_DeleteThread(sleeper_id), -1); /* not dormant */
    CHECK_EQ(ee_TerminateThread(sleeper_id), sleeper_id);
    CHECK_EQ(ee_TerminateThread(sleeper_id), -1);
    CHECK_EQ(ee_ReferThreadStatus(sleeper_id, NULL), EE_THS_DORMANT);
    ee_StartThread(sleeper_id, NULL);
    ee_kernel_run();
    ee_WakeupThread(sleeper_id);
    ee_kernel_run();
    CHECK_TRACE("z3 woke");

    /* Terminating a semaphore waiter takes it off the queue. */
    trace[0] = '\0';
    sema = make_sema(0, 1);
    id = make_thread(waiter, 10);
    ee_StartThread(id, "w");
    ee_kernel_run();
    CHECK_EQ(ee_TerminateThread(id), id);
    {
        EeSemaParam info;
        ee_ReferSemaStatus(sema, &info);
        CHECK_EQ(info.numWaitThreads, 0);
    }
    ee_SignalSema(sema);
    ee_kernel_run();
    CHECK_TRACE("w");
    CHECK_EQ(ee_DeleteThread(id), id);
    CHECK_EQ(ee_DeleteThread(id), -1);
    end();
}

/* --- errors from the host and bad arguments --- */

static void test_errors(void)
{
    EeThreadParam p;

    CHECK_EQ(ee_CreateThread(NULL), -1); /* before init */
    CHECK_EQ(ee_kernel_run(), 0);
    begin();
    CHECK_EQ(ee_kernel_init(0), -1);
    CHECK_EQ(ee_SleepThread(), -1);
    CHECK_EQ(ee_CreateThread(NULL), -1);
    memset(&p, 0, sizeof(p));
    p.entry = say;
    p.initPriority = 128;
    CHECK_EQ(ee_CreateThread(&p), -1);
    p.entry = NULL;
    p.initPriority = 1;
    CHECK_EQ(ee_CreateThread(&p), -1);
    CHECK_EQ(ee_StartThread(0, NULL), -1);
    CHECK_EQ(ee_StartThread(EE_MAX_THREADS, NULL), -1);
    CHECK_EQ(ee_WakeupThread(0), -1);
    CHECK_EQ(ee_ReferThreadStatus(0, NULL), -1);
    CHECK_EQ(ee_SignalSema(0), -1);
    CHECK_EQ(ee_WaitSema(EE_MAX_SEMAS), -1);
    for (int i = 1; i < EE_MAX_THREADS; i++)
        CHECK_EQ(make_thread(say, 1), i);
    CHECK_EQ(make_thread(say, 1), -1);
    end();
}

/* --- determinism --- */

static void worker(void *arg)
{
    for (int i = 0; i < 4; i++) {
        log_str(arg);
        if (i & 1)
            ee_WaitSema(sema);
        else
            ee_RotateThreadReadyQueue(20);
    }
}

static void run_mixed(char *out, size_t size)
{
    begin();
    sema = make_sema(0, 8);
    ee_StartThread(make_thread(worker, 20), "p");
    ee_StartThread(make_thread(worker, 20), "q");
    ee_StartThread(make_thread(worker, 10), "r");
    for (int i = 0; i < 6; i++) {
        ee_kernel_run();
        ee_iSignalSema(sema);
    }
    ee_kernel_run();
    snprintf(out, size, "%s", trace);
    end();
}

static void test_determinism(void)
{
    char first[512], second[512];
    run_mixed(first, sizeof(first));
    run_mixed(second, sizeof(second));
    CHECK(first[0] != '\0');
    CHECK_EQ(strcmp(first, second), 0);
}

int main(void)
{
    test_priority_order();
    test_preempt_on_start();
    test_sleep_wakeup();
    test_semaphores();
    test_rotate();
    test_change_priority();
    test_interrupts();
    test_interrupt_point();
    test_lifecycle();
    test_errors();
    test_determinism();
    return check_finish("test_ee_kernel");
}
