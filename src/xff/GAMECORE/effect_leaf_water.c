#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "script_class.h"
#include "camera_class.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/effect_leaf_water.h"

extern s128 All1Vector;
extern float ZUnitVector[];
extern L2 RO_0017D3D0;
extern L2 RO_0017D3E0;
extern ArrowWater B_0018AD70[25];
extern int B_0018AD78[]; /* &B_0018AD70[0].layout, which has its own label */

extern void AI_GetRandomCircleOfsXZ(void *, float, float);
extern float AI_GetInterRatio(float, float, float, float, float);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern void AI_UpdateVelocity(float *, float, float);
extern ObjLayout *GetLayoutClass(int);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, void *, int);
extern char *GetScrLwsOriClass(void *);
extern int GetWaterSurfacePositionY(float *, float *, void *, float, float);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void *SCRGetFirstObj(void *);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, void *, float);
extern void UpdateLayoutClassGeometry(char *);
extern void UpdateLayoutClassPastGeometry(char *);
extern int clipByMinMaxCube(void *, void *, void *);
extern char *getEditWorkInitData(int);
extern int *getFogUnderWater(void);
extern int *getSpecialEffectObjWork(void *);
extern float iosGetATan2fExact(float, float);
extern float iosGetRandom(void);
extern void iosGetSinCosf(void *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosRotMatrixX(void *, float);
extern void iosUnitMatrix(void *);
extern CameraContext *iosgluGetCameraContext();
extern void *memset(void *, int, unsigned int);
extern void modelResetSurface(int);
extern int ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildEnvPacket(void *, float, int, void *, int, int);
#ifdef TARGET_PC
#define ptclmanBuildEnvPacket(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, int, int, int))ptclmanBuildEnvPacket)(a0, a2, a3, a4, a5)
#endif
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildVtxPacket(int, int);
extern void ptclmanEnd(void);
extern void texTransRequest(int, int, int);
extern void transMicroCode(int);

static void set_rock_falling(void *obj);
static void clear_rock_falling(void *obj);
static void update_leaf_gust(Leaf *a);
static void spawn_particles(Leaf *a);
static void move_leaf(Leaf *a);
static void update_leaf(Leaf *a);
static void update_particle(ParticleList *list, Particle *p);
static void init_effect_work(EffectWork *w, LeafObject *obj);
static void collect_motion_nodes(LeafObject *obj, EffectWork *work, Leaf *scale);
static void draw_leaves(LeafObject *obj, EffectWork *w, char *tbl, s128 *colp);
static void draw_particles(LeafObject *obj, EffectWork *w, char *a2, char *a3, char *tbl);
static void place_ripple_layout(Leaf *o, int idx);
static void start_ripple(Leaf *p, int i);
static int find_ripple_surface(Leaf *p, int i);

#define QUAT_MATRIX                                             \
    "vaddw.xyz vf12, vf0, vf0w\n"                               \
    "lqc2 vf11, 0x0(%1)\n"                                      \
    "vmr32.w vf14, vf0\n"                                       \
    "vmr32.w vf15, vf0\n"                                       \
    "vmr32.w vf16, vf0\n"                                       \
    "vopmula.xyz ACC, vf11, vf12\n"                             \
    "vmadd.xyz vf11, vf0, vf0\n"                                \
    "vmadd.xyz vf10, vf11, vf12\n"                              \
    "vmul.xyz vf13, vf11, vf10\n"                               \
    "vopmula.xyz ACC, vf11, vf10\n"                             \
    "vmaddw.xyz vf15, vf10, vf11w\n"                            \
    "vmsubw.xyz vf16, vf10, vf11w\n"                            \
    "vopmula.xyz ACC, vf13, vf12\n"                             \
    "vmadd.xyz vf17, vf13, vf12\n"                              \
    "vopmula.xyz ACC, vf15, vf12\n"                             \
    "vmadd.xyz vf15, vf0, vf0\n"                                \
    "vsub.xyz vf14, vf12, vf17\n"                               \
    "vmove.yz vf17, vf14\n"                                     \
    "vmove.y vf14, vf16\n"                                      \
    "vmove.y vf16, vf15\n"                                      \
    "vmove.y vf15, vf17\n"                                      \
    "vmove.z vf14, vf15\n"                                      \
    "vmove.z vf15, vf16\n"                                      \
    "vmove.z vf16, vf17\n"

#ifdef TARGET_PC
#define SCALE_F(src, dst, f)                                      \
    { EeReg o0 = EE_REG(src); \
        EeReg o1 = EE_REG((float)(f)); \
        EeReg o2 = EE_REG(dst); \
        EeReg r2 = {{0}}; \
        r2 = o1; \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_qmtc2(6, r2); \
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0)); \
        vu0_store(EE_ADDR(o2, 0x0), 5); }
#else
#define SCALE_F(src, dst, f)                                      \
    __asm__ __volatile__("mfc1 $2, %1\n"                        \
                         "lqc2 vf5, 0x0(%0)\n"                  \
                         "qmtc2.ni $2, vf6\n"                   \
                         "vmulx.xyzw vf5, vf5, vf6x\n"          \
                         "sqc2 vf5, 0x0(%2)\n"                  \
                         :                                      \
                         : "r"(src), "f"(f), "r"(dst)           \
                         : "$2", "memory")
#endif

typedef struct { int used; int a; int arg; int c; int d; } Arrow;

static inline float vlenBits(void *v)
{
    int bits;
    float f;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = EE_REG(v);
        vu0_load(7, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        o0 = vu0_cfc2q();
        o1 = o0;
        EE_OUT(bits, o0);
        EE_OUT(f, o1);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%2)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni %0, $vi22\n"
                         "mtc1 %0, %1\n"
                         : "=&r"(bits), "=f"(f)
                         : "r"(v)
                         : "memory");
#endif
    return f;
}

