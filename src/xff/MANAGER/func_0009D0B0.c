/* Clip callback for IsWaterSurfaceExistAround: for one water surface triangle near the probe, drops a ray from the
 * triangle's centre and records the triangle's height when it is the closest one found so far. The squared-distance
 * asms hardcode $2 and their own mtc1 like the Original. */
typedef int s128 __attribute__((mode(TI)));

typedef union Vec4 {
    struct {
        float x, y, z, w;
    } v;
    s128 q;
} Vec4;

typedef union {
    struct {
        float x, y, z, w;
    } v;
    long long d[2];
} Vec4s;

typedef struct {
    Vec4 org;
    Vec4 e1;
    Vec4 e2;
    float y;
} WaterTri;

typedef struct {
    int found;
    float dist;
    int pad[2];
    Vec4 pos;
    float lo, hi;
} WaterRes;

typedef struct {
    int version;
    char pad4[0x38];
    unsigned short *ids;
    short *remap;
} WaterJudge;

typedef struct {
    char pad0[0x20];
    WaterJudge *judge;
} LayoutWork;

typedef struct {
    char pad0[0x158];
    float *m158;
    char pad15C[0x164 - 0x15C];
    float *m164;
    char pad168[0x184 - 0x168];
    LayoutWork *work;
} LayoutClass;

extern LayoutClass *GetLayoutClass(void *);
extern long ClipCollisionDirectCallBackOneObj(void *, Vec4 *, Vec4 *, void *, int, int, void *, int);
extern void *GetGeometryPointerCollisionDB(void *);
extern int func_000AE060(void *);
extern int func_000AE020();
extern void *memset(void *, int, unsigned int);

static inline void applyM(float *dst, float *m, float *src)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)"
                         : : "r"(src), "r"(m), "r"(dst) : "memory");
}

static inline void vadd(Vec4 *dst, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vscale(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline float dist2(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float dist2xz(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    register float r __asm__("$f0");
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline int surfaceId(char *hit)
{
    return func_000AE060(GetGeometryPointerCollisionDB(hit));
}


/* Drops a ray from top onto obj's surfaces. Unless it meets this water within res->hi, the water at height y is
 * recorded. */
static inline void recordWater(void *obj, Vec4 *top, float y, WaterRes *res)
{
    char hit[0x50];
    Vec4 end;
    WaterJudge *judge = GetLayoutClass(obj)->work->judge;
    unsigned short *ids = judge->ids;
    float h;
    int ok;

    end.q = top->q;
    end.v.y += -1000.0f;
    h = 3.40282347e+38f;
    if (ClipCollisionDirectCallBackOneObj(hit, top, &end, obj, 0, 0, func_000AE020, 0)) {
        int id = surfaceId(hit);

        if (!(judge->version < 4 ? id == ids[0] : judge->remap[id] == ids[1]))
            goto miss;
        ok = 1;
        h = top->v.y - *(float *)(hit + 0x44);
    } else {
    miss:
        ok = 0;
    }
    if (ok == 0 || res->hi <= h) {
        res->dist = y;
        res->found = 1;
    }
}

static int func_0009D0B0(void *obj, WaterTri *tri, WaterRes *res)
{
    LayoutClass *layout = GetLayoutClass(obj);
    Vec4s p;
    Vec4s c;
    Vec4 e[3];
    Vec4 q;
    Vec4 top;
    float y;
    float r;
    float d;
    int i;

    c.v.x = 0.0f;
    c.v.y = tri->y;
    c.v.z = 0.0f;
    c.v.w = 1.0f;
    p = c;
    applyM(&p.v.x, layout->m158, &p.v.x);
    y = p.v.y;
    if (y < res->dist) {
        memset(&c, 0, sizeof(c));
        r = 0.0f;
        c.v.w = 1.0f;
        e[0].q = tri->org.q;
        vadd(&e[1], &tri->org, &tri->e1);
        vadd(&e[2], &tri->org, &tri->e2);
        for (i = 0; i < 3; i++)
            vadd((Vec4 *)&c, (Vec4 *)&c, &e[i]);
        vscale((Vec4 *)&c, 0.33333332f);
        for (i = 0; i < 3; i++) {
            d = dist2((Vec4 *)&c, &e[i]);
            if (r < d)
                r = d;
        }
        r = res->lo + fsqrt(r);
        r *= r;
        applyM(&q.v.x, layout->m164, &res->pos.v.x);
        if (dist2xz(&q, (Vec4 *)&c) <= r) {
            top.q = *(s128 *)&c;
            top.v.y = tri->y;
            applyM(&top.v.x, layout->m158, &top.v.x);
            recordWater(obj, &top, y, res);
        }
    }
    return 0;
}
