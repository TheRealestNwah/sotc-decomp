/*
 * The Sound driver's test oracle (sound/sg2_ref.c): the owner's
 * SG2IOPM1.IRX, read from the Disc image given as argv[1], running on the
 * interpreter, through the hand-worked scenario in sg2_scenario.h. Without a
 * Disc image the test has nothing to run and passes.
 */
#include "sg2_ref.h"
#include "sg2_scenario.h"

static int ref_rpc(void *drv, const struct sg2_cmd *cmds, int n, uint8_t *reply)
{
    int r = sg2_ref_rpc(drv, cmds, n, reply);
    if (r != 0)
        fprintf(stderr, "sg2_ref: %s\n", sg2_ref_error(drv));
    return r;
}

static void run(const uint8_t *irx, size_t size)
{
    uint8_t *ram = calloc(1, IOP_RAM_SIZE);
    struct sg2_ref *ref = 0;
    if (!ram)
        exit(1);
    sd_record_init(&rec, ram, SG2_REF_BASE, 1);
    if (sg2_ref_open(&ref, irx, size, ram, &sd_record_ops, &rec) != 0) {
        fprintf(stderr, "sg2_ref_open: %s\n", ref ? sg2_ref_error(ref) : "out of memory");
        check_failures++;
        sg2_ref_close(ref);
        free(ram);
        return;
    }
    CHECK(strcmp(sg2_ref_module(ref)->name, "sg2iop_driver") == 0);
    CHECK_EQ(sg2_ref_module(ref)->import_count, 26);
    scenario_rpc = ref_rpc;
    scenario_drv = ref;
    sg2_scenario(ram);
    sg2_ref_close(ref);
    sd_record_free(&rec);
    free(ram);
}

int main(int argc, char **argv)
{
    size_t size = 0;
    uint8_t *irx = argc > 1 && argv[1][0] ? sg2_read_driver(argv[1], &size) : 0;
    if (!irx) {
        printf("test_sg2_ref: no Disc image, nothing to check\n");
        return 0;
    }
    run(irx, size);
    free(irx);
    return check_finish("test_sg2_ref");
}