static inline float vdistBits(void *a, void *b)
{
    int bits;
    float f;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = {{0}};
        EeReg o2 = EE_REG(a);
        EeReg o3 = EE_REG(b);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        o0 = vu0_cfc2q();
        o1 = o0;
        EE_OUT(bits, o0);
        EE_OUT(f, o1);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni %0, $vi22\n"
                         "mtc1 %0, %1\n"
                         : "=&r"(bits), "=f"(f)
                         : "r"(a), "r"(b)
                         : "memory");
#endif
    return f;
}

#define SCALE(s,d,f) vu0_scale4(d, s, f)

/* The .dld handle helpers: an encoded handle resolves to an entry of the table stored before it. */
static inline int dldRef(unsigned int *h)
{
    unsigned int enc = *h;
    register unsigned int m REGPIN("$2");
    unsigned int off;
    char *t;

    ASM_BARRIER_VOLATILE("" : : "r"(enc));
    m = 0x3FFFF;
    off = enc & m;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
}

static inline char *dldResolveB(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int m;
    int off;
    char *t;
    ASM_BARRIER_VOLATILE("" : "+r"(v));
    m = 0x3FFFF;
    ASM_BARRIER_VOLATILE("" : "+r"(m));
    off = v & m;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void addTo(void *v, void *add)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(add);
        EeReg o1 = EE_REG(v);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(add), "r"(v) : "memory");
#endif
}

static inline void initLeaf(Leaf *leaf, int *w)
{
    float angle = iosGetRandom() * 6.2831853f;
    LeafGust *gust;

    leaf->angle = angle;
    iosGetSinCosf(leaf->rot.f, angle);
    vu0_clear(leaf->vel.f);
    gust = &leaf->gust;
    vu0_clear(gust->vel.f);
    gust->time = 0.0f;
    gust->age = 0.0f;
    gust->on = 1;
    leaf->moved = 0.0f;
    leaf->speed = 0.0f;
    leaf->bursts = 0;
    leaf->alpha = 1.0f;
    leaf->turnSpeed = 0.0f;
    leaf->home.q = leaf->pos.q;
    leaf->size = iosGetRandom();
    leaf->work = (EffectWork *)w[0];
    leaf->moved = iosGetRandom();
}

static inline void clearGroup(Particle *p)
{
    vu0_clear(p->pos.f);
    p->next = 0;
    p->active = 0;
    p->level = 0.0f;
    p->size = 0.0f;
    p->time = 0.0f;
    p->growSpeed = 0.0f;
}

static inline void linkGroups(ParticleList *groups, void *list)
{
    Particle *p = list;
    int i;

    groups->free = p;
    for (i = 0; i < groups->count; i++, p++) {
        clearGroup(p);
        if (i < groups->count - 1)
            p->next = p + 1;
        else
            p->next = 0;
    }
}

static inline void rotate(void *v, void *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(quat) : "memory");
#endif
}

static inline void quatPosToMatrix(void *m, void *quat, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__(QUAT_MATRIX
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(quat) : "memory");
#endif
    vu0_setTrans(m, pos);
}

static inline void clearEntry(int id)
{
    int i;

    for (i = 0; i < 25; i++) {
        if (B_0018AD70[i].layout == id) {
            B_0018AD70[i].on = 0;
            B_0018AD70[i].layout = 0;
            B_0018AD70[i].t = 0;
            B_0018AD70[i].needsPlace = 1;
            break;
        }
    }
}

static inline void quatRotateVector(float *out, float *quat, float *vec)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

