/*
 * Disassembles one of the game's VU1 microprogram sets from the owner's
 * MANAGER.XFF, to read while translating it to C (docs/vu1-microprograms.md).
 *
 *   vu1dis <MANAGER.XFF> <set> [-o listing.txt]
 *   vu1dis <MANAGER.XFF> --list
 *
 * <set> is an index into MicroCode[] (0 = MC_SOLID) or a symbol name such
 * as MC_SOLID. The listing is the owner's local working copy: it is the
 * game's code, so it never goes into the repository.
 */
#include "vu1.h"
#include "vu1_mc.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int parse_set(const char *s)
{
    for (int i = 0; i < VU1_MC_COUNT; i++)
        if (strcmp(s, vu1_mc_symbol(i)) == 0 || strcmp(s, vu1_mc_symbol(i) + 3) == 0)
            return i;
    char *end;
    long v = strtol(s, &end, 0);
    return (*end == 0 && v >= 0 && v < VU1_MC_COUNT) ? (int)v : -1;
}

int main(int argc, char **argv)
{
    const char *path = NULL, *set_arg = NULL, *output = NULL;
    int list = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-o") == 0 && i + 1 < argc)
            output = argv[++i];
        else if (strcmp(argv[i], "--list") == 0)
            list = 1;
        else if (!path)
            path = argv[i];
        else if (!set_arg)
            set_arg = argv[i];
    }
    if (!path || (!set_arg && !list)) {
        fprintf(stderr, "usage: %s <MANAGER.XFF> <set> [-o listing.txt] | --list\n", argv[0]);
        return 2;
    }
    size_t size = 0;
    uint8_t *xff = vu1_mc_read_file(path, &size);
    if (!xff) {
        fprintf(stderr, "%s: cannot read\n", path);
        return 1;
    }
    static uint8_t micro[VU1_MICRO_SIZE];
    if (list) {
        for (int i = 0; i < VU1_MC_COUNT; i++) {
            const uint8_t *packet;
            size_t packet_size;
            int n = -1;
            if (vu1_mc_find(xff, size, i, &packet, &packet_size) == 0)
                n = vu1_mc_upload(packet, packet_size, micro);
            printf("%2d %-24s %5d instruction pairs\n", i, vu1_mc_symbol(i), n);
        }
        free(xff);
        return 0;
    }
    int set = parse_set(set_arg);
    const uint8_t *packet;
    size_t packet_size;
    if (set < 0 || vu1_mc_find(xff, size, set, &packet, &packet_size) != 0) {
        fprintf(stderr, "%s: no microprogram set %s\n", path, set_arg);
        free(xff);
        return 1;
    }
    memset(micro, 0, sizeof(micro));
    int n = vu1_mc_upload(packet, packet_size, micro);
    if (n < 0) {
        fprintf(stderr, "%s: unexpected VIF codes in %s\n", path, vu1_mc_symbol(set));
        free(xff);
        return 1;
    }
    FILE *out = output ? fopen(output, "w") : stdout;
    if (!out) {
        fprintf(stderr, "%s: cannot write\n", output);
        free(xff);
        return 1;
    }
    struct vu1 vu;
    memcpy(vu.micro, micro, sizeof(micro));
    fprintf(out, "; %s: %d instruction pairs\n", vu1_mc_symbol(set), n);
    for (int pc = 0; pc < n; pc++) {
        char line[160];
        vu1_disasm(vu1_fetch(&vu, (uint32_t)pc), (uint32_t)pc, line, sizeof(line));
        fprintf(out, "L%03x: %s\n", pc, line);
    }
    if (output)
        fclose(out);
    free(xff);
    return 0;
}
