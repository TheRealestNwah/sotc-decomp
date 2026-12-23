#include "manager/cloth.h"

/* MANAGER cloths: simulation, drawing and the layout objects a chain moves. The whole file needs
 * -fno-strict-aliasing. */

typedef union { s128 q[4]; float f[16]; } Matrix;

typedef struct {
    int mat;
    char pad4[0xC];
    s128 pt;
} SkinWeight;

typedef struct {
    int n;
    SkinWeight *w;
} SkinList;

typedef struct {
    char pad0[0xC];
    SkinList anchor;
    SkinList root;
    char pad1C[8];
} ClothAnchor;

typedef struct {
    char pad0[4];
    float interval;
    char pad8[0x1C];
} ClothInterval;

typedef struct {
    int frame;
    int next;
    float rate;
} ClothFrame;

/* Parameters for initLayoutObj; char *, so the stores may alias a definition's name and keep its load after them. */
typedef struct {
    char *v[15];
} InitParam;

typedef struct {
    char *buf[3];
    int verts;
    int cur;
} MeshClass;

typedef struct {
    s128 pos;
    s128 nrm;
    float u;
    float v;
    float one;
    int zero;
    float r;
    float g;
    float b;
    float a;
} MeshVertex;

typedef struct {
    char pad0[0xB0];
    MeshVertex v[1];
} MeshBuffer;

#define VERT(k, i, j) \
    ((MeshVertex *)((char *)&((MeshBuffer *)GetMeshClass(c->mesh)->buf[k])->v[j] \
                    + (i) * (GetMeshClass(c->mesh)->verts * 64 + 16)))

extern char rootPtn[];
extern Vec4 ZeroVector;
extern Vec4 XUnitVector;
extern float ZUnitVector[];
extern char UnitMatrix[];
extern CollisionFinder InitialCollisionFinder;

