extern int func_000781E0(void *);
extern int ModelDispGetWorkSize(int);

/* Each flag test adds n * 64 itself (a shared unit variable turns the tests into early conditional moves without the Original's xori); the 0x123 constant is an opaque local set before the flag chain. */
static int func_00074270(char *w) {
    int n = *(int *)(w + 4);
    int hasExtra = 0;
    int flags;
    int size;
    int base;
    int total;
    int extra;
    int x;

    if (*(int *)(w + 0x78) != 0 || *(int *)(w + 0xC) != 0 || *(int *)(w + 0x10) != 0 ||
        *(void **)(w + 8) != 0)
        hasExtra = 1;
    extra = 0x123;
    __asm__("" : "+r"(extra));
    flags = *(int *)(w + 0x3C);
    size = 0;
    if (flags & 2)
        size += n * 64;
    if (flags & 4)
        size += n * 64;
    if (flags & 0x10)
        size += n * 64;
    if (flags & 0x20)
        size += n * 64;
    if (flags & 8)
        size += n * 64;
    if (flags & 0x40)
        size += n * 64;
    total = 0;
    if (hasExtra)
        total = extra;
    if (flags & 0x80)
        size += n * 64;
    if (flags & 1)
        size += n * 16;
    base = total + size;
    total = base + 0x33;
    if (*(int *)(w + 0x38) != 0 || *(int *)(w + 0xC) != 0)
        total = base + 0xF6;
    if (func_000781E0(w) == 1)
        total += 0x43;
    if (*(char **)(w + 8) != 0)
    {
        x = (n * 4 + (n >> 6)) * 32;
        x += 0x73;
        x += ModelDispGetWorkSize(*(int *)(*(char **)(w + 8) + 0x20));
        total += x;
    }
    return total;
}