/* quatRotateVector with vec and quat pinned to $3/$4. */
static inline void quatRotateVectorP(float *out, float *quat0, float *vec0)
{
    register float *vec REGPIN("$3") = vec0;
    register float *quat REGPIN("$4") = quat0;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline float randSign(float r)
{
    return (iosGetRandom() - 0.5f < 0.0f) ? -r : r;
}

static inline int isNew(int i)
{
    if (B_0018AD70[i].on != 0 && B_0018AD70[i].prev == 0)
        return 1;
    return 0;
}

void SCRRockFall(void *character)
{
    RequestCharacterMotionShiftFunc(character, &set_rock_falling);
}

void SCRRockReset(void *character)
{
    RequestCharacterMotionShiftFunc(character, &clear_rock_falling);
}

static void set_rock_falling(void *obj)
{
    ((int *)((ScriptDemoObject *)GetScrLwsOriClass(obj))->work)[4] = 1;
}

static void clear_rock_falling(void *obj)
{
    ((int *)((ScriptDemoObject *)GetScrLwsOriClass(obj))->work)[4] = 0;
}

/* Starts and ends a leaf's random horizontal gust and applies it to the position. */
static void update_leaf_gust(Leaf *a)
{
    float speed = a->work->gustSpeed;

    if (a->gust.on == 0) {
        if (a->gust.age > a->gust.time) {
            float r = iosGetRandom();

            a->gust.time = r * AI_GetInterRatioOutCut(speed, 0.0f, 1.0f, 1.0f, 0.1f);
            a->gust.age = 0.0f;
            vu0_clear(a->gust.vel.f);
            a->gust.vel.f[0] = iosGetRandom() * 2.0f - 1.0f;
            a->gust.vel.f[2] = iosGetRandom() * 2.0f - 1.0f;
            vu0_normalize3(a->gust.vel.f, a->gust.vel.f);
            vu0_scale4(a->gust.vel.f, a->gust.vel.f, speed);
            a->gust.on = 1;
        }
    } else if (a->gust.age > a->gust.time) {
        a->gust.time = 0.1f;
        a->gust.age = 0.0f;
        vu0_clear(a->gust.vel.f);
        a->gust.on = 0;
    }
    vu0_add3(a->work->force.f, a->work->force.f, a->gust.vel.f);
}

/* Particle spawner: takes particles off the emitter's free list while the camera is in range of the origin.
 * The body sits under if (p != 0) with break in the else so the null test stays at the loop top; the float zero
 * is (float)z of an int that stays 0; iosgluGetCameraContext is called without arguments. */
static void spawn_particles(Leaf *a)
{
    union { s128 q; float f[4]; } cam;
    float off[4] __attribute__((aligned(16)));
    int z = 0;
    int n;
    float f;
    ParticleList *l = (ParticleList *)&a->work->particleCount;
    Particle *p;
    float r;
    float sz;
    char *c;

    for (n = 0; (float)n < a->work->settings->emitCount; n++) {
        p = l->free;
        f = (float)z;
        if (p != 0) {
            c = (char *)iosgluGetCameraContext();
            r = a->work->settings->emitDist;
            cam.q = ((CameraContext *)c)->pos;
            if (r * r > vu0_distSq(&cam, a->pos.f)) {
                float v = AI_GetInterRatio(a->size, f, 1.0f, a->work->sizeMin, a->work->sizeMax) + f;

                l->free = p->next;
                p->active = 1;
                p->next = 0;
                p->owner = a;
                sz = a->work->settings->growSpeed;
                p->size = v;
                p->growSpeed = sz;
                if (n == 0) {
                    p->pos.q = a->pos.q;
                } else {
                    off[0] = (2.0f * iosGetRandom() - 1.0f) * a->work->settings->emitSpread;
                    off[1] = f;
                    off[2] = (2.0f * iosGetRandom() - 1.0f) * a->work->settings->emitSpread;
                    off[3] = f;
                    vu0_add3(p, a->pos.f, off);
                }
                iosGetSinCosf(p->rot.f, iosGetRandom() * 6.2831853f);
            }
        } else {
            break;
        }
    }
    if (n > 0) {
        LeafSettings *pr;

        a->bursts++;
        pr = a->work->settings;
        if (pr->emitMax <= (float)a->bursts || a->speed < pr->emitMinSpeed) {
            a->bursts = 0;
            a->moved = 0.0f;
        } else {
            a->moved = a->moved * pr->emitDecay;
        }
    }
}

/* Path-follow step: integrates the move vector and speed, clamps the distance to home and steers by
 * AI_GetSideSignalFromDirLev. The mfc1/mtc1 sit inside the asm blocks; the pins and the empty asm clobbering $3
 * put the &gcGlobalVar temp in v0 like the Original. */
static void move_leaf(Leaf *a)
{
    struct {
        Vec t0;
        Vec t1;
        Vec v;
        Vec t3;
        Vec dirA;
        Vec dirB;
    } L __attribute__((aligned(16)));
    EffectWork *p;
    float lim;
    float len;
    float d;
    float gf;
    float f3;
    float f12;
    float f4;
    float f1;
    float f0;
    float f20;

    {
        register EffectWork *o REGPIN("$2") = a->work;
        register char *src REGPIN("$3") = o->force.f;
        lim = o->maxDist;
        SCALE_F(src, &L.v, o->response);
    }
    ASM_BARRIER_VOLATILE("" ::: "$3");
    SCALE_F(&L.v, &L.t0, gcGlobalVar.animeDelta);
    vu0_add3(a->vel.f, a->vel.f, &L.t0);
    SCALE_F(a->vel.f, &L.t1, gcGlobalVar.animeDelta);
    vu0_add3(a->pos.f, a->pos.f, &L.t1);
    a->speed = vlenBits(a->vel.f);
    a->moved = a->moved + a->speed * gcGlobalVar.animeDelta;
    d = vdistBits(a->pos.f, a->home.f);
    if (lim < d) {
        vu0_sub3(&L.t3, a->pos.f, a->home.f);
        d = lim / vlenBits(&L.t3);
        SCALE_F(&L.t3, &L.t3, d);
        vu0_add3(a->pos.f, a->home.f, &L.t3);
    }
    p = a->work;
    if (p->settings->turns != 0) {
        L.dirA.q = p->force.q;
        f20 = gcGlobalVar.animeDelta;
        L.dirA.y = 0.0f;
        vu0_unit3(&L.dirA);
        vu0_normalize3(&L.dirB, a->vel.f);
        f1 = (float)AI_GetSideSignalFromDirLev(&L.dirB, &L.dirA);
        len = vlenBits(&L.v);
        {
            register EffectWork *oo REGPIN("$3") = a->work;
            LeafSettings *t = oo->settings;
            f3 = a->turnSpeed;
            f3 = f3 + (-f3 * t->damping * f20 + f1 * t->turnRate * len * f20 / (a->size + 1.0f));
            a->turnSpeed = f3;
            f12 = a->angle + f3 * f20;
            a->angle = f12;
        }
        iosGetSinCosf(a->rot.f, f12);
    }
}

/* Per-frame path follow of one leaf or ripple: weighted pull towards the waypoints, damping, random jitter,
 * then the movement step and a particle burst above the speed bound. Must share the file with
 * spawn_particles or its last bc1f comes out as bc1fl. The scale takes its float under an "r" constraint; the
 * loop's zero argument is assigned twice so it is not hoisted. */
static void update_leaf(Leaf *a)
{
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec t4;
    LeafNode *p;
    int i;
    int n;
    float len;
    float len2;
    float ratio;
    float k;
    float lim;
    float rate;
    float z;
    float inv;
    float w;
    Vec *d;

    vu0_clear(a->work->force.f);
    update_leaf_gust(a);
    n = a->work->nodeCount;
    p = a->work->nodes;
    for (i = 0; i < n; i++) {
        vu0_sub3(&t0, a->pos.f, p);
        len = vu0_length3b(&t0);
        z = 0.0f;
        z = AI_GetInterRatioOutCut(len, z, p->radius, 1.0f, z);
        w = p->force * z / len;
        d = &t1;
        SCALE(&t0, d, w);
        t1.y = 0.0f;
        vu0_add3(a->work->force.f, a->work->force.f, d);
        p++;
    }
    k = -a->work->damping;
    SCALE(a->vel.f, &t2, k);
    vu0_add3(a->work->force.f, a->work->force.f, &t2);
    rate = a->work->returnRate;
    lim = rate * 0.1f;
    vu0_dist3b(a->home.f, a->pos.f);
    vu0_sub3(&t3, a->home.f, a->pos.f);
    len2 = vu0_length3b(&t3);
    if (0.0f < len2) {
        inv = 1.0f / len2;
        SCALE(&t3, &t3, inv);
    }
    ratio = AI_GetInterRatioOutCut(len2, 0.0f, a->work->maxDist, 0.0f, rate);
    ratio = ratio * ratio;
    SCALE(&t3, &t4, ratio);
    if (iosGetRandom() < lim)
        vu0_add3(a->work->force.f, a->work->force.f, &t4);
    move_leaf(a);
    {
        LeafSettings *q = a->work->settings;
        float f4 = a->speed;

        if (q->emitInterval < a->moved * (f4 * q->emitBySpeed + 1.0f) && q->emitMinSpeed < f4)
            spawn_particles(a);
    }
    a->gust.age = a->gust.age + gcGlobalVar.animeDelta;
}

/* Ages one particle: fades its level in and out, moves it, and returns it to the free list. */
static void update_particle(ParticleList *list, Particle *p)
{
    Leaf *owner = p->owner;

    if (p->active) {
        LeafSettings *s;
        float half = 0.5f / owner->work->settings->lifeTime;
        float r = AI_GetInterRatio(owner->size, 0.0f, 1.0f, 1.0f - half, half + 1.0f);
        float t;
        float end, in, out;

        s = owner->work->settings;
        t = p->time;
        end = s->lifeTime * r;
        in = s->fadeIn * r;
        out = s->fadeOut * r;
        if (end < t) {
            vu0_clear(p);
            p->next = 0;
            p->growSpeed = 0.0f;
            p->active = 0;
            do {
                p->level = 0.0f;
                p->size = 0.0f;
            } while (0);
            p->time = 0.0f;
            p->next = list->free;
            list->free = p;
        } else {
            float start = end - out;

            if (start < t)
                p->level = AI_GetInterRatio(t, start, end, s->level, 0.0f);
            else if (in < t)
                p->level = s->level;
            else
                p->level = AI_GetInterRatio(t, 0.0f, in, 0.0f, s->level);
        }
        if (p->active) {
            AI_UpdateVelocity(&p->growSpeed, owner->work->settings->growAccel, owner->work->settings->growSpeedMax);
            p->size += p->growSpeed * gcGlobalVar.animeDelta;
        }
        p->time += gcGlobalVar.animeDelta;
    }
}

/* Fills the effect work from the object's layout data and edit data. */
static void init_effect_work(EffectWork *w, LeafObject *obj)
{
    LeafDef *p = obj->def;
    LeafRes *res = (LeafRes *)dldResolve(&p->res);
    int i;
    int r;
    LeafDef *q;
    LeafNode *sp;
    int *zp;

    r = (int)getEditWorkInitData(p->settings);
    w->nodeCount = 0;
    sp = w->nodes;
    for (i = 6; i >= 0; i--) {
        vu0_clear(sp);
        sp->force = 0.0f;
        sp->radius = 0.0f;
        sp++;
    }
    q = obj->def;
    w->leafCount = q->circle != 0 ? q->count : q->countX * q->countZ;
    w->textureCount = dldRef(&res->textures);
    w->sizeMax = 1.5f;
    w->sizeMin = 0.5f;
    w->maxDist = res->maxDist;
    w->gustSpeed = 0.1f;
    w->damping = 0.5f;
    w->response = 1.0f;
    vu0_clear(w->x130.f);
    w->settings = (LeafSettings *)r;
    zp = &w->particleCount;
    zp[0] = 0;
    zp[1] = 0;
    zp[0] = res->particleCount;
    w->nextRipple = 0;
}

/* Builds the list of up to seven visible nodes. The Original rebuilds the mask, object table address and 0.05f
 * in each iteration: the empty asm operands keep them in the loop, the volatile asm after each entry load keeps
 * it ahead of the constant that follows, and idx * 4 is pinned to $a0. */
static void collect_motion_nodes(LeafObject *obj, EffectWork *work, Leaf *scale)
{
    LeafRes *p;
    char *list;
    int count = 0;
    int n = 0;
    LeafResNode *e;
    LeafNode *out;
    char *base;
    int i;

    p = dldResolve(&obj->def->res);
    list = dldResolve(&p->nodes);
    base = work->nodes;
    if (list != 0)
        count = dldCount(&p->nodes);
    if (count > 0) {
        ASM_BARRIER("" : "+r"(n));
        ASM_BARRIER_VOLATILE("");
        out = (char *)(n * 0x20 + (unsigned int)base);
        e = list;
        for (i = count; i != 0; i--, e++) {
            char *node = dldResolveB((unsigned int *)e);
            char *objs;
            void *first;
            s128 pos[2];
            float k;
            int idx;

            idx = e->list;
            ASM_BARRIER_VOLATILE("" : "+r"(idx));
            objs = &gcGlobalVar.objGroups[0];
            ASM_BARRIER_VOLATILE("" : "+r"(objs));
            { register int a0 REGPIN("$4") = idx * 4; first = SCRGetFirstObj((char *)(a0 + (int)objs)); }

            if (first != 0 && node != 0 && n < 7) {
                GetMotionNodeQuaternionPos(&pos[1], &pos[0], first, *(void **)(node + 8), 1);
                if (e->always == 0) {
                    float sc = scale->pos.f[1];

                    k = 0.05f;
                    ASM_BARRIER_VOLATILE("" : "+f"(k) : "f"(((float *)pos)[1]));
                    if (!(((float *)pos)[1] <= sc + k))
                        continue;
                }
                n++;
                out->pos.q = pos[0];
                out->force = e->force;
                out->radius = e->radius;
                out++;
            }
        }
    }
    work->nodeCount = n;
}

/* Sets up the fallen-leaf effect: the leaves are scattered in a circle or on a jittered grid, each with a random
 * angle and two random factors, and the particle groups behind them are cleared and chained. */
void fallenLeafInit(LeafObject *obj)
{
    int *w = getSpecialEffectObjWork(obj);
    EffectWork *work = (EffectWork *)((char *)w + 0x10);
    Leaf *leaf;
    char *groups;
    LeafDef *param;
    s128 base[1];
    s128 row[1];
    int i;
    int j;

    w[1] = (int)((char *)w + 0x170);
    w[0] = (int)work;
    init_effect_work(work, obj);
    groups = (char *)w[1] + (work->leafCount << 7);
    leaf = (char *)w[1];
    w[2] = (int)groups;
    param = obj->def;
    base[0] = obj->pos.q;
    if (param->circle != 0) {
        float r0;
        float r1;
        int n;

        i = param->count;
        r1 = param->radiusMax;
        r0 = param->radiusMin;
        for (n = 0; n < i; n++) {
            char *pos = leaf->pos.f;

            AI_GetRandomCircleOfsXZ(pos, r0, r1);
            addTo(pos, base);
            initLeaf(leaf, w);
            leaf++;
        }
    } else {
        ((float *)base)[0] -= obj->def->sizeX * 0.5f;
        ((float *)base)[2] -= obj->def->sizeZ * 0.5f;
        for (j = 0; j < obj->def->countZ; j++) {
            row[0] = base[0];
            for (i = 0; i < obj->def->countX; i++) {
                leaf->pos.q = row[0];
                leaf->pos.f[0] += iosGetRandom() * obj->def->sizeX;
                leaf->pos.f[2] += iosGetRandom() * obj->def->sizeZ;
                initLeaf(leaf, w);
                leaf++;
            }
        }
    }
    linkGroups((ParticleList *)&work->particleCount, groups);
}

/* Draws the leaves, one display list per texture, faded by the distance to the camera. */
static void draw_leaves(LeafObject *obj, EffectWork *w, char *tbl, s128 *colp)
{
    int n = w->textureCount;
    int rem = w->leafCount % n;
    int per = n >= 0 ? w->leafCount / n : w->leafCount;
    int i;
    char *tab;
    char *p;
    char *cur;
    char *cam;
    struct { L2 env; float m[16]; s128 eye; s128 col; } L;

    p = dldResolve(&obj->def->res);
    {
        unsigned int *h = (unsigned int *)p;
        int off = *h & 0x3FFFF;
        char *t = off != 0 ? *(char **)((char *)h - off) : 0;
        if (t != 0 && t != (char *)DldSysUndefSymbol)
            tab = *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC);
        else
            tab = 0;
    }
    cur = tbl;
    L.env = RO_0017D3D0;
    cam = (char *)iosgluGetCameraContext();
    if (w->textureCount <= 0)
        return;
    iosUnitMatrix(L.m);
    iosRotMatrixX(L.m, 1.5707963f);
    L.eye = ((CameraContext *)cam)->pos;
    if (tab == 0)
        return;
    iosDlPushLayer(0x12);
    modelResetSurface(0x12);
    for (i = 0; i < n; i++) {
        Leaf *e = cur;
        int cnt = 0;
        float r = w->settings->drawDist;
        float r2 = r * r;
        float near = r2 * 0.8f;
        int m = per + (i < rem);
        int k;

        L.col = *colp;
        if (m > 0) {
            s128 *eye = &L.eye;

            k = m;
            do {
                float d;

                k--;
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(eye);
                    EeReg o2 = EE_REG(e->pos.f);
                    EeReg r2 = {{0}};
                    vu0_load(5, EE_ADDR(o1, 0x0));
                    vu0_load(6, EE_ADDR(o2, 0x0));
                    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    r2 = vu0_qmfc2(7);
                    o0 = r2;
                    EE_OUT(d, o0);
                }
#else
                asm("lqc2 vf5, 0x0(%1)\n"
                    "lqc2 vf6, 0x0(%2)\n"
                    "vsub.xyzw vf7, vf5, vf6\n"
                    "vmul.xyz vf7, vf7, vf7\n"
                    "vaddy.x vf7, vf7, vf7y\n"
                    "vaddz.x vf7, vf7, vf7z\n"
                    "qmfc2.ni $2, vf7\n"
                    "mtc1 $2, %0\n"
                    : "=f"(d) : "r"(eye), "r"(e->pos.f) : "$2");
#endif
                if (d < near) {
                    e->alpha = ((float *)&L.col)[3];
                    cnt++;
                } else if (d < r2) {
                    cnt++;
                    e->alpha = AI_GetInterRatio(d, near, r2, ((float *)&L.col)[3], 0.0f);
                } else {
                    e->alpha = -1.0f;
                }
                e++;
            } while (k != 0);
        }
        if (cnt > 0) {
            int dl = ptclDisplayListGet(cnt);
            if (dl != 0) {
                char *out = (char *)dl;
                char *tex = *(char **)(dldResolve((unsigned int *)(tab + i * 4)) + 0xC);

                for (k = 0, e = cur; k < m; k++, e++) {
                    if (0.0f <= e->alpha) {
                        *(s128 *)out = e->pos.q;
                        *(s128 *)(out + 0x20) = e->rot.q;
                        *(float *)(out + 0xC) = AI_GetInterRatio(e->size, 0.0f, 1.0f, w->sizeMin, w->sizeMax);
                        *(s128 *)(out + 0x10) = L.col;
                        *(float *)(out + 0x1C) = e->alpha;
                        out += 0x30;
                    }
                }
                ptclDisplayListPut(cnt);
                texTransRequest((int)tex, 0, 0);
                transMicroCode(7);
                ptclmanBegin();
                ptclmanBuildMatPacket(0, 1.0f, 1.0f);
                ptclmanBuildEnvPacket(&L.env, 1.0f, 2, L.m, 0, 0);
                ptclmanBuildVtxPacket(dl, cnt);
                ptclmanEnd();
            }
        }
        w->drawnLeaves += cnt;
        cur += m << 7;
    }
    iosDlPopLayer();
}

