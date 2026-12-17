/* Parked: 72 diffs, same length (98 words; 85 before j was pinned to $s7). Constants-only sibling of func_00018228 (see that file): 0x160-byte allocation, packet 2 at +0xC0, 4-quad copy from D_00135D30, 0x60000009 / 0x6C058000, GS reg low word 0x8004. Written the same way as func_00018228 (constant locals before iosMallocAlign, int arg widened to s64); the remaining diffs are the same. */
typedef unsigned long u64;
typedef long s64;
typedef int s128 __attribute__((mode(TI)));
extern char rootPtn[];
extern s128 D_00135D30[];
extern void *iosMallocAlign(void *, int, int);

#ifdef NONMATCHING
static void *func_000183F0(int arg)
{
    s64 giftag = 0x60000009;
    s64 tag20 = 0x1000400000008002L;
    s64 four = 4;
    s64 nloop = 0xDF00000004L;
    s64 tag48 = 0x1000400000008004L;
    int prim = 0x1000101;
    char *buf = iosMallocAlign(rootPtn, 0x160, 0x10);
    char **slot;
    int i;

    *(int *)(buf + 8) = (int)(buf + 0x20);
    *(int *)(buf + 0xC) = (int)(buf + 0xC0);
    *(int *)buf = 0;
    *(int *)(buf + 4) = 0;
    slot = (char **)(buf + 8);
    for (i = 0; i < 2; i++) {
        char *p = *slot;
        s128 *src = D_00135D30;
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
        *(int *)(p + 0x3C) = 0x6C058000;
        *(s64 *)(p + 0x48) = nloop;
        *(s64 *)(p + 0x20) = (sel << 47) | tag20;
        dst = (s128 *)(p + 0x50);
        for (j = 0; j < 4; j++)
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
