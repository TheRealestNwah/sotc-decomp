typedef struct {
    char pad0[0x14];
    float w;
    float h;
    char pad1C[0x18];
    int nx;
    int ny;
    int cw;
    int ch;
} AreaMap;
typedef struct {
    int pad0[2];
    unsigned int slot[37];
} StageArea;
typedef struct {
    int pad0;
    unsigned int state : 2;
    unsigned int flags : 30;
    char pad8[0x38 - 8];
    unsigned int links;
} Part;

extern AreaMap *D_0017A868;
extern StageArea *D_0017A86C;
extern int D_0017A874;
extern int D_0017A880;
extern int B_00188738[];
extern char B_001886F0[];
extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern int getDrawScreenWidth(void);
extern void iosInitKPrintfContext(void *, float, float, float, float, float, float, int, int);
extern int func_00028058(int *, int, int);
extern int func_000281F0(int, unsigned int *);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline Part *getPart(int id, int slot)
{
    StageArea *area = D_0017A86C + ((id >> 5) & 0x3FF);

    return (Part *)dldResolve(&area->slot[slot]) + ((id << 27) >> 27);
}

/* The same part in the first slot, with the index added first. */
static inline Part *getFirstPart(int id)
{
    StageArea *area = D_0017A86C + ((id >> 5) & 0x3FF);

    return (Part *)(((id << 27) >> 27) * sizeof(Part) + (int)dldResolve(&area->slot[0]));
}

static inline void addPending(int id)
{
    getFirstPart(id)->state |= 2;
    B_00188738[D_0017A880++] = id;
}

static inline char *areaParts(int id, int slot)
{
    StageArea *s = D_0017A86C + ((id >> 5) & 0x3FF);

    return dldResolve(&s->slot[slot]);
}

#define INDEX(id) (((id) << 27) >> 27)
#define PART_IN(id, slot_) ((Part *)areaParts(id, slot_) + INDEX(id))
#define FIRST_PART(id) ((Part *)(INDEX(id) * sizeof(Part) + (int)areaParts(id, 0)))
#define ADD_PENDING(id) \
    { \
        FIRST_PART(id)->state |= 2; \
        B_00188738[D_0017A880++] = (id); \
    }

static inline int listHas(int *list, int v)
{
    int i;

    for (i = 0; list[i] >= 0; i++) {
        if (list[i] == v)
            return 1;
    }
    return 0;
}

/* Whether the area at grid cell (x, y) is in the list. */
static inline int hasArea(int *list, int x, int y)
{
    int id = func_00028058(list, x, y);

    if (id >= 0) {
        if (listHas(list, id))
            return 1;
    }
    return 0;
}

/* Requests the area at grid cell (x, y) as entry n and returns 1. An area the current one doesn't link to is only
 * marked as pending. */
static inline int addArea(int *req, int n, unsigned int *links, int x, int y)
{
    int id = func_00028058(req, x, y);

    if (id >= 0) {
        if (links == 0 || !func_000281F0(id, links)) {
            req[n] = id;
            return 1;
        }
        addPending(id);
    }
    return 0;
}

static inline int isPending(int *list, int n, int id)
{
    while (--n != -1) {
        if (*list == id)
            return 1;
        list++;
    }
    return 0;
}

/* Picks the stage areas to load around the camera: its own cell, then the neighbours on the side of the cell the
 * camera is in, and near the middle the neighbours already loaded (cur). Without an area under the camera the
 * request stays as it is. The areas they link to are added to the pending list.
 * The $6 pin puts the second test's row in place before its branch, and the $2 clobber keeps the first branch on ry
 * from being a likely one, both like the Original. */
