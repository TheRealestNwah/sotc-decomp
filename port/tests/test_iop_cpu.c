/*
 * The R3000 interpreter (sound/iop_cpu.c) on hand-assembled programs whose
 * results are worked out here.
 */
#include "check.h"
#include "iop_cpu.h"
#include "mips_asm.h"

#include <stdlib.h>
#include <string.h>

static uint8_t *ram;

/* Runs `code` at 0x1000 as a function and returns v0. */
static uint32_t run(struct iop_cpu *cpu, const uint32_t *code, int n, iop_cpu_status *status)
{
    m_emit(ram, 0x1000, code, n);
    uint32_t ret = 0;
    *status = iop_cpu_call(cpu, 0x1000, 0x8000, 0, 0, 10000, &ret);
    return ret;
}

static uint32_t run_code(struct iop_cpu *cpu, const uint32_t *code, int n, iop_cpu_status *st)
{
    return run(cpu, code, n, st);
}
#define N(a) ((int)(sizeof(a) / sizeof((a)[0])))

static void test_arithmetic(void)
{
    struct iop_cpu cpu;
    iop_cpu_status st;
    iop_cpu_init(&cpu, ram, 0, 0);

    static const uint32_t add[] = { M_LI(R_A0, 1000), M_LI(R_A1, -3), M_ADDU(R_V0, R_A0, R_A1), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, add, N(add), &st), 997u);
    CHECK_EQ(st, IOP_CPU_RETURNED);

    /* lui/ori, shifts, set-less-than */
    static const uint32_t shifts[] = {
        M_LUI(R_T0, 0x8000), M_ORI(R_T0, R_T0, 0x0010), /* t0 = 0x80000010 */
        M_SRA(R_T1, R_T0, 4),                           /* 0xF8000001 */
        M_SRL(R_T2, R_T0, 4),                           /* 0x08000001 */
        M_SUBU(R_V0, R_T1, R_T2),                       /* 0xF0000000 */
        M_SLT(R_T3, R_T0, R_ZERO), M_ADDU(R_V0, R_V0, R_T3), /* + 1 (negative) */
        M_SLTU(R_T3, R_T0, R_ZERO), M_ADDU(R_V0, R_V0, R_T3), /* + 0 */
        M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, shifts, N(shifts), &st), 0xF0000001u);

    /* mult/div: hi:lo, signed and unsigned, R3000 divide-by-zero results */
    static const uint32_t mul[] = { M_LI(R_A0, -7), M_LI(R_A1, 3), M_MULT(R_A0, R_A1), M_MFLO(R_V0), M_MFHI(R_V1), M_SW(R_V1, 0x3000, R_ZERO),
                                    M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, mul, N(mul), &st), (uint32_t)-21);
    CHECK_EQ(m_get32(ram + 0x3000), 0xFFFFFFFFu);
    static const uint32_t mulu[] = { M_LI(R_A0, -1), M_LI(R_A1, 2), M_MULTU(R_A0, R_A1), M_MFHI(R_V0), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, mulu, N(mulu), &st), 1u);
    static const uint32_t div[] = { M_LI(R_A0, -7), M_LI(R_A1, 2), M_DIV(R_A0, R_A1), M_MFLO(R_V0), M_MFHI(R_V1), M_SW(R_V1, 0x3000, R_ZERO),
                                    M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, div, N(div), &st), (uint32_t)-3);
    CHECK_EQ(m_get32(ram + 0x3000), (uint32_t)-1);
    static const uint32_t div0[] = { M_LI(R_A0, 5), M_DIV(R_A0, R_ZERO), M_MFLO(R_V0), M_MFHI(R_V1), M_SW(R_V1, 0x3000, R_ZERO), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, div0, N(div0), &st), 0xFFFFFFFFu);
    CHECK_EQ(m_get32(ram + 0x3000), 5u);
    static const uint32_t div0n[] = { M_LI(R_A0, -5), M_DIV(R_A0, R_ZERO), M_MFLO(R_V0), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, div0n, N(div0n), &st), 1u);
    static const uint32_t divmin[] = { M_LUI(R_A0, 0x8000), M_LI(R_A1, -1), M_DIV(R_A0, R_A1), M_MFLO(R_V0),
                                       M_MFHI(R_V1), M_SW(R_V1, 0x3000, R_ZERO), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, divmin, N(divmin), &st), 0x80000000u);
    CHECK_EQ(m_get32(ram + 0x3000), 0u);
    static const uint32_t divu0[] = { M_LI(R_A0, 9), M_DIVU(R_A0, R_ZERO), M_MFLO(R_V0), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, divu0, N(divu0), &st), 0xFFFFFFFFu);

    /* $zero stays zero */
    static const uint32_t zero[] = { M_LI(R_ZERO, 5), M_MOVE(R_V0, R_ZERO), M_JR(R_RA), M_NOP };
    CHECK_EQ(run_code(&cpu, zero, N(zero), &st), 0u);

    /* add overflows trap, addu doesn't */
    static const uint32_t ovf[] = { M_LUI(R_A0, 0x7FFF), M_ORI(R_A0, R_A0, 0xFFFF), M_ADDI(R_V0, R_A0, 1), M_JR(R_RA), M_NOP };
    run_code(&cpu, ovf, N(ovf), &st);
    CHECK_EQ(st, IOP_CPU_OVERFLOW);
    CHECK_EQ(cpu.fault_pc, 0x1008u);
}