/* Draws the live particles. The env is a struct copy of RO_0017D3E0 in one stack struct with All1Vector and the
 * matrix, and the second loop's stores sit in a do-while(0). */
static void draw_particles(LeafObject *obj, EffectWork *w, char *a2, char *a3, char *tbl)
{
    int cnt = w->particleCount;
    int n = 0;
    int i;
    Particle *e;
    char *out;
    int dl;
    char *p;
    unsigned int *h2;
    unsigned int v2;
    char *t;
    char *tex;
    struct { s128 one; L2 env; float m[16]; } L;

    {
        for (i = 0, e = tbl; i < cnt; i++, e++) {
            if (e->active != 0 && e->owner != 0 && 0.0f <= e->owner->alpha)
                n++;
        }
    }
    if (n <= 0)
        return;
    dl = ptclDisplayListGet(n);
    if (dl == 0)
        return;
    out = (char *)dl;
    p = dldResolve(&obj->def->res);
    h2 = (unsigned int *)(p + 4);
    v2 = *h2;
    {
        int off = v2 & 0x3FFFF;
        t = off != 0 ? *(char **)((char *)h2 - off) : 0;
    }
    t = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
    tex = *(char **)(t + 0xC);
    L.env = RO_0017D3E0;
    L.one = All1Vector;
    iosUnitMatrix(L.m);
    iosRotMatrixX(L.m, 1.5707963f);
    {
        for (i = 0, e = tbl; i < cnt; i++, e++) {
            if (e->active != 0 && e->owner != 0 && 0.0f <= e->owner->alpha) {
                *(s128 *)out = e->pos.q;
                do {
                    ((Vec4 *)(out + 0x20))->q = e->rot.q;
                    *(float *)(out + 0xC) = e->size;
                    ((float *)&L.one)[3] = e->level;
                } while (0);
                *(s128 *)(out + 0x10) = L.one;
                out += 0x30;
            }
        }
    }
    if (*getFogUnderWater() != 0) {
        iosDlPushLayer(0xB);
    } else {
        iosDlPushLayer(0x12);
        modelResetSurface(0x12);
    }
    ptclDisplayListPut(n);
    texTransRequest((int)tex, 0, 0);
    transMicroCode(7);
    ptclmanBegin();
    ptclmanBuildMatPacket(0, 1.0f, 1.0f);
    ptclmanBuildEnvPacket(&L.env, 1.0f, 2, L.m, 0, 0);
    ptclmanBuildVtxPacket(dl, n);
    ptclmanEnd();
    iosDlPopLayer();
    w->drawnParticles = n;
}

