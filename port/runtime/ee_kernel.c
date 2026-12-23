#include "ee_kernel.h"

#include "fiber.h"

#include <string.h>

typedef struct Thread Thread;

typedef struct Queue {
    Thread *head, *tail;
} Queue;

struct Thread {
    int used;
    int id;
    EeThreadParam param; /* as created */
    int priority;
    int status;
    int wait_type;
    int wait_id;
    int wakeup_count;
    int wait_result;
    int delaying;      /* in DelayThread until wake_time */
    int intr_disabled; /* DIntr state; the EE keeps it per thread context */
    uint64_t wake_time, delay_seq;
    void *start_arg;
    Fiber *fiber;
    /* Links in the one queue the thread is on: a ready queue while it is
     * ready or running, a semaphore's wait queue while it waits on one. */
    Thread *prev, *next;
};

typedef struct Sema {
    int used;
    EeSemaParam param; /* as created */
    int count;
    int waiting;
    Queue waiters;
} Sema;

static struct {
    int ready_to_run;
    size_t stack_size;
    Fiber *host;
    Thread *current; /* NULL while the host runs */
    int interrupt_depth;
    Fiber *graveyard; /* fiber of a thread that deleted itself */
    Queue ready[EE_MAX_PRIORITY + 1];
    uint64_t now, delay_seq;
    int host_intr_disabled;
    uint32_t intc_mask, intc_pending;
    int next_handler_id;
    struct {
        int id;
        int (*fn)(int cause);
    } handlers[EE_INTC_CAUSES][EE_MAX_INTC_HANDLERS];
    Thread threads[EE_MAX_THREADS]; /* index = id; 0 unused */
    Sema semas[EE_MAX_SEMAS];       /* index = id; 0 unused */
} k;

/* Queues */

static void queue_push(Queue *q, Thread *t)
{
    t->next = NULL;
    t->prev = q->tail;
    if (q->tail)
        q->tail->next = t;
    else
        q->head = t;
    q->tail = t;
}

static void queue_remove(Queue *q, Thread *t)
{
    if (t->prev)
        t->prev->next = t->next;
    else
        q->head = t->next;
    if (t->next)
        t->next->prev = t->prev;
    else
        q->tail = t->prev;
    t->prev = t->next = NULL;
}

static void make_ready(Thread *t)
{
    t->status = EE_THS_READY;
    t->wait_type = 0;
    t->wait_id = 0;
    queue_push(&k.ready[t->priority], t);
}

static Thread *pick(void)
{
    for (int p = 0; p <= EE_MAX_PRIORITY; p++)
        if (k.ready[p].head)
            return k.ready[p].head;
    return NULL;
}

/* Switching */

static void collect_graveyard(void)
{
    if (k.graveyard) {
        fiber_destroy(k.graveyard);
        k.graveyard = NULL;
    }
}

/* Makes next (NULL for the host) the running context. With final set, the
 * current thread is never resumed from here. */
static void switch_from(Fiber *from, Thread *next, int final)
{
    Fiber *to = next ? next->fiber : k.host;

    if (next)
        next->status = EE_THS_RUN;
    k.current = next;
    if (from == to)
        return;
    if (final)
        fiber_exit_to(from, to);
    else
        fiber_switch(from, to);
    collect_graveyard();
}

static void switch_to(Thread *next, int final)
{
    switch_from(k.current ? k.current->fiber : k.host, next, final);
}

/* Switches if a thread outranks the running one. Only a running thread
 * outside an interrupt handler switches. */
static void reschedule(void)
{
    Thread *best;

    if (!k.current || k.interrupt_depth)
        return;
    best = pick();
    if (best && best != k.current) {
        k.current->status = EE_THS_READY;
        switch_to(best, 0);
    }
}

static int may_block(void)
{
    return k.current && !k.interrupt_depth;
}

/* Takes the running thread off its ready queue and runs the next one. */
static void block_current(int wait_type, int wait_id, Queue *wait_queue)
{
    Thread *t = k.current;

    queue_remove(&k.ready[t->priority], t);
    t->status = EE_THS_WAIT;
    t->wait_type = wait_type;
    t->wait_id = wait_id;
    if (wait_queue)
        queue_push(wait_queue, t);
    switch_to(pick(), 0);
}

