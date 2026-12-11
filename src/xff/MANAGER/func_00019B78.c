/* Parked: 106 diffs. Two-buffer GIF display list for a small triangle fan. The vertex quadwords (a 0.866/-0.5 triangle, twice) are stored element by element on the stack, in offset order, and copied in. The 64-bit GIF tag constants are locals set up before the iosMallocAlign call, which puts them in $s2-$s6 as in the Original. The declaration order (reversed) picks the register for each. Remaining: the float constants load in a different order and gcc stores the five reused values early; the sel words are computed with movz instead of the Original's two movn copies (writing sel inline twice made it worse, 126); and the tail stores after the copy loop advance the pointer with separate addiu in the Original. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef long s64;

extern char rootPtn[];
extern void *iosMallocAlign(char *, int, int);

static void *func_00019B78(s64 arg)
{
    float v[32] __attribute__((aligned(16)));
    char *list;
    int *hdr;
    char **slot;
    int buf;
    s64 giftag = 0x6000000D;
    s64 tag20 = (0x10004000L << 0x20) | 0x8002;
    s64 four = 4;
    s64 nloop = (0xDFL << 0x20) | 4;
    s64 tag48 = (0x10004000L << 0x20) | 0x8008;
    int prim = 0x01000101;

    v[0] = 0.0f; v[1] = 0.0f; v[2] = 1.0f; v[3] = 1.0f;
    v[4] = -0.8660254f; v[5] = 0.0f; v[6] = -0.5f; v[7] = 1.0f;
    v[8] = 0.0f; v[9] = 2.0f; v[10] = 0.0f; v[11] = 1.0f;
    v[12] = 0.0f; v[13] = 0.0f; v[14] = 1.0f; v[15] = 1.0f;
    v[16] = 0.8660254f; v[17] = 0.0f; v[18] = -0.5f; v[19] = 1.0f;
    v[20] = 0.0f; v[21] = 2.0f; v[22] = 0.0f; v[23] = 1.0f;
    v[24] = -0.8660254f; v[25] = 0.0f; v[26] = -0.5f; v[27] = 1.0f;
    v[28] = 0.8660254f; v[29] = 0.0f; v[30] = -0.5f; v[31] = 1.0f;
    list = iosMallocAlign(rootPtn, 0x1E0, 0x10);
    hdr = (int *)list;
    hdr[2] = (int)(list + 0x20);
    hdr[0] = 0x12;
    hdr[3] = (int)(list + 0x100);
    hdr[1] = 0;
    slot = (char **)(list + 8);
    for (buf = 0; buf < 2; buf++) {
        char *p = *slot;
        s128 *dst;
        s128 *src = (s128 *)v;
        int *q;
        unsigned int i;
        s64 sel = (arg << 7) | (arg != 0 ? 2 : 0x42);

        *(s64 *)(p + 0x40) = (sel << 0x2F) | tag48;
        *(s64 *)(p + 0x0) = giftag;
        *(int *)(p + 0x8) = 0x10000000;
        *(int *)(p + 0xC) = 0;
        *(int *)(p + 0x10) = 0;
        *(int *)(p + 0x14) = 0;
        *(int *)(p + 0x18) = prim;
        *(int *)(p + 0x1C) = 0x6C0103A0;
        *(s64 *)(p + 0x28) = four;
        *(int *)(p + 0x30) = 0;
        *(int *)(p + 0x34) = 0;
        *(int *)(p + 0x38) = 0;
        *(int *)(p + 0x3C) = 0x6C098000;
        *(s64 *)(p + 0x48) = nloop;
        *(s64 *)(p + 0x20) = (sel << 0x2F) | tag20;
        dst = (s128 *)(p + 0x50);
        for (i = 0; i < 8; i++)
            *dst++ = *src++;
        q = (int *)dst;
        *q++ = 0x14000012;
        *q++ = 0;
        q[1] = 0x10000000;
        q[0] = 0;
        slot += 1;
    }
    return list;
}
#endif