extern void *iosMallocAlign(void *, int, int);
extern void iosCopyMatrix(void *, void *);
extern char *iosgluGetCameraContext(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void isysInitGroup(void *);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void isysRequestDeleteObj(void *);
extern void isysDeleteGroupAllObj(void *);
extern char *GetLayoutClass(void *);
extern void *SearchLayoutObjDefByName(void *, char *);
extern void *initLayoutObj(char *, void *, void *, void *);
extern void *initLayoutObjVU0Secure(char *, void *, void *, void *);
extern int SetLayoutObjAccessSwitch(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void CopyGeometryPointer(ClothFix *, int, int, int);
extern void GetGeometryPointerPosition(Vec4 *, ClothFix *);
extern void SetGeometryPointerChainPos(void *, void *, int, float);
extern float GetDistanceSquare(float *, float *);
extern float GetArbitraryDirectionInverseMatrix(float *, float *, float *, float *);
extern void GetQuaternionByAxisDirZY(void *, Vec4 *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, Vec4 *);
extern void clothmath_doubleTensionMove(Vec4 *p, Vec4 *q, Vec4 *anchor, float maxSq, float k, float lim);
extern MeshClass *GetMeshClass(void *);
extern void *meshCreate(void *, int, int, int, int);
extern void meshDisp(void *);
extern void meshFlip(void *);
extern void meshObjectFree(void *);
extern int modelGetDlLayerIndex(void *, int, int);
extern void modelSetSurface(void *, int, int);
extern void transMicroCode(int);
extern void DebugDispCollisionFinder(void *, int, int);
extern int glBegin(int); /* int: matches the register choice for func_000BCA98's loop bounds. */
extern void glEnd(void);
extern void glEnable(int);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glLoadMatrixf(void *);
extern void glVertex3fv(void *);

static inline void skin(Vec4 *out, SkinList *l, char *mats)
{
    int n = l->n;
    SkinWeight *w = l->w;

    __asm__ __volatile__("lqc2 vf13, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf13x\n"
                         "vmadday.xyzw ACC, vf15, vf13y\n"
                         "vmaddaz.xyzw ACC, vf16, vf13z\n"
                         "vmaddw.xyzw vf18, vf17, vf13w\n"
                         : : "r"(&w->pt), "r"(mats + w->mat * 64));
    if (n != 1) {
        n--;
        w++;
        while (n--) {
            __asm__ __volatile__("lqc2 vf13, 0x0(%0)\n"
                                 "lqc2 vf14, 0x0(%1)\n"
                                 "lqc2 vf15, 0x10(%1)\n"
                                 "lqc2 vf16, 0x20(%1)\n"
                                 "lqc2 vf17, 0x30(%1)\n"
                             "vmulax.xyzw ACC, vf14, vf13x\n"
                             "vmadday.xyzw ACC, vf15, vf13y\n"
                             "vmaddaz.xyzw ACC, vf16, vf13z\n"
                             "vmaddw.xyzw vf13, vf17, vf13w\n"
                             "vadd.xyzw vf18, vf18, vf13\n"
                                 : : "r"(&w->pt), "r"(mats + w->mat * 64));
            w++;
        }
    }
    __asm__ __volatile__("sqc2 vf18, 0x0(%0)" : : "r"(out) : "memory");
}

static inline void stepPoints(Vec4 *o, Vec4 *p, Vec4 *v, int n)
{
    while (n--) {
        __asm__ __volatile__("lqc2 vf10, 0x0(%0)\n"
                                 "lqc2 vf20, 0x0(%1)\n"
                             "vaddx.y vf10, vf10, vf3x\n"
                             "vadd.xyz vf10, vf10, vf2\n"
                             "vrnext.x vf11, R\n"
                             "vrnext.y vf11, R\n"
                             "vrnext.z vf11, R\n"
                             "vsubw.xyz vf11, vf11, vf0w\n"
                             "vadd.xyz vf11, vf11, vf11\n"
                             "vsubw.xyz vf11, vf11, vf0w\n"
                             "vmulx.xyz vf11, vf11, vf5x\n"
                             "vadd.xyz vf10, vf10, vf11\n"
                             "vmulx.xyz vf12, vf10, vf4x\n"
                             "vadd.xyz vf20, vf20, vf12\n"
                                 "sqc2 vf10, 0x0(%0)\n"
                                 "sqc2 vf20, 0x0(%2)\n"
                                 : : "r"(v), "r"(p), "r"(o) : "memory");
        o++;
        p++;
        v++;
    }
}

static inline void spread(Vec4 *o, int n)
{
    o++;
    n--;
    while (n--) {
            __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                             "vmulx.xyz vf22, vf22, vf4x\n"
                             "vadd.xyz vf20, vf20, vf22\n"
                                 "sqc2 vf20, 0x0(%0)\n"
                                 : : "r"(o) : "memory");
        o++;
    }
}

static void func_000BBE58(Cloth *cloth, char *lc, int mode, float t0, float t1)
{
    ClothDef *h = cloth->def;
    int count = h->count;
    int n = h->n;
    float d = 1.0f - h->drag;
    float vel;
    float wind;
    float grav;
    float jitter;
    float stiff;
    char *ctx;

    if (mode == 0)
        vel = d * 0.5f * t0;
    else
        vel = d * t0;
    ctx = *(char **)(lc + 0x19C);
    wind = h->wind;
    jitter = *(float *)(ctx + 0x84) * wind * 0.3f;
    if (mode != 0)
        grav = t0 * -14.699999f * h->gravity;
    else
        grav = 0.0f;
    __asm__ __volatile__("lqc2 vf2, 0x0(%0)\n"
                         "qmtc2.ni %1, vf3\n"
                         "qmtc2.ni %2, vf4\n"
                         "qmtc2.ni %3, vf5\n"
                         "qmtc2.ni %4, vf6\n"
                         "vmulx.xyz vf2, vf2, vf6x\n"
                         : : "r"(ctx + 0x70), "r"(grav), "r"(vel), "r"(jitter), "r"(wind));
    {
        ClothStrand *s = cloth->strands;
        int c = count;

        while (c--) {
            stepPoints(s->pts, s->old, s->vel, n);
            s++;
        }
    }
    t0 *= 26.999999f;
    stiff = h->stiffness;
    if (mode != 0)
        grav = h->damping * t0;
    else
        grav = h->damping * 0.5f * t0;
    __asm__ __volatile__("qmtc2.ni %0, vf3\n"
                         "qmtc2.ni %1, vf4\n"
                         : : "r"(stiff), "r"(grav));
    {
        ClothStrand *s = cloth->strands;
        ClothAnchor *a = (ClothAnchor *)h->param;
        int c = count;
        Vec4 root;

        while (c--) {
            Vec4 *o = s->pts;

            skin(&root, &a->root, *(char **)(lc + 0x15C));
            skin(o, &a->anchor, *(char **)(lc + 0x15C));
        __asm__ __volatile__("lqc2 vf20, 0x0(%0)\n"
                             "lqc2 vf21, 0x0(%1)\n"
                             "vsub.xyzw vf22, vf20, vf21\n"
                             "vmulx.xyz vf22, vf22, vf3x\n"
                             : : "r"(&root), "r"(o));
            spread(s->pts, n);
            a++;
            s++;
        }
    }
}

static inline float subRsqrt(Vec4 *out, Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf8, vf5, vf6\n"
                         "vmul.xyz vf7, vf8, vf8\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vrsqrt Q, vf0w, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b), "r"(out) : "$2", "memory");
    return r;
}

static inline void scaleAdd(Vec4 *out, Vec4 *base, Vec4 *dir, float k)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "vadd.xyz vf7, vf7, vf5\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(base), "r"(dir), "f"(k), "r"(out) : "$8", "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dot3(Vec4 *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline void scaleXYZW(Vec4 *out, Vec4 *src, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(src), "r"(k) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a) : "memory");
}

