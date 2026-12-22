/* Blood effect: skins every vertex of the hit character's model and spawns a drop at each one within range of the hit. The mesh data is walked straight from its VIF packets by walk(), a GCC nested function (GNU C): the Original reaches the parent's locals through the static chain in $v0. */
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct { float x, y, z; int n; } Weight;
typedef struct { float x, y, z; } Vec3;

typedef struct {
    char pad0[0x18];
    union {
        long flags;
        struct { int lo; unsigned int n; } w;
    } u;
    char pad20[0x100];
} Mat;

typedef struct {
    unsigned int size;
    int pad4;
    int mat;
    int padC;
    unsigned int *data;
    char pad14[0xC];
} Mesh;

typedef struct {
    char pad0[0x18];
    int flags;
    char pad1C[0x34];
    Mat *mat;
    char pad54[0xC];
    Mesh *mesh;
} Model;

typedef struct { char pad0[0x144]; char **res; char pad148[0x18]; float (*mtx)[4][4]; } Layout;
typedef struct { Vec4 col; Vec4 vel; int time; int ofs; int pad28[2]; } Blood;
static const int RO_0017D230[] = { 32, 16, 8, 5 };
extern float D_0017A9D4;
extern float D_0017A9D8;
extern int D_0017A9DC;
extern Vec4 D_0017A9E0;
extern int D_0017A9F0;

static inline unsigned int *findUnpack(unsigned int *p, int *size)
{
    unsigned int c;

    while (((*p >> 24) & 0x60) != 0x60)
        p++;
    c = *p;
    *size = ((RO_0017D230[(c >> 24) & 3] * ((int)(((c >> 24) & 0xF) >> 2) + 1)) >> 5) * (int)((c >> 16) & 0xFF);
    return p + 1;
}

static inline void splitWeights(void *bone, void *frac, void *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x0(%2)\n"
                         "vftoi0.xyzw vf25, vf24\n"
                         "vitof0.xyzw vf26, vf25\n"
                         "vsub.xyzw vf24, vf24, vf26\n"
                         "sqc2 vf25, 0x0(%0)\n"
                         "sqc2 vf24, 0x0(%1)\n"
                         : : "r"(bone), "r"(frac), "r"(src) : "memory");
}

static inline void unitVec(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

static inline void clearSum(void)
{
    __asm__ __volatile__("vsub.xyzw vf24, vf0, vf0\n"
                         "vsub.xyzw vf25, vf0, vf0\n");
}

static inline float sumDist(void *pos)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vsub.xyzw vf6, vf24, vf5\n"
                         "vmul.xyz vf5, vf6, vf6\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         ".word 0x4A2503BD\n"
                         "vwaitq\n"
                         "vaddq.x vf5, vf0, Q\n"
                         "qmfc2.ni $2, vf5\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(pos) : "$2");
    return r;
}

static inline void addWeighted(void *sum, void *v, void *m, float w)
{
    __asm__ __volatile__("lqc2 vf27, 0x0(%1)\n"
                         "lqc2 vf1, 0x0(%2)\n"
                         "lqc2 vf2, 0x10(%2)\n"
                         "lqc2 vf3, 0x20(%2)\n"
                         "lqc2 vf4, 0x30(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf26\n"
                         "vmulax.xyzw ACC, vf1, vf27x\n"
                         "vmadday.xyzw ACC, vf2, vf27y\n"
                         "vmaddaz.xyzw ACC, vf3, vf27z\n"
                         "vmaddw.xyzw vf27, vf4, vf27w\n"
                         "vmulx.xyzw vf27, vf27, vf26x\n"
                         "vadd.xyzw vf24, vf24, vf27\n"
                         : : "r"(sum), "r"(v), "r"(m), "f"(w) : "$8");
}

static inline void colorToVec(void *out, unsigned int c)
{
    __asm__ __volatile__("pextlb $8, $0, %1\n"
                         "pextlh $9, $0, $8\n"
                         "qmtc2.ni $9, vf5\n"
                         "vitof0.xyzw vf4, vf5\n"
                         "sqc2 vf4, 0x0(%0)\n"
                         : : "r"(out), "r"(c) : "$8", "$9");
}

