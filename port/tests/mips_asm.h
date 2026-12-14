/* Encoders for the MIPS I instructions the IOP tests hand-assemble. */
#ifndef SOTC_PORT_TESTS_MIPS_ASM_H
#define SOTC_PORT_TESTS_MIPS_ASM_H

#include <stdint.h>

enum {
    R_ZERO = 0, R_AT = 1, R_V0 = 2, R_V1 = 3, R_A0 = 4, R_A1 = 5, R_A2 = 6, R_A3 = 7,
    R_T0 = 8, R_T1 = 9, R_T2 = 10, R_T3 = 11, R_S0 = 16, R_S1 = 17, R_SP = 29, R_RA = 31
};

#define m_r(rs, rt, rd, sa, fn) \
    ((uint32_t)(rs) << 21 | (uint32_t)(rt) << 16 | (uint32_t)(rd) << 11 | (uint32_t)(sa) << 6 | (uint32_t)(fn))
#define m_i(op, rs, rt, imm) \
    ((uint32_t)(op) << 26 | (uint32_t)(rs) << 21 | (uint32_t)(rt) << 16 | ((uint32_t)(imm) & 0xFFFFu))

#define M_NOP 0u
#define M_SLL(rd, rt, sa) m_r(0, rt, rd, sa, 0x00)
#define M_SRL(rd, rt, sa) m_r(0, rt, rd, sa, 0x02)
#define M_SRA(rd, rt, sa) m_r(0, rt, rd, sa, 0x03)
#define M_SLLV(rd, rt, rs) m_r(rs, rt, rd, 0, 0x04)
#define M_SRAV(rd, rt, rs) m_r(rs, rt, rd, 0, 0x07)
#define M_JR(rs) m_r(rs, 0, 0, 0, 0x08)
#define M_JALR(rd, rs) m_r(rs, 0, rd, 0, 0x09)
#define M_SYSCALL(code) ((uint32_t)(code) << 6 | 0x0C)
#define M_BREAK(code) ((uint32_t)(code) << 16 | 0x0D)
#define M_MFHI(rd) m_r(0, 0, rd, 0, 0x10)
#define M_MFLO(rd) m_r(0, 0, rd, 0, 0x12)
#define M_MULT(rs, rt) m_r(rs, rt, 0, 0, 0x18)
#define M_MULTU(rs, rt) m_r(rs, rt, 0, 0, 0x19)
#define M_DIV(rs, rt) m_r(rs, rt, 0, 0, 0x1A)
#define M_DIVU(rs, rt) m_r(rs, rt, 0, 0, 0x1B)
#define M_ADD(rd, rs, rt) m_r(rs, rt, rd, 0, 0x20)
#define M_ADDU(rd, rs, rt) m_r(rs, rt, rd, 0, 0x21)
#define M_SUBU(rd, rs, rt) m_r(rs, rt, rd, 0, 0x23)
#define M_AND(rd, rs, rt) m_r(rs, rt, rd, 0, 0x24)
#define M_OR(rd, rs, rt) m_r(rs, rt, rd, 0, 0x25)
#define M_NOR(rd, rs, rt) m_r(rs, rt, rd, 0, 0x27)
#define M_SLT(rd, rs, rt) m_r(rs, rt, rd, 0, 0x2A)
#define M_SLTU(rd, rs, rt) m_r(rs, rt, rd, 0, 0x2B)
#define M_MOVE(rd, rs) M_ADDU(rd, rs, R_ZERO)
#define M_BLTZ(rs, off) m_i(1, rs, 0, off)
#define M_BGEZ(rs, off) m_i(1, rs, 1, off)
#define M_BGEZAL(rs, off) m_i(1, rs, 0x11, off)
#define M_J(addr) (2u << 26 | ((uint32_t)(addr) >> 2 & 0x03FFFFFFu))
#define M_JAL(addr) (3u << 26 | ((uint32_t)(addr) >> 2 & 0x03FFFFFFu))
#define M_BEQ(rs, rt, off) m_i(4, rs, rt, off)
#define M_BNE(rs, rt, off) m_i(5, rs, rt, off)
#define M_BLEZ(rs, off) m_i(6, rs, 0, off)
#define M_BGTZ(rs, off) m_i(7, rs, 0, off)
#define M_ADDI(rt, rs, imm) m_i(8, rs, rt, imm)
#define M_ADDIU(rt, rs, imm) m_i(9, rs, rt, imm)
#define M_LI(rt, imm) M_ADDIU(rt, R_ZERO, imm)
#define M_SLTI(rt, rs, imm) m_i(10, rs, rt, imm)
#define M_SLTIU(rt, rs, imm) m_i(11, rs, rt, imm)
#define M_ANDI(rt, rs, imm) m_i(12, rs, rt, imm)
#define M_ORI(rt, rs, imm) m_i(13, rs, rt, imm)
#define M_LUI(rt, imm) m_i(15, 0, rt, imm)
#define M_LB(rt, off, rs) m_i(0x20, rs, rt, off)
#define M_LH(rt, off, rs) m_i(0x21, rs, rt, off)
#define M_LWL(rt, off, rs) m_i(0x22, rs, rt, off)
#define M_LW(rt, off, rs) m_i(0x23, rs, rt, off)
#define M_LBU(rt, off, rs) m_i(0x24, rs, rt, off)
#define M_LHU(rt, off, rs) m_i(0x25, rs, rt, off)
#define M_LWR(rt, off, rs) m_i(0x26, rs, rt, off)
#define M_SB(rt, off, rs) m_i(0x28, rs, rt, off)
#define M_SH(rt, off, rs) m_i(0x29, rs, rt, off)
#define M_SWL(rt, off, rs) m_i(0x2A, rs, rt, off)
#define M_SW(rt, off, rs) m_i(0x2B, rs, rt, off)
#define M_SWR(rt, off, rs) m_i(0x2E, rs, rt, off)

static inline void m_put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static inline uint32_t m_get32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* Writes `n` instructions at `addr` in `ram`. */
static inline void m_emit(uint8_t *ram, uint32_t addr, const uint32_t *code, int n)
{
    for (int i = 0; i < n; i++)
        m_put32(ram + addr + 4u * (uint32_t)i, code[i]);
}

#endif
