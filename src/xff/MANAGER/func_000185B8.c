/* 30 diffs (was 89), compiles to 101 of the Original's 112 words (more saved registers in the Original), and the uncompared tail is not counted (issue #5326). VIF packet allocator in the func_00018228 family (see that park): 0x180 bytes, header count 4, two 0xB0-byte packets, 5-quad copy of D_00135D70 (the Original counts the copy down from 4 with bgez, unlike func_00018228), same constants and GS regs as func_00018228. The GIF tags and constants are s64 locals set before the loop, the packet slots are walked through a pointer, and both select values are computed at the top of the loop. Remaining: register allocation only (the 0x6000000A tag and the table pointer swap $s5/$s6, the arg copy and loop counter swap $t1/$t2, 2/0x42/0x10000000 rotate through $t3-$t5). */
typedef long s64;
typedef int s128 __attribute__((mode(TI)));
extern char rootPtn[];
extern s128 D_00135D70[];
extern void *iosMallocAlign(void *, int, int);

#ifdef NONMATCHING
static void *func_000185B8(int arg)
{
    char *buf = iosMallocAlign(rootPtn, 0x180, 0x10);
    s128 *table;
    s64 giftag = 0x6000000A;
    s64 tag20 = 0x1000400000008002L;
    s64 four = 4;
    s64 nloop = 0xDF00000004L;
    s64 tag48 = 0x1000400000008005L;
    char **slot;
    int i;

    table = D_00135D70;
    *(int *)buf = 4;
    *(int *)(buf + 8) = (int)(buf + 0x20);
    *(int *)(buf + 0xC) = (int)(buf + 0xD0);
    *(int *)(buf + 4) = 0;
    slot = (char **)(buf + 8);
    for (i = 0; i < 2; i++) {
        char *p = *slot;
        s128 *src = table;
        s128 *dst;
        int j;
        s64 sel = ((s64)arg << 7) | (arg == 0 ? 0x42 : 2);
        s64 sel2 = ((s64)arg << 7) | (arg == 0 ? 0x42 : 2);

        *(s64 *)(p + 0) = giftag;
        *(int *)(p + 8) = 0x10000000;
        *(int *)(p + 0xC) = 0;
        *(int *)(p + 0x10) = 0;
        *(int *)(p + 0x14) = 0;
        *(int *)(p + 0x18) = 0x1000101;
        *(int *)(p + 0x1C) = 0x6C0103A0;
        *(s64 *)(p + 0x28) = four;
        *(int *)(p + 0x30) = 0;
        *(int *)(p + 0x34) = 0;
        *(int *)(p + 0x38) = 0;
        *(int *)(p + 0x3C) = 0x6C068000;
        *(s64 *)(p + 0x48) = nloop;
        *(s64 *)(p + 0x20) = (sel << 47) | tag20;
        *(s64 *)(p + 0x40) = (sel2 << 47) | tag48;
        dst = (s128 *)(p + 0x50);
        for (j = 4; j >= 0; j--)
            *dst++ = *src++;
        *(int *)dst = 0x14000012;
        dst = (s128 *)((char *)dst + 4);
        *(int *)dst = 0;
        dst = (s128 *)((char *)dst + 4);
        *(int *)dst = 0;
        *(int *)((char *)dst + 4) = 0x10000000;
        slot += 1;
    }
    return buf;
}
#endif
