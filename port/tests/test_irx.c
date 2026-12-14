/*
 * The IRX loader (sound/irx.c) on a synthetic module built here: IOPMOD
 * header, relocations of every supported type (a HI16/LO16 pair whose low
 * half carries), an import table, and a run of the loaded entry point on
 * the interpreter.
 */
#include "check.h"
#include "iop_cpu.h"
#include "irx.h"
#include "mips_asm.h"

#include <stdlib.h>
#include <string.h>

enum { IMAGE_OFF = 0xA0, TEXT_SIZE = 0x48, FILE_SIZE = 0x50, MEM_SIZE = 0x60, REL_OFF = 0x100, SH_OFF = 0x140 };

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
}

/* Builds the module into `f` (0x200 bytes) and returns its size. */
static size_t build(uint8_t *f)
{
    memset(f, 0, 0x200);
    memcpy(f, "\x7F" "ELF\x01\x01\x01", 7);
    put16(f + 16, 0xFF80);
    put16(f + 18, 8);
    m_put32(f + 20, 1);
    m_put32(f + 28, 52);     /* phoff */
    m_put32(f + 32, SH_OFF); /* shoff */
    put16(f + 42, 32);
    put16(f + 44, 2);
    put16(f + 46, 40);
    put16(f + 48, 2);

    uint8_t *ph = f + 52; /* IOPMOD, then LOAD */
    m_put32(ph, 0x70000080);
    m_put32(ph + 4, 0x74);
    m_put32(ph + 16, 0x28);
    m_put32(ph + 32, 1);
    m_put32(ph + 36, IMAGE_OFF);
    m_put32(ph + 48, FILE_SIZE);
    m_put32(ph + 52, MEM_SIZE);

    uint8_t *mi = f + 0x74;
    m_put32(mi, 0xFFFFFFFF); /* no module info */
    m_put32(mi + 4, 0);      /* entry */
    m_put32(mi + 8, 0x7FF0); /* gp */
    m_put32(mi + 12, TEXT_SIZE);
    m_put32(mi + 16, 0x8);
    m_put32(mi + 20, 0x10);
    put16(mi + 24, 0x0102);
    memcpy(mi + 26, "synthetic", 10);

    static const uint32_t text[] = {
        M_ADDIU(R_SP, R_SP, -16),
        M_SW(R_RA, 0, R_SP),
        M_LUI(R_T0, 0),         /* 0x08 HI16 of 0x48 */
        M_LW(R_T0, 0x48, R_T0), /* 0x0C LO16 */
        M_JAL(0x38),            /* 0x10 R_MIPS_26 */
        M_MOVE(R_A0, R_T0),
        M_LW(R_RA, 0, R_SP),
        M_JR(R_RA),
        M_ADDIU(R_SP, R_SP, 16),
        0x41E00000u, 0, 0x0101, /* 0x24: import table header */
        0, 0,                   /* 0x30: name */
        M_JR(R_RA), M_LI(R_ZERO, 7), /* 0x38: stub for export 7 */
        0, 0,                   /* 0x40: end of table */
        0x1234, 0x8             /* 0x48: data; 0x4C: R_MIPS_32 pointer to 0x08 */
    };
    m_emit(f, IMAGE_OFF, text, (int)(sizeof text / sizeof text[0]));
    memcpy(f + IMAGE_OFF + 0x30, "libtest", 7);

    static const uint32_t rel[][2] = { { 0x08, 5 }, { 0x0C, 6 }, { 0x10, 4 }, { 0x4C, 2 } };
    for (int i = 0; i < 4; i++) {
        m_put32(f + REL_OFF + 8 * i, rel[i][0]);
        m_put32(f + REL_OFF + 8 * i + 4, rel[i][1]);
    }
    uint8_t *sh = f + SH_OFF + 40; /* section 1: .rel.text */
    m_put32(sh + 4, 9);
    m_put32(sh + 16, REL_OFF);
    m_put32(sh + 20, 32);
    return SH_OFF + 80;
}