static void exit_current(int delete_self)
{
    Thread *t = k.current;
    Fiber *self = t->fiber;

    queue_remove(&k.ready[t->priority], t);
    t->status = EE_THS_DORMANT;
    if (delete_self) {
        /* Freed by whichever context runs next. */
        k.graveyard = self;
        t->fiber = NULL;
        t->used = 0;
    }
    switch_from(self, pick(), 1);
}

static void thread_main(void *arg)
{
    Thread *t = arg;

    collect_graveyard();
    t->param.entry(t->start_arg);
    exit_current(0);
}

/* Lookups */

static Thread *thread_get(int id, int allow_self)
{
    if (!k.ready_to_run)
        return NULL;
    if (id == EE_TH_SELF)
        return allow_self ? k.current : NULL;
    if (id < 1 || id >= EE_MAX_THREADS || !k.threads[id].used)
        return NULL;
    return &k.threads[id];
}

static Sema *sema_get(int id)
{
    if (!k.ready_to_run || id < 1 || id >= EE_MAX_SEMAS || !k.semas[id].used)
        return NULL;
    return &k.semas[id];
}

/* Kernel */

int ee_kernel_init(size_t host_stack_size)
{
    if (k.ready_to_run)
        return -1;
    memset(&k, 0, sizeof(k));
    k.host = fiber_init_thread();
    if (!k.host)
        return -1;
    k.stack_size = host_stack_size ? host_stack_size : EE_DEFAULT_HOST_STACK;
    k.ready_to_run = 1;
    return 0;
}

void ee_kernel_shutdown(void)
{
    if (!k.ready_to_run || k.current)
        return;
    collect_graveyard();
    for (int i = 1; i < EE_MAX_THREADS; i++)
        fiber_destroy(k.threads[i].fiber);
    fiber_exit_thread(k.host);
    memset(&k, 0, sizeof(k));
}

int ee_kernel_run(void)
{
    Thread *t;

    if (!k.ready_to_run || k.current || k.interrupt_depth)
        return 0;
    t = pick();
    if (t)
        switch_to(t, 0);
    return pick() != NULL;
}

void ee_kernel_interrupt(void (*handler)(void *arg), void *arg)
{
    k.interrupt_depth++;
    handler(arg);
    k.interrupt_depth--;
    reschedule();
}

void ee_kernel_interrupt_point(void)
{
    if (!may_block())
        return;
    k.current->status = EE_THS_READY;
    switch_to(NULL, 0);
}

/* Threads */

int ee_CreateThread(const EeThreadParam *param)
{
    if (!k.ready_to_run || !param || !param->entry || param->initPriority < 0 ||
        param->initPriority > EE_MAX_PRIORITY)
        return -1;
    for (int id = 1; id < EE_MAX_THREADS; id++) {
        Thread *t = &k.threads[id];
        if (t->used)
            continue;
        memset(t, 0, sizeof(*t));
        t->used = 1;
        t->id = id;
        t->param = *param;
        t->priority = param->initPriority;
        t->status = EE_THS_DORMANT;
        return id;
    }
    return -1;
}

int ee_DeleteThread(int id)
{
    Thread *t = thread_get(id, 0);

    if (!t || t == k.current || t->status != EE_THS_DORMANT)
        return -1;
    fiber_destroy(t->fiber);
    t->fiber = NULL;
    t->used = 0;
    return id;
}

int ee_StartThread(int id, void *arg)
{
    Thread *t = thread_get(id, 0);

    if (!t || t->status != EE_THS_DORMANT)
        return -1;
    /* A thread that ran before starts over on a fresh context. */
    if (t->fiber ? !fiber_reset(t->fiber, thread_main, t)
                 : !(t->fiber = fiber_create(k.stack_size, thread_main, t))) {
        t->fiber = NULL;
        return -1;
    }
    t->start_arg = arg;
    t->intr_disabled = 0;
    t->priority = t->param.initPriority;
    t->wakeup_count = 0;
    make_ready(t);
    reschedule();
    return id;
}

