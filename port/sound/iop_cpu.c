/* R3000 interpreter: see iop_cpu.h. */
#include "iop_cpu.h"

#include <string.h>

void iop_cpu_init(struct iop_cpu *cpu, uint8_t *ram, iop_syscall_hook hook, void *user)
{
    memset(cpu, 0, sizeof *cpu);
    cpu->ram = ram;
    cpu->hook = hook;
    cpu->hook_user = user;
}

void iop_cpu_stop(struct iop_cpu *cpu)
{
    if (cpu->status == IOP_CPU_RUNNING)
        cpu->status = IOP_CPU_STOPPED;
}

uint8_t *iop_cpu_ptr(struct iop_cpu *cpu, uint32_t addr, uint32_t size)
{
    uint32_t phys = addr & 0x1FFFFFFFu;
    if (phys >= IOP_RAM_SIZE || size > IOP_RAM_SIZE - phys)
        return 0;
    return cpu->ram + phys;
}

static uint32_t get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

uint32_t iop_cpu_read32(struct iop_cpu *cpu, uint32_t addr)
{
    uint8_t *p = iop_cpu_ptr(cpu, addr, 4);
    return p ? get32(p) : 0;
}

void iop_cpu_write32(struct iop_cpu *cpu, uint32_t addr, uint32_t value)
{
    uint8_t *p = iop_cpu_ptr(cpu, addr, 4);
    if (p)
        put32(p, value);
}

static uint8_t *mem(struct iop_cpu *cpu, uint32_t addr, uint32_t size)
{
    uint8_t *p = (addr & (size - 1)) ? 0 : iop_cpu_ptr(cpu, addr, size);
    if (!p && cpu->status == IOP_CPU_RUNNING) {
        cpu->status = IOP_CPU_BAD_ADDRESS;
        cpu->fault_addr = addr;
    }
    return p;
}

static void fault(struct iop_cpu *cpu, iop_cpu_status status)
{
    if (cpu->status == IOP_CPU_RUNNING)
        cpu->status = status;
}