static inline float sqrtF(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void limitLen(Vec4 *out, Vec4 *base, float len, float lim)
{
    Vec4 g;
    float r = subRsqrt(&g, out, base);
    if (r < lim) {
        scaleAdd(out, base, &g, len * r);
    }
}

/* out is listed twice in scaleAdd's asm, and tp is taken before subRsqrt: together they put
 * &tmp in a3 and &d in t1 and set them up in the Original's order. */
static void func_000BC1B8(Cloth *cloth, void *work)
{
    ClothDef *h = cloth->def;
    ClothStrand *s = cloth->strands;
    float len = h->param[1];
    float lim = h->param[2];
    float len2 = len * len;
    int n = h->count;

    while (n-- != 0) {
        Vec4 *p = s->pts;
        int j;
        for (j = 1; j < h->n; j++) {
            Vec4 tmp;
            Vec4 d;
            Vec4 *next = p + 1;
            Vec4 *tp = &tmp;
            float r = subRsqrt(&d, next, p);
            if (r < lim) {
                scaleAdd(tp, p, &d, len * r);
            } else {
                tmp.q = next->q;
            }
            if (j < h->n - 1) {
                Vec4 e;
                float l2;
                subXYZ(&e, p + 2, &tmp);
                l2 = dot3(&e);
                if (len2 < l2) {
                    Vec4 f;
                    float l = sqrtF(l2);
                    float k = 1.0f - (l - len) / l;
                    scaleXYZW(&f, &e, 1.0f - k * k);
                    addXYZ(&tmp, &f);
                    limitLen(&tmp, p, len, lim);
                }
            }
            p[1].q = tmp.q;
            p = next;
        }
        s++;
    }
}

/* Takes the velocities from the move, then turns a chain's layout objects along its segments. */
static inline void scaleXYZ(Vec4 *out, Vec4 *src, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(src), "r"(k) : "memory");
}

static inline float length(Vec4 *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline void normalize(Vec4 *a)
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
                         : : "r"(a), "r"(a) : "memory");
}

static void func_000BC3B0(Cloth *cloth, void *work, float t0, float t1)
{
    ClothDef *h = cloth->def;
    ClothStrand *s = cloth->strands;
    int n = h->count;
    int m = h->n;

    while (n-- != 0) {
        Vec4 *a = s->pts;
        Vec4 *b = s->old;
        Vec4 *dst = s->vel;
        int k = m;
        while (k-- != 0) {
            Vec4 tmp;
            subXYZ(&tmp, a, b);
            scaleXYZ(dst, &tmp, t1);
            dst->f[3] = 0.0f;
            a++;
            b++;
            dst++;
        }
        s++;
    }
    switch (h->type) {
    case 0:
        break;
    case 1: {
        Vec4 *p = cloth->strands->pts;
        int first = cloth->fix.fixed;
        int last = 0;
        int *node;
        for (node = isysGroupForFirst(cloth->group, 0); node != 0; node = isysGroupForNext(node, 0)) {
            Vec4 d;
            Vec4 *next = p + 1;
            char *lc;
            last = *node;
            lc = GetLayoutClass((void *)last);
            subXYZ(&d, p, next);
            if (first) {
                float l = length(&d);
                first = 0;
                *(float *)(lc + 0x98) = l / h->param[1];
            }
            normalize(&d);
            GetQuaternionByAxisDirZY(*(void **)(lc + 0x13C), &d, ZUnitVector);
            (*(Vec4 **)(lc + 0x134))->q = p->q;
            p = next;
            UpdateLayoutClassSimpleGeometry(lc, 0.0f);
        }
        if (last)
            isysGroupForExit(last, 0);
        break;
    }
    }
}

/* In case 1, one q variable serves as the loops' first argument and as the s->pts reload,
 * which keeps those loads in $a0; m pinned to $a0 fixes case 0's rotation, and case 0's
 * locals are declared len, s, lim, m, n for the Original's load order. */

static void func_000BC5C8(Cloth *cloth, void *work, int unused)
{
    ClothDef *h = cloth->def;

    switch (h->type) {
    case 0:
    default: {
        float len = h->param[1];
        ClothStrand *s = cloth->strands;
        float lim = h->param[2];
        register int m asm("$4") = h->n - 1;
        int n = h->count;

        while (n--) {
            Vec4 *p = s->pts;
            int j = m;
            while (j--) {
                limitLen(p + 1, p, len, lim);
                p++;
            }
            s++;
        }
        break;
    }
    case 1: {
        ClothFix *geo = &cloth->fix;
        if (geo->fixed != 0) {
            int n = h->n;
            ClothStrand *s = cloth->strands;
            float len = h->param[1];
            float lim = h->param[2];
            float len2;
            Vec4 *p;
            int j;
            int m;
            Vec4 *q;

            {
                int k = n - 1;
                GetGeometryPointerPosition(&s->pts[k], geo);
            }
            len2 = len * len;
            q = s->pts;
            p = q + 1;
            m = n - 2;
            j = m;
            while (j--) {
                q = p;
                p++;
                clothmath_doubleTensionMove(q, p, q - 1, len2, len, lim);
            }
            q = s->pts;
            p = q + m;
            j = m;
            while (j--) {
                q = p;
                p--;
                clothmath_doubleTensionMove(q, p, q + 1, len2, len, lim);
            }
        } else {
            func_000BC1B8(cloth, work);
        }
        break;
    }
    }
}

