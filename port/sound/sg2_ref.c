/* The Sound driver on the IOP interpreter: see sg2_ref.h. */
#include "sg2_ref.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum {
    MAX_THREADS = 8,
    STACK_AREA = 0x1D0000,   /* thread stacks, allocated upwards */
    STACK_AREA_END = 0x1F0000,
    MAIN_STACK_TOP = 0x1F8000, /* the start routine, and interrupt handlers below */
    IRQ_STACK_TOP = 0x1FC000,
    MAX_STEPS = 50000000
};

enum thread_state { T_DORMANT, T_READY, T_SLEEP, T_SERVING };

struct thread {
    uint32_t entry, stack_top;
    int priority;
    enum thread_state state;
    int wakeups;
    struct iop_regs regs;
};

struct handler {
    struct sg2_ref *ref;
    uint32_t func, arg;
};

/* What an import does; indexed by syscall code. */
enum hle {
    H_UNKNOWN,
    H_SD_INIT, H_SD_SET_PARAM, H_SD_GET_PARAM, H_SD_SET_SWITCH, H_SD_SET_ADDR, H_SD_GET_ADDR,
    H_SD_SET_CORE_ATTR, H_SD_VOICE_TRANS, H_SD_BLOCK_TRANS, H_SD_VOICE_TRANS_STATUS,
    H_SD_BLOCK_TRANS_STATUS, H_SD_SET_EFFECT_ATTR, H_SD_SET_TRANS_INTR_HANDLER,
    H_SIF_INIT_RPC, H_SIF_REGISTER_RPC, H_SIF_SET_RPC_QUEUE, H_SIF_RPC_LOOP,
    H_MEMCPY, H_MEMSET, H_STRTOL,
    H_CREATE_THREAD, H_START_THREAD, H_GET_THREAD_ID, H_SLEEP_THREAD, H_WAKEUP_THREAD, H_DELAY_THREAD
};

static const struct {
    const char *library;
    uint16_t index;
    enum hle hle;
} imports[] = {
    { "libsd", 4, H_SD_INIT },
    { "libsd", 5, H_SD_SET_PARAM },
    { "libsd", 6, H_SD_GET_PARAM },
    { "libsd", 7, H_SD_SET_SWITCH },
    { "libsd", 9, H_SD_SET_ADDR },
    { "libsd", 10, H_SD_GET_ADDR },
    { "libsd", 11, H_SD_SET_CORE_ATTR },
    { "libsd", 17, H_SD_VOICE_TRANS },
    { "libsd", 18, H_SD_BLOCK_TRANS },
    { "libsd", 19, H_SD_VOICE_TRANS_STATUS },
    { "libsd", 20, H_SD_BLOCK_TRANS_STATUS },
    { "libsd", 23, H_SD_SET_EFFECT_ATTR },
    { "libsd", 26, H_SD_SET_TRANS_INTR_HANDLER },
    { "sifcmd", 14, H_SIF_INIT_RPC },
    { "sifcmd", 17, H_SIF_REGISTER_RPC },
    { "sifcmd", 19, H_SIF_SET_RPC_QUEUE },
    { "sifcmd", 22, H_SIF_RPC_LOOP },
    { "sysclib", 12, H_MEMCPY },
    { "sysclib", 14, H_MEMSET },
    { "sysclib", 36, H_STRTOL },
    { "thbase", 4, H_CREATE_THREAD },
    { "thbase", 6, H_START_THREAD },
    { "thbase", 20, H_GET_THREAD_ID },
    { "thbase", 24, H_SLEEP_THREAD },
    { "thbase", 25, H_WAKEUP_THREAD },
    { "thbase", 33, H_DELAY_THREAD },
};

struct sg2_ref {
    struct iop_cpu cpu;
    struct irx_module mod;
    enum hle hle[IRX_MAX_IMPORTS + 1];
    const struct sd_ops *sd;
    void *sd_user;
    struct thread threads[MAX_THREADS];
    int nthreads;
    int current; /* index into threads, -1 for the start routine */
    uint32_t next_stack;
    uint32_t rpc_func, rpc_buf; /* from sceSifRegisterRpc */
    int rpc_thread;
    struct handler handlers[2];
    char error[160];
};