static void test_branches(void)
{
    struct iop_cpu cpu;
    iop_cpu_status st;
    iop_cpu_init(&cpu, ram, 0, 0);

    /* Sum 1..10 in a loop; the delay slot runs on every iteration. */
    static const uint32_t loop[] = {
        M_LI(R_V0, 0), M_LI(R_T0, 10), M_LI(R_T1, 0),
        /* 0x100C */ M_ADDU(R_V0, R_V0, R_T0),
        M_ADDIU(R_T0, R_T0, -1),
        M_BGTZ(R_T0, -3),
        M_ADDIU(R_T1, R_T1, 1), /* delay slot: counts iterations */
        M_ADDU(R_V0, R_V0, R_T1), /* + 10 */
        M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, loop, N(loop), &st), 65u);

    /* Not-taken branches still run their delay slot; jal sets ra past the slot. */
    static const uint32_t slots[] = {
        M_LI(R_V0, 0),
        M_BEQ(R_ZERO, R_V0, 2), M_ADDIU(R_V0, R_V0, 1), /* taken, slot runs */
        M_ADDIU(R_V0, R_V0, 100),                     /* skipped */
        M_BNE(R_ZERO, R_ZERO, 2), M_ADDIU(R_V0, R_V0, 2), /* not taken, slot runs */
        M_BLTZ(R_V0, 2), M_ADDIU(R_V0, R_V0, 4),
        M_BGEZ(R_V0, 2), M_ADDIU(R_V0, R_V0, 8),
        M_ADDIU(R_V0, R_V0, 100), /* skipped */
        M_BLEZ(R_V0, 2), M_NOP,
        M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, slots, N(slots), &st), 15u);

    /* jal to a leaf that doubles a0, then jalr */
    static const uint32_t calls[] = {
        M_MOVE(R_S0, R_RA),
        M_JAL(0x1100), M_LI(R_A0, 21),
        M_LUI(R_T0, 0), M_ORI(R_T0, R_T0, 0x1100),
        M_JALR(R_RA, R_T0), M_MOVE(R_A0, R_V0),
        M_JR(R_S0), M_NOP
    };
    static const uint32_t leaf[] = { M_JR(R_RA), M_ADDU(R_V0, R_A0, R_A0) };
    m_emit(ram, 0x1100, leaf, 2);
    CHECK_EQ(run_code(&cpu, calls, N(calls), &st), 84u);

    /* bgezal links even when not taken */
    static const uint32_t link[] = { M_MOVE(R_S0, R_RA), M_LI(R_T0, -1), M_BGEZAL(R_T0, 4), M_NOP,
                                     M_MOVE(R_V0, R_RA), M_JR(R_S0), M_NOP };
    CHECK_EQ(run_code(&cpu, link, N(link), &st), 0x100Cu + 4u);
}

