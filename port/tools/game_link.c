/* Links Game code with the port (roadmap.md, M3 phase B): anything Game code
 * needs that nothing provides is a stub that stops loudly (tools/port_link.py).
 * Given the owner's Disc image, it loads the three modules' data and binds
 * their pointers. It doesn't run Game code yet. */
#include "disc_image.h"
#include "module_data.h"

#include <stdio.h>
#include <stdlib.h>

extern const ModuleData module_KERNEL, module_MANAGER, module_GAMECORE;
extern const void *port_link_resolve(void *context, const char *name);

/* The UCRT has these only as inlines, and Game code declares its own: taking
 * their addresses here gives them a definition to link to. */
const void *const game_link_crt[] = {(const void *)sscanf};

int main(int argc, char **argv)
{
    static const ModuleData *const modules[] = {&module_KERNEL, &module_MANAGER, &module_GAMECORE};
    DiscImage *disc = NULL;

    if (argc < 2 || disc_open(argv[1], &disc) != DISC_OK) {
        fprintf(stderr, "usage: game_link <Disc image>\n");
        return 1;
    }
    for (int i = 0; i < 3; i++) {
        const ModuleData *m = modules[i];
        const char *missing = "";
        DiscFile file;
        void *xff;
        ModuleStatus status;

        if (disc_find_file(disc, m->file, &file) != DISC_OK || !(xff = malloc(file.size)) ||
            disc_read(disc, (uint64_t)file.lsn * DISC_SECTOR_SIZE, xff, file.size) != DISC_OK) {
            fprintf(stderr, "%s: can't read it\n", m->file);
            return 1;
        }
        status = module_data_load(m, xff, file.size, port_link_resolve, NULL, &missing);
        printf("%s: status %d, %u relocations %s\n", m->file, (int)status, (unsigned)m->reloc_count, missing);
        free(xff);
        if (status != MODULE_OK)
            return 1;
    }
    disc_close(disc);
    return 0;
}
