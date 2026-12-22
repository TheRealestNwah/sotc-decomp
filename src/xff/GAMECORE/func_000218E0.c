/* func_000218E0: Parked attempt, 1 diff (was 302), same size. Fresh rewrite: getKind helper as in func_00020850, a switch on the kind, and forceLoadSeamlessStage() with no argument followed by return at each hit. Remaining: the bltz after getChipNo(i, j) in the default case is a bltzl here (reorg annuls the D_0017A318 load it takes from the branch target; the Original does not). Break/return forms, loop forms, empty asm and a 25 minute permuter run did not change it. */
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
extern void forceLoadSeamlessStage(void);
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

static inline int getKind(int x, int y)
{
    Grp *g = D_0017A340.chips[getChipNo(x, y)].grp;
    return g != 0 ? g->kind : 0;
}

void func_000218E0(int x, int y, int cx, int cy)
{
    Grp *g;
    int kind;
    int i, j, z, xx;
    Span *s;
    Rect *r;

    while (!SeamlessStageLoadComplete()) {
        func_00021020(x, y, cx, cy);
        scrRun();
    }
    kind = getKind(cx, cy);
    switch (kind) {
    case 5:
        g = D_0017A340.chips[getChipNo(cx, cy)].grp;
        s = (Span *)g->list + g->n - 1;
        for (i = 0; i < g->n; i++) {
            for (j = 0; j < s->w; j++) {
                if (getChipNo(s->x + j, s->y) >= 0) {
                    for (z = 0; z < 2; z++) {
    if (func_0001EF58(s->x + j, s->y, z, x, y, cx, cy) != 0) {
        if (getChipState(getChipNo(s->x + j, s->y), z) == 0) {
            forceLoadSeamlessStage();
            return;
        }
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
        if (getChipState(getChipNo(xx, j), z) == 0) {
            forceLoadSeamlessStage();
            return;
        }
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
        if (getChipState(getChipNo(i, j), z) == 0) {
            forceLoadSeamlessStage();
            return;
        }
    }
}
                }
            }
        }
        break;
    }
}
#endif