static void test_memory(void)
{
    struct iop_cpu cpu;
    iop_cpu_status st;
    iop_cpu_init(&cpu, ram, 0, 0);
    m_put32(ram + 0x2000, 0x89ABCDEFu);
    m_put32(ram + 0x2004, 0x01234567u);

    static const uint32_t loads[] = {
        M_LUI(R_T0, 0x8000), M_ORI(R_T0, R_T0, 0x2000), /* kseg0 mirror */
        M_LB(R_V0, 3, R_T0),  /* 0x89 sign-extended */
        M_LBU(R_T1, 3, R_T0), M_ADDU(R_V0, R_V0, R_T1), /* -119 + 137 = 18 */
        M_LH(R_T1, 2, R_T0), M_ADDU(R_V0, R_V0, R_T1), /* + (int16)0x89AB */
        M_LHU(R_T1, 0, R_T0), M_ADDU(R_V0, R_V0, R_T1), /* + 0xCDEF */
        M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, loads, N(loads), &st), (uint32_t)(18 + (int16_t)0x89AB + 0xCDEF));

    /* Unaligned word via lwl/lwr at 0x2001: bytes EF CD AB 89 67 45 23 01 -> 0x6789ABCD */
    static const uint32_t unaligned[] = {
        M_LI(R_T0, 0x2001), M_LWR(R_V0, 0, R_T0), M_LWL(R_V0, 3, R_T0), M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, unaligned, N(unaligned), &st), 0x6789ABCDu);

    static const uint32_t ustore[] = {
        M_LI(R_T0, 0x2011), M_LUI(R_T1, 0x1122), M_ORI(R_T1, R_T1, 0x3344),
        M_SWR(R_T1, 0, R_T0), M_SWL(R_T1, 3, R_T0), M_JR(R_RA), M_NOP
    };
    memset(ram + 0x2010, 0xAA, 8);
    run_code(&cpu, ustore, N(ustore), &st);
    static const uint8_t expect[8] = { 0xAA, 0x44, 0x33, 0x22, 0x11, 0xAA, 0xAA, 0xAA };
    CHECK(memcmp(ram + 0x2010, expect, 8) == 0);

    static const uint32_t stores[] = {
        M_LI(R_T0, 0x2020), M_LI(R_T1, -2), M_SW(R_T1, 0, R_T0), M_SH(R_ZERO, 2, R_T0), M_SB(R_ZERO, 0, R_T0),
        M_LW(R_V0, 0, R_T0), M_JR(R_RA), M_NOP
    };
    CHECK_EQ(run_code(&cpu, stores, N(stores), &st), 0x0000FF00u);

    /* Faults: misaligned word, outside RAM */
    static const uint32_t misaligned[] = { M_LI(R_T0, 0x2002), M_LW(R_V0, 0, R_T0), M_JR(R_RA), M_NOP };
    run_code(&cpu, misaligned, N(misaligned), &st);
    CHECK_EQ(st, IOP_CPU_BAD_ADDRESS);
    CHECK_EQ(cpu.fault_addr, 0x2002u);
    static const uint32_t outside[] = { M_LUI(R_T0, 0x0020), M_SW(R_ZERO, 0, R_T0), M_JR(R_RA), M_NOP };
    run_code(&cpu, outside, N(outside), &st);
    CHECK_EQ(st, IOP_CPU_BAD_ADDRESS);
    CHECK_EQ(cpu.fault_addr, 0x00200000u);
    static const uint32_t brk[] = { M_BREAK(7) };
    run_code(&cpu, brk, N(brk), &st);
    CHECK_EQ(st, IOP_CPU_BREAK);
}

