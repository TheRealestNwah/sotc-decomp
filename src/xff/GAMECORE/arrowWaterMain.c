typedef int s128 __attribute__((mode(TI)));
/* Arrow-water ripple effect: a 25-entry table of slots and the 0x80-byte ripple objects behind it.
 * Needs -fno-strict-aliasing. */
typedef struct {
    int on;
    int prev;
    int pad8;
    float t;
    int handle;
} ArrowWater;

extern ArrowWater B_0018AD70[25];
typedef struct { char pad0[0x190]; float dt; char pad194[0x9C]; char x230[4]; } GlobalVar;
extern GlobalVar gcGlobalVar;
extern int *getSpecialEffectObjWork(void *);
extern char *getEditWorkInitData(int);
extern void func_00053058(void *, void *, void *);
extern void func_00052A38(void *);
extern void func_000540D0(void *, int);
extern void func_00052D18(void *, void *);
extern void func_00053AE0(void *, void *, void *, void *, void *);

extern int B_0018AD78[];
extern char *GetLayoutClass(int);
extern float iosGetRandom(void);
extern int GetWaterSurfacePositionY(float *, float *, void *, float, float);

static inline void quatRotateVector(float *out, float *quat, float *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void addXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float randSign(float r)
{
    return (iosGetRandom() - 0.5f < 0.0f) ? -r : r;
}

typedef union { char *c; float f; } PU;
typedef union { char *c; int i; float f; } PI;
typedef struct { float x; int y; float z; int w; } __attribute__((aligned(8))) Ofs;
extern float ZUnitVector[];
extern float iosGetATan2fExact(float, float);
extern void func_00052558(void *);

static inline void setUnit(void *p)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(p) : "memory");
}

