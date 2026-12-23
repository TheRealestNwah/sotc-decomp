/* KERNEL's data from the owner's Disc image, bound to the names Game code
 * uses. Local only: needs the Disc image. Expected values come from the file
 * itself, so nothing of the game is in this source. */
#include "disc_image.h"
#include "module_data.h"

#include "check.h"

#include <stdlib.h>
#include <string.h>

extern const ModuleData module_KERNEL;

/* As src/xff/KERNEL/iosmemory.c declares it: a table in .data. */
extern signed char D_00040650[];

/* Stands in for the functions, which don't all build for the port yet. */
static int stand_in;

static const void *resolve(void *context, const char *name)
{
    (void)name;
    ++*(int *)context;
    return &stand_in;
}

int main(int argc, char **argv)
{
    DiscImage *disc = NULL;
    DiscFile file;
    unsigned char *xff;
    int resolved = 0;
    const ModuleData *m = &module_KERNEL;

    if (argc < 2 || disc_open(argv[1], &disc) != DISC_OK)
        return 77; /* no Disc image: skip */
    CHECK_EQ(disc_find_file(disc, m->file, &file), DISC_OK);
    if (check_failures)
        return check_finish("test_module_kernel");
    xff = malloc(file.size);
    CHECK(xff != NULL);
    CHECK_EQ(disc_read(disc, (uint64_t)file.lsn * DISC_SECTOR_SIZE, xff, file.size), DISC_OK);
    CHECK_EQ(module_data_load(m, xff, file.size, resolve, &resolved, NULL), MODULE_OK);

    CHECK(resolved > 0);
    /* The extern sits inside one of the blocks and reads the file's bytes. */
    int found = 0;
    for (uint32_t i = 0; i < m->section_count; i++) {
        const ModuleSection *s = &m->sections[i];
        uintptr_t at = (uintptr_t)D_00040650 - (uintptr_t)s->block;
        if ((uintptr_t)D_00040650 >= (uintptr_t)s->block && at < s->size && s->file_offset) {
            CHECK(!memcmp(D_00040650, xff + s->file_offset + at, 0x80));
            found = 1;
        }
    }
    CHECK(found);
    /* Every data pointer lands in its target section. */
    for (uint32_t i = 0; i < m->reloc_count; i++) {
        const ModuleReloc *r = &m->relocs[i];
        uint32_t word;
        memcpy(&word, m->sections[r->section].block + r->offset, 4);
        if (r->target != MODULE_FUNCTION) {
            uintptr_t at = word - (uintptr_t)m->sections[r->target].block;
            CHECK(at <= m->sections[r->target].size);
        }
    }
    free(xff);
    disc_close(disc);
    return check_finish("test_module_kernel");
}