static inline void swapBuffers(Cloth *cloth)
{
    ClothStrand *s = cloth->strands;
    int n = cloth->def->count;

    cloth->flip = (cloth->flip + 1) & 1;
    if (cloth->flip) {
        while (n--) {
            s->pts = s->buf[1];
            s->old = s->buf[0];
            s++;
        }
    } else {
        while (n--) {
            s->pts = s->buf[0];
            s->old = s->buf[1];
            s++;
        }
    }
}

static inline void step(Cloth *cloth, char *lc, int f, float t0, float t1)
{
    swapBuffers(cloth);
    func_000BBE58(cloth, lc, f, t0, t1);
    func_000BC5C8(cloth, lc, 0);
    func_000BC3B0(cloth, lc, t0, t1);
}

/* Steps every cloth of a layout object, or hands off to the work's override. */
int GetClothDynamics(void *obj, float t0, float t1, int mode, void *arg)
{
    char *lc = GetLayoutClass(obj);
    ClothWork *r;
    Cloth *c;
    int n;

    do {
        if (*(int *)(lc + 0x180) == 0)
            return 0;
        r = *(ClothWork **)(lc + 0x178);
    } while (0);
    if (r->override != 0) {
        r->override(obj, t0, t1, mode, arg);
        return 1;
    }
    n = r->count;
    c = r->cloths;
    if (mode == 2) {
        while (n-- != 0) {
            int f = r->check(c, arg) != 0;
            if (t0 != 0.0f)
                step(c, lc, f, t0, t1);
            c++;
        }
    } else {
        while (n-- != 0) {
            if (t0 != 0.0f)
                step(c, lc, mode, t0, t1);
            c++;
        }
    }
    return 1;
}

static void func_000BCA98(Cloth *cloth)
{
    ClothDef *h = cloth->def;
    ClothStrand *s = cloth->strands;
    int i;
    int j;

    DebugDispCollisionFinder(&cloth->finder, 0, 0);
    glEnable(3);
    glEnable(7);
    glLoadMatrixf(UnitMatrix);
    iosDlPushLayer(0x17);
    glBegin(8);
    glBlendFunc(5, 1);
    glEnd();
    glColor4f(0.0f, 0.19999999f, 0.19999999f, 1.0f);
    for (i = 0; i < h->count - 1; i++) {
        glBegin(5);
        for (j = 0; j < h->n; j++) {
            glVertex3fv(&s[i].pts[j]);
            glVertex3fv(&s[i + 1].pts[j]);
        }
        glEnd();
    }
    glColor4f(0.5f, 0.5f, 0.5f, 1.0f);
    for (i = 0; i < h->count; i++) {
        glBegin(2);
        for (j = 0; j < h->n; j++) {
            glVertex3fv(&s[i].pts[j]);
        }
        glEnd();
    }
    for (j = 0; j < h->n; j++) {
        glBegin(2);
        for (i = 0; i < h->count; i++) {
            glVertex3fv(&s[i].pts[j]);
        }
        glEnd();
    }
    iosDlPopLayer();
}