static void func_000283D8(int *req, int *cur)
{
    float *cam = (float *)(gcGlobalVar + 0x340);
    int x = (int)(D_0017A868->w * (float)D_0017A868->nx * 0.5f - cam[0]);
    int y = (int)(cam[2] + D_0017A868->h * (float)D_0017A868->ny * 0.5f);
    int cw = (int)(D_0017A868->w / (float)D_0017A868->cw);
    int ch = (int)(D_0017A868->h / (float)D_0017A868->ch);
    int cx = x / cw, rx = x % cw;
    int cy = y / ch, ry = y % ch;
    int id = func_00028058(0, cx, cy);
    unsigned int *links;
    int n;
    int i, j;

    if (id < 0) {
        for (i = 0; cur[i] >= 0; i++)
            req[i] = cur[i];
        req[i] = -1;
        return;
    }
    links = &getPart(id, D_0017A874)->links;
    iosInitKPrintfContext(B_001886F0, (float)-getDrawScreenWidth() * 0.5f + 30.0f, 130.0f, 1.0f,
                          1.0f, 1.0f, 1.0f, 1, 0);
    for (i = 0; B_00188738[i] >= 0; i++)
        getFirstPart(B_00188738[i])->state &= ~2;
    D_0017A880 = 0;
    n = 0;
    if (addArea(req, 0, links, cx, cy))
        n = 1;
    if (rx < (cw >> 1) - (cw >> 6)) {
        int sx = cx - 1;

        if (addArea(req, n, links, sx, cy))
            n++;
        if (ry < (ch >> 1) - (ch >> 6)) {
            __asm__("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, sx, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, sx, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row __asm__("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, sx, cy - 1)) {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            } else if (hasArea(cur, sx, cy + 1)) {
                if (addArea(req, n, links, sx, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            }
        }
    } else if (rx > (cw >> 1) + (cw >> 6)) {
        int sx = cx + 1;

        if (addArea(req, n, links, sx, cy))
            n++;
        if (ry < (ch >> 1) - (ch >> 6)) {
            __asm__("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, sx, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, sx, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row __asm__("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, sx, cy - 1)) {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            } else if (hasArea(cur, sx, cy + 1)) {
                if (addArea(req, n, links, sx, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, sx, cy - 1))
                    n++;
            }
        }
    } else {
        int side = -1;

        if (hasArea(cur, cx - 1, cy)) {
            if (addArea(req, n, links, cx - 1, cy))
                n++;
        } else if (hasArea(cur, cx + 1, cy)) {
            if (addArea(req, n, links, cx + 1, cy))
                n++;
            side = 1;
        } else {
            if (addArea(req, n, links, cx - 1, cy))
                n++;
        }
        if (ry < (ch >> 1) - (ch >> 6)) {
            __asm__("" : : : "$2");
            if (addArea(req, n, links, cx, cy - 1))
                n++;
            if (addArea(req, n, links, cx + side, cy - 1))
                n++;
        } else if (ry > (ch >> 1) + (ch >> 6)) {
            if (addArea(req, n, links, cx, cy + 1))
                n++;
            if (addArea(req, n, links, cx + side, cy + 1))
                n++;
        } else {
            if (hasArea(cur, cx, cy - 1)) {
                if (addArea(req, n, links, cx, cy - 1))
                    n++;
            } else {
                register int row __asm__("$6");
                int below = cy + 1;
                int found = hasArea(cur, cx, below);

                row = below;
                if (found) {
                    if (addArea(req, n, links, cx, row))
                        n++;
                } else {
                    if (addArea(req, n, links, cx, cy - 1))
                        n++;
                }
            }
            if (hasArea(cur, cx + side, cy - 1)) {
                if (addArea(req, n, links, cx + side, cy - 1))
                    n++;
            } else if (hasArea(cur, cx + side, cy + 1)) {
                if (addArea(req, n, links, cx + side, cy + 1))
                    n++;
            } else {
                if (addArea(req, n, links, cx + side, cy - 1))
                    n++;
            }
        }
    }
    req[n] = -1;
    for (i = 0; req[i] >= 0; i++) {
        unsigned int *ref;

        j = 0;
        ref = &PART_IN(req[i], D_0017A874)->links;
        if (dldResolve(ref) != 0) {
            for (; req[j] >= 0; j++) {
                if (i != j && func_000281F0(req[j], ref) && !isPending(B_00188738, D_0017A880, req[j]))
                    ADD_PENDING(req[j])
            }
        }
    }
    B_00188738[D_0017A880] = -1;
}
