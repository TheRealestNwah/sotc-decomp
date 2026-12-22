/* Works out which stage grid cell the position is in: the cell's indices, centre, area number and quarter,
 * and its name ("%c%d", or "--" without a stage). Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char name[4];
    Vec4 *position;
    int offsetX;
    int offsetZ;
    int width;
    int depth;
    int x;
    int z;
    int area;
    int part;
    char pad28[8];
    Vec4 center;
} StageContext;

typedef struct {
    char pad0[0x14];
    float width;
    float depth;
    char pad1C[0x18];
    int columns;
    int rows;
} StageGrid;

extern StageGrid *D_0017A868;
extern void *D_0017A86C;
extern Vec4 ZeroPoint;
extern void iosSPrintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);

int GetStageContext(StageContext *c)
{
    float *pos;

    strcpy(c->name, "--");
    c->center.q = ZeroPoint.q;
    if (D_0017A868 != 0 && D_0017A86C != 0) {
        pos = c->position->f;
        c->offsetX = D_0017A868->width * D_0017A868->columns * 0.5f - pos[0];
        c->offsetZ = pos[2] + D_0017A868->depth * D_0017A868->rows * 0.5f;
        c->width = D_0017A868->width;
        c->depth = D_0017A868->depth;
        c->x = c->offsetX / c->width;
        c->z = c->offsetZ / c->depth;
        c->x = c->x < 0 ? 0 : c->x;
        c->z = c->z < 0 ? 0 : c->z;
        c->x = c->x < D_0017A868->columns - 1 ? c->x : D_0017A868->columns - 1;
        c->z = c->z < D_0017A868->rows - 1 ? c->z : D_0017A868->rows - 1;
        c->center.f[0] = D_0017A868->width * D_0017A868->columns * 0.5f - (c->x * D_0017A868->width + D_0017A868->width * 0.5f);
        c->center.f[2] = (c->z * D_0017A868->depth + D_0017A868->depth * 0.5f) - D_0017A868->depth * D_0017A868->rows * 0.5f;
        c->area = c->z * D_0017A868->columns + c->x;
        c->part = (c->center.f[2] < pos[2] ? 2 : 0) + (pos[0] < c->center.f[0]);
        iosSPrintf(c->name, "%c%d", c->x + 'A', c->z);
        return 1;
    }
    return 0;
}
