#include "port.h"
#include "ps2_call.h"

#include <assert.h>
#include <stdio.h>

static char seen[128];

static void reordered(float speed, void *actor)
{
    snprintf(seen, sizeof(seen), "%g %d", speed, *(int *)actor);
}

static int wide(void *actor, float f, long long l, int a, float g)
{
    snprintf(seen, sizeof(seen), "%d %g %lld %d %g", *(int *)actor, f, l, a, g);
    return 7;
}

static float answers(int a, float f)
{
    return (float)a + f;
}

static void unknown(int a, float f, long long l)
{
    snprintf(seen, sizeof(seen), "%d %g %lld", a, f, l);
}

PortSignature port_signatures[] = {
    {(void (*)(void))reordered, "v:fi"},
    {(void (*)(void))wide, "i:iflif"},
    {(void (*)(void))answers, "f:if"},
};
const int port_signature_count = 3;

#define CHECK(text) assert(!strcmp(seen, text))

#include <string.h>

int main(void)
{
    int actor = 42;
    long long big = -5000000000LL;

    PS2_CALL(reordered, &actor, 2.5f);
    CHECK("2.5 42");
    /* one dispatcher's order: ints and floats interleaved another way */
    assert(PS2_CALL(wide, &actor, 3, big, 1.0f, 2.0f) == 7);
    CHECK("42 1 3 -705032704 2"); /* the callee's k-th int gets the k-th int passed */
    assert(PS2_CALL(wide, &actor, 1.5f, -1, 9, 0.5f) == 7);
    CHECK("42 1.5 -1 9 0.5");
    for (int i = 0; i < 100; i++) /* a float result must not fill the x87 stack */
        PS2_CALL(answers, 1, 1.0f);
    assert(answers(1, 0.5f) == 1.5f);
    PS2_CALL(unknown, 1, 2.0f, big);
    CHECK("1 2 -5000000000");
    puts("ok");
    return 0;
}
