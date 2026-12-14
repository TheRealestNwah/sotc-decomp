#include "arena.h"
#include "check.h"

#include <string.h>

static int all_zero(const unsigned char *p, size_t size)
{
    for (size_t i = 0; i < size; i++)
        if (p[i])
            return 0;
    return 1;
}

static void test_init_regions(void)
{
    unsigned char *ram, *spr;

    CHECK_EQ(arena_base_ptr, NULL);
    CHECK_EQ(arena_init(), ARENA_OK);
    CHECK(arena_base_ptr != NULL);
    CHECK_EQ(arena_init(), ARENA_ERR_STATE);

    CHECK(arena_is_committed(ARENA_EE_RAM_BASE, ARENA_EE_RAM_SIZE));
    CHECK(arena_is_committed(ARENA_SCRATCHPAD_BASE, ARENA_SCRATCHPAD_SIZE));
    CHECK(!arena_is_committed(ARENA_HOST_BASE, 1));
    CHECK(!arena_is_committed(ARENA_EE_RAM_SIZE - 1, 2));

    /* Both regions start zeroed and are writable end to end. */
    ram = arena_base_ptr + ARENA_EE_RAM_BASE;
    spr = arena_ptr(ARENA_SCRATCHPAD_BASE);
    CHECK(all_zero(ram + 0x100000, 0x1000));
    CHECK(all_zero(spr, ARENA_SCRATCHPAD_SIZE));
    ram[0] = 0x11;
    ram[ARENA_EE_RAM_SIZE - 1] = 0x22;
    spr[0] = 0x33;
    spr[ARENA_SCRATCHPAD_SIZE - 1] = 0x44;
    CHECK_EQ(ram[0], 0x11);
    CHECK_EQ(ram[ARENA_EE_RAM_SIZE - 1], 0x22);
    CHECK_EQ(*(unsigned char *)arena_ptr(ARENA_SCRATCHPAD_BASE + ARENA_SCRATCHPAD_SIZE - 1), 0x44);
}

static void test_pointer_conversion(void)
{
    uint32_t offsets[] = {1, 0x100000, ARENA_EE_RAM_SIZE - 4, ARENA_SCRATCHPAD_BASE, 0xFFFFFFFFu};

    CHECK_EQ(arena_ptr(0), NULL);
    CHECK_EQ(arena_offset(NULL), 0u);
    for (size_t i = 0; i < sizeof(offsets) / sizeof(offsets[0]); i++) {
        void *p = arena_ptr(offsets[i]);
        CHECK_EQ((unsigned char *)p, arena_base_ptr + offsets[i]);
        CHECK(arena_contains(p));
        CHECK_EQ(arena_offset(p), offsets[i]);
    }
    CHECK(arena_contains(arena_base_ptr));
    CHECK(!arena_contains((const void *)((uintptr_t)arena_base_ptr - 1)));
    CHECK(!arena_contains(&offsets[0]));

    /* A 32-bit offset stored in game data reads back as a pointer. */
    {
        uint32_t *table = arena_ptr(0x200000);
        uint32_t *target = arena_ptr(0x300040);
        *target = 0xC0105505u;
        table[0] = arena_offset(target);
        CHECK_EQ(table[0], 0x300040u);
        CHECK_EQ(*(uint32_t *)arena_ptr(table[0]), 0xC0105505u);
    }
}

static void test_ps2_addresses(void)
{
    static const struct {
        uint32_t address;
        int ok;
        uint32_t offset;
    } cases[] = {
        {0x00000000u, 1, 0x00000000u},
        {0x00100000u, 1, 0x00100000u},
        {0x01FFFFFFu, 1, 0x01FFFFFFu},
        {0x02000000u, 0, 0},           /* past RAM */
        {0x20123450u, 1, 0x00123450u}, /* uncached */
        {0x30123450u, 1, 0x00123450u}, /* uncached accelerated */
        {0x80123450u, 1, 0x00123450u}, /* kseg0 */
        {0xA0123450u, 1, 0x00123450u}, /* kseg1 */
        {0x82000000u, 0, 0},
        {0x70000000u, 1, 0x70000000u}, /* scratchpad */
        {0x70003FFFu, 1, 0x70003FFFu},
        {0x70004000u, 0, 0},
        {0x10000000u, 0, 0}, /* hardware registers */
        {0x12000000u, 0, 0},
        {0x1FC00000u, 0, 0}, /* BIOS */
        {0xFFFFFFFFu, 0, 0},
    };

    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        uint32_t offset = 0xDEADBEEFu;
        int ok = arena_ps2_to_offset(cases[i].address, &offset);
        CHECK_EQ(ok, cases[i].ok);
        if (ok && cases[i].ok)
            CHECK_EQ(offset, cases[i].offset);
    }
}

static void test_commit(void)
{
    unsigned char *host;

    CHECK_EQ(arena_commit(ARENA_HOST_BASE + 0x100, 0x20000), ARENA_OK);
    /* Rounded out to whole pages. */
    CHECK(arena_is_committed(ARENA_HOST_BASE, 0x30000));
    CHECK(!arena_is_committed(ARENA_HOST_BASE + 0x30000, 1));

    host = arena_ptr(ARENA_HOST_BASE);
    CHECK(all_zero(host, 0x30000));
    memset(host, 0x5A, 0x30000);

    /* Committing again, overlapping, keeps what is there. */
    CHECK_EQ(arena_commit(ARENA_HOST_BASE + 0x10000, 0x40000), ARENA_OK);
    CHECK_EQ(host[0x2FFFF], 0x5A);
    CHECK(all_zero(host + 0x30000, 0x20000));

    /* Decommit drops the contents; a later commit reads zero. */
    CHECK_EQ(arena_decommit(ARENA_HOST_BASE, 0x50000), ARENA_OK);
    CHECK(!arena_is_committed(ARENA_HOST_BASE, 1));
    CHECK_EQ(arena_commit(ARENA_HOST_BASE, 0x10000), ARENA_OK);
    CHECK(all_zero(host, 0x10000));
    CHECK_EQ(arena_decommit(ARENA_HOST_BASE, 0x10000), ARENA_OK);

    /* The top of the arena is reachable; past it is not. */
    CHECK_EQ(arena_commit(0xFFFF0000u, 0x10000), ARENA_OK);
    *(unsigned char *)arena_ptr(0xFFFFFFFFu) = 1;
    CHECK_EQ(arena_decommit(0xFFFF0000u, 0x10000), ARENA_OK);
    CHECK_EQ(arena_commit(0xFFFF0000u, 0x10001), ARENA_ERR_RANGE);
    CHECK_EQ(arena_commit(0x1000, 0), ARENA_ERR_RANGE);
    CHECK(!arena_is_committed(0x1000, 0));
}

static void test_shutdown(void)
{
    arena_shutdown();
    CHECK_EQ(arena_base_ptr, NULL);
    CHECK_EQ(arena_ptr(0), NULL);
    CHECK_EQ(arena_commit(0, 1), ARENA_ERR_STATE);
    CHECK(!arena_is_committed(0, 1));
    arena_shutdown(); /* harmless twice */

    /* A fresh arena starts zeroed again. */
    CHECK_EQ(arena_init(), ARENA_OK);
    CHECK_EQ(*(unsigned char *)arena_ptr(ARENA_SCRATCHPAD_BASE), 0);
    CHECK(!arena_is_committed(ARENA_HOST_BASE, 1));
    arena_shutdown();
}

int main(void)
{
    test_init_regions();
    test_pointer_conversion();
    test_ps2_addresses();
    test_commit();
    test_shutdown();
    return check_finish("test_arena");
}
