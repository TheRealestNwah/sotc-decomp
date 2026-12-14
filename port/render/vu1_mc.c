#include "vu1_mc.h"

#include "vu1.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const symbols[VU1_MC_COUNT] = {
    "MC_SOLID",          "MC_SOLID_WATER",         "MC_SOLID_WATER_REFRACT", "MC_SOLID_DISSOLVE", "MC_SOLID_POINTLIGHT",
    "MC_SKIN",           "MC_SKIN_DISSOLVE",       "MC_PARTICLE",            "MC_SOLID_SHADOW_VOLUME",
    "MC_SKIN_SHADOW_VOLUME", "MC_MESH",            "MC_LINE",                "MC_COLLISION",
};

const char *vu1_mc_symbol(int set)
{
    return set >= 0 && set < VU1_MC_COUNT ? symbols[set] : NULL;
}

static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* A NUL-terminated string at `off` in a table of `size` bytes, or NULL. */
static const char *table_string(const uint8_t *table, size_t size, uint32_t off)
{
    if (off >= size || !memchr(table + off, 0, size - off))
        return NULL;
    return (const char *)table + off;
}

int vu1_mc_find(const uint8_t *xff, size_t size, int set, const uint8_t **packet, size_t *packet_size)
{
    const char *want = vu1_mc_symbol(set);
    if (!want || size < 0x70 || memcmp(xff, "xff2", 4) != 0)
        return -1;
    uint32_t nsyms = rd32(xff + 9 * 4), nsect = rd32(xff + 16 * 4);
    uint32_t symtab = rd32(xff + 21 * 4), symstr = rd32(xff + 22 * 4), sections = rd32(xff + 23 * 4);
    uint32_t names = rd32(xff + 26 * 4), shstr = rd32(xff + 27 * 4);
    if (symtab >= size || symstr >= size || sections >= size || names >= size || shstr >= size)
        return -1;
    if ((uint64_t)nsyms * 16 > size - symtab || (uint64_t)nsect * 0x20 > size - sections ||
        (uint64_t)nsect * 4 > size - names)
        return -1;

    /* .vutext's index and contents. */
    uint32_t vutext = 0, vt_off = 0, vt_size = 0;
    for (uint32_t i = 0; i < nsect; i++) {
        const char *name = table_string(xff + shstr, size - shstr, rd32(xff + names + 4 * i));
        if (name && strcmp(name, ".vutext") == 0) {
            const uint8_t *s = xff + sections + 0x20 * i;
            vutext = i;
            vt_size = rd32(s + 8);
            vt_off = rd32(s + 28);
            break;
        }
    }
    if (!vutext || !vt_off || vt_off > size || vt_size > size - vt_off)
        return -1;

    for (uint32_t i = 0; i < nsyms; i++) {
        const uint8_t *s = xff + symtab + 16 * i;
        const char *name = table_string(xff + symstr, size - symstr, rd32(s));
        uint16_t shndx = (uint16_t)(s[14] | s[15] << 8);
        if (name && shndx == vutext && strcmp(name, want) == 0) {
            uint32_t value = rd32(s + 4);
            if (value >= vt_size)
                return -1;
            *packet = xff + vt_off + value;
            *packet_size = vt_size - value;
            return 0;
        }
    }
    return -1;
}

int vu1_mc_upload(const uint8_t *packet, size_t size, uint8_t *micro)
{
    if (size < 16)
        return -1;
    uint32_t tag = rd32(packet);
    uint32_t qwc = tag & 0xFFFFu, id = (tag >> 28) & 7u;
    if (id != 6 || (size_t)qwc * 16 > size - 16) /* expect one "ret" tag */
        return -1;
    /* VIF codes start in the tag's upper half (TTE off). */
    size_t pos = 8, end = 16 + (size_t)qwc * 16;
    int uploaded = 0;
    while (pos + 4 <= end) {
        uint32_t code = rd32(packet + pos);
        uint32_t cmd = (code >> 24) & 0x7Fu, num = (code >> 16) & 0xFFu, imm = code & 0xFFFFu;
        pos += 4;
        if (cmd == 0x00)
            continue;
        if (cmd != 0x4A)
            return -1;
        uint32_t n = num ? num : 256;
        pos = (pos + 7) & ~(size_t)7; /* MPG data is 64-bit aligned */
        if ((size_t)n * 8 > end - pos || (imm + n) * 8 > VU1_MICRO_SIZE)
            return -1;
        memcpy(micro + (size_t)imm * 8, packet + pos, (size_t)n * 8);
        pos += (size_t)n * 8;
        if ((int)(imm + n) > uploaded)
            uploaded = (int)(imm + n);
    }
    return uploaded;
}

uint8_t *vu1_mc_read_file(const char *path, size_t *size)
{
    FILE *f = fopen(path, "rb");
    if (!f)
        return NULL;
    uint8_t *data = NULL;
    long n;
    if (fseek(f, 0, SEEK_END) == 0 && (n = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0) {
        data = malloc((size_t)n);
        if (data && fread(data, 1, (size_t)n, f) != (size_t)n) {
            free(data);
            data = NULL;
        }
        *size = (size_t)n;
    }
    fclose(f);
    return data;
}