static void hook(struct iop_cpu *cpu, uint32_t code, void *user)
{
    int *calls = user;
    (*calls)++;
    CHECK_EQ(code, 1u);
    cpu->regs.r[R_V0] = cpu->regs.r[R_A0] + 1;
}

int main(void)
{
    uint8_t *ram = calloc(1, IOP_RAM_SIZE);
    uint8_t file[0x200];
    if (!ram)
        return 1;
    size_t size = build(file);

    struct irx_module mod;
    const uint32_t base = 0x18000; /* the HI16 needs the LO16's carry */
    CHECK_EQ(irx_load(file, size, ram, base, &mod), IRX_OK);
    CHECK(strcmp(mod.name, "synthetic") == 0);
    CHECK_EQ(mod.version, 0x0102);
    CHECK_EQ(mod.entry, base);
    CHECK_EQ(mod.gp, base + 0x7FF0);
    CHECK_EQ(mod.image_size, (uint32_t)MEM_SIZE);
    CHECK_EQ(m_get32(ram + base + 0x08), M_LUI(R_T0, 2));
    CHECK_EQ(m_get32(ram + base + 0x0C), M_LW(R_T0, (int16_t)0x8048, R_T0));
    CHECK_EQ(m_get32(ram + base + 0x10), M_JAL(base + 0x38));
    CHECK_EQ(m_get32(ram + base + 0x4C), base + 0x08);

    CHECK_EQ(mod.import_count, 1);
    CHECK(strcmp(mod.imports[0].library, "libtest") == 0);
    CHECK_EQ(mod.imports[0].version, 0x0101);
    CHECK_EQ(mod.imports[0].index, 7);
    CHECK_EQ(mod.imports[0].stub, base + 0x38);
    CHECK_EQ(m_get32(ram + base + 0x3C), M_SYSCALL(1));
    CHECK_EQ(irx_import_code(&mod, "libtest", 7), 1u);
    CHECK_EQ(irx_import_code(&mod, "libtest", 8), 0u);

    /* bss is cleared */
    memset(ram + base + FILE_SIZE, 0xCC, MEM_SIZE - FILE_SIZE);
    CHECK_EQ(irx_load(file, size, ram, base, &mod), IRX_OK);
    CHECK_EQ(ram[base + MEM_SIZE - 1], 0);

    struct iop_cpu cpu;
    int calls = 0;
    iop_cpu_init(&cpu, ram, hook, &calls);
    uint32_t ret = 0;
    CHECK_EQ(iop_cpu_call(&cpu, mod.entry, 0x8000, 0, 0, 1000, &ret), IOP_CPU_RETURNED);
    CHECK_EQ(ret, 0x1235u);
    CHECK_EQ(calls, 1);

    /* Errors */
    CHECK_EQ(irx_load(file, size, ram, IOP_RAM_SIZE - 0x20, &mod), IRX_ERR_RANGE);
    CHECK_EQ(irx_load(file, size, ram, base + 2, &mod), IRX_ERR_FORMAT);
    file[16] = 0x02; /* ET_EXEC */
    CHECK_EQ(irx_load(file, size, ram, base, &mod), IRX_ERR_FORMAT);
    file[16] = 0x80;
    m_put32(file + REL_OFF + 4, 3); /* R_MIPS_REL32 */
    CHECK_EQ(irx_load(file, size, ram, base, &mod), IRX_ERR_RELOC);
    m_put32(file + REL_OFF + 4, 5);
    m_put32(file + REL_OFF + 12, 0); /* HI16 without its LO16 */
    CHECK_EQ(irx_load(file, size, ram, base, &mod), IRX_ERR_RELOC);
    CHECK_EQ(irx_load(file, 40, ram, base, &mod), IRX_ERR_FORMAT);

    free(ram);
    return check_finish("test_irx");
}
