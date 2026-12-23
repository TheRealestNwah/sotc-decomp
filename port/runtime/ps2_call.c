#include "ps2_call.h"

#include <assert.h>
#include <stdarg.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARGS 16
#define MAX_SLOTS (2 * MAX_ARGS) /* 4-byte stack slots */

typedef int (*IntCall)(uint32_t, ...);
typedef double (*FloatCall)(uint32_t, ...);

#define SLOTS4(i) s[i], s[i + 1], s[i + 2], s[i + 3]
#define SLOTS(i) SLOTS4(i), SLOTS4(i + 4), SLOTS4(i + 8), SLOTS4(i + 12)

static int by_address(const void *a, const void *b)
{
    uintptr_t x = (uintptr_t)((const PortSignature *)a)->fn;
    uintptr_t y = (uintptr_t)((const PortSignature *)b)->fn;

    return x < y ? -1 : x > y;
}

static const char *find(void (*fn)(void))
{
    static int sorted;
    PortSignature key = {fn, 0};
    const PortSignature *found;

    if (!sorted) {
        qsort(port_signatures, (size_t)port_signature_count, sizeof(key), by_address);
        sorted = 1;
    }
    found = bsearch(&key, port_signatures, (size_t)port_signature_count, sizeof(key), by_address);
    return found ? found->signature : 0;
}

/* Calling through another function type is the point; UBSan would stop it. */
__attribute__((no_sanitize("function")))
int port_ps2_call(void (*fn)(void), const char *kinds, ...)
{
    uint64_t ints[MAX_ARGS];
    uint32_t floats[MAX_ARGS], written[MAX_SLOTS], s[MAX_SLOTS] = {0};
    int ni = 0, nf = 0, nw = 0, n = 0;
    const char *signature = find(fn);
    va_list ap;

    assert(strlen(kinds) <= MAX_ARGS);
    va_start(ap, kinds);
    for (const char *k = kinds; *k; k++) {
        if (*k == 'f') {
            float f = (float)va_arg(ap, double);
            memcpy(&floats[nf], &f, 4);
            written[nw++] = floats[nf++];
        } else if (*k == 'i') {
            int v = va_arg(ap, int);
            ints[ni++] = (uint64_t)(int64_t)v; /* sign-extended, as in an EE register */
            written[nw++] = (uint32_t)v;
        } else {
            /* A 64-bit integer, or a double, which the EE passes like one. */
            if (*k == 'd') {
                double d = va_arg(ap, double);
                memcpy(&ints[ni], &d, 8);
            } else {
                ints[ni] = va_arg(ap, uint64_t);
            }
            memcpy(&written[nw], &ints[ni++], 8);
            nw += 2;
        }
    }
    va_end(ap);

    if (!signature) {
        memcpy(s, written, (size_t)nw * 4);
    } else {
        int ii = 0, fi = 0;

        assert(strlen(signature + 2) <= MAX_ARGS);
        for (const char *p = signature + 2; *p; p++) {
            if (*p == 'f') {
                s[n++] = fi < nf ? floats[fi++] : 0;
                continue;
            }
            uint64_t v = ii < ni ? ints[ii++] : 0;
            s[n++] = (uint32_t)v;
            if (*p != 'i')
                s[n++] = (uint32_t)(v >> 32);
        }
    }

    /* cdecl: the caller cleans up, so slots the callee doesn't take are harmless. */
    if (signature && (signature[0] == 'f' || signature[0] == 'd')) {
        ((FloatCall)fn)(SLOTS(0), SLOTS(16));
        return 0;
    }
    return ((IntCall)fn)(SLOTS(0), SLOTS(16));
}