/* Executes the instruction at pc; pc and next_pc advance as for a delay slot. */
static void step(struct iop_cpu *cpu)
{
    struct iop_regs *r = &cpu->regs;
    uint32_t pc = r->pc;
    uint8_t *ip = mem(cpu, pc, 4);
    if (!ip) {
        cpu->fault_pc = pc;
        return;
    }
    uint32_t insn = get32(ip);
    uint32_t rs = insn >> 21 & 31, rt = insn >> 16 & 31, rd = insn >> 11 & 31, sa = insn >> 6 & 31;
    uint32_t s = r->r[rs], t = r->r[rt];
    uint32_t imm = (uint32_t)(int32_t)(int16_t)insn, uimm = insn & 0xFFFF;
    uint32_t addr = s + imm;
    uint32_t delay_target = r->next_pc;
    uint32_t value = 0;
    int write = -1; /* register written this step */
    uint8_t *p;

    /* The branch/jump in this instruction decides where the slot after it goes. */
    uint32_t target = pc + 4 + (imm << 2);
    r->pc = delay_target;
    r->next_pc = delay_target + 4;
#define BRANCH(cond) \
    do { \
        if (cond) \
            r->next_pc = target; \
    } while (0)

    switch (insn >> 26) {
    case 0x00: /* SPECIAL */
        switch (insn & 63) {
        case 0x00: value = t << sa; write = (int)rd; break;
        case 0x02: value = t >> sa; write = (int)rd; break;
        case 0x03: value = (uint32_t)((int32_t)t >> sa); write = (int)rd; break;
        case 0x04: value = t << (s & 31); write = (int)rd; break;
        case 0x06: value = t >> (s & 31); write = (int)rd; break;
        case 0x07: value = (uint32_t)((int32_t)t >> (s & 31)); write = (int)rd; break;
        case 0x08: r->next_pc = s; break;
        case 0x09: r->next_pc = s; value = pc + 8; write = (int)rd; break;
        case 0x0C:
            if (!cpu->hook) {
                fault(cpu, IOP_CPU_NO_HOOK);
                break;
            }
            cpu->hook(cpu, insn >> 6 & 0xFFFFF, cpu->hook_user);
            break;
        case 0x0D: fault(cpu, IOP_CPU_BREAK); break;
        case 0x10: value = r->hi; write = (int)rd; break;
        case 0x11: r->hi = s; break;
        case 0x12: value = r->lo; write = (int)rd; break;
        case 0x13: r->lo = s; break;
        case 0x18: {
            int64_t m = (int64_t)(int32_t)s * (int32_t)t;
            r->lo = (uint32_t)m;
            r->hi = (uint32_t)((uint64_t)m >> 32);
            break;
        }
        case 0x19: {
            uint64_t m = (uint64_t)s * t;
            r->lo = (uint32_t)m;
            r->hi = (uint32_t)(m >> 32);
            break;
        }
        case 0x1A: /* R3000 results for a zero divisor and INT_MIN / -1 */
            if (t == 0) {
                r->lo = (int32_t)s < 0 ? 1u : 0xFFFFFFFFu;
                r->hi = s;
            } else if (s == 0x80000000u && t == 0xFFFFFFFFu) {
                r->lo = s;
                r->hi = 0;
            } else {
                r->lo = (uint32_t)((int32_t)s / (int32_t)t);
                r->hi = (uint32_t)((int32_t)s % (int32_t)t);
            }
            break;
        case 0x1B:
            if (t == 0) {
                r->lo = 0xFFFFFFFFu;
                r->hi = s;
            } else {
                r->lo = s / t;
                r->hi = s % t;
            }
            break;
        case 0x20:
            value = s + t;
            if ((~(s ^ t) & (s ^ value)) >> 31)
                fault(cpu, IOP_CPU_OVERFLOW);
            else
                write = (int)rd;
            break;
        case 0x21: value = s + t; write = (int)rd; break;
        case 0x22:
            value = s - t;
            if (((s ^ t) & (s ^ value)) >> 31)
                fault(cpu, IOP_CPU_OVERFLOW);
            else
                write = (int)rd;
            break;
        case 0x23: value = s - t; write = (int)rd; break;
        case 0x24: value = s & t; write = (int)rd; break;
        case 0x25: value = s | t; write = (int)rd; break;
        case 0x26: value = s ^ t; write = (int)rd; break;
        case 0x27: value = ~(s | t); write = (int)rd; break;
        case 0x2A: value = (int32_t)s < (int32_t)t; write = (int)rd; break;
        case 0x2B: value = s < t; write = (int)rd; break;
        default: fault(cpu, IOP_CPU_BAD_INSTRUCTION); break;
        }
        break;
    case 0x01: /* REGIMM */
        switch (rt) {
        case 0x00: BRANCH((int32_t)s < 0); break;
        case 0x01: BRANCH((int32_t)s >= 0); break;
        case 0x10: BRANCH((int32_t)s < 0); value = pc + 8; write = 31; break;
        case 0x11: BRANCH((int32_t)s >= 0); value = pc + 8; write = 31; break;
        default: fault(cpu, IOP_CPU_BAD_INSTRUCTION); break;
        }
        break;
    case 0x02: r->next_pc = (pc & 0xF0000000u) | (insn & 0x03FFFFFFu) << 2; break;
    case 0x03:
        r->next_pc = (pc & 0xF0000000u) | (insn & 0x03FFFFFFu) << 2;
        value = pc + 8;
        write = 31;
        break;
    case 0x04: BRANCH(s == t); break;
    case 0x05: BRANCH(s != t); break;
    case 0x06: BRANCH((int32_t)s <= 0); break;
    case 0x07: BRANCH((int32_t)s > 0); break;
    case 0x08:
        value = s + imm;
        if ((~(s ^ imm) & (s ^ value)) >> 31)
            fault(cpu, IOP_CPU_OVERFLOW);
        else
            write = (int)rt;
        break;
    case 0x09: value = s + imm; write = (int)rt; break;
    case 0x0A: value = (int32_t)s < (int32_t)imm; write = (int)rt; break;
    case 0x0B: value = s < imm; write = (int)rt; break;
    case 0x0C: value = s & uimm; write = (int)rt; break;
    case 0x0D: value = s | uimm; write = (int)rt; break;
    case 0x0E: value = s ^ uimm; write = (int)rt; break;
    case 0x0F: value = uimm << 16; write = (int)rt; break;
    case 0x20:
        if ((p = mem(cpu, addr, 1)) != 0) {
            value = (uint32_t)(int32_t)(int8_t)p[0];
            write = (int)rt;
        }
        break;
    case 0x21:
        if ((p = mem(cpu, addr, 2)) != 0) {
            value = (uint32_t)(int32_t)(int16_t)(p[0] | p[1] << 8);
            write = (int)rt;
        }
        break;
    case 0x22: /* LWL */
        if ((p = iop_cpu_ptr(cpu, addr & ~3u, 4)) != 0) {
            uint32_t w = get32(p), sh = (addr & 3) * 8;
            value = (t & (0x00FFFFFFu >> sh)) | (w << (24 - sh));
            write = (int)rt;
        } else
            (void)mem(cpu, addr & ~3u, 4);
        break;
    case 0x23:
        if ((p = mem(cpu, addr, 4)) != 0) {
            value = get32(p);
            write = (int)rt;
        }
        break;
    case 0x24:
        if ((p = mem(cpu, addr, 1)) != 0) {
            value = p[0];
            write = (int)rt;
        }
        break;
    case 0x25:
        if ((p = mem(cpu, addr, 2)) != 0) {
            value = (uint32_t)(p[0] | p[1] << 8);
            write = (int)rt;
        }
        break;
    case 0x26: /* LWR */
        if ((p = iop_cpu_ptr(cpu, addr & ~3u, 4)) != 0) {
            uint32_t w = get32(p), sh = (addr & 3) * 8;
            value = (t & ~(0xFFFFFFFFu >> sh)) | (w >> sh);
            write = (int)rt;
        } else
            (void)mem(cpu, addr & ~3u, 4);
        break;
    case 0x28:
        if ((p = mem(cpu, addr, 1)) != 0)
            p[0] = (uint8_t)t;
        break;
    case 0x29:
        if ((p = mem(cpu, addr, 2)) != 0) {
            p[0] = (uint8_t)t;
            p[1] = (uint8_t)(t >> 8);
        }
        break;
    case 0x2A: /* SWL */
        if ((p = iop_cpu_ptr(cpu, addr & ~3u, 4)) != 0) {
            uint32_t w = get32(p), sh = (addr & 3) * 8;
            put32(p, (w & ~(0xFFFFFFFFu >> (24 - sh))) | (t >> (24 - sh)));
        } else
            (void)mem(cpu, addr & ~3u, 4);
        break;
    case 0x2B:
        if ((p = mem(cpu, addr, 4)) != 0)
            put32(p, t);
        break;
    case 0x2E: /* SWR */
        if ((p = iop_cpu_ptr(cpu, addr & ~3u, 4)) != 0) {
            uint32_t w = get32(p), sh = (addr & 3) * 8;
            put32(p, (w & ~(0xFFFFFFFFu << sh)) | (t << sh));
        } else
            (void)mem(cpu, addr & ~3u, 4);
        break;
    default: fault(cpu, IOP_CPU_BAD_INSTRUCTION); break;
    }
#undef BRANCH

    if (cpu->status != IOP_CPU_RUNNING && cpu->status != IOP_CPU_STOPPED) {
        /* A fault leaves the registers as they were before the instruction. */
        r->pc = pc;
        r->next_pc = delay_target;
        cpu->fault_pc = pc;
        return;
    }
    if (write > 0)
        r->r[write] = value;
    cpu->steps++;
}

