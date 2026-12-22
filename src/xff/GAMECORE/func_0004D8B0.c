typedef int s128 __attribute__((mode(TI)));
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

typedef struct { char pad0[0x160]; float (*mtx)[4][4]; } Layout;
extern void setBossDeathEffect(int, int, float);
static const int RO_0017D2E0[] = { 32, 16, 8, 5 };

static inline unsigned int *findUnpack(unsigned int *p, int *size)
{
    unsigned int c;

    while (((*p >> 24) & 0x60) != 0x60)
        p++;
    c = *p;
    *size = ((RO_0017D2E0[(c >> 24) & 3] * ((int)(((c >> 24) & 0xF) >> 2) + 1)) >> 5) * (int)((c >> 16) & 0xFF);
    return p + 1;
}

static inline Vec4 toVec4(void *p, float w)
{
    Vec4 v;

    v.x = ((float *)p)[0];
    v.y = ((float *)p)[1];
    v.z = ((float *)p)[2];
    v.w = w;
    return v;
}

static inline void toVec4p(Vec4 *v, void *p, float w)
{
    v->x = ((float *)p)[0];
    v->y = ((float *)p)[1];
    v->z = ((float *)p)[2];
    v->w = w;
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
    __asm__ __volatile__("lqc2 vf24, 0x0(%0)\n"
                         "lqc2 vf27, 0x0(%1)\n"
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
                         "sqc2 vf24, 0x0(%0)\n"
                         : : "r"(sum), "r"(v), "r"(m), "f"(w) : "$8");
}

/* Finds the vertex of the skinned model nearest to pos, within 50 units, and starts the boss death effect on it with
 * the two numbers packed in its group data. Returns whether there was one. The packet walker is a nested function
 * (func_0004D440): it hands its results over in this function's locals. The empty asm delays the loads through m, so
 * hit is cleared first like in the Original. */
static int func_0004D8B0(Layout *layout, Model *m, void *pos, int a3, int a4)
{
    Weight *wgt;
    void *b;
    char *grp;
    Vec3 *vtx;
    Model *model;
    auto unsigned int *walk(int *out, unsigned int *p, Mat *h) __asm__("func_0004D440");
    unsigned int *walk(int *out, unsigned int *p, Mat *h)
    {
        int size;
        int *sz = &size;

        wgt = 0;
        b = grp = 0;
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
            grp = (void *)p;
            p += size;
        }
        if ((int)(h->u.flags >> 2) & 1) {
            p = findUnpack(p, sz);
            b = (void *)p;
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
    Mat *mats;
    unsigned int *hit;
    float best;
    Mesh *mesh;

    __asm__("" : "+r"(m));
    model = m;
    hit = 0;
    best = 50.0f;
    mesh = m->mesh;
    mats = m->mat;

    for (; mesh->size != 0; mesh++) {
        Mat *mat = &mats[mesh->mat];
        unsigned int *p = mesh->data;
        unsigned int *end = (unsigned int *)((char *)p + mesh->size);

        if ((int)(mat->u.flags >> 17) & 1) {
            for (;;) {
                unsigned int i;

                p = walk(&cnt, p, mat);
                for (i = 0; i < (unsigned int)cnt; i++) {
                    float dist;
                    int j;
                    int n = wgt[i].n;
                    Vec4 t = { wgt[i].x, wgt[i].y, wgt[i].z, 0.0f };
                    Vec4 sum;
                    Vec4 v = { vtx[i].x, vtx[i].y, vtx[i].z, 1.0f };

                    unitVec(&sum);
                    splitWeights(bone, frac, &t);
                    clearSum();
                    for (j = 0; j < n; j++)
                        addWeighted(&sum, &v, layout->mtx[bone[j]], frac[j]);
                    dist = sumDist(pos);
                    if (dist < best) {
                        best = dist;
                        hit = (unsigned int *)(grp + i * mat->u.w.n * 4);
                    }
                }
                while ((((unsigned char *)p)[3] & 0x60) != 0x60) {
                    p++;
                    if (!(p < end))
                        goto next;
                }
            }
        }
    next:;
    }
    if (hit != 0) {
        setBossDeathEffect(*hit & 0xFFFF, *hit >> 16, 0.05f);
        return 1;
    }
    return 0;
}
