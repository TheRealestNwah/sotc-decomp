/*
 * A Game module's data, loaded from the owner's XFF into blocks the port
 * links the C `extern`s to (ADR 0021). tools/module_data.py generates the
 * blocks and one ModuleData per module.
 */
#ifndef SOTC_PORT_MODULE_DATA_H
#define SOTC_PORT_MODULE_DATA_H

#include <stddef.h>
#include <stdint.h>

/* A relocation target that isn't a section: functions[addend], by name. */
#define MODULE_FUNCTION 0xFFFFu
/* Not a pointer: a float constant at `offset` that is NaN or infinity on x86,
 * a very large number on the PS2. It becomes the largest float. */
#define MODULE_PS2_FLOAT 0xFFFEu

typedef struct ModuleSection {
    uint32_t file_offset; /* in the XFF; 0: not stored, filled with zeros */
    uint32_t size;
    unsigned char *block;
} ModuleSection;

/* A 4-byte pointer at `offset` of sections[section]. */
typedef struct ModuleReloc {
    uint16_t section;
    uint16_t target; /* a section, or MODULE_FUNCTION */
    uint32_t offset;
    uint32_t addend; /* into the target section, or a function index */
} ModuleReloc;

typedef struct ModuleData {
    const char *file;   /* "KERNEL.XFF" */
    uint32_t file_size; /* of the XFF the map was made from */
    uint32_t file_hash; /* 32-bit FNV-1a of it */
    const ModuleSection *sections;
    uint32_t section_count;
    const ModuleReloc *relocs;
    uint32_t reloc_count;
    const char *const *functions;
    uint32_t function_count;
} ModuleData;

/* The port's address of a function (or of another module's symbol), or NULL. */
typedef const void *(*ModuleResolve)(void *context, const char *name);

typedef enum ModuleStatus {
    MODULE_OK = 0,
    MODULE_ERR_FILE,    /* not the XFF the map was made from */
    MODULE_ERR_MAP,     /* a section or relocation out of bounds */
    MODULE_ERR_SYMBOL,  /* the resolver returned NULL */
    MODULE_ERR_ADDRESS  /* an address that doesn't fit 4 bytes (ADR 0020) */
} ModuleStatus;

/* Fills the blocks from `file` and applies the relocations. On
 * MODULE_ERR_SYMBOL, *missing (if not NULL) names the symbol. */
ModuleStatus module_data_load(const ModuleData *module, const void *file, size_t size, ModuleResolve resolve,
                              void *context, const char **missing);

#endif
