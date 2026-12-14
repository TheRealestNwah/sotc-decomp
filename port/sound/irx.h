/*
 * IRX loader for the IOP interpreter (iop_cpu.h): places an IOP module's
 * ELF image in IOP RAM, applies its relocations and wires its imports to
 * the host. Used only by the Sound driver's test oracle.
 *
 * An IRX is an ELF of type 0xFF80 for the R3000 with an IOPMOD program
 * header (module info, entry point, sizes) and one loadable segment linked
 * at 0. Relocations are REL (R_MIPS_32, _26, _HI16, _LO16), all against
 * the module itself. Imports are stub tables in .text: a header (magic
 * 0x41E00000, version, an 8-byte library name) followed by pairs of
 * `jr $ra` / `addiu $0, $0, index`. The loader rewrites each stub's delay
 * slot into `syscall code`, with codes numbered from 1 in table order.
 */
#ifndef SOTC_PORT_SOUND_IRX_H
#define SOTC_PORT_SOUND_IRX_H

#include "iop_cpu.h"

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define IRX_MAX_IMPORTS 64

struct irx_import {
    char library[9];   /* e.g. "libsd" */
    uint16_t version;  /* e.g. 0x0105 */
    uint16_t index;    /* export number within the library */
    uint32_t stub;     /* IOP address of the stub */
};

struct irx_module {
    char name[32];
    uint16_t version;
    uint32_t base;      /* load address */
    uint32_t entry;     /* IOP address */
    uint32_t gp;
    uint32_t text_size, data_size, bss_size; /* as the IOPMOD header gives them */
    uint32_t image_size; /* everything loaded, bss included */
    int import_count;
    struct irx_import imports[IRX_MAX_IMPORTS]; /* syscall code n is imports[n - 1] */
};

typedef enum irx_status {
    IRX_OK = 0,
    IRX_ERR_FORMAT,   /* not an IRX, or a malformed one */
    IRX_ERR_RELOC,    /* an unsupported or out-of-range relocation */
    IRX_ERR_RANGE,    /* the image doesn't fit in IOP RAM at that base */
    IRX_ERR_IMPORTS   /* more import stubs than IRX_MAX_IMPORTS */
} irx_status;

/* Loads `file` (size bytes) at `base` (4-byte aligned) in `ram`
 * (IOP_RAM_SIZE bytes) and fills `out`. */
irx_status irx_load(const uint8_t *file, size_t size, uint8_t *ram, uint32_t base, struct irx_module *out);

/* The syscall code of an import, or 0 if the module doesn't import it. */
uint32_t irx_import_code(const struct irx_module *mod, const char *library, uint16_t index);

const char *irx_status_string(irx_status status);

#ifdef __cplusplus
}
#endif

#endif
