/* 63 diffs, same size (121 words; was ~100). Static (alabel): spawns one 0x20-byte chip-arg script object (createScriptObj with func_00024638) per cell along an axis of the D_0017A340 grid: mode 0 iterates x (a2..a2+count) at fixed y from a3, mode 1 iterates y (a3..) at fixed x from a2. D_0017A340 is read directly (no pointer local), count is advanced in place (count += i), the fixed y is negated at the store, and gcGlobalVar+0x308 goes through an inline helper (found by the permuter) so the full gcGlobalVar address is hoisted like the Original's. Remaining: the Original keeps count in t0 until the loop guard (ours copies it to s2 at entry), and the callee-saved numbering of the fixed value and the grid pointer copy differs. */
typedef struct {
    char pad00[0x28];
    int x0;
    int y0;
    char pad30[4];
    int y1;
    int divX;
    int divY;
} StageGrid;
typedef struct { int a; int b; } ChipArg;
extern StageGrid D_0017A340;
extern char gcGlobalVar[];
extern char rootPtn;
extern void func_00024638(void);
extern ChipArg *iosMallocAlign(void *, int, int);
extern int createScriptObj();

#ifdef NONMATCHING
static inline int *fieldAt(char *base, int off)
{
    return (int *)(base + off);
}

static void func_0001ED58(int unused, int mode, int a2, int a3, int count)
{
    int i;
    int end;
    int fixed;
    ChipArg *o;

    switch (mode) {
    case 0:
        i = a2;
        count += i;
        fixed = D_0017A340.y0 + (D_0017A340.y1 - a3 / D_0017A340.divY);
        for (; i < count; i++) {
            int v = D_0017A340.x0 + i / D_0017A340.divX;
            o = iosMallocAlign(&rootPtn, 0x20, 0x10);
            o->a = v;
            o->b = -fixed;
            createScriptObj(func_00024638, o, *fieldAt(gcGlobalVar, 0x308), 0x1000, 0, 1, 0, 0);
        }
        break;
    case 1:
        i = a3;
        count += i;
        fixed = D_0017A340.x0 + a2 / D_0017A340.divX;
        for (; i < count; i++) {
            int v = D_0017A340.y0 + (D_0017A340.y1 - i / D_0017A340.divY);
            o = iosMallocAlign(&rootPtn, 0x20, 0x10);
            o->a = fixed;
            o->b = -v;
            createScriptObj(func_00024638, o, *fieldAt(gcGlobalVar, 0x308), 0x1000, 0, 1, 0, 0);
        }
        break;
    }
}
#endif