/* A hook that adds its code to a0 and, for code 2, calls back into guest code. */
static int hook_calls;
static void hook(struct iop_cpu *cpu, uint32_t code, void *user)
{
    (void)user;
    hook_calls++;
    if (code == 2) {
        uint32_t args[1] = { 5 }, ret = 0;
        iop_cpu_status st = iop_cpu_call(cpu, 0x1100, 0x6000, args, 1, 1000, &ret);
        CHECK_EQ(st, IOP_CPU_RETURNED);
        cpu->regs.r[R_V0] = ret;
    } else if (code == 3) {
        iop_cpu_stop(cpu);
    } else {
        cpu->regs.r[R_V0] = cpu->regs.r[R_A0] + code;
    }
}

static void test_syscall(void)
{
    struct iop_cpu cpu;
    iop_cpu_status st;
    iop_cpu_init(&cpu, ram, hook, 0);

    /* An import stub: jr ra with the syscall in its delay slot. */
    static const uint32_t stubs[] = { M_JR(R_RA), M_SYSCALL(7), M_JR(R_RA), M_SYSCALL(2), M_JR(R_RA), M_SYSCALL(3) };
    m_emit(ram, 0x1200, stubs, 6);
    static const uint32_t leaf[] = { M_JR(R_RA), M_ADDU(R_V0, R_A0, R_A0) };
    m_emit(ram, 0x1100, leaf, 2);

    static const uint32_t calls[] = {
        M_MOVE(R_S0, R_RA),
        M_JAL(0x1200), M_LI(R_A0, 35), /* v0 = 42 */
        M_MOVE(R_S1, R_V0),
        M_JAL(0x1208), M_LI(R_A0, 0),  /* nested call: v0 = 10, registers kept */
        M_ADDU(R_V0, R_V0, R_S1),
        M_JR(R_S0), M_NOP
    };
    CHECK_EQ(run_code(&cpu, calls, N(calls), &st), 52u);
    CHECK_EQ(st, IOP_CPU_RETURNED);
    CHECK_EQ(hook_calls, 2);

    /* A stop leaves the CPU ready to resume after the stub. */
    static const uint32_t stop[] = { M_MOVE(R_S0, R_RA), M_JAL(0x1210), M_NOP, M_LI(R_V0, 9), M_JR(R_S0), M_NOP };
    m_emit(ram, 0x1000, stop, N(stop));
    cpu.regs.r[R_RA] = IOP_CPU_RETURN_ADDR;
    cpu.regs.r[R_SP] = 0x8000;
    cpu.regs.pc = 0x1000;
    cpu.regs.next_pc = 0x1004;
    CHECK_EQ(iop_cpu_run(&cpu, 1000), IOP_CPU_STOPPED);
    CHECK_EQ(cpu.regs.pc, 0x100Cu);
    CHECK_EQ(iop_cpu_run(&cpu, 1000), IOP_CPU_RETURNED);
    CHECK_EQ(cpu.regs.r[R_V0], 9u);

    /* No hook: a syscall faults. */
    iop_cpu_init(&cpu, ram, 0, 0);
    static const uint32_t bare[] = { M_SYSCALL(1), M_JR(R_RA), M_NOP };
    run_code(&cpu, bare, N(bare), &st);
    CHECK_EQ(st, IOP_CPU_NO_HOOK);

    /* Out of steps */
    static const uint32_t spin[] = { M_BEQ(R_ZERO, R_ZERO, -1), M_NOP };
    m_emit(ram, 0x1000, spin, 2);
    uint32_t ret;
    CHECK_EQ(iop_cpu_call(&cpu, 0x1000, 0x8000, 0, 0, 100, &ret), IOP_CPU_STEPS);
}

int main(void)
{
    ram = calloc(1, IOP_RAM_SIZE);
    if (!ram)
        return 1;
    test_arithmetic();
    test_branches();
    test_memory();
    test_syscall();
    free(ram);
    return check_finish("test_iop_cpu");
}
