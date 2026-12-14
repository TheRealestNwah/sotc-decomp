/* IRX loader: see irx.h. */
#include "irx.h"

#include <string.h>

enum {
    ET_IRX = 0xFF80,
    EM_MIPS = 8,
    PT_LOAD = 1,
    PT_IOPMOD = 0x70000080,
    SHT_REL = 9,
    R_MIPS_NONE = 0,
    R_MIPS_32 = 2,
    R_MIPS_26 = 4,
    R_MIPS_HI16 = 5,
    R_MIPS_LO16 = 6,
    IMPORT_MAGIC = 0x41E00000u,
    STUB_JR_RA = 0x03E00008u
};

static uint16_t rd16(const uint8_t *p)
{
    return (uint16_t)(p[0] | p[1] << 8);
}

static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

static void wr32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static int in_file(size_t size, uint32_t off, uint32_t len)
{
    return off <= size && len <= size - off;
}

/* Applies one REL section. `hi` remembers pending HI16 words until their LO16. */
static irx_status relocate(const uint8_t *rel, uint32_t count, uint8_t *image, uint32_t image_size, uint32_t base)
{
    uint32_t pending[64];
    int npending = 0;
    for (uint32_t i = 0; i < count; i++) {
        uint32_t off = rd32(rel + i * 8), info = rd32(rel + i * 8 + 4);
        uint32_t type = info & 0xFF;
        if (info >> 8)
            return IRX_ERR_RELOC; /* only module-relative relocations */
        if (type == R_MIPS_NONE)
            continue;
        if (off > image_size - 4 || (off & 3))
            return IRX_ERR_RELOC;
        uint8_t *p = image + off;
        uint32_t w = rd32(p);
        switch (type) {
        case R_MIPS_32: wr32(p, w + base); break;
        case R_MIPS_26: wr32(p, (w & 0xFC000000u) | (((w & 0x03FFFFFFu) + (base >> 2)) & 0x03FFFFFFu)); break;
        case R_MIPS_HI16:
            if (npending == 64)
                return IRX_ERR_RELOC;
            pending[npending++] = off;
            break;
        case R_MIPS_LO16: {
            int16_t lo = (int16_t)(w & 0xFFFF);
            for (int k = 0; k < npending; k++) {
                uint8_t *h = image + pending[k];
                uint32_t hw = rd32(h);
                uint32_t value = ((hw & 0xFFFF) << 16) + (uint32_t)(int32_t)lo + base;
                uint32_t hi = (value + 0x8000) >> 16;
                wr32(h, (hw & 0xFFFF0000u) | (hi & 0xFFFF));
            }
            npending = 0;
            wr32(p, (w & 0xFFFF0000u) | ((uint32_t)(lo + (int32_t)base) & 0xFFFF));
            break;
        }
        default: return IRX_ERR_RELOC;
        }
    }
    return npending ? IRX_ERR_RELOC : IRX_OK;
}

