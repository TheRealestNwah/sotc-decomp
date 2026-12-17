#ifdef NONMATCHING
/* 78 diffs (86 before i was pinned to $t1; was 88: an empty asm after the first (b << 47) | gif0 store, found by tools/sweep.py). First of six sibling GS packet-set builders (func_00018228, func_000183F0, func_000185B8, func_00019DE0, func_00019FB8, func_0001A190: same frame shape, different constants and copy counts). Allocates 0x160 bytes from rootPtn, sets size 0x14 and two packet pointers (+0x20, +0xC0), then fills each packet with GIF tag 0x60000009, register words, a flag-dependent 64-bit value ((flag << 7 | 4 or 0x44) << 47 | 0x10004000_00008004, and the 5/0x45 variant), a 4-qword copy from D_00135F40 and the 0x14000014 trailer. The 64-bit constants declared as initialized locals before the iosMallocAlign call reproduce the Original's frame 0x50 and callee-saved constants; gcc assigns them in roughly reverse declaration order. Remaining differences: the Original computes gif4 before the call into s1 and keeps the D_00135F40 base in fp (ours: registers shifted by one), recomputes flag << 7 inside the loop for the first value while hoisting it for the second, keeps the literal 4 in a2 inside the loop, and uses movn for both selects (ours: movz for the second). A match here would carry over to the other five. */
typedef unsigned long u64;
typedef int s128 __attribute__((mode(TI)));

extern char rootPtn[];
extern s128 D_00135F40[];
extern void *iosMallocAlign(void *, int, int);

typedef struct {
    int size;
    int zero;
    int *pkt[2];
} PktSet;

void *func_00019DE0(int flag)
{
    u64 dma = 0x60000009;
    u64 a45 = 0x45;
    u64 a5 = 5;
    u64 gif0 = 0x1000400000008000;
    u64 tag48 = 0xDF00000004;
    u64 a44 = 0x44;
    u64 gif4 = 0x1000400000008004;
    PktSet *set = iosMallocAlign(rootPtn, 0x160, 0x10);
    register int i asm("$9");

    set->size = 0x14;
    set->zero = 0;
    set->pkt[0] = (int *)((char *)set + 0x20);
    set->pkt[1] = (int *)((char *)set + 0xC0);
    for (i = 0; i < 2; i++) {
        char *p = (char *)set->pkt[i];
        s128 *src = D_00135F40;
        s128 *dst;
        unsigned int j;
        int *q;
        u64 f = flag;
        u64 a, b;

        a = (f << 7) | (flag ? 4 : a44);
        b = flag ? (f << 7) | a5 : (f << 7) | a45;
        *(u64 *)(p + 0x40) = (a << 47) | gif4;
        *(u64 *)(p + 0x0) = dma;
        *(int *)(p + 8) = 0x10000000;
        *(int *)(p + 0xC) = 0;
        *(int *)(p + 0x10) = 0;
        *(int *)(p + 0x14) = 0;
        *(int *)(p + 0x18) = 0x1000101;
        *(int *)(p + 0x1C) = 0x6C0103A0;
        *(u64 *)(p + 0x28) = 4;
        *(int *)(p + 0x30) = 0;
        *(int *)(p + 0x34) = 0;
        *(int *)(p + 0x38) = 0;
        *(int *)(p + 0x3C) = 0x6C058000;
        *(u64 *)(p + 0x48) = tag48;
        *(u64 *)(p + 0x20) = (b << 47) | gif0;
        __asm__ volatile("");
        dst = (s128 *)(p + 0x50);
        for (j = 0; j < 4; j++)
            *dst++ = *src++;
        q = (int *)dst;
        *q = 0x14000014;
        q++;
        *q = 0;
        q++;
        q[1] = 0x10000000;
        q[0] = 0;
    }
    return set;
}
#endif