/* Computes the points' normals from their neighbours, writes the mesh and draws it on the model's layer. */
static inline void normalizeTo(void *dst, Vec4 *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static void func_000BCCE8(Cloth *c)
{
    ClothDef *h = c->def;
    ClothStrand *s = c->strands;
    char *lc = c->layout;
    int i;
    int j;

    if (h->type != 0)
        return;
    for (i = 0; i < h->count; i++) {
        for (j = 0; j < h->n; j++) {
            __asm__ __volatile__("lqc2 vf2, 0x0(%0)" : : "r"(&s[i].pts[j]));
            if (i != 0)
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf10, vf2, vf3\n"
                                     : : "r"(&s[i - 1].pts[j]));
            else
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf10, vf3, vf2\n"
                                     : : "r"(&s[i + 1].pts[j]));
            if (j != 0)
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf11, vf2, vf3\n"
                                     : : "r"(&s[i].pts[j - 1]));
            else
                __asm__ __volatile__("lqc2 vf3, 0x0(%0)\n"
                                     "vsub.xyz vf11, vf3, vf2\n"
                                     : : "r"(&s[i].pts[j + 1]));
            __asm__ __volatile__("vopmula.xyz ACC, vf10, vf11\n"
                                 "vopmsub.xyz vf7, vf11, vf10\n"
                                 "vsub.w vf7, vf7, vf7\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(&s[i].nrm[j]) : "memory");
        }
    }
    for (i = 0; i < h->count; i++) {
        for (j = 0; j < h->n; j++) {
            VERT(GetMeshClass(c->mesh)->cur, i, j)->pos = s[i].pts[j].q;
            normalizeTo(&VERT(GetMeshClass(c->mesh)->cur, i, j)->nrm, &s[i].nrm[j]);
        }
    }
    {
        char **m = *(char ***)(lc + 0x144);

        iosDlPushLayer(modelGetDlLayerIndex(*(void **)(m[0] + 0x20), h->surface,
                                            0.0f < *(float *)(m[3] + 0xDC)));
    }
    transMicroCode(0);
    modelSetSurface(*(void **)(**(char ***)(lc + 0x144) + 0x20), h->surface, 0);
    transMicroCode(10);
    iosCopyMatrix(GetMeshClass(c->mesh)->buf[GetMeshClass(c->mesh)->cur] + 0x40, iosgluGetCameraContext() + 0x1A0);
    meshDisp(c->mesh);
    meshFlip(c->mesh);
    iosDlPopLayer();
}

/* Sets up one cloth: its mesh, its strands' point arrays and one simulation step. Returns 1 for a chain without a
 * sub type. */
static inline void swapPoints(Cloth *c, ClothDef *h)
{
    ClothStrand *s;
    int i;

    c->flip = 0;
    s = c->strands;
    i = h->count;
    c->flip = 1;
    while (i-- != 0) {
        s->pts = s->buf[1];
        s->old = s->buf[0];
        s++;
    }
}

static inline void spreadFirst(Cloth *c)
{
    ClothDef *h = c->def;
    ClothStrand *s = c->strands;
    int i = h->count;

    while (i-- != 0) {
        Vec4 *p = s->pts;
        int j;

        Vec4 *q = p;

        for (j = 1; j < h->n; j++) {
            q[1].q = p->q;
            q++;
        }
        s++;
    }
}

static int func_000BD050(Cloth *c, void *heap, ClothDef *h, void *obj)
{
    char *lc = GetLayoutClass(obj);
    int ret;
    int k;
    int i;
    int j;
    int n;
    Vec4 *p;

    isysInitGroup(c->group);
    ret = 0;
    c->skipDraw = 1;
    c->access = 1;
    c->def = h;
    c->layout = lc;
    c->mesh = 0;
    switch (h->type) {
    case 0:
    default:
        c->mesh = meshCreate(rootPtn, h->count, h->n, 1, 1);
        for (k = 0; k < 2; k++) {
            for (i = 0; i < h->count; i++) {
                for (j = 0; j < h->n; j++) {
                    unsigned char *col = ((ClothDefStrand *)h->param)[i].col[j];

                    VERT(k, i, j)->u = ((ClothDefStrand *)h->param)[i].uv[j][0];
                    VERT(k, i, j)->v = ((ClothDefStrand *)h->param)[i].uv[j][1];
                    VERT(k, i, j)->one = 1.0f;
                    VERT(k, i, j)->zero = 0;
                    VERT(k, i, j)->r = col[0];
                    VERT(k, i, j)->g = col[1];
                    VERT(k, i, j)->b = col[2];
                    VERT(k, i, j)->a = col[3];
                }
            }
        }
        break;
    case 1:
        ret = h->sub == 0;
        c->fix.fixed = 0;
        break;
    }
    n = h->count * h->n;
    p = iosMallocAlign(heap, n * 64 + h->count * 24, 0x10);
    c->strands = (ClothStrand *)(p + n * 4);
    {
        int i;
        int j;

        for (i = 0; i < h->count; i++) {
            c->strands[i].buf[0] = p;
            p += h->n;
            c->strands[i].buf[1] = p;
            p += h->n;
            c->strands[i].vel = p;
            p += h->n;
            c->strands[i].nrm = p;
            p += h->n;
            for (j = 0; j < h->n; j++) {
                c->strands[i].vel[j].q = ZeroVector.q;
                c->strands[i].nrm[j].q = ZeroVector.q;
            }
        }
    }
    swapPoints(c, h);
    func_000BBE58(c, lc, 1, 0.0f, 0.0f);
    spreadFirst(c);
    c->finder = InitialCollisionFinder;
    return ret;
}

static inline void initParam(InitParam *p, int type)
{
    p->v[7] = (char *)type;
    p->v[0] = 0;
    p->v[1] = 0;
    p->v[2] = 0;
    p->v[3] = 0;
    p->v[8] = 0;
    p->v[4] = 0;
    p->v[5] = 0;
    p->v[6] = 0;
    p->v[9] = 0;
    p->v[10] = 0;
    p->v[11] = 0;
    p->v[12] = 0;
    p->v[13] = 0;
    p->v[14] = 0;
}