iop_cpu_status iop_cpu_run(struct iop_cpu *cpu, uint64_t max_steps)
{
    cpu->status = IOP_CPU_RUNNING;
    for (uint64_t n = 0; n < max_steps; n++) {
        if (cpu->regs.pc == IOP_CPU_RETURN_ADDR)
            return cpu->status = IOP_CPU_RETURNED;
        step(cpu);
        if (cpu->status != IOP_CPU_RUNNING)
            return cpu->status;
    }
    if (cpu->regs.pc == IOP_CPU_RETURN_ADDR)
        return cpu->status = IOP_CPU_RETURNED;
    return cpu->status = IOP_CPU_STEPS;
}

iop_cpu_status iop_cpu_call(struct iop_cpu *cpu, uint32_t addr, uint32_t sp, const uint32_t *args, int nargs,
                            uint64_t max_steps, uint32_t *ret)
{
    struct iop_regs saved = cpu->regs;
    iop_cpu_status saved_status = cpu->status;
    for (int i = 0; i < nargs && i < 4; i++)
        cpu->regs.r[IOP_A0 + i] = args[i];
    cpu->regs.r[IOP_SP] = sp;
    cpu->regs.r[IOP_RA] = IOP_CPU_RETURN_ADDR;
    cpu->regs.pc = addr;
    cpu->regs.next_pc = addr + 4;
    iop_cpu_status st = iop_cpu_run(cpu, max_steps);
    if (ret)
        *ret = cpu->regs.r[IOP_V0];
    if (st == IOP_CPU_RETURNED)
        cpu->regs = saved;
    cpu->status = st == IOP_CPU_RETURNED ? saved_status : st;
    return st;
}

const char *iop_cpu_status_string(iop_cpu_status status)
{
    switch (status) {
    case IOP_CPU_RUNNING: return "running";
    case IOP_CPU_RETURNED: return "returned";
    case IOP_CPU_STOPPED: return "stopped";
    case IOP_CPU_STEPS: return "out of steps";
    case IOP_CPU_BAD_ADDRESS: return "bad address";
    case IOP_CPU_BAD_INSTRUCTION: return "bad instruction";
    case IOP_CPU_BREAK: return "break";
    case IOP_CPU_OVERFLOW: return "overflow";
    case IOP_CPU_NO_HOOK: return "syscall without a hook";
    }
    return "?";
}