/* Per-frame fallen-leaf update: when the padded box around the area is in view, updates and draws the leaves and
 * particles. mx is declared before mn (stack slot order), s2++/s2-- after the quad load (register allocation),
 * and the camera argument goes through a local pinned to $6 followed by an empty asm. */
void fallenLeafMain(LeafObject *obj)
{
    int *w = getSpecialEffectObjWork(obj);
    char *s7 = (char *)w[2];
    char *s6 = (char *)w[1];
    Particle *s4 = (Particle *)s7;
    EffectWork *s2 = (EffectWork *)w[0];
    LeafSettings *d = getEditWorkInitData(obj->def->settings);
    LeafDef *a2 = obj->def;
    Leaf *s0 = (Leaf *)s6;
    unsigned int *h = &a2->res;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    LeafRes *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    struct { s128 a; } lo, hi;
    float *mx = (float *)&lo;
    float *mn = (float *)&hi;
    int i;
    int clipped;
    register char *cam REGPIN("$6");

    lo.a = obj->pos.q;
    s2++;
    s2--;
    hi.a = lo.a;
    if (a2->circle != 0) {
        mn[0] = mn[0] - (a2->radiusMin + p->maxDist + d->sizeMax);
        mn[2] = mn[2] - (a2->radiusMin + p->maxDist + d->sizeMax);
        mx[0] = mx[0] + (a2->radiusMax + p->maxDist + d->sizeMax);
        mx[2] = mx[2] + (a2->radiusMax + p->maxDist + d->sizeMax);
    } else {
        mn[0] = mn[0] - (a2->sizeX * 0.5f + p->maxDist + d->sizeMax);
        mn[2] = mn[2] - (a2->sizeZ * 0.5f + p->maxDist + d->sizeMax);
        mx[0] = mx[0] + (a2->sizeX * 0.5f + p->maxDist + d->sizeMax);
        mx[2] = mx[2] + (a2->sizeZ * 0.5f + p->maxDist + d->sizeMax);
    }
    cam = (char *)iosgluGetCameraContext()->clipView;
    ASM_BARRIER_VOLATILE("");
    clipped = clipByMinMaxCube(mn, mx, cam);
    s2->drawnLeaves = 0;
    s2->drawnParticles = 0;
    if (clipped == 0) {
        collect_motion_nodes(obj, s2, s6);
        s2->sizeMin = d->sizeMin;
        s2->sizeMax = d->sizeMax;
        s2->gustSpeed = d->gustSpeed;
        s2->damping = d->damping;
        s2->response = d->response;
        s2->returnRate = d->returnRate;
        for (i = 0; i < s2->leafCount; i++, s0++)
            update_leaf(s0);
        for (i = 0; i < s2->particleCount; i++, s4++)
            update_particle((ParticleList *)&s2->particleCount, s4);
        draw_particles(obj, s2, s6, d, s7);
        draw_leaves(obj, s2, s6, (s128 *)d);
    }
}