/* Places a new ripple: unit vectors at +0x50/+0x60, flags reset, offset (layout 0x70/0x74 of the owner's +0x114 data) rotated by the layout quaternion and added to its position, facing from ZUnitVector, angle via iosGetATan2fExact, then func_00052558. Loading the layout quaternion pointer through q before the first quatRotateVector gets the right temps there. The facing rotation uses a copy of the helper with vec/quat pinned to $3/$4, and the copies pq/pp of p, taken before the q+0x18 store, give the Original's scheduling of the 0x20 copy and the 0x1C store. */
static inline void quatRotateVectorP(float *out, float *quat0, float *vec0)
{
    register float *vec __asm__("$3") = vec0;
    register float *quat __asm__("$4") = quat0;

    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static void func_00054388(char *p, int i)
{
    float dir[4] __attribute__((aligned(16)));
    Ofs ofs __attribute__((aligned(16)));
    char *pq;
    char *lay = GetLayoutClass(B_0018AD78[i * 5]);
    char *q;
    char *w;
    Ofs t;
    char *pp;

    setUnit(p + 0x50);
    q = p + 0x60;
    setUnit(q);
    *(int *)(q + 0x10) = 0;
    *(int *)(q + 0x14) = 0;
    pq = pp = p;
    *(int *)(q + 0x18) = 1;
    *(int *)(p + 0x8) = 0;
    *(float *)(p + 0x10) = 1.0f;
    *(int *)(p + 0xC) = 0;
    *(int *)(p + 0x14) = 0;
    *(int *)(p + 0x18) = 0;
    w = ((PI *)p)->c;
    t.x = *(float *)(((PU *)(w + 0x114))->c + 0x70);
    t.y = 0;
    t.z = *(float *)(((PU *)(w + 0x114))->c + 0x74);
    t.w = 0;
    ofs = t;
    q = (char *)*(int *)(lay + 0x13C); quatRotateVector((float *)&ofs, (float *)q, (float *)&ofs);
    addXYZ((float *)(p + 0x40), *(float **)(lay + 0x134), (float *)&ofs);
    *(s128 *)(pq + 0x20) = *(s128 *)(p + 0x40);
    quatRotateVectorP(dir, (float *)*(int *)(lay + 0x13C), ZUnitVector);
    *(float *)(p + 0x34) = -dir[0];
    *(int *)(p + 0x38) = 0;
    *(float *)(p + 0x30) = dir[2];
    *(int *)(p + 0x3C) = 0;
    *(int *)(p + 0x18) = 0;
    *(float *)(pp + 0x1C) = iosGetATan2fExact(-dir[0], dir[2]);
    func_00052558(p);
}

static int func_00054598(char *p, int i)
{
    float pos[4] __attribute__((aligned(16)));
    float ofs[4] __attribute__((aligned(16)));
    float out[4] __attribute__((aligned(16)));
    char *lay;
    float y;
    float d;

    lay = GetLayoutClass(B_0018AD78[i * 5]);
    if (lay == 0)
        return 0;
    ofs[0] = randSign(*(float *)(*(char **)(*(char **)p + 0x114) + 0x70));
    *(int *)&ofs[1] = 0;
    ofs[2] = randSign(*(float *)(((PU *)(*(char **)p + 0x114))->c + 0x74));
    *(int *)&ofs[3] = 0;
    quatRotateVector(ofs, *(float **)(lay + 0x13C), ofs);
    addXYZ(pos, (float *)(p + 0x20), ofs);
    d = 0.1f;
    y = *(float *)(p + 0x24);
    return GetWaterSurfacePositionY(out, pos, gcGlobalVar.x230, y + d, y - d);
}

typedef struct {
    char *owner;
    char pad4[0xF0];
    int count;
    char padF8[4];
    float param[6];
    char pad114[4];
    int live;
    int x11C;
    int groups;
    char pad124[0x2C];
    int cursor;
} WaterWork;

static inline int pending(ArrowWater *e)
{
    if (e->on != 0) {
        if (e->prev == 0)
            return 1;
    }
    return 0;
}

static inline void spawnNew(WaterWork *w, char *obj)
{
    int i;

    w->live = 0;
    w->x11C = 0;
    for (i = 0; i < w->count; i++) {
        if (pending(&B_0018AD70[i]))
            func_00054388(obj + i * 0x80, i);
    }
}

static inline void ageAll(void)
{
    int i;

    for (i = 0; i < 25; i++) {
        B_0018AD70[i].prev = B_0018AD70[i].on;
        if (B_0018AD70[i].on != 0)
            B_0018AD70[i].t += gcGlobalVar.dt;
    }
}

void arrowWaterMain(char *obj)
{
    void **work = (void **)getSpecialEffectObjWork(obj);
    WaterWork *w = work[0];
    char *water = work[1];
    char *group = work[2];
    char *d = getEditWorkInitData(*(int *)(*(char **)(obj + 0x1C) + 8));
    char *p;
    int k;
    int i;
    char *g = group;

    spawnNew(w, water);
    func_00053058(obj, w, water);
    w->param[0] = *(float *)(d + 0x10);
    w->param[1] = *(float *)(d + 0x14);
    w->param[2] = *(float *)(d + 0x18);
    w->param[3] = *(float *)(d + 0x1C);
    w->param[4] = *(float *)(d + 0x20);
    w->param[5] = *(float *)(d + 0x24);
    k = w->cursor;
    for (i = 0; i < w->count; i++, k++) {
        if (k >= w->count)
            k = 0;
        if (B_0018AD70[k].on != 0 && B_0018AD70[k].handle != 0) {
            B_0018AD70[k].handle = func_00054598(water + k * 0x80, k);
            w->cursor = k + 1;
            break;
        }
    }
    for (p = water, i = 0; i < w->count; i++, p += 0x80) {
        if (B_0018AD70[i].on != 0) {
            func_00052A38(p);
            func_000540D0(p, i);
            w->live++;
        }
    }
    for (i = 0; i < w->groups; i++, g += 0x40)
        func_00052D18(&w->groups, g);
    func_00053AE0(obj, w, water, d, group);
    ageAll();
}
