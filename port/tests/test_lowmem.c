#include "lowmem.h"

#include "check.h"
#include "fiber.h"

#include <stdlib.h>

static int global;
static Fiber *host;
static uintptr_t stack_address;

/* A 4-byte field, as game structures have, must give the pointer back. */
static int fits(const void *p)
{
    return (const void *)(uintptr_t)(int32_t)(intptr_t)p == p;
}

static void on_fiber(void *arg)
{
    int local = 0;

    stack_address = (uintptr_t)&local;
    CHECK(fits(&local));
    fiber_switch(arg, host);
}

int main(void)
{
    uint32_t ram = lowmem_init();
    volatile unsigned char *at;
    Fiber *fiber;

    CHECK(ram != 0);
    if (!ram)
        return check_finish("test_lowmem");
    CHECK_EQ(lowmem_init(), ram);
#if !__has_feature(address_sanitizer)
    /* Room for the game: at least three quarters of the PS2's RAM. ASan's
     * own globals sit below the array, so it isn't checked there. */
    CHECK(ram <= LOWMEM_EE_RAM_END / 4);
#endif

    at = (volatile unsigned char *)(uintptr_t)ram;
    CHECK_EQ(at[0], 0);
    at[0] = 0x11;
    at = (volatile unsigned char *)(uintptr_t)(LOWMEM_EE_RAM_END - 1);
    at[0] = 0x22;
    CHECK_EQ(at[0], 0x22);

    at = (volatile unsigned char *)(uintptr_t)LOWMEM_SCRATCHPAD_BASE;
    CHECK_EQ(at[LOWMEM_SCRATCHPAD_SIZE - 1], 0);
    at[LOWMEM_SCRATCHPAD_SIZE - 1] = 0x33;
    CHECK_EQ(at[LOWMEM_SCRATCHPAD_SIZE - 1], 0x33);

    CHECK(fits(&global));
    CHECK(fits((const void *)(uintptr_t)&main));
    /* DMA addresses keep only 28 bits. */
    CHECK((uintptr_t)&global < 0x10000000u);

    host = fiber_init_thread();
    fiber = fiber_create(0x10000, on_fiber, NULL);
    CHECK(host != NULL && fiber != NULL);
    if (host && fiber) {
        CHECK(fiber_reset(fiber, on_fiber, fiber));
        fiber_switch(host, fiber);
        CHECK(stack_address != 0);
        fiber_destroy(fiber);
        fiber_exit_thread(host);
    }
#ifdef _WIN32
    /* Windows keeps the whole process below 2 GB, host allocations too. */
    CHECK(fits(malloc(1)) && fits(malloc(1 << 26)));
#endif
    return check_finish("test_lowmem");
}