/* Keeps the layout object of ripple idx on o: turns it to o's yaw and places it so that the owner's offset lands
 * on o's position. A ripple whose layout is gone is cleared. */
static void place_ripple_layout(Leaf *o, int idx)
{
    ObjLayout *layout = GetLayoutClass(B_0018AD70[idx].layout);

    if (layout != 0) {
        if (B_0018AD70[idx].needsPlace != 0) {
            Vec4 axis;
            Vec4 quat;
            Vec4 offset;
            V4h t;
            Vec4 *v;
            EE_LONG hi;
            float y;

            memset(&axis, 0, 0x10);
            axis.f[1] = 1.0f;
            UpdateLayoutClassPastGeometry(layout);
            y = axis.f[1];
            if (o->rot.f[1] < 0.0f)
                y = -y;
            axis.f[1] = y;
            SetQuaternionByCosineAxisRotateVWithNoRegularize(&quat, &axis, o->rot.f[0]);
            /* The empty asms keep these stores ahead of the loads after them. */
            **(s128**)&layout->worldQuat = quat.q;
            ASM_BARRIER("" : "+m"(quat));
            t.x = o->work->settings->rippleX;
            t.y = 0.0f;
            t.z = o->work->settings->rippleZ;
            t.w = 0.0f;
            ((Pair *)&offset)->lo = ((Pair *)&t)->lo;
            hi = ((Pair *)&t)->hi;
            ASM_BARRIER("" : "+r"(hi));
            ((Pair *)&offset)->hi = hi;
            v = &offset;
            ASM_BARRIER("" : "+r"(v));
            rotate(v, layout->worldQuat);
            vu0_sub3(layout->worldPos, o->pos.f, &offset);
            quatPosToMatrix(layout->matrices, layout->worldQuat, layout->worldPos);
            UpdateLayoutClassGeometry(layout);
        }
    } else {
        clearEntry(B_0018AD70[idx].layout);
    }
}

