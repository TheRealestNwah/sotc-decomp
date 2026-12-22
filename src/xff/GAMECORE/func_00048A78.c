typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char *tbl[2];
    int rows;
    int cols;
    int cur;
} Mesh;

extern Vec4 ZUnitVector;
extern char UnitMatrix[];
extern Mesh *GetMeshClass(int);
extern char *iosgluGetCameraContext(void);
extern void iosCopyMatrix(void *, void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

static inline void matVec(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vcross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

typedef struct { char c[0x40]; } Cell;
#define cell(id, row, col) ((char *)((col) * 0x40 + (int)GetMeshClass(id)->tbl[GetMeshClass(id)->cur]) + (row) * ((GetMeshClass(id)->cols << 6) + 0x10))

static inline char *cell2(int id, int row, int col)
{
    int off = col * 0x40;

    return (char *)(off + (int)GetMeshClass(id)->tbl[GetMeshClass(id)->cur]) + row * ((GetMeshClass(id)->cols << 6) + 0x10);
}

/* Rebuilds a ribbon mesh along the point list of an AI trail object, facing the camera; prev and next are the
 * neighbouring meshes and start is the first point. */
static void func_00048A78(char *o, int mesh, int prev, int next, int start)
{
    Vec4 p;
    Vec4 cur;
    Vec4 nxt;
    Vec4 old;
    Vec4 dir;
    Vec4 side;
    float m[4][4] __attribute__((aligned(16)));
    int i;
    Mesh *prevMesh = 0;
    int n = GetMeshClass(mesh)->cols;
    Vec4 *pt = (Vec4 *)P(o, 0x70) + start;
    float *alpha = (float *)P(P(o, 4), 0x44) + start;
    float z;
    float nextZ;
    float full = 128.0f;
    int j;

    iosCopyMatrix(m, iosgluGetCameraContext() + 0x1A0);
    if (prev != 0)
    prevMesh = GetMeshClass(prev);
    if (next != 0)
    GetMeshClass(next);
    p.q = pt->q;
    p.f[3] = 1.0f;
    matVec(&cur, m, &p);
    z = cur.f[2];
    cur.f[2] = 0.0f;
    for (i = 0; i < n; i++) {
        if (i == n - 1 && next == 0) {
            Vec4 d;

            vsub3(&d, &pt[i], &pt[i - 1]);
            vadd3(&p, &pt[i], &d);
        } else {
            p.q = pt[i + 1].q;
        }
        p.f[3] = 1.0f;
        matVec(&nxt, m, &p);
        nextZ = nxt.f[2];
        nxt.f[2] = 0.0f;
        vsub3(&dir, &cur, &nxt);
        normalize(&dir);
        vcross(&side, &ZUnitVector, &dir);
        vscale4(&side, &side, pt[i].f[3] * 0.5f);
        if (i == 0 && prev != 0) {
            float none = 0.0f;

            for (j = 0; j < 2; j++) {
                __asm__("" : "+f"(none)); /* keeps 0.0f in a register */
                if (start < I(o, 0x340) - 2) {
                    F(cell(mesh, j, 0), 0xEC) = none;
                } else if (start <= I(o, 0x98)) {
                    F(cell(mesh, j, 0), 0xEC) = F(cell(prev, j, prevMesh->cols - 1), 0xEC);
                } else {
                    F(cell(mesh, j, 0), 0xEC) = none;
                }
                *(s128 *)(cell(mesh, j, 0) + 0xB0) = *(s128 *)(cell(prev, j, prevMesh->cols - 1) + 0xB0);
            }
        } else {
            Vec4 last;
            float none = 0.0f;

            for (j = 0; j < 2; j++) {
                __asm__("" : "+f"(none));
                if (start + i < I(o, 0x340) - 2) {
                    F(cell2(mesh, j, i), 0xEC) = none;
                } else if (start + i <= I(o, 0x98)) {
                    F(cell2(mesh, j, i), 0xEC) = alpha[i] * full;
                } else {
                    F(cell2(mesh, j, i), 0xEC) = none;
                }
                if (j == 0)
                vadd3(cell2(mesh, j, i) + 0xB0, &cur, &side);
                else
                vsub3(cell2(mesh, j, i) + 0xB0, &cur, &side);
                F(cell2(mesh, j, i), 0xB8) = z;
            }
            last.q = side.q;
        }
        z = nextZ;
        old.q = cur.q;
        cur.q = nxt.q;
        cur.f[2] = 0.0f;
    }
    iosCopyMatrix(GetMeshClass(mesh)->tbl[GetMeshClass(mesh)->cur] + 0x40, UnitMatrix);
}