void CreateClothChildLayoutObj(void *obj, char *res, int secure)
{
    char *lc = GetLayoutClass(obj);
    ClothDef *c = *(ClothDef **)(lc + 0x180);
    ClothDef *p;
    char *grp;
    int count;
    int i;
    void *def;
    InitParam param;

    if (c == 0)
        return;
    p = c;
    count = 0;
    for (; p->type >= 0; p++)
        count++;
    grp = (char *)(*(ClothWork **)(lc + 0x178))->cloths;
    for (i = 0; i < count; i++, c++, grp += 0x90) {
        if (c->type == 1) {
            initParam(&param, c->type);
            def = SearchLayoutObjDefByName(res + 0xC, c->name);
            if (def != 0) {
                int n = c->n - 1;
                if (secure) {
                    while (n--)
                        isysAddGroupWithLinkParam(initLayoutObjVU0Secure(c->name, rootPtn, def, &param), grp + 8, 0, 0);
                } else {
                    while (n--)
                        isysAddGroupWithLinkParam(initLayoutObj(c->name, rootPtn, def, &param), grp + 8, 0, 0);
                }
            }
        }
    }
}

ClothWork *InitClothWork(void *heap, void *obj, int *init)
{
    int n = 0;
    char *cls = GetLayoutClass(obj);
    ClothDef *d = *(ClothDef **)(cls + 0x180);
    ClothDef *e = d;
    ClothWork *cw;
    Cloth *w;
    int i;

    while (e->type >= 0) {
        e++;
        n++;
    }
    cw = iosMallocAlign(heap, sizeof(ClothWork), 4);
    w = iosMallocAlign(heap, n * sizeof(Cloth), 0x10);
    cw->count = n;
    cw->cloths = w;
    cw->hasChain = 0;
    cw->access = 1;
    cw->systemAccess = 1;
    *(ClothWork **)(cls + 0x178) = cw;
    for (i = 0; i < n; i++) {
        cw->hasChain |= func_000BD050(w, heap, d, obj);
        w++;
        d++;
    }
    if (init[4])
        ((void (*)(void *))init[4])(obj);
    cw->override = (void *)init[5];
    cw->xC = init[6];
    cw->check = (void *)init[7];
    return cw;
}

int CheckClothChainDetect(void *point, void *obj, float *pos, float r)
{
    ClothWork *h;
    Cloth *c;
    int n;
    int i;

    h = *(ClothWork **)(GetLayoutClass(obj) + 0x178);
    n = h->count;
    c = h->cloths;
    for (i = 0; i < n; i++, c++) {
        ClothDef *s = c->def;
        float *p;
        register float len __asm__("$f26");
        register float bestT __asm__("$f21");
        register float bestD __asm__("$f20");
        int best;
        int j;
        register float half __asm__("$f23");
        float lim;

        if (s->type != 1)
            continue;
        best = -1;
        j = 0;
        p = (float *)c->strands->pts;
        len = s->param[1];
        bestT = 0.0f;
        bestD = bestT;
        if (s->n > 0) {
        half = 0.5f;
        { float t = len * half + r; lim = t * t; }
        do {
            float *q = p + 4;
            Vec4 mid;
            Matrix m;
            Matrix m2;
            Vec4 l;
            float seg;
            float z;
            float d;

            __asm__ __volatile__("mfc1 $8, %0\n"
                                 "qmtc2.ni $8, vf7\n"
                                 "lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsubx.w vf8, vf0, vf7x\n"
                                 "vmulax.xyz ACC, vf5, vf7x\n"
                                 "vmaddw.xyz vf5, vf6, vf8w\n"
                                 "sqc2 vf5, 0x0(%3)\n"
                                 : : "f"(half), "r"(p), "r"(q), "r"(mid.f) : "$8", "memory");
            if (!(GetDistanceSquare(pos, mid.f) < lim))
                continue;
            seg = GetArbitraryDirectionInverseMatrix(m.f, m2.f, p, q);
            if (seg < 0.0f)
                continue;
            __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                                 "lqc2 vf14, 0x0(%2)\n"
                                 "lqc2 vf15, 0x10(%2)\n"
                                 "lqc2 vf16, 0x20(%2)\n"
                                 "lqc2 vf17, 0x30(%2)\n"
                                 "vmulax.xyzw ACC, vf14, vf8x\n"
                                 "vmadday.xyzw ACC, vf15, vf8y\n"
                                 "vmaddaz.xyzw ACC, vf16, vf8z\n"
                                 "vmaddw.xyzw vf10, vf17, vf8w\n"
                                 "sqc2 vf10, 0x0(%0)\n"
                                 : : "r"(l.f), "r"(pos), "r"(m.f) : "memory");
            z = l.f[2];
            if (z < -r)
                continue;
            if (seg + r < z)
                continue;
            if (r * r < l.f[0] * l.f[0] + l.f[1] * l.f[1])
                continue;
            if (!(z < 0.0f) && !(seg < z)) {
                best = j;
                bestT = z;
                break;
            }
            if (best < 0) {
                best = j;
                if (z < 0.0f) {
                    bestD = -z;
                    bestT = z;
                } else if (seg < z) {
                    bestD = z - seg;
                    bestT = z;
                }
            } else {
                if (z < 0.0f)
                    d = -z;
                else if (seg < z)
                    d = z - seg;
                else
                    continue;
                if (d < bestD) {
                    bestD = d;
                    bestT = z;
                    best = j;
                }
            }
        } while (p += 4, ++j < s->n);
        }
        if (best >= 0) {
            SetGeometryPointerChainPos(point, obj, i, bestT + best * len);
            return 1;
        }
    }
    return 0;
}