static void fail(struct sg2_ref *ref, const char *what)
{
    if (!ref->error[0])
        snprintf(ref->error, sizeof ref->error, "%s (pc %08X: %s)", what, (unsigned)ref->cpu.fault_pc,
                 iop_cpu_status_string(ref->cpu.status));
    iop_cpu_stop(&ref->cpu);
}

static uint32_t arg(struct sg2_ref *ref, int i)
{
    if (i < 4)
        return ref->cpu.regs.r[IOP_A0 + i];
    return iop_cpu_read32(&ref->cpu, ref->cpu.regs.r[IOP_SP] + 4u * (uint32_t)i);
}

static uint8_t *iop_ptr(struct sg2_ref *ref, uint32_t addr, uint32_t size)
{
    return iop_cpu_ptr(&ref->cpu, addr, size);
}

static int trans_handler(int channel, void *p)
{
    struct handler *h = p;
    struct sg2_ref *ref = h->ref;
    uint32_t args[2] = { (uint32_t)channel, h->arg }, ret = 0;
    iop_cpu_status st = iop_cpu_call(&ref->cpu, h->func, IRQ_STACK_TOP - 0x10, args, 2, MAX_STEPS, &ret);
    if (st != IOP_CPU_RETURNED)
        fail(ref, "transfer handler did not return");
    return (int)ret;
}

static int ready_thread(struct sg2_ref *ref)
{
    int best = -1;
    for (int i = 0; i < ref->nthreads; i++)
        if (ref->threads[i].state == T_READY &&
            (best < 0 || ref->threads[i].priority < ref->threads[best].priority))
            best = i;
    return best;
}

/* Puts thread `t` in the ready state; stops the running code if it should
 * be preempted. */
static void make_ready(struct sg2_ref *ref, int t)
{
    ref->threads[t].state = T_READY;
    if (ref->current >= 0 && ref->threads[t].priority < ref->threads[ref->current].priority)
        iop_cpu_stop(&ref->cpu);
}

