/* Seamless stage: splits the stage into chips and loads and unloads each chip's models and map data around the
 * camera (original offsets 0x1EA58-0x24C30).
 * Built with -fno-strict-aliasing (config/ee_cflags.json). */
#include "port.h"
#include "gc_global.h"
#include "object_class.h"
#include "gamecore/seamless_stage.h"

static int unlinkChipObj(SeamlessObj *o);
static void loadChipLineTex(int unused, int mode, int startX, int startY, int count);
static int needsChipLoad(int x, int y, int z, int cx, int cy, int ox, int oy);
static void mapDataLoadThread(LoadRequest *r);
static void unloadChipTex(int x, int z);
static void mapDataUnloadThread(int *req);
static void unloadChip(int layer, int x, int y);
static void loadCellRuns(Cell *cells, int total, int minX, int minY, int w, int h, int cx, int cy, int ox, int oy);
static void loadCellsAround(int cx, int cy, int x, int y);
static void loadGroupCells(int a0, int a1, int x, int y);
static void unloadFarChips(int px, int pz, int x, int z);
static void loadNextChipNow(int x, int y, int cx, int cy);
static void updateFogFar(void);
static void seamlessStageThread(void);
static void setRectAreaGroup(CellRect *r, int val);
static void addRectAreaGroup(AreaRectEntry *a);
static void addPointAreaGroup(AreaPointEntry *a);
static void initAreaGroups(SheetPair *p);
static void createChipObjThread(int *req);
static void stageTexLoadThread(int *req);
static void stageTexUnloadThread(int *p);
static void unloadAllChipsThread(UnloadReq *req);
static void deleteChipObjThread(void *obj);

static inline int roundChip(float f)
{
    int i = f;
    int r;

    if (f - (float)i < 0.5f)
        r = i;
    else if (f < 0.0f)
        r = i - 1;
    else
        r = i + 1;
    return r;
}

void getStageChipID(float *pos, ChipID *x, ChipID *z)
{
    x->i = roundChip((-pos[0] - D_0017A340.offsetX) / D_0017A340.chipW);
    z->i = roundChip((-pos[2] - D_0017A340.offsetZ) / D_0017A340.chipD);
}

int getStageAreaIndexByPos(float *pos)
{
    int row, col;
    EE_LONG r0;
    float fx = -pos[0] - D_0017A340.offsetX;
    float fz = -pos[2] - D_0017A340.offsetZ;
    col = (int)(fx / D_0017A340.chipW);
    row = (int)(fz / D_0017A340.chipD);
    col = col / D_0017A340.unitX;
    row = D_0017A340.areaH - row / D_0017A340.unitZ - 1;
    r0 = row;
    if (col < 0 || col > D_0017A340.areaW - 1)
        col = -1;
    if (r0 < 0 || r0 > D_0017A340.areaH - 1)
        row = -1;
    ASM_BARRIER("" : "+r"(row));
    return areaIndex(col, row);
}

/* Unlinks a stage object whose chip state is 3 or 6; returns 1 if it did. */
static int unlinkChipObj(SeamlessObj *o)
{
    int no = chipNo(o->x, o->y);
    SeamlessObj *prev;
    SeamlessObj *next;

    if (getChipStateAt(no, o->layer) == 3 || getChipStateAt(no, o->layer) == 6) {
        prev = o->prev;
        next = o->next;
        if (o == D_0017A3D4)
            D_0017A3D4 = next;
        if (prev != 0)
            prev->next = next;
        if (next != 0)
            next->prev = prev;
        D_0017A3D0--;
        return 1;
    }
    return 0;
}

static inline int cellX(int x)
{
    return D_0017A340.originX + x / D_0017A340.unitX;
}

static inline int cellY(int y)
{
    return D_0017A340.originZ + (D_0017A340.areaH - y / D_0017A340.unitZ);
}

