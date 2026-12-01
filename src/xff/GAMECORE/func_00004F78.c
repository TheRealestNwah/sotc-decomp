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

#ifdef NONMATCHING
/* Parked: 10 words differ, all scheduling: the Original moves the 1.0f copy and a2 = 0 in the first
   iosInitKPrintfContext setup in the other order, and orders the color constant, the hit test and the
   kprintfContext arguments a little differently in the selected-entry display. The hit flag goes through an
   empty asm so gcc materialises it with xor/sltiu before the branch, like the Original (43 words without it). */
static inline void disp3(char *ctx, int i, int sel, LayoutClass *cls)
{
    if (i == sel) {
        iosSetKPrintfColorContext(ctx, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C638, cls->name);
    }
}
static inline void disp4(char *ctx, LayoutClass *cls, int hit)
{
    if (hit) {
        iosSetKPrintfColorContext(ctx, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C638, cls->name);
    }
}
static inline void disp(char *ctx, int hit, LayoutClass *cls)
{
    if (hit) {
        iosSetKPrintfColorContext(ctx, 0, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C638, cls->name);
    }
}
static inline void disp2(char *ctx, LayoutClass *cls, int hit)
{
    if (hit) {
        iosSetKPrintfColorContext(ctx, 0, 1.0f, 1.0f, 1.0f, 1.0f);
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
        iosInitKPrintfContext(ctx, 0, 0, 100.0f, -120.0f, 1.0f, 0.5f, 0.0f, 1.0f);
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
        { int d = D_00179A54; int h; cls = GetLayoutClass(ob2); h = count == d; __asm__("" : "+r"(h)); disp(ctx, h, cls); }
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
#endif