static void hook(struct iop_cpu *cpu, uint32_t code, void *user)
{
    struct sg2_ref *ref = user;
    const struct sd_ops *sd = ref->sd;
    void *su = ref->sd_user;
    uint32_t *v0 = &cpu->regs.r[IOP_V0];
    enum hle h = code <= (uint32_t)ref->mod.import_count ? ref->hle[code] : H_UNKNOWN;

    switch (h) {
    case H_UNKNOWN: fail(ref, "call to an unknown import"); break;
    case H_SD_INIT: *v0 = (uint32_t)sd->init(su, (int)arg(ref, 0)); break;
    case H_SD_SET_PARAM: sd->set_param(su, (uint16_t)arg(ref, 0), (uint16_t)arg(ref, 1)); break;
    case H_SD_GET_PARAM: *v0 = sd->get_param(su, (uint16_t)arg(ref, 0)); break;
    case H_SD_SET_SWITCH: sd->set_switch(su, (uint16_t)arg(ref, 0), arg(ref, 1)); break;
    case H_SD_SET_ADDR: sd->set_addr(su, (uint16_t)arg(ref, 0), arg(ref, 1)); break;
    case H_SD_GET_ADDR: *v0 = sd->get_addr(su, (uint16_t)arg(ref, 0)); break;
    case H_SD_SET_CORE_ATTR: sd->set_core_attr(su, (uint16_t)arg(ref, 0), (uint16_t)arg(ref, 1)); break;
    case H_SD_VOICE_TRANS: {
        uint32_t size = arg(ref, 4);
        *v0 = (uint32_t)sd->voice_trans(su, (int16_t)arg(ref, 0), (uint16_t)arg(ref, 1),
                                        iop_ptr(ref, arg(ref, 2), size), arg(ref, 3), size);
        break;
    }
    case H_SD_BLOCK_TRANS: {
        uint32_t size = arg(ref, 3);
        *v0 = (uint32_t)sd->block_trans(su, (int16_t)arg(ref, 0), (uint16_t)arg(ref, 1),
                                        arg(ref, 2) ? iop_ptr(ref, arg(ref, 2), size) : 0, size);
        break;
    }
    case H_SD_VOICE_TRANS_STATUS:
        *v0 = sd->voice_trans_status(su, (int16_t)arg(ref, 0), (int16_t)arg(ref, 1));
        break;
    case H_SD_BLOCK_TRANS_STATUS:
        *v0 = sd->block_trans_status(su, (int16_t)arg(ref, 0), (int16_t)arg(ref, 1));
        break;
    case H_SD_SET_EFFECT_ATTR: {
        const uint8_t *p = iop_ptr(ref, arg(ref, 1), 20);
        struct sd_effect_attr a;
        if (!p) {
            fail(ref, "effect attributes outside IOP memory");
            break;
        }
        a.core = (int32_t)iop_cpu_read32(cpu, arg(ref, 1));
        a.mode = (int32_t)iop_cpu_read32(cpu, arg(ref, 1) + 4);
        a.depth_l = (int16_t)(p[8] | p[9] << 8);
        a.depth_r = (int16_t)(p[10] | p[11] << 8);
        a.delay = (int32_t)iop_cpu_read32(cpu, arg(ref, 1) + 12);
        a.feedback = (int32_t)iop_cpu_read32(cpu, arg(ref, 1) + 16);
        *v0 = (uint32_t)sd->set_effect_attr(su, (int)arg(ref, 0), &a);
        break;
    }
    case H_SD_SET_TRANS_INTR_HANDLER: {
        uint32_t ch = arg(ref, 0);
        if (ch > 1) {
            fail(ref, "transfer handler for an unknown channel");
            break;
        }
        struct handler *hd = &ref->handlers[ch];
        *v0 = hd->func;
        hd->ref = ref;
        hd->func = arg(ref, 1);
        hd->arg = arg(ref, 2);
        sd->set_trans_intr_handler(su, (int)ch, hd->func ? trans_handler : 0, hd->func ? hd : 0);
        break;
    }
    case H_SIF_INIT_RPC:
    case H_SIF_SET_RPC_QUEUE: *v0 = 0; break;
    case H_SIF_REGISTER_RPC:
        if (arg(ref, 1) != SG2_RPC_SERVER || ref->rpc_func) {
            fail(ref, "unexpected RPC server");
            break;
        }
        ref->rpc_func = arg(ref, 2);
        ref->rpc_buf = arg(ref, 3);
        ref->rpc_thread = ref->current;
        *v0 = 0;
        break;
    case H_SIF_RPC_LOOP:
        if (ref->current < 0) {
            fail(ref, "RPC loop outside a thread");
            break;
        }
        ref->threads[ref->current].state = T_SERVING;
        iop_cpu_stop(cpu);
        break;
    case H_MEMCPY:
    case H_MEMSET: {
        uint32_t dst = arg(ref, 0), n = arg(ref, 2);
        uint8_t *d = iop_ptr(ref, dst, n);
        const uint8_t *s = h == H_MEMCPY ? iop_ptr(ref, arg(ref, 1), n) : 0;
        if (!d || (h == H_MEMCPY && !s)) {
            fail(ref, h == H_MEMCPY ? "memcpy outside IOP memory" : "memset outside IOP memory");
            break;
        }
        if (h == H_MEMCPY)
            memmove(d, s, n);
        else
            memset(d, (int)(arg(ref, 1) & 0xFF), n);
        *v0 = dst;
        break;
    }
    case H_STRTOL: {
        uint32_t s = arg(ref, 0);
        char buf[32];
        int i = 0;
        uint8_t *p;
        while (i < 31 && (p = iop_ptr(ref, s + (uint32_t)i, 1)) != 0 && *p)
            buf[i++] = (char)*p;
        buf[i] = 0;
        *v0 = (uint32_t)strtol(buf, 0, (int)arg(ref, 2));
        if (arg(ref, 1))
            fail(ref, "strtol end pointer not supported");
        break;
    }
    case H_CREATE_THREAD: {
        uint32_t p = arg(ref, 0);
        uint32_t stack = iop_cpu_read32(cpu, p + 12);
        if (ref->nthreads == MAX_THREADS || stack > STACK_AREA_END - ref->next_stack) {
            fail(ref, "too many threads");
            break;
        }
        struct thread *t = &ref->threads[ref->nthreads++];
        memset(t, 0, sizeof *t);
        t->entry = iop_cpu_read32(cpu, p + 8);
        t->priority = (int)iop_cpu_read32(cpu, p + 16);
        ref->next_stack += (stack + 15) & ~15u;
        t->stack_top = ref->next_stack;
        t->state = T_DORMANT;
        *v0 = (uint32_t)ref->nthreads; /* thread ids are 1-based */
        break;
    }
    case H_START_THREAD: {
        uint32_t id = arg(ref, 0);
        if (id < 1 || id > (uint32_t)ref->nthreads || ref->threads[id - 1].state != T_DORMANT) {
            fail(ref, "StartThread on a bad thread");
            break;
        }
        struct thread *t = &ref->threads[id - 1];
        memset(&t->regs, 0, sizeof t->regs);
        t->regs.r[IOP_A0] = arg(ref, 1);
        t->regs.r[IOP_SP] = t->stack_top - 0x10;
        t->regs.r[IOP_GP] = ref->mod.gp;
        t->regs.r[IOP_RA] = IOP_CPU_RETURN_ADDR;
        t->regs.pc = t->entry;
        t->regs.next_pc = t->entry + 4;
        make_ready(ref, (int)id - 1);
        *v0 = 0;
        break;
    }
    case H_GET_THREAD_ID: *v0 = (uint32_t)(ref->current + 1); break;
    case H_SLEEP_THREAD: {
        struct thread *t = ref->current >= 0 ? &ref->threads[ref->current] : 0;
        if (!t) {
            fail(ref, "SleepThread outside a thread");
            break;
        }
        *v0 = 0;
        if (t->wakeups > 0) {
            t->wakeups--;
            break;
        }
        t->state = T_SLEEP;
        iop_cpu_stop(cpu);
        break;
    }
    case H_WAKEUP_THREAD: {
        uint32_t id = arg(ref, 0);
        if (id < 1 || id > (uint32_t)ref->nthreads) {
            fail(ref, "WakeupThread on a bad thread");
            break;
        }
        if (ref->threads[id - 1].state == T_SLEEP)
            make_ready(ref, (int)id - 1);
        else
            ref->threads[id - 1].wakeups++;
        *v0 = 0;
        break;
    }
    case H_DELAY_THREAD: *v0 = 0; break;
    }
}

