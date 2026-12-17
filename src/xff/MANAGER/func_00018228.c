/* Parked: 72 diffs, same length (98 words; 85 before j was pinned to $s7). Allocates and fills a pair of VIF/GIF packets (iosMallocAlign 0x180 bytes, header words 8/0xC point at the two 0xB0-byte packets): each packet gets the DMAtag-like words (0x6000000A, 0x10000000, 0x01000101, 0x6C0103A0, 0x6C068000), two GS-reg qwords whose value is ((arg << 7) | (arg ? 2 : 0x42)) << 47 | 0x10004000_0000800x, a 5-quad copy of D_00135CE0, and a 0x14000012 / 0x10000000 tail. Sibling func_000183F0 differs only in constants (0x160 bytes, 4 quads from D_00135D30, 0x60000009, 0x6C058000, reg low word 8004). The GIF tag constants are locals set before iosMallocAlign (declared in reverse so they land in $s2-$s6 like the Original, with the 0x01000101 word in $s1), and arg is an int widened to s64 for the shift. Remaining: the Original keeps the source table address in $s7 and a copy of arg in $t2, and computes (arg << 7) twice (one copy hoisted into $t1, one inside the loop) with two movn; ours computes one sel with movz. Writing the two GS-reg values as separate expressions made it worse (95-108). */
typedef unsigned long u64;
typedef long s64;
typedef int s128 __attribute__((mode(TI)));
extern char rootPtn[];
extern s128 D_00135CE0[];
extern void *iosMallocAlign(void *, int, int);

#ifdef NONMATCHING
static void *func_00018228(int arg)
{
    s64 giftag = 0x6000000A;
    s64 tag20 = 0x1000400000008002L;
    s64 four = 4;
    s64 nloop = 0xDF00000004L;
    s64 tag48 = 0x1000400000008005L;
    int prim = 0x1000101;
    char *buf = iosMallocAlign(rootPtn, 0x180, 0x10);
    char **slot;
    int i;

    *(int *)(buf + 8) = (int)(buf + 0x20);
    *(int *)(buf + 0xC) = (int)(buf + 0xD0);
    *(int *)buf = 0;
    *(int *)(buf + 4) = 0;
    slot = (char **)(buf + 8);
    for (i = 0; i < 2; i++) {
        char *p = *slot;
        s128 *src = D_00135CE0;
        s128 *dst;
        register unsigned int j asm("$23");
        s64 sel = ((s64)arg << 7) | (arg != 0 ? 2 : 0x42);

        *(s64 *)(p + 0x40) = (sel << 47) | tag48;
        *(s64 *)(p + 0) = giftag;
        *(int *)(p + 8) = 0x10000000;
        *(int *)(p + 0xC) = 0;
        *(int *)(p + 0x10) = 0;
        *(int *)(p + 0x14) = 0;
        *(int *)(p + 0x18) = prim;
        *(int *)(p + 0x1C) = 0x6C0103A0;
        *(s64 *)(p + 0x28) = four;
        *(int *)(p + 0x30) = 0;
        *(int *)(p + 0x34) = 0;
        *(int *)(p + 0x38) = 0;
        *(int *)(p + 0x3C) = 0x6C068000;
        *(s64 *)(p + 0x48) = nloop;
        *(s64 *)(p + 0x20) = (sel << 47) | tag20;
        dst = (s128 *)(p + 0x50);
        for (j = 0; j < 5; j++)
            *dst++ = *src++;
        {
            int *q = (int *)dst;
            *q++ = 0x14000012;
            *q++ = 0;
            q[1] = 0x10000000;
            q[0] = 0;
        }
        slot += 1;
    }
    return buf;
}
#endif