static inline void createChip(int x, int y)
{
    ChipArg *arg = iosMallocAlign(rootPtn, 0x20, 0x10);

    arg->x = x;
    arg->y = -y;
    createScriptObj((void *)stageTexLoadThread, arg, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

/* Starts a texture load script (stageTexLoadThread) for each cell of a line: mode 0 along x, mode 1 along y. */
static void loadChipLineTex(int unused, int mode, int startX, int startY, int count)
{
    int i;
    int x;
    int y;

    switch (mode) {
    case 0:
        y = cellY(startY);
        for (i = startX; i < startX + count; i++) {
            x = cellX(i);
            createChip(x, y);
        }
        break;
    case 1:
        x = cellX(startX);
        for (i = startY; i < startY + count; i++) {
            y = cellY(i);
            createChip(x, y);
        }
        break;
    }
}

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

static int needsChipLoad(int x, int y, int z, int cx, int cy, int ox, int oy)
{
    int no = chipNo(x, y);
    AreaGroup *g;
    int kind;

    if (no < 0)
        return 0;
    if (getChipStateAt(no, z) == 0 || getChipStateAt(no, z) == 5) {
        g = D_0017A340.chips[no].grp;
        kind = g != 0 ? g->kind : 0;
        switch (kind) {
        case 1:
            if (D_0017A340.chips[no].grp == D_0017A340.chips[chipNo(ox, oy)].grp)
                return 1;
            break;
        case 2:
        case 3:
            if (D_0017A340.chips[no].grp != D_0017A340.chips[chipNo(ox, oy)].grp && D_0017A340.chips[no].f14 == 0)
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

/* Map data load thread: marks a line of state 1 chips as state 2, loads them and waits. */
static void mapDataLoadThread(LoadRequest *r)
{
    int z = r->z;
    int mode = r->dir;
    int x = r->x;
    int y = r->y;
    int n = r->count;
    int no = -1;
    int i;
    int c;
    int st[4];

    switch (mode) {
    case 0:
        no = chipNo(x, y);
        for (i = 0; i < n; i++) {
            c = chipNo(x + i, y);
            if (getChipState(c, z) == 1) {
                D_0017A340.chips[c].flags[z].lo = 2;
            } else {
                no = -1;
                break;
            }
        }
        break;
    case 1:
        no = x * D_0017A340.rows + y;
        for (i = 0; i < n; i++) {
            c = chipNo(x, y + i);
            if (getChipState(c, z) == 1) {
                D_0017A340.chips[c].flags[z].lo = 2;
            } else {
                no = -1;
                break;
            }
        }
        break;
    }
    if (no != -1) {
        sheetMgrMapDataLoad(D_0017A34C, D_0017A330[z], D_0017A338[mode], no, n, st);
        while ((unsigned)(st[0] - 0xDEAF) >= 2)
            isysSleepSubThread();
    }
    iosFree(r);
}

static void unloadChipTex(int x, int z)
{
    StageMap *g = &D_0017A340;
    int bx = g->originX + x / g->unitX;
    int bz = g->originZ + (g->areaH - z / g->unitZ);
    int *req = iosMallocAlign(rootPtn, 0x20, 0x10);

    req[0] = bx;
    req[1] = -bz;
    createScriptObj((void *)stageTexUnloadThread, req, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

static void mapDataUnloadThread(int *req)
{
    int x = req[1];
    int idx = req[0];
    int state = req[2];
    int reload = req[3];
    int status;
    int data = D_0017A340.chips[x].data[idx];

    sheetMgrMapDataUnloadOneBlock(D_0017A330[idx], x, data != 0 ? *(int *)(data + 0x10) : 0, &status);
    while (status != 0xDEAF && status != 0xDEB0)
        isysSleepSubThread();
    clearChip(x, idx, state);
    if (reload)
        forceLoadSeamlessStage();
    iosFree(req);
}

/* Marks a loaded (3) or pending (6) chip as unloading (4) and starts its unload scripts. */
static void unloadChip(int layer, int x, int y)
{
    int chip = chipNo(x, y);
    int *p;

    if (getChipState(chip, layer) != 3 && getChipState(chip, layer) != 6)
        return;
    p = iosMallocAlign(rootPtn, 0x10, 0x10);
    p[0] = layer;
    p[1] = chip;
    p[2] = 0;
    p[3] = getChipState(chip, layer) == 6;
    D_0017A340.chips[chip].flags[layer].lo = 4;
    createScriptObj((void *)mapDataUnloadThread, p, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    unloadChipTex(x, y);
}

void EntrySeamlessStageObject(int id, int arg, int x, int y, int layer, int hi)
{
    int chip = chipNo(x, y);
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
    D_0017A340.chips[chip].data[layer] = (int)o;
    D_0017A340.chips[chip].flags[layer].hi = hi;
    D_0017A340.chips[chip].flags[layer].lo = 3;
    other = others[layer];
    q = (SeamlessObj *)D_0017A340.chips[chip].data[other];
    if (q != 0)
        pid = q->id;
    else
        pid = 0;
    if (getChipState(chip, other) == 3) {
        unlinkChipObj((SeamlessObj *)getChip(x, y)->data[other]);
        unloadChip(other, x, y);
        if (pid != 0)
            ((Layout *)GetLayoutClass(pid))->work->flags |= 0x10;
    } else if (getChipState(chip, other) == 4) {
        if (pid != 0)
            ((Layout *)GetLayoutClass(pid))->work->flags |= 0x10;
    } else {
        if (pid != 0)
            ((Layout *)GetLayoutClass(pid))->work->flags &= ~0x10;
    }
}

/* Starts the scripts that place and load the run's chips. */
static inline void requestLoad(Run *run)
{
    int z = run->z;
    int dir = run->dir;
    int x = run->x;
    int y = run->y;
    int count = run->count;
    LoadRequest *request;

    loadChipLineTex(z, dir, x, y, count);
    request = iosMallocAlign(rootPtn, 0x20, 0x10);
    request->z = z;
    request->dir = dir;
    request->x = x;
    request->y = y;
    request->count = count;
    createScriptObj((void *)mapDataLoadThread, request, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

/* Groups the visible cells into straight runs of chips and starts loading each run. */
static void loadCellRuns(Cell *cells, int total, int minX, int minY, int w, int h, int cx, int cy, int ox, int oy)
{
    int map[w][h];
    Run *cur;
    Run *head = 0;
    int x;
    int y;
    int i;
    int k;
    int dir;
    /* Appends a run to the list and marks its cells as taken. */
    auto inline void addRun(int, int, int, int, int);

    inline void addRun(int dir, int z, int x, int y, int count)
    {
        Run *run = iosMallocAlign(rootPtn, 0x18, 4);
        int i;

        run->dir = dir;
        run->z = z;
        run->x = minX + x;
        run->y = minY + y;
        run->count = count;
        run->next = 0;
        cur = head;
        if (cur == 0)
            head = run;
        else {
            for (;;) {
                if (cur->next == 0) {
                    cur->next = run;
                    break;
                }
                cur = cur->next;
            }
        }
        switch (dir) {
        case 0:
            for (i = 0; i < count; i++)
                map[x + i][y] = -2;
            break;
        case 1:
            for (i = 0; i < count; i++)
                map[x][y + i] = -2;
            break;
        }
    }

    for (y = 0; y < h; y++)
        for (x = 0; x < w; x++)
            map[x][y] = -1;
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            for (k = 0; k < total; k++) {
                if (minX + x == cells[k].x && minY + y == cells[k].y) {
                    for (i = 0; i < 2; i++) {
                        if (needsChipLoad(minX + x, minY + y, i, cx, cy, ox, oy)) {
                            map[x][y] = i;
                            break;
                        }
                        map[x][y] = -1;
                    }
                    break;
                }
            }
        }
    }
    for (y = 0; y < h; y++) {
        for (x = 0; x < w; x++) {
            if (map[x][y] >= 0) {
                int countX;
                int countY;

                i = x;
                countX = 0;
                do {
                    i++;
                    countX++;
                } while (i < w && map[i][y] == map[x][y]);
                i = y;
                countY = 0;
                do {
                    i++;
                    countY++;
                } while (i < h && map[x][i] == map[x][y]);
                dir = countX < countY;
                addRun(dir, map[x][y], x, y, dir ? countY : countX);
            }
        }
    }
    /* Here y is the layer and x the direction. Chips already loading (state 5) are cut off both ends of a run. */
    for (y = 0; y < 2; y++) {
        for (x = 0; x < 2; x++) {
            for (cur = head; cur != 0; cur = cur->next) {
                if (cur->z == y && cur->dir == x) {
                    int unloaded = 0;
                    int dx;
                    int dy;

                    for (i = 0; i < cur->count; i++) {
                        dx = x == 0 ? i : 0;
                        dy = x == 1 ? i : 0;
                        if (getChipState(chipNo(cur->x + dx, cur->y + dy), cur->z) == 0)
                            unloaded++;
                    }
                    i = 0;
                    while (1) {
                        dx = x == 0 ? i : 0;
                        dy = x == 1 ? i : 0;
                        if (getChipState(chipNo(cur->x + dx, cur->y + dy), cur->z) == 5) {
                            if (x == 0)
                                cur->x++;
                            else
                                cur->y++;
                            if (--cur->count <= 0)
                                goto next;
                            i++;
                        } else
                            break;
                    }
                    i = cur->count - 1;
                    while (1) {
                        dx = x == 0 ? i : 0;
                        dy = x == 1 ? i : 0;
                        if (getChipState(chipNo(cur->x + dx, cur->y + dy), cur->z) == 5) {
                            if (--cur->count <= 0)
                                goto next;
                            i--;
                        } else
                            break;
                    }
                    if (unloaded != 0 && cur->count > 0) {
                        for (i = 0; i < cur->count; i++) {
                            dx = x == 0 ? i : 0;
                            dy = x == 1 ? i : 0;
                            D_0017A340.chips[chipNo(cur->x + dx, cur->y + dy)].flags[cur->z].lo = 1;
                        }
                        requestLoad(cur);
                    }
                }
            next:;
            }
        }
    }
    cur = head;
    while (cur != 0) {
        Run *run = cur;

        cur = cur->next;
        iosFree(run);
    }
}

/* Collects the cells to show around the centre, by the group kind of chip (x, y), and loads them. */
static void loadCellsAround(int cx, int cy, int x, int y)
{
    Range r;
    Range t;
    AreaGroup *g;
    int minX = 9999;
    int maxX = -1;
    int minY = 9999;
    int maxY = -1;
    int total;
    int kind;
    int x0, x1, y0, y1;
    int i, j, k, n;
    CellRect *s;
    Cell *buf;

    t.near = D_0017A314;
    t.far = D_0017A314 + D_0017A318;
    r = t;
    g = D_0017A340.chips[chipNo(x, y)].grp;
    if (D_0017A32C != 0) {
        D_0017A314 = D_0017A31C;
        D_0017A318 = D_0017A320;
        D_0017A3B4 = 0;
        r.near = D_0017A314;
        r.far = D_0017A314 + D_0017A318;
        setZFogFar(D_0017A340.chipW * 0.5f + D_0017A340.chipW * (float)(r.far - 1));
    }

    total = 0;
    kind = getKind(x, y);
    if (kind < 4) {
    if (kind > 0) {
        if (D_0017A340.chips[chipNo(x, y)].f14 != 0) {
            y0 = cy - r.far;
            y1 = cy + r.far;
            x0 = cx - r.far;
            x1 = cx + r.far;
            if (x1 > D_0017A340.columns - 1)
                x1 = D_0017A340.columns - 1;
            if (y0 < 0)
                y0 = 0;
            if (y1 > D_0017A340.rows - 1)
                y1 = D_0017A340.rows - 1;
            if (x0 < 0)
                x0 = 0;
            minY = y0;
            minX = x0;
            maxX = x1;
            maxY = y1;
            total = (maxX - minX) * (maxY - minY);
            buf = iosMallocAlign(rootPtn, total * 16, 0x10);
            k = 0;
            for (j = minY; j < maxY; j++) {
                for (i = x0; i < x1; i++) {
                    buf[k].x = i;
                    buf[k].y = j;
                    k++;
                }
            }
        } else {
            s = g->list;
            for (i = 0; i < g->count; i++, s++) {
                x0 = s->s.x;
                y0 = s->s.y;
                x1 = s->s.x + s->s.w;
                y1 = s->s.y + s->s.h;
                if (x0 < minX)
                    minX = x0;
                if (y0 < minY)
                    minY = y0;
                if (maxX < x1)
                    maxX = x1;
                if (maxY < y1)
                    maxY = y1;
                total += (x1 - x0) * (y1 - y0);
            }
            buf = iosMallocAlign(rootPtn, total * 16, 0x10);
            k = 0;
            for (n = 0, s = g->list; n < g->count; n++, s++) {
                y0 = s->s.y;
                x0 = s->s.x;
                y1 = y0 + s->s.h;
                x1 = x0 + s->s.w;
                for (j = y0; j < y1; j++) {
                    for (i = x0; i < x1; i++) {
                        buf[k].x = i;
                        buf[k].y = j;
                        k++;
                    }
                }
            }
        }
        loadCellRuns(buf, total, minX, minY, maxX - minX + 1, maxY - minY + 1, cx, cy, x, y);
        iosFree(buf);
        return;
    }
    }
    {
        y0 = cy - r.far;
        x0 = cx - r.far;
        x1 = cx + r.far;
        y1 = cy + r.far;
        if (x1 > D_0017A340.columns - 1)
            x1 = D_0017A340.columns - 1;
        if (y1 > D_0017A340.rows - 1)
            y1 = D_0017A340.rows - 1;
        if (x0 < 0)
            x0 = 0;
        if (y0 < 0)
            y0 = 0;
        total = (x1 - x0) * (y1 - y0);
        buf = iosMallocAlign(rootPtn, total * 16, 0x10);
        k = 0;
        for (j = y0; j < y1; j++) {
            for (i = x0; i < x1; i++) {
                buf[k].x = i;
                buf[k].y = j;
                k++;
            }
        }
        loadCellRuns(buf, total, x0, y0, x1 - x0, y1 - y0, cx, cy, x, y);
        iosFree(buf);
    }
}

static void loadGroupCells(int a0, int a1, int x, int y)
{
    AreaGroup *g = D_0017A340.chips[chipNo(x, y)].grp;
    int minX = 9999;
    int maxX = -1;
    int minY = 9999;
    int maxY = -1;
    int total = 0;
    int n;
    int i;
    int k;
    CellSpan *r;
    Cell *buf;

    n = g->count;
    r = (CellSpan *)g->list + n - 1;
    for (i = 0; i < n; i++) {
        total += r->w;
        r--;
    }
    buf = iosMallocAlign(rootPtn, total * 16, 0x10);
    r = (CellSpan *)g->list + g->count - 1;
    k = 0;
    for (i = 0; i < g->count; i++, r--) {
        int j;

        for (j = 0; j < r->w; j++) {
            buf[k].x = r->x + j;
            buf[k].y = r->y;
            k++;
        }
        if (r->x < minX)
            minX = r->x;
        if (r->x + r->w > maxX)
            maxX = r->x + r->w;
        if (r->y < minY)
            minY = r->y;
        if (r->y > maxY)
            maxY = r->y;
    }
    loadCellRuns(buf, total, minX, minY, maxX - minX + 1, maxY - minY + 1, a0, a1, x, y);
    iosFree(buf);
}

static inline int get_kind(int c)
{
    return D_0017A340.chips[c].grp != 0 ? D_0017A340.chips[c].grp->kind : 0;
}

static inline int unload_ready(SeamlessObj *o)
{
    if (getChipState(chipNo(o->x, o->y), o->layer) == 6) {
        unlinkChipObj(o);
        unloadChip(o->layer, o->x, o->y);
        return 1;
    }
    return 0;
}

#define ABSZ(x) ((x) < zero ? -(x) : (x))
#define FAR(d) (ABSZ((float)(d) + half) > (float)(D_0017A314 + D_0017A318))

static void unloadFarChips(int px, int pz, int x, int z)
{
    AreaGroup *g = D_0017A340.chips[chipNo(x, z)].grp;
    int kind = get_kind(chipNo(x, z));
    SeamlessObj *o;
    float half, zero;

    switch (kind) {
    case 1:
    case 2:
    case 3:
        o = D_0017A3D4;
        if (o != 0) {
            half = 0.5f;
            zero = 0.0f;
            do {
                AreaGroup *og = D_0017A340.chips[chipNo(o->x, o->y)].grp;
                if (!unload_ready(o)) {
                    if ((og != g && D_0017A340.chips[chipNo(x, z)].f14 == 0)
                        || FAR(o->x - px) || FAR(o->y - pz)) {
                        unlinkChipObj(o);
                        unloadChip(o->layer, o->x, o->y);
                    }
                }
                o = o->next;
            } while (o != 0);
        }
        break;
    case 5:
        for (o = D_0017A3D4; o != 0; o = o->next) {
            int found = 0;
            int i;
            CellSpan *e;
            if (unload_ready(o))
                continue;
            for (i = 0, e = g->list; i < g->count; i++, e++) {
                if (e->x <= o->x && o->x < e->x + e->w && e->y == o->y) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                unlinkChipObj(o);
                unloadChip(o->layer, o->x, o->y);
            }
        }
        break;
    case 0:
    case 4:
        o = D_0017A3D4;
        if (o != 0) {
            half = 0.5f;
            zero = 0.0f;
            do {
                int c = chipNo(o->x, o->y);
                if (!unload_ready(o)) {
                    if ((get_kind(c) == 3 && D_0017A340.chips[c].f14 == 0)
                        || FAR(o->x - px) || FAR(o->y - pz)) {
                        unlinkChipObj(o);
                        unloadChip(o->layer, o->x, o->y);
                    }
                }
                o = o->next;
            } while (o != 0);
        }
        break;
    }
}

int SeamlessStageLoadComplete(void)
{
    StageMap *m = &D_0017A340;
    int x;
    int y;
    int i;
    int no;

    if (m->chips == 0)
        return 1;
    for (y = 0; y < m->rows; y++) {
        for (x = 0; x < D_0017A340.columns; x++) {
            no = chipNo(x, y);
            for (i = 0; i < 2; i++) {
                if (getChipState(no, i) == 1 || getChipState(no, i) == 2 || getChipState(no, i) == 4)
                    return 0;
            }
        }
    }
    return 1;
}

/* Loads the first unloaded visible chip next to (x, y) at once: the chips of the current group, or the square around
 * the player. needsChipLoad has to be defined in this file for the match (one delay slot). */
static void loadNextChipNow(int x, int y, int cx, int cy)
{
    AreaGroup *g;
    int kind;
    int i, j, z, xx;
    CellSpan *s;
    CellRect *r;

    while (!SeamlessStageLoadComplete()) {
        unloadFarChips(x, y, cx, cy);
        scrRun();
    }
    kind = getKind(cx, cy);
    switch (kind) {
    case 5:
        g = D_0017A340.chips[chipNo(cx, cy)].grp;
        s = (CellSpan *)g->list + g->count - 1;
        for (i = 0; i < g->count; i++) {
            for (j = 0; j < s->w; j++) {
                if (chipNo(s->x + j, s->y) >= 0) {
                    for (z = 0; z < 2; z++) {
    if (needsChipLoad(s->x + j, s->y, z, x, y, cx, cy) != 0) {
        if (getChipState(chipNo(s->x + j, s->y), z) == 0) {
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
        g = D_0017A340.chips[chipNo(cx, cy)].grp;
        r = g->list;
        for (i = 0; i < g->count; i++, r++) {
            for (j = r->s.y; j < r->s.y + r->s.h; j++) {
                for (xx = r->s.x; xx < r->s.x + r->s.w; xx++) {
                    if (chipNo(xx, j) >= 0) {
                        for (z = 0; z < 2; z++) {
    if (needsChipLoad(xx, j, z, x, y, cx, cy) != 0) {
        if (getChipState(chipNo(xx, j), z) == 0) {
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
                if (chipNo(i, j) >= 0) {
                    for (z = 0; z < 2; z++) {
    if (needsChipLoad(i, j, z, x, y, cx, cy) != 0) {
        if (getChipState(chipNo(i, j), z) == 0) {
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

static void updateFogFar(void)
{
    if (D_0017A3B4) {
        D_0017A3B0 += B_0018860C;
        setZFogFar(D_0017A3B0);
        D_0017A3B4--;
        if (D_0017A31C < D_0017A314 || !D_0017A3B4)
            D_0017A314 = D_0017A31C;
        if (D_0017A320 < D_0017A318 || !D_0017A3B4)
            D_0017A318 = D_0017A320;
    } else {
        if (D_0017A31C != D_0017A314)
            D_0017A314 = D_0017A31C;
        if (D_0017A320 != D_0017A318)
            D_0017A318 = D_0017A320;
    }
}

static inline AreaGroup *getGroup(int x, int y)
{
    return D_0017A340.chips[chipNo(x, y)].grp;
}

static inline void normalizePos(float *pos, float *x, float *z)
{
    *x = (-pos[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    *z = (-pos[2] - D_0017A340.offsetZ) / D_0017A340.chipD;
}

static inline void getChipPos(float *pos, int *cx, int *cz)
{
    float x;
    float z;

    normalizePos(pos, &x, &z);
    *cx = x;
    *cz = z;
}

/* Sets how many chips around the camera to keep loaded, and the fog step that goes with it. */
static inline void setRange(int near, int extra)
{
    if (D_0017A31C != near || D_0017A320 != extra) {
        float range;

        D_0017A31C = near;
        D_0017A320 = extra;
        range = (D_0017A340.chipW * 0.5f + D_0017A340.chipW * (float)(near + extra - 1) - D_0017A3B0) / 15.0f;
        D_0017A3B4 = 15;
        B_0018860C = range;
    }
}

/* 1 when the position in the chip has just come within 0.42 of either edge. */
#define CROSSED(now, before) (((now) < 0.42f && (before) >= 0.42f) || ((now) > 0.58f && (before) <= 0.58f))

/* The empty asm keeps the last compared distance live up to the call, as the Original's branches need. */
static inline void loadNear(int idX, int idZ, int cx, int cz, float dist)
{
    ASM_BARRIER("" : "+r"(idZ) : "f"(dist));
    unloadFarChips(idX, idZ, cx, cz);
}

static void seamlessStageThread(void)
{
    float lastX = -1.0f;
    float lastZ = -1.0f;
    AreaGroup *lastAreaGroup = 0;
    int idX;
    int idZ;

    ResetCamFinalizer();
    while (!CheckCamFinalizerReady())
        isysSleepSubThread();
    while (D_0017A340.chips != 0) {
        float x;
        float z;
        int cx;
        int cz;

        gcGlobalVar.ticks[3].end = iosGetTCountExtension();
        isysSleepSubThread();
        gcGlobalVar.ticks[3].start = iosGetTCountExtension();
        if (D_0017A340.state == 0)
            continue;
        getStageChipID(gcGlobalVar.cameraPos, (ChipID *)&idX, (ChipID *)&idZ);
        getChipPos(gcGlobalVar.cameraPos, &cx, &cz);
        if (chipNo(cx, cz) >= 0) {
            AreaGroup *group = getGroup(cx, cz);
            float nowX;
            float nowZ;
            float oldX;
            float oldZ;
            int kind;

            normalizePos(gcGlobalVar.cameraPos, &x, &z);
            oldX = lastX - (float)(int)x;
            nowX = x - (float)(int)x;
            oldZ = lastZ - (float)(int)z;
            nowZ = z - (float)(int)z;
            kind = getKind(cx, cz);
            switch (kind) {
            case 5:
                setRange(D_0017A324, D_0017A328);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                setRange(group->near, group->extra);
                break;
            case 0:
                setRange(D_0017A324, D_0017A328);
                break;
            }
            switch (kind) {
            case 5:
                if (D_0017A340.busy == 0) {
                    if (D_0017A32C || group != lastAreaGroup || CROSSED(nowZ, oldZ) || CROSSED(nowX, oldX)) {
                        loadGroupCells(idX, idZ, cx, cz);
                        if (D_0017A32C) {
                            loadNextChipNow(idX, idZ, cx, cz);
                            D_0017A32C = 0;
                        }
                        if (D_0017A340.busy == 0)
                            loadNear(idX, idZ, cx, cz, nowX);
                    } else {
                        if (D_0017A340.busy == 0)
                            loadNear(idX, idZ, cx, cz, nowX);
                    }
                }
                break;
            case 3:
                if (D_0017A340.busy == 0) {
                    unloadFarChips(idX, idZ, cx, cz);
                    if (D_0017A340.busy == 0) {
                        if (D_0017A32C || group != lastAreaGroup || CROSSED(nowX, oldX) || CROSSED(nowZ, oldZ)) {
                            loadCellsAround(idX, idZ, cx, cz);
                            if (D_0017A32C) {
                                loadNextChipNow(idX, idZ, cx, cz);
                                D_0017A32C = 0;
                            }
                        }
                    }
                }
                break;
            default:
                if (D_0017A340.busy == 0) {
                    if (D_0017A32C || group != lastAreaGroup || CROSSED(nowX, oldX) || CROSSED(nowZ, oldZ)) {
                        loadCellsAround(idX, idZ, cx, cz);
                        if (D_0017A32C) {
                            loadNextChipNow(idX, idZ, cx, cz);
                            D_0017A32C = 0;
                        }
                    }
                    if (D_0017A340.busy == 0)
                        unloadFarChips(idX, idZ, cx, cz);
                }
                break;
            }
            lastX = x;
            lastZ = z;
            lastAreaGroup = group;
        }
        updateFogFar();
    }
}

/* chipNo with the range test written the other way round, as setRectAreaGroup needs. */
static inline int cellIdx(int x, int y)
{
    if (x >= 0 && x < D_0017A340.columns && y >= 0 && y < D_0017A340.rows)
        return y * D_0017A340.columns + x;
    return -1;
}

static void setRectAreaGroup(CellRect *r, int val)
{
    int y, x;

    for (y = r->s.y; y < r->s.y + r->s.h; y++) {
        for (x = r->s.x; x < r->s.x + r->s.w; x++) {
            if (D_0017A340.chips[cellIdx(x, y)].grp == 0) {
                D_0017A340.chips[cellIdx(x, y)].grp = (AreaGroup *)val;
                D_0017A340.chips[cellIdx(x, y)].f14 = r->s.group;
            }
        }
    }
}

static void addRectAreaGroup(AreaRectEntry *a)
{
    AreaSrc *src = (AreaSrc *)dldData(&a->sheet);
    AreaGroup *g = iosMallocAlign(rootPtn, 0x24, 0x10);
    AreaSrc *p;
    CellRect *r;
    int i;

    g->entry = (int)a;
    g->near = a->unkC;
    g->extra = a->unk10;
    g->next = D_0017A310;
    D_0017A310 = g;
    g->count = dldCount(&a->sheet);
    g->kind = a->unk8;
    g->list = iosMallocAlign(rootPtn, g->count * 12, 0x10);
    p = src;
    r = g->list;
    for (i = 0; i < g->count; i++) {
        r->s.x = p->x;
        r->s.y = D_0017A340.rows - p->y - p->h;
        r->s.w = p->w;
        r->s.h = p->h;
        r->s.group = p->unk14;
        setRectAreaGroup(r, (int)g);
        p++;
        r++;
    }
}

static inline int getGrpState(int no)
{
    AreaGroup *g = D_0017A340.chips[no].grp;

    return g != 0 ? g->kind : 0;
}

static inline void removeGroup(AreaGroup *g)
{
    AreaGroup **h = &D_0017A310;
    AreaGroup *p = *h;

    if (p == g) {
        *h = g->next;
        iosFree(g);
    } else {
        while (p != 0) {
            if (p->next == g) {
                p->next = g->next;
                iosFree(g);
                break;
            }
            p = p->next;
        }
    }
}

void DeleteNoUseLoadAreaGroupData(AreaGroup *g)
{
    int x;
    int y;

    for (y = 0; y < D_0017A340.rows; y++) {
        for (x = 0; x < D_0017A340.columns; x++) {
            if (getGrpState(chipNo(x, y)) == 5 && D_0017A340.chips[chipNo(x, y)].grp == g) {
                return;
            }
        }
    }
    removeGroup(g);
}

static inline AreaGroup *newGroup(void)
{
    AreaGroup *g = iosMallocAlign(rootPtn, 0x24, 0x10);

    g->x = -1;
    g->y = -1;
    g->near = 0;
    g->extra = 0;
    g->entry = 0;
    g->next = D_0017A310;
    D_0017A310 = g;
    return g;
}

static void addPointAreaGroup(AreaPointEntry *a)
{
    PointSrc *src = (PointSrc *)dldData(&a->sheet);
    AreaGroup *g = newGroup();
    PointSrc *p;
    Point *r;
    int i;

    g->kind = 5;
    g->x = a->x;
    g->y = D_0017A340.rows - a->y - 1;
    g->near = a->unk8;
    g->extra = a->unkC;
    g->count = dldCount(&a->sheet);
    g->list = iosMallocAlign(rootPtn, g->count * 8, 0x10);
    p = src;
    r = g->list;
    for (i = 0; i < g->count; i++) {
        r->s.x = p->x;
        r->s.y = D_0017A340.rows - p->y - 1;
        r->s.z = p->z;
        p++;
        r++;
    }
    D_0017A340.chips[chipNo(a->x, D_0017A340.rows - a->y - 1)].grp = g;
}

static void initAreaGroups(SheetPair *p)
{
    char *a = dldData(&p->listA);
    char *b = dldData(&p->listB);
    int na = dldCount(&p->listA);
    int nb = dldCount(&p->listB);
    int i;

    for (i = 0; i < na; i++)
        addRectAreaGroup((AreaRectEntry *)(a + i * 0x14));
    for (i = 0; i < nb; i++)
        addPointAreaGroup((AreaPointEntry *)(b + i * 0x14));
}

void InitSeamlessStageLoad(StageArg *arg)
{
    StageMap *m = &D_0017A340;
    StageHdr *h = arg->hdr;
    int i;

    m->state = 0;
    if (h->cw == 0 || h->ch == 0)
        return;
    m->arg = (int)arg;
    m->hdr = (int)h;
    m->originX = h->nx;
    m->originZ = h->ny;
    m->areaW = h->cw;
    m->areaH = h->ch;
    m->offsetX = h->sx * (float)h->nx;
    m->offsetZ = h->sy * (float)h->ny;
    m->unitX = h->dx;
    m->unitZ = h->dy;
    m->chipW = h->ox;
    m->chipD = h->oy;
    m->columns = h->cw * h->dx;
    m->rows = h->ch * h->dy;
    m->a24 = 0;
    m->count = m->columns * m->rows;
    D_0017A340.sheetA = (int)dldData(&h->h44);
    D_0017A340.sheetACount = dldCount(&h->h44);
    D_0017A340.sheetB = (int)dldData(&h->h48);
    D_0017A340.sheetBCount = dldCount(&h->h48);
    D_0017A340.chips = (ChipRow *)iosMallocAlign(rootPtn, D_0017A340.count * 0x18, 0x10);
    memset(D_0017A340.chips, 0, D_0017A340.count * 0x18);
    for (i = 0; i < D_0017A340.count; i++) {
        StageMap *map = &D_0017A340;

        clearChip(i, 0, 0);
        clearChip(i, 1, 0);
        map->chips[i].grp = 0;
    }
    D_0017A340.state = 1;
    initAreaGroups((SheetPair *)h);
    if (D_0017A340.chips != 0)
        gcCreateScriptObj(seamlessStageThread, 0, rootPtn, 0x2000, 0, 1, RO_0017CCB8);
}

static void createChipObjThread(int *req)
{
    char *root = rootPtn;
    const char *name = RO_0017CCD0;
    char *mod = *(char **)req;
    int model = *(int *)(mod + 0x20);
    char desc[0x7C];
    void *obj;

    memset(desc, 0, sizeof(desc));
    *(const char **)(desc + 0x0) = name;
    *(int *)(desc + 0x4) = 1;
    *(int *)(desc + 0x3C) = 6;
    *(void **)(desc + 0x60) = DispLayoutObjModel;
    *(void **)(desc + 0x68) = ClipLayoutObjModel;
    *(void **)(desc + 0x6C) = CalcLightLayoutObj;
    *(char **)(desc + 0x8) = mod;
    obj = CreateLayoutObj(root, 0, desc);
    isysResolveOneModuleObj((int)mod);
    modelInitialize(*(int *)mod, model, D_0017A3D8);
    if (obj != 0)
        EntrySeamlessStageObject((int)obj, req[2], req[4], req[5], req[6], req[3]);
    iosMallocSetExecGarbageCallback(*(int *)(mod + 0x1C), garbageNmoCallBack, (int)mod);
    iosFree(req);
    schedGarbageDisableFlag--;
}

#define ROW(c) (D_0017A340.chips[c])

static inline int loadModule(int file, int size, void *ptn)
{
    int buf;
    int mod;

    for (;;) {
        buf = iosMallocInGarbagePtn(size, 0x80);
        if (buf != 0)
            break;
        vschedSetNextFrameForceGarbage();
        sheetWait();
    }
    sheetFileRead(file, buf, size);
    mod = isysCreateModuleObjExisted(buf, modelGetWorkSize(isysGetXffEntryPointPreRelocation(buf)), ptn, 1, 0, 1, 0);
    if (mod != 0) {
        isysResolveOneModuleObj(mod);
        isysAddGroupWithLinkParam(mod, D_0017A3AC, 0, 0);
        isysAddGroupWithLinkParam(mod, &gcGlobalVar.resourceInfo[4], 0, 0);
    }
    return mod;
}

/* loadModule takes rootPtn as a parameter and each arm has its own p, as the match needs. */
int loadCdSeamlessStageFile(int file, int mode, int arg2, int size, int x, int y, int z)
{
    int mod;

    if (mode == 0) {
        int chip = chipNo(x, y);
        int *p = iosMallocAlign(rootPtn, 0x10, 0x10);

        p[2] = 5;
        p[0] = z;
        p[1] = chip;
        ROW(chip).flags[z].lo = 4;
        createScriptObj((void *)mapDataUnloadThread, p, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
        unloadChipTex(x, y);
        return 0;
    }
    mod = loadModule(file, size, rootPtn);
    if (mod != 0) {
        int *p = iosMallocAlign(rootPtn, 0x1C, 4);

        p[0] = mod;
        p[1] = mode;
        p[2] = arg2;
        p[3] = size;
        p[4] = x;
        p[5] = y;
        p[6] = z;
        schedGarbageDisableFlag += 1;
        createScriptObj((void *)createChipObjThread, p, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
    } else {
        int chip = chipNo(x, y);
        int *p = iosMallocAlign(rootPtn, 0x1C, 0x10);

        p[0] = x;
        p[1] = y;
        p[2] = z;
        p[3] = 0;
        p[4] = 0;
        p[5] = 0;
        p[6] = (int)D_0017A3D4;
        if (D_0017A3D4 != 0)
            ((int *)D_0017A3D4)[5] = (int)p;
        D_0017A3D0 += 1;
        D_0017A3D4 = (SeamlessObj *)p;
        ROW(chip).data[z] = (int)p;
        ROW(chip).flags[z].hi = 0;
        ROW(chip).flags[z].lo = 6;
    }
    return mod;
}

/* getAreaSize reads the chip width as volatile. */
typedef struct {
    char pad00[0x38];
    int unitX;
    char pad3C[4];
    volatile float chipW;
} AreaSizeView;

float getAreaSize(void)
{
    float integer_factor = (float)D_0017A340.unitX;
    float float_factor = ((AreaSizeView *)&D_0017A340)->chipW;
    return float_factor * integer_factor;
}

void getStageAreaID(const float *position, int *x, int *z)
{
    StageMap *g = &D_0017A340;
    int iz = (-position[2] - g->offsetZ) / g->chipD;
    int ix = (-position[0] - g->offsetX) / g->chipW;
    int column = ix / g->unitX;
    int row = g->areaH - iz / g->unitZ - 1;

    if (column < 0 || column > g->areaW - 1)
        *x = -1;
    else
        *x = column;
    if (row < 0 || row > D_0017A340.areaH - 1)
        *z = -1;
    else
        *z = row;
}

/* Writes the area name for `position`, e.g. "C4": a column letter, a row
   digit and a terminator. Out-of-range cells are shifted down by 2. */
void getStageAreaName(char *name, const float *position)
{
    StageMap *g = &D_0017A340;
    int z = (-position[2] - g->offsetZ) / g->chipD;
    int x = (-position[0] - g->offsetX) / g->chipW;
    int column = x / g->unitX;

    /* The original reuses the z coordinate's variable for the row. */
    z = g->areaH - z / g->unitZ - 1;
    if (column < 0 || column > g->areaW - 1)
        name[0] = column + 0x3F;
    else
        name[0] = column + 0x41;
    if (z < 0 || z > D_0017A340.areaH - 1)
        name[1] = z + 0x3F;
    else
        name[1] = z + 0x30;
    name[2] = 0;
}

void getStageAreaNameUV(char *name, int x, int z)
{
    int column = x / D_0017A340.unitX;
    int row = D_0017A340.areaH - z / D_0017A340.unitZ - 1;
    if (column < 0 || column > D_0017A340.areaW - 1)
        name[0] = column + 0x3F;
    else
        name[0] = column + 0x41;
    if (row < 0 || row > D_0017A340.areaH - 1)
        name[1] = row + 0x3F;
    else
        name[1] = row + 0x30;
    name[2] = 0;
}

void getPosOnMap(const float *position, float *x, float *z)
{
    *x = (-position[0] * (float)D_0017A340.originX) / D_0017A340.offsetX;
    *z = (-position[2] * (float)D_0017A340.originZ) / D_0017A340.offsetZ;
}

void SetSeamlessZFogDist(int start, int len)
{
    if (D_0017A31C == start && D_0017A320 == len)
        return;
    D_0017A31C = start;
    D_0017A320 = len;
    B_0018860C = (D_0017A380 * 0.5f + D_0017A380 * (float)(start + len - 1) - D_0017A3B0) / 15.0f;
    D_0017A3B4 = 15;
}

void *getSeamlessStageHighModelDispDist(void)
{
    return &D_0017A314;
}

void *getSeamlessStageMiddleModelDispDist(void)
{
    return &D_0017A318;
}

void *getSeamlessStageHighModelDispDistDefault(void)
{
    return &D_0017A324;
}

void *getSeamlessStageMiddleModelDispDistDefault(void)
{
    return &D_0017A328;
}

/* Reuse the byte-aliasing ID view for the position/output boundary. */
void getStageChipIDReal(float *pos, ChipID *x, ChipID *z)
{
    x->i = (-pos[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    z->i = (-pos[2] - D_0017A340.offsetZ) / D_0017A340.chipD;
}

void getStageChipIDWithOffset(float *pos, ChipID *x, ChipID *z, float *ox, float *oz)
{
    float fx = (-pos[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    float fz = (-pos[2] - D_0017A340.offsetZ) / D_0017A340.chipD;

    x->i = fx;
    z->i = fz;
    *ox = fx - x->i;
    *oz = fz - z->i;
}

void getStageNormalizePosition(const float *position, float *x, float *z)
{
    *x = (-position[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    *z = (-position[2] - D_0017A340.offsetZ) / D_0017A340.chipD;
}

void getCameraPosOnMap(float *x, float *z)
{
    StageMap *map = &D_0017A340;
    float *cam = gcGlobalVar.cameraPos;

    *x = -cam[0] * map->originX / map->offsetX;
    *z = -cam[2] * map->originZ / map->offsetZ;
}

void getSeamlessStageCenter(float *out, float *pos)
{
    int ix = (-pos[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    int iz = (-pos[2] - D_0017A340.offsetZ) / D_0017A340.chipD;

    out[0] = -((float)ix * D_0017A340.chipW + D_0017A340.chipW * 0.5f + D_0017A340.offsetX);
    out[2] = -((float)iz * D_0017A340.chipD + D_0017A340.chipD * 0.5f + D_0017A340.offsetZ);
}

void *getSeamlessStageEnv(void)
{
    return &D_0017A340;
}

void *getStageLayout(int x, int y, int layer)
{
    void *r;
    if (D_0017A340.chips[chipNo(x, y)].data[layer])
        r = (void *)((SeamlessObj *)D_0017A340.chips[chipNo(x, y)].data[layer])->id;
    else
        r = 0;
    return r;
}

int getStageStat(int x, int y, int layer)
{
    return getChipState(chipNo(x, y), layer);
}

AreaGroup *GetLoadAreaGroupData(void)
{
    return D_0017A310;
}

AreaGroup *CreateLoadAreaGroupData(void)
{
    AreaGroup *g = iosMallocAlign(rootPtn, 0x24, 0x10);

    g->entry = 0;
    g->x = -1;
    g->y = -1;
    g->near = 0;
    g->extra = 0;
    g->next = D_0017A310;
    D_0017A310 = g;
    return g;
}

void DeleteLoadAreaGroupData(AreaGroup *g)
{
    AreaGroup **h = &D_0017A310;
    AreaGroup *p = *h;
    if (p == g) {
        *h = g->next;
        iosFree(g);
        return;
    }
    while (p != 0) {
        if (p->next == g) {
            p->next = g->next;
            iosFree(g);
            break;
        }
        p = p->next;
    }
}

void forceLoadSeamlessStage(void)
{
    D_0017A32C = 1;
}

void SetSeamlessStageControlObject(int arg0)
{
    D_0017A364 = arg0;
}

void UpdateSeamlessStageLoad(void)
{
    StageMap *s = &D_0017A340;

    if (s->chips != 0) {
        s->state = 1;
    }
}

void DeleteAllSeamlessStageObject(void)
{
    SeamlessObj *o;

    if (D_0017A348 != 0) {
        o = D_0017A3D4;
        if (o != 0) {
            do {
                if (unlinkChipObj(o) != 0)
                    unloadChip(o->layer, o->x, o->y);
            } while (o != 0);
        }
    }
}

void DeleteSeamlessStageLoad(void)
{
    StageMap *s = &D_0017A340;
    if (s->chips != 0) {
        iosFree(s->chips);
        s->chips = 0;
    }
}

int GetStageChipNum(void)
{
    StageMap *s = &D_0017A340;

    if (s->chips == 0) {
        return 0;
    }
    return s->count;
}

void *DeleteSeamlessStageObject(int layer, int group, unsigned int *count)
{
    void *object = getChipObject(layer, group);
    if (getChipState(group, layer) == 5) {
        *count = 0;
        return 0;
    }
    *count = D_0017A340.chips[group].flags[layer].hi;
    return object;
}

void *GetSeamlessStageObjectGroup(void)
{
    return D_0017A3AC;
}

void PauseSeamlessStageManager(int arg0)
{
    D_0017A344 = arg0;
    if (arg0 == 0) {
        D_0017A32C = 1;
    }
}

void UnloadAllSeamlessStageObject(int arg)
{
    int req[2];

    if (D_0017A348 == 0)
        return;
    req[1] = arg;
    req[0] = 1;
    createScriptObj((void *)unloadAllChipsThread, req, (int)gcGlobalVar.ptn, 0x4000, 0, 1, 0, 0);
    for (;;) {
        int *g;
        int n = 0;
        int *last = 0;

        for (g = isysGroupForFirst(D_0017A3AC, 0); g != 0; g = isysGroupForNext(g, 0)) {
            last = (int *)*g;
            n++;
        }
        if (last != 0)
            isysGroupForExit((int)last, 0);
        if (n == 0 && req[0] == 0)
            break;
        isysSleepSubThread();
    }
}

int getChipNo(int x, int y)
{
    if (x < 0 || x >= D_0017A340.columns || y < 0 || y >= D_0017A340.rows)
        return -1;
    return y * D_0017A340.columns + x;
}

void getStageIDWithOffset(float *pos, ChipID *x, ChipID *z, float *ox, float *oz)
{
    float fx = (-pos[0] - D_0017A340.offsetX) / (D_0017A340.chipW * D_0017A340.unitX);
    float fz = (pos[2] - D_0017A340.offsetZ) / (D_0017A340.chipD * D_0017A340.unitZ);

    x->i = fx;
    z->i = fz;
    *ox = fx - x->i;
    *oz = fz - z->i;
}

int getStageStatByChipNo(int chip, int k)
{
    if (chip != -1)
        return D_0017A348[chip].flags[k].lo;
    return 7;
}

void ClearStageChipParam(int x, int y, int v)
{
    clearChip(x, y, v);
}

void getStageChipIDFloat(const float *position, float *x, float *z)
{
    *x = (-position[0] - D_0017A340.offsetX) / D_0017A340.chipW;
    *z = (-position[2] - D_0017A340.offsetZ) / D_0017A340.chipD;
}

static void stageTexLoadThread(int *req)
{
    int st;
    sheetMgrStageTexLoad(D_0017A34C, req[0], req[1], &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        isysSleepSubThread();
    iosFree(req);
}

static void stageTexUnloadThread(int *p)
{
    int st;

    sheetMgrStageTexUnload(D_0017A34C, p[0], p[1], &st);
    while ((unsigned int)(st - 0xDEAF) >= 2) {
        isysSleepSubThread();
    }
    iosFree(p);
}

void seamlessstage_mallocerrorfunc(void)
{
    int m = 0;
    int *g;

    for (g = isysGroupForFirst(D_0017A3AC, 0); g != 0; g = isysGroupForNext(g, 0)) {
        m = *g;
        getModuleSize(m);
    }
    if (m != 0)
        isysGroupForExit(m, 0);
}

int isSeamlessStage(void)
{
    return D_0017A340.state;
}

void *initSeamlessStageObj(void *a, void *b)
{
    LayoutDesc d;
    unsigned char *name = (unsigned char *)RO_0017CCD0;
    memset(&d, 0, 0x7C);
    d.name = name;
    d.b = b;
    d.a = 1;
    d.c = 6;
    d.disp = DispLayoutObjModel;
    d.clip = ClipLayoutObjModel;
    d.light = CalcLightLayoutObj;
    return CreateLayoutObj(a, 0, &d);
}

static inline void *getChipObjectUnlessLoading(int layer, int group, unsigned int *count)
{
    void *object = getChipObject(layer, group);
    if (getChipState(group, layer) == 5) {
        *count = 0;
        return 0;
    }
    *count = D_0017A340.chips[group].flags[layer].hi;
    return object;
}

void unloadCdSeamlessStageFile(int group, int layer)
{
    unsigned int count;
    void *obj = getChipObjectUnlessLoading(layer, group, &count);

    if (obj != 0)
        createScriptObj((void *)deleteChipObjThread, obj, (int)gcGlobalVar.ptn, 0x1000, 0, 1, 0, 0);
}

void WaitUnloadSeamlessStageObject(int keep)
{
    if (D_0017A340.chips != 0) {
        SeamlessObj *o = D_0017A3D4;

        while (o != 0) {
            if (unlinkChipObj(o) != 0)
                unloadChip(o->layer, o->x, o->y);
        }
    }
    while (1) {
        int n = 0;
        void *last = 0;
        int *it;

        for (it = isysGroupForFirst(D_0017A3AC, 0); it != 0; it = isysGroupForNext(it, 0)) {
            last = (void *)*it;
            n++;
        }
        if (last != 0)
            isysGroupForExit((int)last, 0);
        if (n == 0) {
            if (keep == 0 && D_0017A340.chips != 0) {
                iosFree(D_0017A340.chips);
                D_0017A340.chips = 0;
            }
            return;
        }
        isysSleepSubThread();
    }
}

static void unloadAllChipsThread(UnloadReq *req)
{
    SeamlessObj *s = D_0017A3D4;
    int n = 0;

    while (s != 0) {
        if (unlinkChipObj(s) != 0) {
            n++;
            unloadChip(s->layer, s->x, s->y);
            if (n % req->step == 0) {
                scrRun();
            }
        }
        s = s->next;
    }
    req->done = 0;
}

void RestartSeamlessStage(void)
{
    StageMap *s = &D_0017A340;

    if (s->chips != 0) {
        s->state = 1;
    }
}

void initStageAlignParam(void)
{
    ((void (*)(void))InitSeamlessStageLoad)();
}

void deleteStageAlignParam(void)
{
    SeamlessObj *o;

    if (D_0017A348 != 0) {
        o = D_0017A3D4;
        if (o != 0) {
            do {
                if (unlinkChipObj(o) != 0)
                    unloadChip(o->layer, o->x, o->y);
            } while (o != 0);
        }
    }
}

static void deleteChipObjThread(void *obj)
{
    ObjLayout *l = GetLayoutClass((int)obj);
    char *s = *(char **)l->model;

    _isysDeleteGroup(s, D_0017A3AC, 0);
    *(EE_LONG *)(l->model + 0x260) |= 0x10;
    iosMallocSetExecGarbageCallback(*(EE_LONG *)(s + 0x1C), (void *)-1, 0);
    isysRequestDeleteObj(s);
    isysRequestDeleteObj(obj);
}
