typedef struct {
    char pad0[0x130];
    char *name;
} LayoutClass;

extern int *GetGlDebugSw(void);
extern void iosInitKPrintfContext(void *, int, int, float, float, float, float, float, float);
extern void iosSetKPrintfColorContext(void *, int, float, float, float, float);
extern void kprintfContext(void *, const char *, ...);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern LayoutClass *GetLayoutClass(void *);
extern char gcGlobalVar[];
extern int D_00179A54;
extern const char RO_0017C638[];
extern const char RO_0017C648[];

/* Lists every layout object with kprintf and returns the one at the selected index D_00179A54 (reset to 0 when
   past the end). The first iosInitKPrintfContext goes through a cast prototype with the second int last (EABI
   assigns int and float registers separately) so a2 = 0 is set before the 1.0f copy, as in the Original. The hit
   flag is computed before GetLayoutClass and goes through an empty asm, so gcc materialises it with xor/sltiu
   before the branch like the Original. The colour call's first two arguments are pinned to $a1/$a0 ahead of the
   branch, so a1 = 0 is set before a0 = ctx. */
static inline void disp(char *ctx, int hit, LayoutClass *cls)
{
    register int z __asm__("$5") = 0;
    register char *c __asm__("$4") = ctx;
    if (hit) {
        iosSetKPrintfColorContext(c, z, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C638, cls->name);
    }
}
static void *func_00004F78(void)
{
    char ctx[0x40];
    int count = 0;
    void *sel = 0;
    void **link;
    void *obj;
    LayoutClass *cls;
    void *ob2;
    void **lk2;

    if (*GetGlDebugSw() != 0) {
        ((void(*)(void *, int, float, float, float, float, float, float, int))iosInitKPrintfContext)(ctx, 0, 100.0f, -120.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0);
        kprintfContext(ctx, RO_0017C648);
    }
    obj = 0;
    for (link = isysGroupForFirst(gcGlobalVar + 0x2B8, 0); link != 0; link = isysGroupForNext(link, 0)) {
        obj = *link;
        count++;
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
    if (D_00179A54 >= count) {
        D_00179A54 = 0;
    }
    count = 0;
    ob2 = 0;
    for (lk2 = isysGroupForFirst(gcGlobalVar + 0x2B8, 0); lk2 != 0; lk2 = isysGroupForNext(lk2, 0)) {
        ob2 = *lk2;
        { int d = D_00179A54; int h; h = count == d; cls = GetLayoutClass(ob2); __asm__("" : "+r"(h)); disp(ctx, h, cls); }
        if (count == D_00179A54) {
            sel = ob2;
        }
        count++;
    }
    if (ob2 != 0) {
        isysGroupForExit(ob2, 0);
    }
    return sel;
}