/* Places a new ripple and starts its splash. Loading the layout quaternion pointer through q before the first
 * quatRotateVector gets the right temps; the copies pq/pp of p give the Original's scheduling. */
static void start_ripple(Leaf *p, int i)
{
    float dir[4] __attribute__((aligned(16)));
    Ofs ofs __attribute__((aligned(16)));
    Leaf *pq;
    ObjLayout *lay = GetLayoutClass(B_0018AD78[i * 5]);
    char *q;
    char *w;
    Ofs t;
    Leaf *pp;

    vu0_clear(p->vel.f);
    q = p->gust.vel.f;
    vu0_clear(q);
    ((LeafGust *)q)->time = 0.0f;
    ((LeafGust *)q)->age = 0.0f;
    pq = pp = p;
    ((LeafGust *)q)->on = 1;
    p->moved = 0.0f;
    p->alpha = 1.0f;
    p->speed = 0.0f;
    p->bursts = 0;
    p->turnSpeed = 0.0f;
    w = ((PI *)p)->c;
    t.x = *(float *)(((PU *)(w + 0x114))->c + 0x70);
    t.y = 0;
    t.z = *(float *)(((PU *)(w + 0x114))->c + 0x74);
    t.w = 0;
    ofs = t;
    q = (char *)lay->worldQuat;
    quatRotateVector((float *)&ofs, (float *)q, (float *)&ofs);
    vu0_add3(p->home.f, lay->worldPos, (float *)&ofs);
    pq->pos.q = p->home.q;
    quatRotateVectorP(dir, lay->worldQuat, ZUnitVector);
    p->rot.f[1] = -dir[0];
    p->rot.f[2] = 0.0f;
    p->rot.f[0] = dir[2];
    p->rot.f[3] = 0.0f;
    p->turnSpeed = 0.0f;
    pp->angle = iosGetATan2fExact(-dir[0], dir[2]);
    spawn_particles(p);
}

/* Picks a random point around the ripple and finds the water surface there. */
static int find_ripple_surface(Leaf *p, int i)
{
    float pos[4] __attribute__((aligned(16)));
    float ofs[4] __attribute__((aligned(16)));
    float out[4] __attribute__((aligned(16)));
    ObjLayout *lay;
    float y;
    float d;

    lay = GetLayoutClass(B_0018AD78[i * 5]);
    if (lay == 0)
        return 0;
    ofs[0] = randSign(p->work->settings->rippleX);
    *(int *)&ofs[1] = 0;
    ofs[2] = randSign(p->work->settings->rippleZ);
    *(int *)&ofs[3] = 0;
    quatRotateVector(ofs, lay->worldQuat, ofs);
    vu0_add3(pos, p->pos.f, ofs);
    d = 0.1f;
    y = p->pos.f[1];
    return GetWaterSurfacePositionY(out, pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER], y + d, y - d);
}

/* Builds the arrow water effect: 25 leaf-like ripple entries, the particle entries and the B_0018AD70 slots.
 * Loading the position through a union with pointer members keeps it after the w+8 store, reading the 0x1C pointer
 * before base is stored keeps it between the lq and the sq, and the do/while (0) gives the Original's store order. */