void ee_ExitThread(void)
{
    if (may_block())
        exit_current(0);
}

void ee_ExitDeleteThread(void)
{
    if (may_block())
        exit_current(1);
}

int ee_iTerminateThread(int id)
{
    Thread *t = thread_get(id, 0);

    if (!t || t == k.current || t->status == EE_THS_DORMANT)
        return -1;
    t->delaying = 0;
    if (t->status == EE_THS_WAIT) {
        if (t->wait_type == EE_TSW_SEMA) {
            Sema *s = &k.semas[t->wait_id];
            queue_remove(&s->waiters, t);
            s->waiting--;
        }
    } else {
        queue_remove(&k.ready[t->priority], t);
    }
    /* Its fiber is abandoned where it stopped and reset on the next start. */
    t->status = EE_THS_DORMANT;
    t->wait_type = 0;
    t->wait_id = 0;
    return id;
}

int ee_TerminateThread(int id)
{
    /* Terminating another thread readies nothing, so no switch follows. */
    return ee_iTerminateThread(id);
}

int ee_iChangeThreadPriority(int id, int priority)
{
    Thread *t = thread_get(id, 1);
    int old;

    if (!t || priority < 0 || priority > EE_MAX_PRIORITY || t->status == EE_THS_DORMANT)
        return -1;
    old = t->priority;
    if (t->status == EE_THS_READY || t->status == EE_THS_RUN) {
        /* Requeued at the back of its new priority, even an unchanged one. */
        queue_remove(&k.ready[old], t);
        t->priority = priority;
        queue_push(&k.ready[priority], t);
    } else {
        t->priority = priority;
    }
    return old;
}

int ee_ChangeThreadPriority(int id, int priority)
{
    int old = ee_iChangeThreadPriority(id, priority);
    if (old >= 0)
        reschedule();
    return old;
}

int ee_iRotateThreadReadyQueue(int priority)
{
    Queue *q;
    Thread *t;

    if (!k.ready_to_run || priority < 0 || priority > EE_MAX_PRIORITY)
        return -1;
    q = &k.ready[priority];
    t = q->head;
    if (t && t != q->tail) {
        queue_remove(q, t);
        queue_push(q, t);
    }
    return priority;
}

int ee_RotateThreadReadyQueue(int priority)
{
    int result = ee_iRotateThreadReadyQueue(priority);
    if (result >= 0)
        reschedule();
    return result;
}

int ee_GetThreadId(void)
{
    return k.current ? k.current->id : -1;
}

int ee_iReferThreadStatus(int id, EeThreadParam *info)
{
    Thread *t = thread_get(id, 1);

    if (!t)
        return -1;
    if (info) {
        *info = t->param;
        info->status = t->status;
        info->currentPriority = t->priority;
        info->waitType = t->status == EE_THS_WAIT ? t->wait_type : 0;
        info->waitId = t->status == EE_THS_WAIT ? t->wait_id : 0;
        info->wakeupCount = t->wakeup_count;
    }
    return t->status;
}

int ee_ReferThreadStatus(int id, EeThreadParam *info)
{
    return ee_iReferThreadStatus(id, info);
}

int ee_SleepThread(void)
{
    Thread *t = k.current;

    if (!may_block())
        return -1;
    if (t->wakeup_count > 0)
        t->wakeup_count--;
    else
        block_current(EE_TSW_SLEEP, 0, NULL);
    return t->id;
}

int ee_iWakeupThread(int id)
{
    Thread *t = thread_get(id, 0);

    if (!t || t == k.current || t->status == EE_THS_DORMANT)
        return -1;
    if (t->status == EE_THS_WAIT && t->wait_type == EE_TSW_SLEEP && !t->delaying)
        make_ready(t);
    else
        t->wakeup_count++;
    return id;
}

int ee_WakeupThread(int id)
{
    int result = ee_iWakeupThread(id);
    if (result >= 0)
        reschedule();
    return result;
}

