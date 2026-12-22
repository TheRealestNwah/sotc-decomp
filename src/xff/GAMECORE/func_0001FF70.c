typedef struct {
    unsigned int state : 4;
    unsigned int rest : 28;
} ChipFlags;

typedef struct {
    int data[2];
    ChipFlags flags[2];
    int pad10[2];
} Chip;

typedef struct {
    char pad0[8];
    Chip *chips;
    char padC[0x48 - 0xC];
    int width;
    int height;
} StageMap;

typedef struct {
    int x;
    int y;
    int pad8[2];
} Cell;

/* A straight line of chips to load, along x (dir 0) or y (dir 1). */
typedef struct Run {
    int dir;
    int z;
    int x;
    int y;
    int count;
    struct Run *next;
} Run;

typedef struct {
    int z;
    int dir;
    int x;
    int y;
    int count;
} LoadRequest;

extern struct {
    char pad0[0x308];
    int group;
} gcGlobalVar;
extern StageMap D_0017A340;
extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern int createScriptObj();
extern int func_0001EF58(int, int, int, int, int, int, int);
extern void func_0001ED58(int, int, int, int, int);
extern void func_0001F560(LoadRequest *);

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
        s = D_0017A340.chips[no].flags[z].state;
    else
        s = 7;
    return s;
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

    func_0001ED58(z, dir, x, y, count);
    request = iosMallocAlign(rootPtn, 0x20, 0x10);
    request->z = z;
    request->dir = dir;
    request->x = x;
    request->y = y;
    request->count = count;
    createScriptObj(func_0001F560, request, gcGlobalVar.group, 0x1000, 0, 1, 0, 0);
}

/* Groups the visible cells into straight runs of chips and starts loading each run. */
static void func_0001FF70(Cell *cells, int total, int minX, int minY, int w, int h, int cx, int cy, int ox, int oy)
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
                        if (func_0001EF58(minX + x, minY + y, i, cx, cy, ox, oy)) {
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
                        if (getChipState(getChipNo(cur->x + dx, cur->y + dy), cur->z) == 0)
                            unloaded++;
                    }
                    i = 0;
                    while (1) {
                        dx = x == 0 ? i : 0;
                        dy = x == 1 ? i : 0;
                        if (getChipState(getChipNo(cur->x + dx, cur->y + dy), cur->z) == 5) {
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
                        if (getChipState(getChipNo(cur->x + dx, cur->y + dy), cur->z) == 5) {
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
                            D_0017A340.chips[getChipNo(cur->x + dx, cur->y + dy)].flags[cur->z].state = 1;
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
