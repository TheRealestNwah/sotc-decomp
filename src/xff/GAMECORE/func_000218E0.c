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
extern ChipRow *D_0017A348;
extern int D_0017A314;
extern int D_0017A318;
extern int SeamlessStageLoadComplete(void);
extern void forceLoadSeamlessStage(void);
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

static inline int getChipStateAt(int no, int z)
{
    int s;

    if (no != -1)
        s = D_0017A348[no].flags[z].lo;
    else
        s = 7;
    return s;
}

static inline int getKind(int x, int y)
{
    Grp *g = D_0017A340.chips[getChipNo(x, y)].grp;
    return g != 0 ? g->kind : 0;
}

/* Visibility test for map chip (x, y) on layer z: only chips whose state is 0 or 5 qualify. By group kind: kind 1 is visible when it shares its group with the chip at (ox, oy); kinds 2 and 3 additionally need the same group or chip +0x14 set, then pass the range test; kinds 0, 4 and 5 take the range test alone. The range test (VIEW) on layer 0 checks |d + 0.5| <= D_0017A314 on both axes around (cx, cy); on other layers the chip must lie outside that square but inside the one of D_0017A314 + D_0017A318. ABS evaluates its argument twice, as in the Original. */
#define ABS(a) ((a) < 0.0f ? -(a) : (a))
#define inRange(dx, dy, r) (ABS((float)(dx) + 0.5f) <= (float)(r) && ABS((float)(dy) + 0.5f) <= (float)(r))

#define VIEW                                                     \
    if (z == 0) {                                                \
        if (inRange(x - cx, y - cy, D_0017A314))                 \
            return 1;                                            \
    } else {                                                     \
        if (!inRange(x - cx, y - cy, D_0017A314) &&              \
            inRange(x - cx, y - cy, D_0017A314 + D_0017A318))    \
            return 1;                                            \
    }

static int func_0001EF58(int x, int y, int z, int cx, int cy, int ox, int oy)
{
    int no = getChipNo(x, y);
    Grp *g;
    int kind;

    if (no < 0)
        return 0;
    if (getChipStateAt(no, z) == 0 || getChipStateAt(no, z) == 5) {
        g = D_0017A340.chips[no].grp;
        kind = g != 0 ? g->kind : 0;
        switch (kind) {
        case 1:
            if (D_0017A340.chips[no].grp == D_0017A340.chips[getChipNo(ox, oy)].grp)
                return 1;
            break;
        case 2:
        case 3:
            if (D_0017A340.chips[no].grp != D_0017A340.chips[getChipNo(ox, oy)].grp && D_0017A340.chips[no].f14 == 0)
                break;
            VIEW;
            break;
        case 0:
        case 4:
        case 5:
            VIEW;
            break;
        }
    }
    return 0;
}

/* Loads the first unloaded visible chip next to (x, y) at once: the chips of the current group, or the square around
 * the player. func_0001EF58 has to be defined in this file for the match (one delay slot). */
static void func_000218E0(int x, int y, int cx, int cy)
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