int ee_iCancelWakeupThread(int id)
{
    Thread *t = thread_get(id, 1);
    int count;

    if (!t)
        return -1;
    count = t->wakeup_count;
    t->wakeup_count = 0;
    return count;
}

int ee_CancelWakeupThread(int id)
{
    return ee_iCancelWakeupThread(id);
}

/* Semaphores */

int ee_CreateSema(const EeSemaParam *param)
{
    if (!k.ready_to_run || !param || param->initCount < 0)
        return -1;
    for (int id = 1; id < EE_MAX_SEMAS; id++) {
        Sema *s = &k.semas[id];
        if (s->used)
            continue;
        memset(s, 0, sizeof(*s));
        s->used = 1;
        s->param = *param;
        s->count = param->initCount;
        return id;
    }
    return -1;
}

int ee_DeleteSema(int id)
{
    Sema *s = sema_get(id);

    if (!s)
        return -1;
    /* Waiters wake with an error, in the order they started waiting. */
    while (s->waiters.head) {
        Thread *t = s->waiters.head;
        queue_remove(&s->waiters, t);
        t->wait_result = -1;
        make_ready(t);
    }
    s->used = 0;
    reschedule();
    return id;
}

int ee_iSignalSema(int id)
{
    Sema *s = sema_get(id);

    if (!s)
        return -1;
    if (s->waiters.head) {
        Thread *t = s->waiters.head;
        queue_remove(&s->waiters, t);
        s->waiting--;
        t->wait_result = id;
        make_ready(t);
    } else {
        /* Like the EE kernel, maxCount is not enforced. */
        s->count++;
    }
    return id;
}

int ee_SignalSema(int id)
{
    int result = ee_iSignalSema(id);
    if (result >= 0)
        reschedule();
    return result;
}

int ee_iPollSema(int id)
{
    Sema *s = sema_get(id);

    if (!s || s->count <= 0)
        return -1;
    s->count--;
    return id;
}

int ee_PollSema(int id)
{
    return ee_iPollSema(id);
}

int ee_WaitSema(int id)
{
    Sema *s = sema_get(id);

    if (!s)
        return -1;
    if (s->count > 0) {
        s->count--;
        return id;
    }
    if (!may_block())
        return -1;
    s->waiting++;
    block_current(EE_TSW_SEMA, id, &s->waiters);
    return k.current->wait_result;
}

int ee_iReferSemaStatus(int id, EeSemaParam *info)
{
    Sema *s = sema_get(id);

    if (!s)
        return -1;
    if (info) {
        *info = s->param;
        info->currentCount = s->count;
        info->numWaitThreads = s->waiting;
    }
    return id;
}

int ee_ReferSemaStatus(int id, EeSemaParam *info)
{
    return ee_iReferSemaStatus(id, info);
}

/* Time */

uint64_t ee_kernel_time(void)
{
    return k.now;
}

/* The delayed thread due first, or NULL. */
static Thread *next_due(void)
{
    Thread *best = NULL;

    for (int i = 1; i < EE_MAX_THREADS; i++) {
        Thread *t = &k.threads[i];
        if (!t->used || !t->delaying || t->wake_time > k.now)
            continue;
        if (!best || t->wake_time < best->wake_time ||
            (t->wake_time == best->wake_time && t->delay_seq < best->delay_seq))
            best = t;
    }
    return best;
}

void ee_kernel_advance_time(uint64_t usec)
{
    Thread *t;

    if (!k.ready_to_run)
        return;
    k.now += usec;
    while ((t = next_due()) != NULL) {
        t->delaying = 0;
        make_ready(t);
    }
    reschedule();
}

int ee_DelayThread(unsigned int usec)
{
    Thread *t = k.current;

    if (!may_block())
        return -1;
    if (usec == 0)
        return 0;
    t->delaying = 1;
    t->wake_time = k.now + usec;
    t->delay_seq = k.delay_seq++;
    block_current(EE_TSW_SLEEP, 0, NULL);
    return 0;
}

/* Interrupts */

static int cause_ok(int cause)
{
    return k.ready_to_run && cause >= 0 && cause < EE_INTC_CAUSES;
}