static inline void calcClothFrame(ClothFrame *f, ClothDef *def, int vertex, float time)
{
    int last;
    float interval = ((ClothInterval *)def->param)[vertex].interval;

    time = time < 0.0f ? 0.0f : time;

    f->frame = time / interval;
    f->next = f->frame + 1;
    last = def->n - 1;
    if (last < f->frame || last < f->next) {
        f->next = last;
        f->frame = last;
        f->rate = 0.0f;
    } else {
        f->rate = (time - f->frame * interval) / interval;
    }
}

static inline void subNormalize(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(out) : "memory");
}

static inline void localDirY(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void scaleDir(Vec4 *out, Vec4 *a, float factor)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0(%0)\n"
                         : : "r"(out), "r"(a), "r"(factor) : "memory");
}

static inline void mulQuat(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

void GetClothQuaternion(Vec4 *out, void *obj, int cloth, int vertex, float time)
{
    ClothFrame f;
    Vec4 dir[1];
    Vec4 up[1];
    s128 rot; /* A scalar, so its address is rebuilt for each use. */
    char *lc = GetLayoutClass(obj);
    Cloth *entry = &(*(ClothWork **)(lc + 0x178))->cloths[cloth];
    ClothDef *def = entry->def;
    ClothStrand *track;
    Vec4 *positions;
    Vec4 *q;

    calcClothFrame(&f, def, vertex, time);
    track = entry->strands;
    track += vertex;
    positions = track->pts;
    subNormalize(dir, &positions[f.next], &positions[f.frame]);
    localDirY(up, *(Vec4 **)(lc + 0x13C));
    scaleDir(up, up, -1.0f);
    GetQuaternionByAxisDirZY(out, dir, up);
    q = *(Vec4 **)(lc + 0x13C);
    SetQuaternionByAxisRotateVWithNoRegularize((Vec4 *)&rot, 0x4000, &XUnitVector);
    mulQuat(out, q, (Vec4 *)&rot);
}

int GetClothWorkSize(ClothDef *def)
{
    int n = 0;
    ClothDef *p = def;
    int size;
    int i;

    while (p->type >= 0) {
        p++;
        n++;
    }
    size = n * 0xC3 + 0x4B;
    for (i = 0; i < n; i++) {
        size = size + (def->count * 24 + def->count * def->n * 64) + 0x33;
        def++;
    }
    return size;
}

/* The prints are compiled out of the Original; the loops are still there. */
void DebugDumpClothResources(ClothDef *res)
{
    int i, j;

    for (; res->type >= 0; res++) {
        for (i = 0; i < res->count; i++) {
            for (j = 0; j < ((ClothAnchor *)res->param)[i].anchor.n; j++) {
            }
            for (j = 0; j < ((ClothAnchor *)res->param)[i].root.n; j++) {
            }
            if (res->surface >= 0) {
                for (j = 0; j < res->n; j++) {
                }
            }
        }
    }
}

int DispCloth(ClothWork *work)
{
    Cloth *p = work->cloths;
    int n = work->count;
    int i;

    for (i = 0; i < n; i++) {
        if (p->skipDraw == 0)
            func_000BCCE8(p);
        else
            p->skipDraw = 0;
        p++;
    }
    return 1;
}

int DebugDispCloth(ClothWork *work)
{
    Cloth *p = work->cloths;
    int n = work->count;
    int i;

    for (i = 0; i < n; i++) {
        func_000BCA98(p);
        p++;
    }
    return 1;
}

void FlushClothWork(void *obj)
{
    int n = 0;
    char *cls = GetLayoutClass(obj);
    ClothDef *d = *(ClothDef **)(cls + 0x180);
    Cloth *w = (*(ClothWork **)(cls + 0x178))->cloths;
    ClothDef *e = d;
    int i;

    while (e->type >= 0) {
        e++;
        n++;
    }
    for (i = 0; i < n; i++) {
        switch (d->type) {
        case 0:
        default:
            meshObjectFree(w->mesh);
            break;
        case 1: {
            int *node;
            int last = 0;
            for (node = isysGroupForFirst(w->group, 0); node != 0; node = isysGroupForNext(node, 0)) {
                last = *node;
                isysRequestDeleteObj((void *)last);
            }
            if (last != 0)
                isysGroupForExit(last, 0);
            isysDeleteGroupAllObj(w->group);
            break;
        }
        }
        d++;
        w++;
    }
}

static inline void applyClothSwitch(ClothWork *work, int enabled)
{
    int remaining;
    int systemFlag;
    Cloth *instance;
    work->access = enabled;
    remaining = work->count;
    instance = work->cloths;
    systemFlag = work->systemAccess;
    for (; --remaining != -1; instance++) {
        int active = 0;
        int *node;
        int last;
        if (enabled)
            active = instance->access ? systemFlag != 0 : 0;
        node = isysGroupForFirst(instance->group, 0);
        last = 0;
        for (; node; node = isysGroupForNext(node, 0)) {
            last = *node;
            SetLayoutObjAccessSwitch((void *)last, active);
        }
        if (last)
            isysGroupForExit(last, 0);
    }
}

void SetClothAccessSwitch(ClothWork *work, int enabled)
{
    applyClothSwitch(work, enabled);
}

void SetClothAccessSwitch_SystemSetting(ClothWork *work, int enabled)
{
    work->systemAccess = enabled;
    applyClothSwitch(work, work->access);
}

static inline void applyClothDisplay(Cloth *instance, int active)
{
    int last = 0;
    int *node = isysGroupForFirst(instance->group, 0);
    for (; node; node = isysGroupForNext(node, 0)) {
        last = *node;
        SetLayoutObjAccessSwitch((void *)last, active);
    }
    if (last)
        isysGroupForExit(last, 0);
}

void SetClothWorkDispFlag(ClothWork *work, int index, int enabled)
{
    Cloth *instance = &work->cloths[index];
    int active = 0;
    instance->access = enabled;
    if (work->access)
        active = enabled != 0;
    applyClothDisplay(instance, active);
}

static inline void lerpVec(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 $8, %0\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         ".set reorder\n"
                         : : "f"(t), "r"(a), "r"(b), "r"(out) : "memory", "$8");
}