irx_status irx_load(const uint8_t *file, size_t size, uint8_t *ram, uint32_t base, struct irx_module *out)
{
    memset(out, 0, sizeof *out);
    if (size < 52 || memcmp(file, "\x7F" "ELF\x01\x01", 6) != 0 || rd16(file + 16) != ET_IRX ||
        rd16(file + 18) != EM_MIPS || (base & 3))
        return IRX_ERR_FORMAT;
    uint32_t phoff = rd32(file + 28), shoff = rd32(file + 32);
    uint16_t phnum = rd16(file + 44), shnum = rd16(file + 48);
    if (!in_file(size, phoff, (uint32_t)phnum * 32) || !in_file(size, shoff, (uint32_t)shnum * 40))
        return IRX_ERR_FORMAT;

    const uint8_t *iopmod = 0, *load = 0;
    for (uint16_t i = 0; i < phnum; i++) {
        const uint8_t *ph = file + phoff + i * 32u;
        if (rd32(ph) == PT_IOPMOD)
            iopmod = ph;
        else if (rd32(ph) == PT_LOAD && !load)
            load = ph;
    }
    if (!iopmod || !load)
        return IRX_ERR_FORMAT;

    /* IOPMOD: module info, entry, gp, text, data, bss sizes, version, name. */
    uint32_t mi_off = rd32(iopmod + 4), mi_size = rd32(iopmod + 16);
    if (mi_size < 27 || !in_file(size, mi_off, mi_size))
        return IRX_ERR_FORMAT;
    const uint8_t *mi = file + mi_off;
    out->entry = rd32(mi + 4) + base;
    out->gp = rd32(mi + 8) + base;
    out->text_size = rd32(mi + 12);
    out->data_size = rd32(mi + 16);
    out->bss_size = rd32(mi + 20);
    out->version = rd16(mi + 24);
    size_t n = mi_size - 26 < sizeof out->name - 1 ? mi_size - 26 : sizeof out->name - 1;
    memcpy(out->name, mi + 26, n);
    out->name[n] = 0;

    uint32_t off = rd32(load + 4), vaddr = rd32(load + 8), filesz = rd32(load + 16), memsz = rd32(load + 20);
    if (vaddr != 0 || filesz > memsz || !in_file(size, off, filesz))
        return IRX_ERR_FORMAT;
    if (base >= IOP_RAM_SIZE || memsz > IOP_RAM_SIZE - base || memsz < 4)
        return IRX_ERR_RANGE;
    uint8_t *image = ram + base;
    memcpy(image, file + off, filesz);
    memset(image + filesz, 0, memsz - filesz);
    out->base = base;
    out->image_size = memsz;

    for (uint16_t i = 0; i < shnum; i++) {
        const uint8_t *sh = file + shoff + i * 40u;
        if (rd32(sh + 4) != SHT_REL)
            continue;
        uint32_t roff = rd32(sh + 16), rsize = rd32(sh + 20);
        if (!in_file(size, roff, rsize) || rsize % 8)
            return IRX_ERR_FORMAT;
        irx_status st = relocate(file + roff, rsize / 8, image, memsz, base);
        if (st != IRX_OK)
            return st;
    }

    /* Import tables in .text. */
    uint32_t text = out->text_size < filesz ? out->text_size : filesz;
    for (uint32_t a = 0; a + 20 <= text; a += 4) {
        if (rd32(image + a) != IMPORT_MAGIC)
            continue;
        struct irx_import head;
        memset(&head, 0, sizeof head);
        head.version = rd16(image + a + 8);
        memcpy(head.library, image + a + 12, 8);
        uint32_t s = a + 20;
        for (; s + 8 <= text && rd32(image + s) == STUB_JR_RA; s += 8) {
            uint32_t slot = rd32(image + s + 4);
            if ((slot & 0xFFFF0000u) != 0x24000000u) /* addiu $0, $0, index */
                break;
            if (out->import_count == IRX_MAX_IMPORTS)
                return IRX_ERR_IMPORTS;
            struct irx_import *imp = &out->imports[out->import_count++];
            *imp = head;
            imp->index = (uint16_t)(slot & 0xFFFF);
            imp->stub = base + s;
            wr32(image + s + 4, (uint32_t)out->import_count << 6 | 0x0C); /* syscall code */
        }
        a = s - 4;
    }
    return IRX_OK;
}

uint32_t irx_import_code(const struct irx_module *mod, const char *library, uint16_t index)
{
    for (int i = 0; i < mod->import_count; i++)
        if (mod->imports[i].index == index && strcmp(mod->imports[i].library, library) == 0)
            return (uint32_t)i + 1;
    return 0;
}

const char *irx_status_string(irx_status status)
{
    switch (status) {
    case IRX_OK: return "ok";
    case IRX_ERR_FORMAT: return "not a valid IRX";
    case IRX_ERR_RELOC: return "unsupported relocation";
    case IRX_ERR_RANGE: return "does not fit in IOP RAM";
    case IRX_ERR_IMPORTS: return "too many imports";
    }
    return "?";
}
