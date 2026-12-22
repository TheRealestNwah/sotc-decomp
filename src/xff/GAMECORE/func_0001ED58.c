/* Creates one stage-chip script (func_00024638) per cell along a line of the stage grid: mode 0 runs along x
 * from cell (startX, startY), mode 1 along y. */
typedef struct {
    char pad00[0x28];
    int x0;
    int y0;
    char pad30[4];
    int y1;
    int divX;
    int divY;
} StageGrid;

typedef struct {
    int x;
    int y;
} ChipArg;

extern StageGrid D_0017A340;
extern struct { char pad[0x308]; int group; } gcGlobalVar;
extern char rootPtn[];
extern void func_00024638(void);
extern ChipArg *iosMallocAlign(void *, int, int);
extern int createScriptObj();

static inline int cellX(int x)
{
    return D_0017A340.x0 + x / D_0017A340.divX;
}

static inline int cellY(int y)
{
    return D_0017A340.y0 + (D_0017A340.y1 - y / D_0017A340.divY);
}

static inline void createChip(int x, int y)
{
    ChipArg *arg = iosMallocAlign(rootPtn, 0x20, 0x10);

    arg->x = x;
    arg->y = -y;
    createScriptObj(func_00024638, arg, gcGlobalVar.group, 0x1000, 0, 1, 0, 0);
}

static void func_0001ED58(int unused, int mode, int startX, int startY, int count)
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
