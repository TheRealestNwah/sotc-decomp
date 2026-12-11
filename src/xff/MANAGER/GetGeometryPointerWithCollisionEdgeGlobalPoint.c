/* Parked: 103 diffs with -fno-strict-aliasing. Finds the edge endpoints (through func_000999E0 for a packed-sign entry, else func_0009AE78 on the collision tree) and returns the parameter of p along the edge on its dominant axis. &pts and &ends live in pointer locals set first (the Original holds them in $s3/$s7 and reads ends back from the stack); GetLayoutClass takes one argument; the sign test is e->packed & 0x80000000, which keeps the bgez delay slot on the fallthrough. Remaining: the Original reloads b[0]/b[1]/b[2] for the numerator where ours keeps them in extra FPRs, so the float registers rotate, and pp[idx] adds in the other operand order. */
#ifdef NONMATCHING
extern char *GetLayoutClass();
extern void func_000999E0(float **, int, char *, int, int);
extern void func_0009AE78(float **, int, char *, int, int, int, int, int);
extern int RO_001407D8[];

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

typedef struct {
    int obj;
    unsigned int packed;
    int edge;
} Edge;

typedef struct {
    int obj;
    unsigned int packed;
    int edge;
    float t;
    int arg;
    char pad[0x1C];
    int kind;
} Result;

void GetGeometryPointerWithCollisionEdgeGlobalPoint(Result *out, Edge *e, float *p, int arg)
{
    float *ends[2];
    float *pts[4];
    float **pe = ends;
    float **pp = pts;
    unsigned int packed;
    int node;
    int low;
    int idx;
    char *layout;
    float *a;
    float *b;
    float dx, dy, dz;
    float t;

    packed = e->packed;
    low = packed & 0xFFFFFF;
    node = (packed >> 24) & 0x7F;
    idx = e->edge;
    layout = GetLayoutClass(e->obj);
    if (e->packed & 0x80000000) {
        func_000999E0(pp, 0, layout, node, low);
    } else {
        char *sh = layout + 0x154;
        char *res = *(char **)(sh + 0x20);
        char *q = *(char **)(*(char **)(layout + 0x184) + 0x20);
        func_0009AE78(pp, 0, res + 0x28, *(int *)(res + 0x24), *(int *)(sh + 8), *(int *)(q + 8),
                      *(int *)(q + 0x14),
                      *(int *)(q + 0x18) + (*(int **)(*(int *)(q + 8) + node * 0x90 + 0x54))[low] * 64);
    }
    pe[0] = pp[idx];
    pe[1] = pp[RO_001407D8[idx]];
    a = ends[0];
    b = ends[1];
    dx = a[0] - b[0];
    dy = a[1] - b[1];
    dz = a[2] - b[2];
    if (ABS(dx) > ABS(dy) && ABS(dx) > ABS(dz))
        t = (p[0] - b[0]) / dx;
    else if (ABS(dy) > ABS(dx) && ABS(dy) > ABS(dz))
        t = (p[1] - b[1]) / dy;
    else
        t = (p[2] - b[2]) / dz;
    out->obj = e->obj;
    out->packed = e->packed;
    out->arg = arg;
    out->kind = 4;
    out->edge = e->edge;
    out->t = t;
}
#endif
