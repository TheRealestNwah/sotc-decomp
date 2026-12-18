/* func_000218E0: Parked attempt, 302 diffs, same size. Archived draft (dropped at 411) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
typedef struct {
    unsigned int lo : 4;
    unsigned int hi : 28;
} ChipFlags;

typedef struct {
    int kind;
    int pad4[4];
    int n;
    void *list;
} Grp;

typedef struct {
    int data[2];
    ChipFlags flags[2];
    Grp *grp;
    int f14;
} ChipRow;

typedef struct {
    char pad0[8];
    ChipRow *chips;
    char padC[0x48 - 0xC];
    int width;
    int height;
} StageMap;

typedef struct {
    short x;
    short y;
    short w;
    short pad;
} Span;

typedef struct {
    short x;
    short y;
    short w;
    short h;
    int pad;
} Rect;

extern StageMap D_0017A340;
extern int D_0017A318;
extern int SeamlessStageLoadComplete(void);
extern void forceLoadSeamlessStage(int);
extern int func_0001EF58(int, int, int, int, int, int, int);
extern void func_00021020(int, int, int, int);
extern void scrRun(void);

static inline int getChipNo(int x, int y)
{
    if (x < 0 || x >= D_0017A340.width || y < 0 || y >= D_0017A340.height)
        return -1;
    return y * D_0017A340.width + x;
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

void func_000218E0(int x, int y, int cx, int cy)
{
    Grp *g;
    register int kind asm("$2");
    int i, j, z, xx, yy, no;
    Span *s;
    Rect *r;

    while (!SeamlessStageLoadComplete()) {
        func_00021020(x, y, cx, cy);
        scrRun();
    }
    g = D_0017A340.chips[getChipNo(cx, cy)].grp;
    kind = 0;
    if (g != 0)
        kind = g->kind;
    switch (kind) {
    case 5:
        g = D_0017A340.chips[getChipNo(cx, cy)].grp;
        s = (Span *)g->list + g->n - 1;
        for (i = 0; i < g->n; i++) {
            for (j = 0; j < s->w; j++) {
                if (getChipNo(s->x + j, s->y) >= 0) {
                    for (z = 0; z < 2; z++) {
                        if (func_0001EF58(s->x + j, s->y, z, x, y, cx, cy) != 0) {
                            no = getChipNo(s->x + j, s->y);
                            if (getChipState(no, z) == 0)
                                goto found;
                        }
                    }
                }
            }
        }
        break;
    case 1:
    case 2:
    case 3:
        g = D_0017A340.chips[getChipNo(cx, cy)].grp;
        r = g->list;
        for (i = 0; i < g->n; i++, r++) {
            for (j = r->y; j < r->y + r->h; j++) {
                for (xx = r->x; xx < r->x + r->w; xx++) {
                    if (getChipNo(xx, j) >= 0) {
                        for (z = 0; z < 2; z++) {
                            if (func_0001EF58(xx, j, z, x, y, cx, cy) != 0) {
                                no = getChipNo(xx, j);
                                if (getChipState(no, z) == 0)
                                    goto found;
                            }
                        }
                    }
                }
            }
        }
        break;
    default:
        for (j = y - D_0017A318; j < y + D_0017A318; j++) {
            for (i = x - D_0017A318; i < x + D_0017A318; i++) {
                if (getChipNo(i, j) >= 0) {
                    for (z = 0; z < 2; z++) {
                        if (func_0001EF58(i, j, z, x, y, cx, cy) != 0) {
                            no = getChipNo(i, j);
                            if (getChipState(no, z) == 0)
                                goto found;
                        }
                    }
                }
            }
        }
        break;
    }
    return;
found:
    forceLoadSeamlessStage(no);
}

#endif