void GetClothPosition(Vec4 *out, void *obj, int cloth, int vertex, float time)
{
    ClothFrame f;
    Cloth *entry = &(*(ClothWork **)(GetLayoutClass(obj) + 0x178))->cloths[cloth];
    ClothDef *def = entry->def;
    ClothStrand *track;
    Vec4 *positions;
    Vec4 *cur;

    calcClothFrame(&f, def, vertex, time);
    track = entry->strands;
    track += vertex;
    positions = track->pts;
    cur = &positions[f.frame];
    if (f.rate == 0.0f) {
        out->q = cur->q;
    } else {
        lerpVec(out, &positions[f.next], cur, f.rate);
    }
    out->f[3] = 1.0f;
}

signed char CheckClothChainExist(ClothWork *work)
{
    return (signed char)work->hasChain;
}

static inline void zeroVector(Vec4 *v)
{
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(v) : "memory");
}

void ResetClothDynamics(void *obj)
{
    char *layout = GetLayoutClass(obj);
    if (*(int *)(layout + 0x180)) {
        ClothWork *work = *(ClothWork **)(layout + 0x178);
        int count = work->count;
        Cloth *instance = work->cloths;
        if (count > 0) {
            int remaining = count;
            do {
                ClothDef *definition = instance->def;
                ClothStrand *chain = instance->strands;
                int i;
                for (i = 0; i < definition->count; i++) {
                    Vec4 *v = chain->vel;
                    int j;
                    for (j = 0; j < definition->n; j++) {
                        zeroVector(v);
                        v++;
                    }
                    chain++;
                }
                instance++;
            } while (--remaining);
        }
    }
}

void SetClothSingleFixedChainLeafFixGeometryPointer(Cloth *cloth, int a, int b, int c)
{
    ClothFix *fix = &cloth->fix;

    fix->fixed = 1;
    CopyGeometryPointer(fix, a, b, c);
    fix->nodeOffset = 0;
}

void SetClothSingleFixedChainLeafFixNodeOffset(Cloth *cloth, signed char offset)
{
    cloth->fix.nodeOffset = offset;
}

int getClothDynamics(Cloth *cloth, void *work, int flag, ClothCallback callback, void *arg, float t0, float t1)
{
    if (t0 != 0.0f) {
        swapBuffers(cloth);
        func_000BBE58(cloth, work, flag, t0, t1);
        if (callback)
            callback(cloth, work, arg);
        else
            func_000BC5C8(cloth, work, 0);
        func_000BC3B0(cloth, work, t0, t1);
    }
    return 1;
}