/* Runs ready threads, highest priority first, until all wait. */
static int schedule(struct sg2_ref *ref)
{
    int t;
    while (!ref->error[0] && (t = ready_thread(ref)) >= 0) {
        struct thread *th = &ref->threads[t];
        ref->current = t;
        ref->cpu.regs = th->regs;
        iop_cpu_status st = iop_cpu_run(&ref->cpu, MAX_STEPS);
        th->regs = ref->cpu.regs;
        if (ref->error[0])
            break;
        if (st == IOP_CPU_RETURNED)
            th->state = T_DORMANT; /* the thread returned: it exits */
        else if (st != IOP_CPU_STOPPED)
            fail(ref, "thread faulted");
        /* Stopped: blocked (state already changed), or preempted (still ready). */
    }
    ref->current = -1;
    return ref->error[0] ? -1 : 0;
}

int sg2_ref_open(struct sg2_ref **out, const uint8_t *irx, size_t size, uint8_t *iop_ram, const struct sd_ops *sd,
                 void *sd_user)
{
    struct sg2_ref *ref = calloc(1, sizeof *ref);
    *out = ref;
    if (!ref)
        return -1;
    ref->sd = sd;
    ref->sd_user = sd_user;
    ref->current = -1;
    ref->next_stack = STACK_AREA;
    iop_cpu_init(&ref->cpu, iop_ram, hook, ref);

    irx_status st = irx_load(irx, size, iop_ram, SG2_REF_BASE, &ref->mod);
    if (st != IRX_OK) {
        snprintf(ref->error, sizeof ref->error, "loading the driver: %s", irx_status_string(st));
        return -1;
    }
    if (SG2_REF_BASE + ref->mod.image_size > STACK_AREA) {
        snprintf(ref->error, sizeof ref->error, "the driver is too big for the oracle's memory map");
        return -1;
    }
    for (int i = 0; i < ref->mod.import_count; i++)
        for (size_t k = 0; k < sizeof imports / sizeof imports[0]; k++)
            if (ref->mod.imports[i].index == imports[k].index &&
                strcmp(ref->mod.imports[i].library, imports[k].library) == 0)
                ref->hle[i + 1] = imports[k].hle;

    /* start(argc = 0): the default thread priority. */
    uint32_t args[2] = { 0, 0 }, ret = 0;
    ref->cpu.regs.r[IOP_GP] = ref->mod.gp;
    iop_cpu_status cs = iop_cpu_call(&ref->cpu, ref->mod.entry, MAIN_STACK_TOP - 0x10, args, 2, MAX_STEPS, &ret);
    if (ref->error[0])
        return -1;
    if (cs != IOP_CPU_RETURNED || ret != 0) {
        snprintf(ref->error, sizeof ref->error, "the driver's start routine failed (%s, %u)",
                 iop_cpu_status_string(cs), (unsigned)ret);
        return -1;
    }
    if (schedule(ref) != 0)
        return -1;
    if (!ref->rpc_func || ref->rpc_thread < 0 || ref->threads[ref->rpc_thread].state != T_SERVING) {
        snprintf(ref->error, sizeof ref->error, "the driver did not start its RPC server");
        return -1;
    }
    return 0;
}