static inline void scaledDiff(void *out, void *a, float s, void *b, float t)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf4, vf4, vf6x\n"
                         "mfc1 $9, %4\n"
                         "qmtc2.ni $9, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vsub.xyz vf6, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "f"(s), "r"(b), "f"(t) : "$8", "$9");
}

static inline void addBlood(Blood *work, unsigned int *q, int base, float spd)
{
    colorToVec(&work[D_0017A9F0].col, *q);
    scaledDiff(&work[D_0017A9F0].vel, &D_0017A9E0, spd * (1.0f / D_0017A9D4), &work[D_0017A9F0].col, spd * (1.0f / D_0017A9D4));
    work[D_0017A9F0].ofs = (int)q - base;
    work[D_0017A9F0].time = (int)D_0017A9D4;
    if (++D_0017A9F0 >= D_0017A9DC)
        D_0017A9F0 = 0;
}

static int func_0004C940(Blood *work, Layout *layout, Model *m, void *pos, int a4, int a5, float range, float speed)
{
    unsigned int *col;
    Weight *wgt;
    Vec3 *vtx;
    Model *model = m;
    /* Skips to each UNPACK command and over its payload; returns the word past the last one. */
    auto unsigned int *walk(int *out, unsigned int *p, Mat *h) __asm__("func_0004C4D8");
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        col = 0;
        wgt = 0;
        p = findUnpack(p, sz);
        *out = *p & 0x7FFF;
        p += size;
        p = findUnpack(p, sz);
        vtx = (void *)p;
        p += size;
        if (h->u.flags & 0x30) {
            p = findUnpack(p, sz);
            p += size;
        }
        if (h->u.w.n) {
            p = findUnpack(p, sz);
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpack(p, sz);
            col = (void *)p;
            p += size;
        }
        if (model->flags & 1) {
            p = findUnpack(p, sz);
            wgt = (void *)p;
            p += size;
        }
        if (h->u.w.n >= 2 || ((int)(h->u.flags >> 5) & 1)) {
            p = findUnpack(p, sz);
            p += size;
        }
        return p;
    }
    int bone[4] __attribute__((aligned(16)));
    float frac[4] __attribute__((aligned(16)));
    int cnt;
    Mesh *mesh;
    Mat *mats;
    int base;

    base = *(int *)(*layout->res + 0x1C);
    mesh = m->mesh;
    mats = m->mat;
    for (; mesh->size != 0; mesh++) {
        Mat *mat = &mats[mesh->mat];
        unsigned int *p;
        unsigned int *end;
        float spd;

        if ((int)(mat->u.flags >> 18) & 1)
            continue;
        spd = ((int)(mat->u.flags >> 19) & 1 ? D_0017A9D8 * 0.5f : D_0017A9D8) * speed;
        p = mesh->data;
        end = (unsigned int *)((char *)p + mesh->size);
        for (;;) {
            unsigned int i;

            p = walk(&cnt, p, mat);
            for (i = 0; i < (unsigned int)cnt; i++) {
                float dist;
                int n = wgt[i].n;
                Vec4 t = { wgt[i].x, wgt[i].y, wgt[i].z, 0.0f };
                Vec4 sum;
                Vec4 v = { vtx[i].x, vtx[i].y, vtx[i].z, 1.0f };
                int j;

                unitVec(&sum);
                splitWeights(bone, frac, &t);
                clearSum();
                for (j = 0; j < n; j++)
                    addWeighted(&sum, &v, layout->mtx[bone[j]], frac[j]);
                dist = sumDist(pos);
                if (dist < range) {
                    addBlood(work, &col[i], base, spd);
                }
            }
            while ((((unsigned char *)p)[3] & 0x60) != 0x60) {
                p++;
                if (!(p < end))
                    goto next;
            }
        }
    next:;
    }
    return 0;
}