void arrowWaterInit(LeafObject *obj)
{
    s128 base;
    LeafDef *lp;
    LeafEffect *w;
    EffectWork *ew;
    Leaf *p;
    char *arr;
    char *end;
    LeafGust *q;
    Particle *ent;
    float f20;
    float f21;
    int n;
    int i;
    int k;
    char *e;

    n = 0x18;
    w = ((char *(*)(PS2_VOID()))getSpecialEffectObjWork)(PS2_IMPLICIT(obj));
    ew = &w->body;
    w->leaves = (char *)w + 0x170;
    w->work = ew;
    init_effect_work(ew, obj);
    k = ew->leafCount;
    arr = w->leaves;
    end = arr + (k << 7);
    p = arr;
    w->particles = end;
    {
        s128 pos = ((union { s128 q; char *p[4]; } *)(obj->pos.f))->q;

        lp = obj->def;
        base = pos;
    }
    f20 = lp->radiusMin;
    f21 = lp->radiusMax;
    do {
        AI_GetRandomCircleOfsXZ(p->pos.f, f20, f21);
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(&base);
            EeReg o1 = EE_REG(p->pos.f);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_load(6, EE_ADDR(o1, 0x0));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store(EE_ADDR(o1, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             :
                             : "r"(&base), "r"(p->pos.f)
                             : "memory");
#endif
        iosGetSinCosf(p->rot.f, iosGetRandom() * 6.2831854f);
        vu0_clear(p->vel.f);
        q = &p->gust;
        vu0_clear(q);
        do {
            q->on = 1;
            n--;
            q->age = 0.0f;
            q->time = 0.0f;
            p->moved = 0.0f;
            p->speed = 0.0f;
            p->bursts = 0;
        } while (0);
        p->alpha = 1.0f;
        p->turnSpeed = 0.0f;
        {
            s128 t = p->pos.q;
            int hd;
            p->size = 0.0f;
            p->home.q = t;
            hd = (int)w->work;
            ASM_BARRIER("");
            p->work = (EffectWork *)hd;
        }
        p->moved = iosGetRandom();
        p++;
    } while (n >= 0);
    e = &ew->particleCount;
    ent = end;
    i = 0;
    *(char **)(e + 4) = ent;
    if (*(int *)e > 0) {
        do {
            vu0_clear(ent);
            ent->next = 0;
            ent->active = 0;
            ent->level = 0.0f;
            ent->size = 0.0f;
            ent->time = 0.0f;
            ent->growSpeed = 0.0f;
            {
                int c = i < *(int *)e - 1;
                i++;
                if (c)
                    ent->next = ent + 1;
                else
                    ent->next = 0;
            }
            ent++;
        } while (i < *(int *)e);
    }
    {
        char *b = (char *)B_0018AD70;
        int one = 1;
        int m = 0x18;
        do {
            m--;
            *(int *)b = 0;
            *(int *)(b + 8) = 0;
            *(int *)(b + 0xC) = 0;
            *(int *)(b + 0x10) = one;
            b += 0x14;

        } while (m >= 0);
    }
}

/* Per-frame arrow water update: starts new ripples, finds the surface for one waiting ripple per frame, updates
 * and draws the live ones, then ages the slots. */
void arrowWaterMain(LeafObject *obj)
{
    int *work = getSpecialEffectObjWork(obj);
    EffectWork *w = (char *)work[0];
    Leaf *ripples = (char *)work[1];
    char *groups = (char *)work[2];
    LeafSettings *d = getEditWorkInitData(obj->def->settings);
    Particle *group = groups;
    Leaf *ripple;
    int i;
    int j;

    w->drawnLeaves = 0;
    w->drawnParticles = 0;
    for (i = 0; i < w->leafCount; i++) {
        if (isNew(i))
            start_ripple(&ripples[i], i);
    }
    collect_motion_nodes(obj, w, ripples);
    w->sizeMin = d->sizeMin;
    w->sizeMax = d->sizeMax;
    w->gustSpeed = d->gustSpeed;
    w->damping = d->damping;
    w->response = d->response;
    w->returnRate = d->returnRate;
    /* Place one waiting ripple per frame, taking turns from the nextRipple cursor. */
    j = w->nextRipple;
    for (i = 0; i < w->leafCount; i++, j++) {
        if (j >= w->leafCount)
            j = 0;
        if (B_0018AD70[j].on != 0 && B_0018AD70[j].needsPlace != 0) {
            B_0018AD70[j].needsPlace = find_ripple_surface(&ripples[j], j);
            w->nextRipple = j + 1;
            break;
        }
    }
    for (i = 0, ripple = ripples; i < w->leafCount; i++, ripple++) {
        if (B_0018AD70[i].on != 0) {
            update_leaf(ripple);
            place_ripple_layout(ripple, i);
            w->drawnLeaves++;
        }
    }
    for (i = 0; i < w->particleCount; i++, group++)
        update_particle((ParticleList *)&w->particleCount, group);
    draw_particles(obj, w, ripples, d, groups);
    {
        int k;

        for (k = 0; k < 25; k++) {
            B_0018AD70[k].prev = B_0018AD70[k].on;
            if (B_0018AD70[k].on != 0)
                B_0018AD70[k].t += gcGlobalVar.animeDelta;
        }
    }
}

/* Returns the work size of a fallen leaf effect. */
int getFallenLeafSize(int *obj)
{
    int *res = (int *)dldResolve((unsigned int *)&obj[7]);
    register int base REGPIN("$5");
    int n;
    base = 0x170;
    n = obj[12] != 0 ? obj[15] : obj[10] * obj[11];
    base = (n << 7) + base;
    ASM_BARRIER_VOLATILE("" : "+r"(base));
    return base + (res[2] << 6);
}

/* Takes a free arrow ripple slot for a layout. */
void EnableArrowWater(int arg)
{
    int i;
    for (i = 0; i < 25; i++) {
        if (((Arrow *)B_0018AD70)[i].used == 0) {
            ((Arrow *)B_0018AD70)[i].used = 1;
            ((Arrow *)B_0018AD70)[i].arg = arg;
            ((Arrow *)B_0018AD70)[i].c = 0;
            ((Arrow *)B_0018AD70)[i].d = 1;
            return;
        }
    }
}

void EndArrowWater(int arg)
{
    int i;
    for (i = 0; i < 25; i++) {
        if (B_0018AD70[i].layout == arg) {
            B_0018AD70[i].on = 0;
            B_0018AD70[i].layout = 0;
            B_0018AD70[i].t = 0;
            B_0018AD70[i].needsPlace = 1;
            return;
        }
    }
}

int getArrowWaterSize(LeafDef *a)
{
    unsigned int *h = &a->res;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    LeafRes *p = (t != 0 && t != (char *)DldSysUndefSymbol)
                  ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
                  : 0;
    return (p->particleCount << 6) + 0xDF0;
}
