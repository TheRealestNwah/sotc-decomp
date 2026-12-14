/*
 * A small R3000 (MIPS I) interpreter, the test oracle for the Sound driver
 * port (docs/sound-driver.md). It runs the owner's SG2IOPM1.IRX so the C
 * driver can be compared with the original call for call; the Native port
 * itself never runs IOP code.
 *
 * Integer instructions only (no coprocessors). Branch delay slots are
 * modelled; load delay slots are not (compiled code never reads a register
 * in the slot after loading it). Memory is the 2 MB of IOP RAM, reached
 * through any of its kseg mirrors. A SYSCALL calls the host hook with the
 * instruction's 20-bit code, which is how the IRX loader wires imports.
 */
#ifndef SOTC_PORT_SOUND_IOP_CPU_H
#define SOTC_PORT_SOUND_IOP_CPU_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IOP_RAM_SIZE 0x200000u

/* Jumping here ends iop_cpu_call / iop_cpu_run with IOP_CPU_RETURNED. */
#define IOP_CPU_RETURN_ADDR 0xFFFFFFF0u

enum iop_reg {
    IOP_ZERO = 0, IOP_AT, IOP_V0, IOP_V1, IOP_A0, IOP_A1, IOP_A2, IOP_A3,
    IOP_GP = 28, IOP_SP = 29, IOP_FP = 30, IOP_RA = 31
};

typedef enum iop_cpu_status {
    IOP_CPU_RUNNING = 0,
    IOP_CPU_RETURNED,  /* reached IOP_CPU_RETURN_ADDR */
    IOP_CPU_STOPPED,   /* a hook asked to stop (iop_cpu_stop) */
    IOP_CPU_STEPS,     /* ran out of steps */
    IOP_CPU_BAD_ADDRESS,
    IOP_CPU_BAD_INSTRUCTION,
    IOP_CPU_BREAK,
    IOP_CPU_OVERFLOW,
    IOP_CPU_NO_HOOK
} iop_cpu_status;

/* Registers and program counter: what a thread switch saves. */
struct iop_regs {
    uint32_t r[32];
    uint32_t hi, lo;
    uint32_t pc;
    uint32_t next_pc; /* pc + 4, or a branch target while in a delay slot */
};

struct iop_cpu;

/* Called for SYSCALL. On return the CPU continues at regs.next_pc, so a hook
 * that emulates a function sets v0 and leaves the rest to the caller's
 * jr ra in the stub (see irx.c). */
typedef void (*iop_syscall_hook)(struct iop_cpu *cpu, uint32_t code, void *user);

struct iop_cpu {
    struct iop_regs regs;
    uint8_t *ram; /* IOP_RAM_SIZE bytes, owned by the caller */
    iop_syscall_hook hook;
    void *hook_user;
    iop_cpu_status status;
    uint32_t fault_pc;   /* pc of the instruction that faulted */
    uint32_t fault_addr; /* the address, for IOP_CPU_BAD_ADDRESS */
    uint64_t steps;      /* instructions executed in total */
};

void iop_cpu_init(struct iop_cpu *cpu, uint8_t *ram, iop_syscall_hook hook, void *user);

/* Runs until a stop, a return to IOP_CPU_RETURN_ADDR, a fault or
 * max_steps instructions. */
iop_cpu_status iop_cpu_run(struct iop_cpu *cpu, uint64_t max_steps);

/* From a hook: stop after the current instruction. */
void iop_cpu_stop(struct iop_cpu *cpu);

/* Calls the function at `addr` with up to four arguments on the stack at
 * `sp`, running until it returns, and restores the previous registers
 * afterwards (so a hook may call back into guest code). Returns the status;
 * *ret gets v0. */
iop_cpu_status iop_cpu_call(struct iop_cpu *cpu, uint32_t addr, uint32_t sp, const uint32_t *args, int nargs,
                            uint64_t max_steps, uint32_t *ret);

/* Memory access in IOP address space (kseg mirrors folded). Returns 0 for an
 * address outside RAM. */
uint8_t *iop_cpu_ptr(struct iop_cpu *cpu, uint32_t addr, uint32_t size);
uint32_t iop_cpu_read32(struct iop_cpu *cpu, uint32_t addr);
void iop_cpu_write32(struct iop_cpu *cpu, uint32_t addr, uint32_t value);

const char *iop_cpu_status_string(iop_cpu_status status);

#ifdef __cplusplus
}
#endif

#endif