void sg2_ref_close(struct sg2_ref *ref)
{
    free(ref);
}

int sg2_ref_rpc(struct sg2_ref *ref, const struct sg2_cmd *cmds, int count, uint8_t reply[SG2_REPLY_SIZE])
{
    if (ref->error[0] || count < 0 || count > SG2_MAX_COMMANDS)
        return -1;
    uint8_t *buf = iop_ptr(ref, ref->rpc_buf, (uint32_t)count * 16);
    if (!buf) {
        fail(ref, "RPC buffer outside IOP memory");
        return -1;
    }
    for (int i = 0; i < count; i++) {
        uint32_t w[4] = { cmds[i].command, cmds[i].arg1, cmds[i].arg2, cmds[i].arg3 };
        for (int k = 0; k < 4; k++)
            for (int b = 0; b < 4; b++)
                buf[i * 16 + k * 4 + b] = (uint8_t)(w[k] >> (8 * b));
    }

    /* The request handler runs on the RPC thread, below its waiting frame. */
    struct thread *rt = &ref->threads[ref->rpc_thread];
    uint32_t args[3] = { 0, ref->rpc_buf, (uint32_t)count * 16 }, ret = 0;
    ref->current = ref->rpc_thread;
    iop_cpu_status st = iop_cpu_call(&ref->cpu, ref->rpc_func, rt->regs.r[IOP_SP] - 0x100, args, 3, MAX_STEPS, &ret);
    ref->current = -1;
    if (ref->error[0])
        return -1;
    if (st != IOP_CPU_RETURNED) {
        fail(ref, "the request handler did not return");
        return -1;
    }
    const uint8_t *r = iop_ptr(ref, ret, SG2_REPLY_SIZE);
    if (!r) {
        fail(ref, "the reply is outside IOP memory");
        return -1;
    }
    memcpy(reply, r, SG2_REPLY_SIZE);
    return schedule(ref);
}

const char *sg2_ref_error(const struct sg2_ref *ref)
{
    return ref->error;
}

const struct irx_module *sg2_ref_module(const struct sg2_ref *ref)
{
    return &ref->mod;
}