int ee_AddIntcHandler(int cause, int (*handler)(int cause), int next)
{
    (void)next;
    if (!cause_ok(cause) || !handler)
        return -1;
    for (int i = 0; i < EE_MAX_INTC_HANDLERS; i++) {
        if (k.handlers[cause][i].id == 0) {
            k.handlers[cause][i].id = ++k.next_handler_id;
            k.handlers[cause][i].fn = handler;
            return k.handlers[cause][i].id;
        }
    }
    return -1;
}

int ee_RemoveIntcHandler(int cause, int id)
{
    if (!cause_ok(cause) || id <= 0)
        return -1;
    for (int i = 0; i < EE_MAX_INTC_HANDLERS; i++) {
        if (k.handlers[cause][i].id == id) {
            /* Keep the rest in the order they were added. */
            memmove(&k.handlers[cause][i], &k.handlers[cause][i + 1],
                    (size_t)(EE_MAX_INTC_HANDLERS - i - 1) * sizeof(k.handlers[cause][0]));
            memset(&k.handlers[cause][EE_MAX_INTC_HANDLERS - 1], 0, sizeof(k.handlers[cause][0]));
            return 0;
        }
    }
    return -1;
}

int ee_iEnableIntc(int cause)
{
    uint32_t bit;

    if (!cause_ok(cause))
        return -1;
    bit = 1u << cause;
    if (k.intc_mask & bit)
        return 0;
    k.intc_mask |= bit;
    return 1;
}

int ee_iDisableIntc(int cause)
{
    uint32_t bit;

    if (!cause_ok(cause))
        return -1;
    bit = 1u << cause;
    if (!(k.intc_mask & bit))
        return 0;
    k.intc_mask &= ~bit;
    k.intc_pending &= ~bit;
    return 1;
}

int ee_EnableIntc(int cause)
{
    return ee_iEnableIntc(cause);
}

int ee_DisableIntc(int cause)
{
    return ee_iDisableIntc(cause);
}

static void run_handlers(void *arg)
{
    int cause = *(int *)arg;
    int (*fns[EE_MAX_INTC_HANDLERS])(int);
    int n = 0;

    /* A handler may remove itself; run the list as it was raised. */
    for (int i = 0; i < EE_MAX_INTC_HANDLERS && k.handlers[cause][i].id; i++)
        fns[n++] = k.handlers[cause][i].fn;
    for (int i = 0; i < n; i++)
        fns[i](cause);
}

/* The running context's interrupt-enable state: a thread's own, or the
 * host's. */
static int *intr_disabled(void)
{
    return k.current ? &k.current->intr_disabled : &k.host_intr_disabled;
}

static void deliver(int cause)
{
    ee_kernel_interrupt(run_handlers, &cause);
}

/* Delivers held causes, lowest first, while the running context accepts
 * them. A cause raised inside a handler is delivered after it. */
static void deliver_pending(void)
{
    while (k.intc_pending && !*intr_disabled() && !k.interrupt_depth) {
        int cause = 0;
        while (!(k.intc_pending & (1u << cause)))
            cause++;
        k.intc_pending &= ~(1u << cause);
        deliver(cause);
    }
}

void ee_kernel_raise_intc(int cause)
{
    if (!cause_ok(cause) || !(k.intc_mask & (1u << cause)))
        return;
    k.intc_pending |= 1u << cause;
    deliver_pending();
}

int ee_DIntr(void)
{
    int *flag = intr_disabled();
    int was = !*flag;

    *flag = 1;
    return was;
}

int ee_EIntr(void)
{
    int *flag = intr_disabled();
    int was = !*flag;

    *flag = 0;
    deliver_pending();
    return was;
}

Fiber *ee_kernel_current_fiber(void)
{
    return k.current ? k.current->fiber : NULL;
}

/* shortcut: a thread terminated while on one of these leaks its own fiber. */
void ee_kernel_switch_fiber(Fiber *to)
{
    Thread *t = k.current;
    Fiber *from;

    if (!t)
        return;
    from = t->fiber;
    t->fiber = to;
    fiber_switch(from, to);
}
