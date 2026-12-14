/*
 * A tiny VU1 instruction encoder for tests: enough to build small synthetic
 * microprograms by hand (no game microcode).
 */
#ifndef SOTC_PORT_TESTS_VU1_ASM_H
#define SOTC_PORT_TESTS_VU1_ASM_H

#include "vu1.h"

#include <stdint.h>
#include <string.h>

enum { DX = 8, DY = 4, DZ = 2, DW = 1, DXYZW = 15 };

#define UNOP 0x000002FFu
#define LNOP 0x8000033Cu
#define EBIT (1u << 30)
#define IBIT (1u << 31)

static inline uint32_t up(unsigned op, unsigned dest, unsigned ft, unsigned fs, unsigned fd)
{
    return dest << 21 | ft << 16 | fs << 11 | fd << 6 | op;
}

/* Upper 0x3C-0x3F table entry (ACC forms, ITOF/FTOI, ABS, CLIP, NOP). */
static inline uint32_t up_special(unsigned index, unsigned dest, unsigned ft, unsigned fs)
{
    return dest << 21 | ft << 16 | fs << 11 | (index >> 2) << 6 | 0x3Cu | (index & 3u);
}

static inline uint32_t lo(unsigned op, unsigned dest, unsigned it, unsigned is, int imm11)
{
    return op << 25 | dest << 21 | it << 16 | is << 11 | ((uint32_t)imm11 & 0x7FFu);
}

static inline uint32_t lo_op(unsigned op6, unsigned it, unsigned is, unsigned id)
{
    return 0x80000000u | it << 16 | is << 11 | id << 6 | op6;
}

static inline uint32_t lo_special(unsigned index, unsigned dest, unsigned ft, unsigned fs)
{
    return 0x80000000u | dest << 21 | ft << 16 | fs << 11 | (index >> 2) << 6 | 0x3Cu | (index & 3u);
}

/* DIV/SQRT/RSQRT/MTIR-style operands: fsf at 21-22, ftf at 23-24. */
static inline uint32_t lo_fields(unsigned index, unsigned ft, unsigned ftf, unsigned fs, unsigned fsf)
{
    return lo_special(index, 0, ft, fs) | ftf << 23 | fsf << 21;
}

static inline void put_pair(struct vu1 *vu, uint32_t pc, uint32_t upper, uint32_t lower)
{
    memcpy(vu->micro + pc * 8, &lower, 4);
    memcpy(vu->micro + pc * 8 + 4, &upper, 4);
}

static inline void put_f(struct vu1 *vu, uint32_t qw, float x, float y, float z, float w)
{
    float v[4] = { x, y, z, w };
    memcpy(vu->mem + qw * 16, v, 16);
}

static inline float get_f(const struct vu1 *vu, uint32_t qw, int field)
{
    float f;
    memcpy(&f, vu->mem + qw * 16 + 4 * field, 4);
    return f;
}

#endif
