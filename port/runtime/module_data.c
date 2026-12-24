#include "module_data.h"

#include <string.h>

static uint32_t fnv1a(const unsigned char *data, size_t size)
{
    uint32_t hash = 0x811C9DC5u;

    for (size_t i = 0; i < size; i++)
        hash = (hash ^ data[i]) * 0x01000193u;
    return hash;
}

ModuleStatus module_data_load(const ModuleData *module, const void *file, size_t size, ModuleResolve resolve,
                              void *context, const char **missing)
{
    const unsigned char *bytes = file;

    if (size != module->file_size || fnv1a(bytes, size) != module->file_hash)
        return MODULE_ERR_FILE;

    for (uint32_t i = 0; i < module->section_count; i++) {
        const ModuleSection *s = &module->sections[i];
        if (!s->file_offset)
            memset(s->block, 0, s->size);
        else if (s->file_offset <= size && s->size <= size - s->file_offset)
            memcpy(s->block, bytes + s->file_offset, s->size);
        else
            return MODULE_ERR_MAP;
    }

    for (uint32_t i = 0; i < module->reloc_count; i++) {
        const ModuleReloc *r = &module->relocs[i];
        uintptr_t address;
        uint32_t word;

        if (r->section >= module->section_count || module->sections[r->section].size < 4 ||
            r->offset > module->sections[r->section].size - 4)
            return MODULE_ERR_MAP;
        if (r->target == MODULE_PS2_FLOAT) {
            unsigned char *at = module->sections[r->section].block + r->offset;
            memcpy(&word, at, 4);
            word = (word & 0x80000000u) | 0x7F7FFFFFu;
            memcpy(at, &word, 4);
            continue;
        }
        if (r->target == MODULE_FUNCTION) {
            const char *name;
            if (r->addend >= module->function_count)
                return MODULE_ERR_MAP;
            name = module->functions[r->addend];
            address = (uintptr_t)resolve(context, name);
            if (!address) {
                if (missing)
                    *missing = name;
                return MODULE_ERR_SYMBOL;
            }
        } else {
            if (r->target >= module->section_count)
                return MODULE_ERR_MAP;
            address = (uintptr_t)module->sections[r->target].block + r->addend;
        }
        if (address > UINT32_MAX)
            return MODULE_ERR_ADDRESS;
        word = (uint32_t)address;
        memcpy(module->sections[r->section].block + r->offset, &word, 4);
    }
    return MODULE_OK;
}
