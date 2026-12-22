typedef struct SeamlessObj {
    int x;
    int y;
    int layer;
    int id;
    int arg;
    struct SeamlessObj *prev;
    struct SeamlessObj *next;
} SeamlessObj;
typedef struct { unsigned int lo : 4; unsigned int hi : 28; } ChipFlags;
typedef struct { SeamlessObj *obj[2]; ChipFlags flags[2]; char pad10[8]; } ChipRow;
typedef struct { char pad0[8]; ChipRow *chips; char padC[0x3C]; int width; int height; } MapSize;
typedef struct { char pad[0x260]; long long flags; } LayoutWork;
typedef struct { char pad[0x144]; LayoutWork *work; } Layout;

extern MapSize D_0017A340;
extern int D_0017A3D0;
extern SeamlessObj *D_0017A3D4;
extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern Layout *GetLayoutClass(int);
extern int func_0001EC38(void *);
extern void func_0001FA68(int, int, int);

static inline int getChipNo(int x, int y)
{
    if (x < 0 || x >= D_0017A340.width || y < 0 || y >= D_0017A340.height)
        return -1;
    return y * D_0017A340.width + x;
}

/* The pins keep the row product and the chip number in the Original's registers. */
static inline ChipRow *getChip(int x, int y)
{
    register int no __asm__("$4");
    register int row __asm__("$5");

    if (x < 0 || x >= D_0017A340.width || (row = y * D_0017A340.width, y < 0) || y >= D_0017A340.height)
        no = -1;
    else {
        no = row + x;
    }
    return (ChipRow *)(no * sizeof(ChipRow) + (int)D_0017A340.chips);
}

static inline int getChipState(int no, int z)
{
    int s;

    if (no != -1)
        s = D_0017A340.chips[no].flags[z].lo;
    else
        s = 7;
    return s;
}

void EntrySeamlessStageObject(int id, int arg, int x, int y, int layer, int hi)
{
    int chip = getChipNo(x, y);
    int others[2] = { 1, 0 };
    SeamlessObj *o = iosMallocAlign(rootPtn, 0x1C, 0x10);
    int other;
    int pid;
    SeamlessObj *q;

    o->id = id;
    o->arg = arg;
    o->x = x;
    o->y = y;
    o->layer = layer;
    o->prev = 0;
    o->next = D_0017A3D4;
    if (D_0017A3D4 != 0)
        D_0017A3D4->prev = o;
    D_0017A3D0++;
    D_0017A3D4 = o;
    D_0017A340.chips[chip].obj[layer] = o;
    D_0017A340.chips[chip].flags[layer].hi = hi;
    D_0017A340.chips[chip].flags[layer].lo = 3;
    other = others[layer];
    q = D_0017A340.chips[chip].obj[other];
    if (q != 0)
        pid = q->id;
    else
        pid = 0;
    if (getChipState(chip, other) == 3) {
        func_0001EC38(getChip(x, y)->obj[other]);
        func_0001FA68(other, x, y);
        if (pid != 0)
            GetLayoutClass(pid)->work->flags |= 0x10;
    } else if (getChipState(chip, other) == 4) {
        if (pid != 0)
            GetLayoutClass(pid)->work->flags |= 0x10;
    } else {
        if (pid != 0)
            GetLayoutClass(pid)->work->flags &= ~0x10;
    }
}
