/* 91 diffs (96 before buf was pinned to $v0), same length (105 words). VIF packet allocator in the func_00018228 family (see that park): 0x140 bytes, two 0xB0-byte packets, 3-quad copy of D_00135F80, tags 0x60000008 / 0x6C048000 / 0x14000014, GS reg low words 8003 (value (arg<<7)|(arg?4:0x44)) and 8002 (value (arg<<7)|(arg?5:0x45)). Same register-allocation diffs as the family: the Original hoists constants into saved registers and recomputes (arg << 7) per use. */
typedef unsigned long u64;
typedef int s128 __attribute__((mode(TI)));
extern char rootPtn[];
extern s128 D_00135F80[];
extern void *iosMallocAlign(void *, int, int);

#ifdef NONMATCHING
static void *func_00019FB8(int arg)
{
    register char *buf asm("$2") = iosMallocAlign(rootPtn, 0x140, 0x10);
    int i;
    int j;

    *(int *)(buf + 8) = (int)(buf + 0x20);
    *(int *)(buf + 0xC) = (int)(buf + 0xB0);
    *(int *)buf = 0;
    *(int *)(buf + 4) = 0;
    for (i = 0; i < 2; i++) {
        char *p = *(char **)(buf + 8 + i * 4);
        s128 *src = D_00135F80;
        s128 *dst;
        u64 a;
        u64 b;

        a = arg != 0 ? (u64)((arg << 7) | 4) : (u64)((arg << 7) | 0x44);
        b = arg != 0 ? (u64)((arg << 7) | 5) : (u64)((arg << 7) | 0x45);
        *(u64 *)(p + 0x40) = (a << 47) | 0x1000400000008003UL;
        *(u64 *)(p + 0) = 0x60000008UL;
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
        *(int *)(p + 0x3C) = 0x6C048000;
        *(u64 *)(p + 0x48) = 0xDF00000004UL;
        *(u64 *)(p + 0x20) = (b << 47) | 0x1000400000008002UL;
        dst = (s128 *)(p + 0x50);
        for (j = 0; j < 3; j++)
            *dst++ = *src++;
        *(int *)dst = 0x14000014;
        dst = (s128 *)((char *)dst + 4);
        *(int *)dst = 0;
        dst = (s128 *)((char *)dst + 4);
        *(int *)((char *)dst + 4) = 0x10000000;
        *(int *)dst = 0;
    }
    return buf;
}
#endif
