#include "gamecore/effect_leaf_water.h"

extern GcGlobal gcGlobalVar;
extern int DldSysUndefSymbol;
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
extern char *GetLayoutClass(int);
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
extern char *iosgluGetCameraContext();
extern void *memset(void *, int, unsigned int);
extern void modelResetSurface(int);
extern int ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildEnvPacket(void *, float, int, void *, int, int);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildVtxPacket(int, int);
extern void ptclmanEnd(void);
extern void texTransRequest(int, int, int);
extern void transMicroCode(int);

static void set_rock_falling(void *obj);
static void clear_rock_falling(void *obj);
static void update_leaf_gust(Wander *w);
static void spawn_particles(Spawner *sp);
static void move_leaf(char *a);
static void update_leaf(char *a);
static void update_particle(WaveList *list, Wave *w);
static void init_effect_work(EditWork *w, char *obj);
static void collect_motion_nodes(char *obj, char *work, char *scale);
static void draw_leaves(char *obj, char *w, char *tbl, s128 *colp);
static void draw_particles(char *obj, char *w, char *a2, char *a3, char *tbl);
static void place_ripple_layout(char *o, int idx);
static void start_ripple(char *p, int i);
static int find_ripple_surface(char *p, int i);

#define I(b, o) (*(int *)((char *)(b) + (o)))
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define P(b, o) (*(char **)((char *)(b) + (o)))
#define Q(b, o) (*(s128 *)((char *)(b) + (o)))
#define WI(o) (*(int *)(w + (o)))
#define WF(o) (*(float *)(w + (o)))
#define DF(o) (*(float *)(d + (o)))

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

#define NORM(v)                                                 \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                  \
                         "vmul.xyz vf7, vf5, vf5\n"             \
                         "vmulax.w ACC, vf0, vf7x\n"            \
                         "vmadday.w ACC, vf0, vf7y\n"           \
                         "vmaddz.w vf7, vf0, vf7z\n"            \
                         "vrsqrt Q, vf0w, vf7w\n"               \
                         "vwaitq\n"                             \
                         "vmulq.xyz vf5, vf5, Q\n"              \
                         "sqc2 vf5, 0x0(%0)\n"                  \
                         :                                      \
                         : "r"(v)                               \
                         : "memory")

#define SCALE_F(src, dst, f)                                      \
    __asm__ __volatile__("mfc1 $2, %1\n"                        \
                         "lqc2 vf5, 0x0(%0)\n"                  \
                         "qmtc2.ni $2, vf6\n"                   \
                         "vmulx.xyzw vf5, vf5, vf6x\n"          \
                         "sqc2 vf5, 0x0(%2)\n"                  \
                         :                                      \
                         : "r"(src), "f"(f), "r"(dst)           \
                         : "$2", "memory")

#define ADD3(a, b, d)                                           \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                  \
                         "lqc2 vf6, 0x0(%1)\n"                  \
                         "vadd.xyz vf5, vf5, vf6\n"             \
                         "sqc2 vf5, 0x0(%2)\n"                  \
                         :                                      \
                         : "r"(a), "r"(b), "r"(d)               \
                         : "memory")

typedef struct { int used; int a; int arg; int c; int d; } Arrow;

/* v = 0 */
static inline void vecClear(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v) : "memory");
}

/* dst.xyz = a.xyz + b.xyz */
static inline void vecAdd(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecNormalize(float *dst, float *src)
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

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline float dist2(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float vlenBits(void *v)
{
    int bits;
    float f;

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
    return f;
}

static inline float vdistBits(void *a, void *b)
{
    int bits;
    float f;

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
    return f;
}

static inline float vlen(void *v)
{
    float f;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n" "vmul.xyz vf7, vf7, vf7\n" "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" ".word 0x4BA703BD\n" "vwaitq\n" "cfc2.ni $2, $vi22\n" "mtc1 $2, %0\n" : "=f"(f) : "r"(v) : "$2", "memory");
    return f;
}

static inline float vdist(void *a, void *b)
{
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" "lqc2 vf6, 0x0(%2)\n" "vsub.xyzw vf7, vf5, vf6\n" "vmul.xyz vf7, vf7, vf7\n" "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" ".word 0x4BA703BD\n" "vwaitq\n" "cfc2.ni $2, $vi22\n" "mtc1 $2, %0\n" : "=f"(f) : "r"(a), "r"(b) : "$2", "memory");
    return f;
}

static inline void vscale(void *dst, void *src, float f)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n" "qmtc2.ni %1, vf6\n" "vmulx.xyzw vf5, vf5, vf6x\n" "sqc2 vf5, 0x0(%2)\n" : : "r"(src), "r"(f), "r"(dst) : "memory");
}

#define SCALE(s,d,f) vscale(d,s,f)

static inline char *dldData(unsigned int *h)
{
    unsigned int enc = *h;
    unsigned int off = enc & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    if (t != 0 && t != (char *)DldSysUndefSymbol)
        return *(char **)(t + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC);
    return 0;
}

/* The .dld handle helpers: an encoded handle resolves to an entry of the table stored before it. */
static inline int dldRef(unsigned int *h)
{
    unsigned int enc = *h;
    register unsigned int m __asm__("$2");
    unsigned int off;
    char *t;

    __asm__ __volatile__("" : : "r"(enc));
    m = 0x3FFFF;
    off = enc & m;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
}

static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *dldResolveB(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int m;
    int off;
    char *t;
    __asm__ __volatile__("" : "+r"(v));
    m = 0x3FFFF;
    __asm__ __volatile__("" : "+r"(m));
    off = v & m;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void addTo(void *v, void *add)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(add), "r"(v) : "memory");
}

static inline void initLeaf(char *leaf, int *w)
{
    float angle = iosGetRandom() * 6.2831853f;
    char *motion;

    F(leaf, 0x1C) = angle;
    iosGetSinCosf(leaf + 0x30, angle);
    vecClear(leaf + 0x50);
    motion = leaf + 0x60;
    vecClear(motion);
    I(motion, 0x10) = 0;
    I(motion, 0x14) = 0;
    I(motion, 0x18) = 1;
    I(leaf, 0x8) = 0;
    I(leaf, 0xC) = 0;
    I(leaf, 0x14) = 0;
    F(leaf, 0x10) = 1.0f;
    I(leaf, 0x18) = 0;
    Q(leaf, 0x40) = Q(leaf, 0x20);
    F(leaf, 0x4) = iosGetRandom();
    I(leaf, 0x0) = w[0];
    F(leaf, 0x8) = iosGetRandom();
}

static inline void clearGroup(LeafGroup *g)
{
    vecClear(g);
    g->next = 0;
    g->x20 = 0;
    g->x24 = 0;
    g->x28 = 0;
    g->x30 = 0;
    g->x2C = 0;
}

static inline void linkGroups(LeafGroups *groups, void *list)
{
    LeafGroup *g = list;
    int i;

    groups->list = g;
    for (i = 0; i < groups->count; i++, g++) {
        clearGroup(g);
        if (i < groups->count - 1)
            g->next = (int)(g + 1);
        else
            g->next = 0;
    }
}

static inline void rotate(void *v, void *quat)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(quat) : "memory");
}

static inline void subtract(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void quatPosToMatrix(void *m, void *quat, void *pos)
{
    __asm__ __volatile__(QUAT_MATRIX
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos));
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
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* quatRotateVector with vec and quat pinned to $3/$4. */
static inline void quatRotateVectorP(float *out, float *quat0, float *vec0)
{
    register float *vec __asm__("$3") = vec0;
    register float *quat __asm__("$4") = quat0;

    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QUAT_MATRIX
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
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
    (*(int **)(GetScrLwsOriClass(obj) + 0x1208))[4] = 1;
}

static void clear_rock_falling(void *obj)
{
    (*(int **)(GetScrLwsOriClass(obj) + 0x1208))[4] = 0;
}

/* Starts and ends a leaf's random horizontal gust and applies it to the position. */
static void update_leaf_gust(Wander *w)
{
    float speed = w->body->speed;

    if (w->moving == 0) {
        if (w->limit > w->time) {
            float r = iosGetRandom();

            w->time = r * AI_GetInterRatioOutCut(speed, 0.0f, 1.0f, 1.0f, 0.1f);
            w->limit = 0.0f;
            vecClear(w->vel.f);
            w->vel.f[0] = iosGetRandom() * 2.0f - 1.0f;
            w->vel.f[2] = iosGetRandom() * 2.0f - 1.0f;
            vecNormalize(w->vel.f, w->vel.f);
            vecScale(w->vel.f, w->vel.f, speed);
            w->moving = 1;
        }
    } else if (w->limit > w->time) {
        w->time = 0.1f;
        w->limit = 0.0f;
        vecClear(w->vel.f);
        w->moving = 0;
    }
    vecAdd(w->body->pos.f, w->body->pos.f, w->vel.f);
}

/* Particle spawner: takes particles off the emitter's free list while the camera is in range of the origin.
 * The body sits under if (p != 0) with break in the else so the null test stays at the loop top; the float zero
 * is (float)z of an int that stays 0; iosgluGetCameraContext is called without arguments. */
static void spawn_particles(Spawner *sp)
{
    union { s128 q; float f[4]; } cam;
    float off[4] __attribute__((aligned(16)));
    int z = 0;
    int n;
    float f;
    List *l = (List *)((char *)sp->em + 0x120);
    Particle *p;
    float r;
    float sz;
    char *c;

    for (n = 0; (float)n < sp->em->params->emitLimit; n++) {
        p = l->head;
        f = (float)z;
        if (p != 0) {
            c = iosgluGetCameraContext();
            r = sp->em->params->range;
            cam.q = *(s128 *)(c + 0x140);
            if (r * r > dist2(&cam, &sp->origin)) {
                float v = AI_GetInterRatio(sp->rate, f, 1.0f, sp->em->rA, sp->em->rB) + f;

                l->head = p->next;
                p->active = 1;
                p->next = 0;
                p->owner = sp;
                sz = sp->em->params->size;
                p->life = v;
                p->size = sz;
                if (n == 0) {
                    p->pos = sp->origin;
                } else {
                    off[0] = (2.0f * iosGetRandom() - 1.0f) * sp->em->params->spread;
                    off[1] = f;
                    off[2] = (2.0f * iosGetRandom() - 1.0f) * sp->em->params->spread;
                    off[3] = f;
                    vecAdd(p, &sp->origin, off);
                }
                iosGetSinCosf((char *)p + 0x10, iosGetRandom() * 6.2831853f);
            }
        } else {
            break;
        }
    }
    if (n > 0) {
        EmitParams *pr;

        sp->counter++;
        pr = sp->em->params;
        if (pr->count <= (float)sp->counter || sp->limit < pr->decayMin) {
            sp->counter = 0;
            sp->amount = 0.0f;
        } else {
            sp->amount = sp->amount * pr->decay;
        }
    }
}

/* Path-follow step: integrates the move vector and speed, clamps the distance to a+0x40 and steers by
 * AI_GetSideSignalFromDirLev. The mfc1/mtc1 sit inside the asm blocks; the pins and the empty asm clobbering $3
 * put the &gcGlobalVar temp in v0 like the Original. */
static void move_leaf(char *a)
{
    struct {
        Vec t0;
        Vec t1;
        Vec v;
        Vec t3;
        Vec dirA;
        Vec dirB;
    } L __attribute__((aligned(16)));
    char *p;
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
        register char *o __asm__("$2") = *(char **)a;
        register char *src __asm__("$3") = o + 0x140;
        lim = *(float *)(o + 0xF0);
        SCALE_F(src, &L.v, *(float *)(o + 0x10C));
    }
    __asm__ __volatile__("" ::: "$3");
    SCALE_F(&L.v, &L.t0, gcGlobalVar.dt);
    ADD3(a + 0x50, &L.t0, a + 0x50);
    SCALE_F(a + 0x50, &L.t1, gcGlobalVar.dt);
    ADD3(a + 0x20, &L.t1, a + 0x20);
    *(float *)(a + 0xC) = vlenBits(a + 0x50);
    *(float *)(a + 8) = *(float *)(a + 8) + *(float *)(a + 0xC) * gcGlobalVar.dt;
    d = vdistBits(a + 0x20, a + 0x40);
    if (lim < d) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(a + 0x20), "r"(a + 0x40), "r"(&L.t3)
                             : "memory");
        d = lim / vlenBits(&L.t3);
        SCALE_F(&L.t3, &L.t3, d);
        ADD3(a + 0x40, &L.t3, a + 0x20);
    }
    p = *(char **)a;
    if (*(int *)(*(char **)(p + 0x114) + 0x28) != 0) {
        L.dirA.q = *(s128 *)(p + 0x140);
        f20 = gcGlobalVar.dt;
        L.dirA.y = 0.0f;
        NORM(&L.dirA);
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             :
                             : "r"(a + 0x50), "r"(&L.dirB)
                             : "memory");
        f1 = (float)AI_GetSideSignalFromDirLev(&L.dirB, &L.dirA);
        len = vlenBits(&L.v);
        {
            register char *oo __asm__("$3") = *(char **)a;
            char *t = *(char **)(oo + 0x114);
            f3 = *(float *)(a + 0x18);
            f3 = f3 + (-f3 * *(float *)(t + 0x1C) * f20 + f1 * *(float *)(t + 0x2C) * len * f20 / (*(float *)(a + 4) + 1.0f));
            *(float *)(a + 0x18) = f3;
            f12 = *(float *)(a + 0x1C) + f3 * f20;
            *(float *)(a + 0x1C) = f12;
        }
        iosGetSinCosf(a + 0x30, f12);
    }
}

/* Per-frame path follow of one leaf or ripple: weighted pull towards the waypoints, damping, random jitter,
 * then the movement step and a particle burst above the speed bound. Must share the file with
 * spawn_particles or its last bc1f comes out as bc1fl. The scale takes its float under an "r" constraint; the
 * loop's zero argument is assigned twice so it is not hoisted. */
static void update_leaf(char *a)
{
    Vec t0;
    Vec t1;
    Vec t2;
    Vec t3;
    Vec t4;
    char *p;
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

    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(*(char **)a + 0x140) : "memory");
    update_leaf_gust((Wander *)a);
    n = *(int *)*(char **)a;
    p = *(char **)a + 0x10;
    for (i = 0; i < n; i++) {
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%2)\n"
                             :
                             : "r"(a + 0x20), "r"(p), "r"(&t0)
                             : "memory");
        len = vlen(&t0);
        z = 0.0f;
        z = AI_GetInterRatioOutCut(len, z, *(float *)(p + 0x14), 1.0f, z);
        w = *(float *)(p + 0x10) * z / len;
        d = &t1;
        SCALE(&t0, d, w);
        t1.y = 0.0f;
        ADD3(*(char **)a + 0x140, d, *(char **)a + 0x140);
        p += 0x20;
    }
    k = -*(float *)(*(char **)a + 0x108);
    SCALE(a + 0x50, &t2, k);
    ADD3(*(char **)a + 0x140, &t2, *(char **)a + 0x140);
    rate = *(float *)(*(char **)a + 0x110);
    lim = rate * 0.1f;
    vdist(a + 0x40, a + 0x20);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(a + 0x40), "r"(a + 0x20), "r"(&t3)
                         : "memory");
    len2 = vlen(&t3);
    if (0.0f < len2) {
        inv = 1.0f / len2;
        SCALE(&t3, &t3, inv);
    }
    ratio = AI_GetInterRatioOutCut(len2, 0.0f, *(float *)(*(char **)a + 0xF0), 0.0f, rate);
    ratio = ratio * ratio;
    SCALE(&t3, &t4, ratio);
    if (iosGetRandom() < lim)
        ADD3(*(char **)a + 0x140, &t4, *(char **)a + 0x140);
    move_leaf(a);
    {
        char *q = *(char **)(*(char **)a + 0x114);
        float f4 = *(float *)(a + 0xC);

        if (*(float *)(q + 0x38) < *(float *)(a + 8) * (f4 * *(float *)(q + 0x3C) + 1.0f) && *(float *)(q + 0x68) < f4)
            spawn_particles((Spawner *)a);
    }
    *(float *)(a + 0x74) = *(float *)(a + 0x74) + gcGlobalVar.dt;
}

/* Ages one particle: fades its level in and out, moves it, and returns it to the free list. */
static void update_particle(WaveList *list, Wave *w)
{
    WaveOwner *owner = w->owner;

    if (w->active) {
        WaveParam *p;
        float half = 0.5f / owner->obj->param->length;
        float r = AI_GetInterRatio(owner->scale, 0.0f, 1.0f, 1.0f - half, half + 1.0f);
        float t;
        float end, in, out;

        p = owner->obj->param;
        t = w->time;
        end = p->length * r;
        in = p->fadeIn * r;
        out = p->fadeOut * r;
        if (end < t) {
            vecClear(w);
            w->next = 0;
            w->speed = 0.0f;
            w->active = 0;
            do {
                w->level = 0.0f;
                w->dist = 0.0f;
            } while (0);
            w->time = 0.0f;
            w->next = list->free;
            list->free = w;
        } else {
            float start = end - out;

            if (start < t)
                w->level = AI_GetInterRatio(t, start, end, p->level, 0.0f);
            else if (in < t)
                w->level = p->level;
            else
                w->level = AI_GetInterRatio(t, 0.0f, in, 0.0f, p->level);
        }
        if (w->active) {
            AI_UpdateVelocity(&w->speed, owner->obj->param->accel, owner->obj->param->maxSpeed);
            w->dist += w->speed * gcGlobalVar.dt;
        }
        w->time += gcGlobalVar.dt;
    }
}

/* Fills the effect work from the object's layout data and edit data. */
static void init_effect_work(EditWork *w, char *obj)
{
    char *p = *(char **)(obj + 0x1C);
    char *d = dldData((unsigned int *)(p + 0x1C));
    int i;
    int r;
    char *q;
    char *sp;
    int *zp;

    r = (int)getEditWorkInitData(*(int *)(p + 8));
    w->zero = 0;
    sp = (char *)w + 0x10;
    for (i = 6; i >= 0; i--) {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)
" : : "r"(sp) : "memory");
        *(int *)(sp + 0x10) = 0;
        *(int *)(sp + 0x14) = 0;
        sp += 0x20;
    }
    q = *(char **)(obj + 0x1C);
    w->count = *(int *)(q + 0x30) != 0 ? *(int *)(q + 0x3C) : *(int *)(q + 0x28) * *(int *)(q + 0x2C);
    w->ref = dldRef((unsigned int *)d);
    w->f2 = 1.5f;
    w->f1 = 0.5f;
    w->f0 = *(float *)(d + 0x10);
    w->f3 = 0.1f;
    w->f4 = 0.5f;
    w->f5 = 1.0f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&w->tail) : "memory");
    w->r114 = r;
    zp = (int *)((char *)w + 0x120);
    zp[0] = 0;
    zp[1] = 0;
    zp[0] = *(int *)(d + 8);
    w->z150 = 0;
}

/* Builds the list of up to seven visible nodes. The Original rebuilds the mask, object table address and 0.05f
 * in each iteration: the empty asm operands keep them in the loop, the volatile asm after each entry load keeps
 * it ahead of the constant that follows, and idx * 4 is pinned to $a0. */
static void collect_motion_nodes(char *obj, char *work, char *scale)
{
    char *p;
    char *list;
    int count = 0;
    int n = 0;
    char *e;
    char *out;
    char *base;
    int i;

    p = dldResolve((unsigned int *)(*(char **)(obj + 0x1C) + 0x1C));
    list = dldResolve((unsigned int *)(p + 0xC));
    base = work + 0x10;
    if (list != 0)
        count = dldCount((unsigned int *)(p + 0xC));
    if (count > 0) {
        __asm__("" : "+r"(n));
        __asm__ volatile("");
        out = (char *)(n * 0x20 + (unsigned int)base);
        e = list;
        for (i = count; i != 0; i--, e += 0x14) {
            char *node = dldResolveB((unsigned int *)e);
            char *objs;
            void *first;
            s128 pos[2];
            float k;
            int idx;

            idx = *(int *)(e + 4);
            __asm__ __volatile__("" : "+r"(idx));
            objs = (char *)&gcGlobalVar + 0x2A8;
            __asm__ __volatile__("" : "+r"(objs));
            { register int a0 asm("$4") = idx * 4; first = SCRGetFirstObj((char *)(a0 + (int)objs)); }

            if (first != 0 && node != 0 && n < 7) {
                GetMotionNodeQuaternionPos(&pos[1], &pos[0], first, *(void **)(node + 8), 1);
                if (*(int *)(e + 0x10) == 0) {
                    float sc = *(float *)(scale + 0x24);

                    k = 0.05f;
                    __asm__ __volatile__("" : "+f"(k) : "f"(((float *)pos)[1]));
                    if (!(((float *)pos)[1] <= sc + k))
                        continue;
                }
                n++;
                *(s128 *)out = pos[0];
                *(float *)(out + 0x10) = *(float *)(e + 8);
                *(float *)(out + 0x14) = *(float *)(e + 0xC);
                out += 0x20;
            }
        }
    }
    *(int *)work = n;
}

/* Sets up the fallen-leaf effect: the leaves are scattered in a circle or on a jittered grid, each with a random
 * angle and two random factors, and the particle groups behind them are cleared and chained. */
void fallenLeafInit(char *obj)
{
    int *w = getSpecialEffectObjWork(obj);
    char *work = (char *)w + 0x10;
    char *leaf;
    char *groups;
    char *param;
    s128 base[1];
    s128 row[1];
    int i;
    int j;

    w[1] = (int)((char *)w + 0x170);
    w[0] = (int)work;
    init_effect_work((EditWork *)work, obj);
    groups = (char *)w[1] + (I(work, 0xF4) << 7);
    leaf = (char *)w[1];
    w[2] = (int)groups;
    param = P(obj, 0x1C);
    base[0] = Q(obj, 0x20);
    if (I(param, 0x30) != 0) {
        float r0;
        float r1;
        int n;

        i = I(param, 0x3C);
        r1 = F(param, 0x38);
        r0 = F(param, 0x34);
        for (n = 0; n < i; n++) {
            char *pos = leaf + 0x20;

            AI_GetRandomCircleOfsXZ(pos, r0, r1);
            addTo(pos, base);
            initLeaf(leaf, w);
            leaf += 0x80;
        }
    } else {
        ((float *)base)[0] -= F(P(obj, 0x1C), 0x20) * 0.5f;
        ((float *)base)[2] -= F(P(obj, 0x1C), 0x24) * 0.5f;
        for (j = 0; j < I(P(obj, 0x1C), 0x2C); j++) {
            row[0] = base[0];
            for (i = 0; i < I(P(obj, 0x1C), 0x28); i++) {
                Q(leaf, 0x20) = row[0];
                F(leaf, 0x20) += iosGetRandom() * F(P(obj, 0x1C), 0x20);
                F(leaf, 0x28) += iosGetRandom() * F(P(obj, 0x1C), 0x24);
                initLeaf(leaf, w);
                leaf += 0x80;
            }
        }
    }
    linkGroups((LeafGroups *)(work + 0x120), groups);
}

/* Draws the leaves, one display list per texture, faded by the distance to the camera. */
static void draw_leaves(char *obj, char *w, char *tbl, s128 *colp)
{
    int n = *(int *)(w + 0xF8);
    int rem = *(int *)(w + 0xF4) % n;
    int per = n >= 0 ? *(int *)(w + 0xF4) / n : *(int *)(w + 0xF4);
    int i;
    char *tab;
    char *p;
    char *cur;
    char *cam;
    struct { L2 env; float m[16]; s128 eye; s128 col; } L;

    p = dldResolve((unsigned int *)(*(char **)(obj + 0x1C) + 0x1C));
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
    cam = iosgluGetCameraContext();
    if (*(int *)(w + 0xF8) <= 0)
        return;
    iosUnitMatrix(L.m);
    iosRotMatrixX(L.m, 1.5707963f);
    L.eye = *(s128 *)(cam + 0x140);
    if (tab == 0)
        return;
    iosDlPushLayer(0x12);
    modelResetSurface(0x12);
    for (i = 0; i < n; i++) {
        char *e = cur;
        int cnt = 0;
        float r = *(float *)(*(char **)(w + 0x114) + 0x30);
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
                asm("lqc2 vf5, 0x0(%1)\n"
                    "lqc2 vf6, 0x0(%2)\n"
                    "vsub.xyzw vf7, vf5, vf6\n"
                    "vmul.xyz vf7, vf7, vf7\n"
                    "vaddy.x vf7, vf7, vf7y\n"
                    "vaddz.x vf7, vf7, vf7z\n"
                    "qmfc2.ni $2, vf7\n"
                    "mtc1 $2, %0\n"
                    : "=f"(d) : "r"(eye), "r"(e + 0x20) : "$2");
                if (d < near) {
                    *(float *)(e + 0x10) = ((float *)&L.col)[3];
                    cnt++;
                } else if (d < r2) {
                    cnt++;
                    *(float *)(e + 0x10) = AI_GetInterRatio(d, near, r2, ((float *)&L.col)[3], 0.0f);
                } else {
                    *(float *)(e + 0x10) = -1.0f;
                }
                e += 0x80;
            } while (k != 0);
        }
        if (cnt > 0) {
            int dl = ptclDisplayListGet(cnt);
            if (dl != 0) {
                char *out = (char *)dl;
                char *tex = *(char **)(dldResolve((unsigned int *)(tab + i * 4)) + 0xC);

                for (k = 0, e = cur; k < m; k++, e += 0x80) {
                    if (0.0f <= *(float *)(e + 0x10)) {
                        *(s128 *)out = *(s128 *)(e + 0x20);
                        *(s128 *)(out + 0x20) = *(s128 *)(e + 0x30);
                        *(float *)(out + 0xC) = AI_GetInterRatio(*(float *)(e + 4), 0.0f, 1.0f, *(float *)(w + 0xFC), *(float *)(w + 0x100));
                        *(s128 *)(out + 0x10) = L.col;
                        *(float *)(out + 0x1C) = *(float *)(e + 0x10);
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
        *(int *)(w + 0x118) += cnt;
        cur += m << 7;
    }
    iosDlPopLayer();
}

/* Draws the live particles. The env is a struct copy of RO_0017D3E0 in one stack struct with All1Vector and the
 * matrix, and the second loop's stores sit in a do-while(0). */
static void draw_particles(char *obj, char *w, char *a2, char *a3, char *tbl)
{
    int cnt = *(int *)(w + 0x120);
    int n = 0;
    int i;
    char *e;
    char *out;
    int dl;
    char *p;
    unsigned int *h2;
    unsigned int v2;
    char *t;
    char *tex;
    struct { s128 one; L2 env; float m[16]; } L;

    {
        for (i = 0, e = tbl; i < cnt; i++, e += 0x40) {
            if (*(int *)(e + 0x20) != 0 && *(int *)(e + 0x34) != 0 &&
                0.0f <= *(float *)(*(char **)(e + 0x34) + 0x10))
                n++;
        }
    }
    if (n <= 0)
        return;
    dl = ptclDisplayListGet(n);
    if (dl == 0)
        return;
    out = (char *)dl;
    p = dldResolve((unsigned int *)(*(char **)(obj + 0x1C) + 0x1C));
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
        for (i = 0, e = tbl; i < cnt; i++, e += 0x40) {
            if (*(int *)(e + 0x20) != 0 && *(int *)(e + 0x34) != 0 &&
                0.0f <= *(float *)(*(char **)(e + 0x34) + 0x10)) {
                *(s128 *)out = *(s128 *)e;
                do {
                    ((Vec4 *)(out + 0x20))->q = ((Vec4 *)(e + 0x10))->q;
                    *(float *)(out + 0xC) = *(float *)(e + 0x28);
                    ((float *)&L.one)[3] = *(float *)(e + 0x24);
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
    *(int *)(w + 0x11C) = n;
}

/* Per-frame fallen-leaf update: when the padded box around the area is in view, updates and draws the leaves and
 * particles. mx is declared before mn (stack slot order), s2++/s2-- after the quad load (register allocation),
 * and the camera argument goes through a local pinned to $6 followed by an empty asm. */
void fallenLeafMain(char *obj)
{
    int *w = getSpecialEffectObjWork(obj);
    char *s7 = (char *)w[2];
    char *s6 = (char *)w[1];
    char *s4 = s7;
    int *s2 = (int *)w[0];
    char *d = getEditWorkInitData(*(int *)(*(char **)(obj + 0x1C) + 8));
    char *a2 = *(char **)(obj + 0x1C);
    char *s0 = s6;
    unsigned int *h = (unsigned int *)(a2 + 0x1C);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    struct { s128 a; } lo, hi;
    float *mx = (float *)&lo;
    float *mn = (float *)&hi;
    int i;
    int clipped;
    register char *cam asm("$6");

    lo.a = *(s128 *)(obj + 0x20);
    s2++;
    s2--;
    hi.a = lo.a;
    if (*(int *)(a2 + 0x30) != 0) {
        mn[0] = mn[0] - (*(float *)(a2 + 0x34) + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mn[2] = mn[2] - (*(float *)(a2 + 0x34) + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mx[0] = mx[0] + (*(float *)(a2 + 0x38) + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mx[2] = mx[2] + (*(float *)(a2 + 0x38) + *(float *)(p + 0x10) + *(float *)(d + 0x14));
    } else {
        mn[0] = mn[0] - (*(float *)(a2 + 0x20) * 0.5f + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mn[2] = mn[2] - (*(float *)(a2 + 0x24) * 0.5f + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mx[0] = mx[0] + (*(float *)(a2 + 0x20) * 0.5f + *(float *)(p + 0x10) + *(float *)(d + 0x14));
        mx[2] = mx[2] + (*(float *)(a2 + 0x24) * 0.5f + *(float *)(p + 0x10) + *(float *)(d + 0x14));
    }
    cam = iosgluGetCameraContext() + 0x5A0;
    __asm__ volatile("");
    clipped = clipByMinMaxCube(mn, mx, cam);
    s2[0x118 / 4] = 0;
    s2[0x11C / 4] = 0;
    if (clipped == 0) {
        collect_motion_nodes(obj, (char *)s2, s6);
        *(float *)((char *)s2 + 0xFC) = *(float *)(d + 0x10);
        *(float *)((char *)s2 + 0x100) = *(float *)(d + 0x14);
        *(float *)((char *)s2 + 0x104) = *(float *)(d + 0x18);
        *(float *)((char *)s2 + 0x108) = *(float *)(d + 0x1C);
        *(float *)((char *)s2 + 0x10C) = *(float *)(d + 0x20);
        *(float *)((char *)s2 + 0x110) = *(float *)(d + 0x24);
        for (i = 0; i < s2[0xF4 / 4]; i++, s0 += 0x80)
            update_leaf((char *)s0);
        for (i = 0; i < s2[0x120 / 4]; i++, s4 += 0x40)
            update_particle((WaveList *)(s2 + 0x120 / 4), (Wave *)s4);
        draw_particles(obj, (char *)s2, s6, d, s7);
        draw_leaves(obj, (char *)s2, s6, (s128 *)d);
    }
}

/* Keeps the layout object of ripple idx on o: turns it to o's yaw and places it so that the owner's offset lands
 * on o's position. A ripple whose layout is gone is cleared. */
static void place_ripple_layout(char *o, int idx)
{
    char *layout = GetLayoutClass(B_0018AD70[idx].layout);

    if (layout != 0) {
        if (B_0018AD70[idx].needsPlace != 0) {
            Vec4 axis;
            Vec4 quat;
            Vec4 offset;
            V4h t;
            Vec4 *v;
            long hi;
            float y;

            memset(&axis, 0, 0x10);
            axis.f[1] = 1.0f;
            UpdateLayoutClassPastGeometry(layout);
            y = axis.f[1];
            if (F(o, 0x34) < 0.0f)
                y = -y;
            axis.f[1] = y;
            SetQuaternionByCosineAxisRotateVWithNoRegularize(&quat, &axis, F(o, 0x30));
            /* The empty asms keep these stores ahead of the loads after them. */
            **(s128 **)(layout + 0x13C) = quat.q;
            __asm__("" : "+m"(quat));
            t.x = F(P(P(o, 0), 0x114), 0x70);
            t.y = 0.0f;
            t.z = F(P(P(o, 0), 0x114), 0x74);
            t.w = 0.0f;
            ((Pair *)&offset)->lo = ((Pair *)&t)->lo;
            hi = ((Pair *)&t)->hi;
            __asm__("" : "+r"(hi));
            ((Pair *)&offset)->hi = hi;
            v = &offset;
            __asm__("" : "+r"(v));
            rotate(v, P(layout, 0x13C));
            subtract(P(layout, 0x134), o + 0x20, &offset);
            quatPosToMatrix(P(layout, 0x158), P(layout, 0x13C), P(layout, 0x134));
            UpdateLayoutClassGeometry(layout);
        }
    } else {
        clearEntry(B_0018AD70[idx].layout);
    }
}

/* Places a new ripple and starts its splash. Loading the layout quaternion pointer through q before the first
 * quatRotateVector gets the right temps; the copies pq/pp of p give the Original's scheduling. */
static void start_ripple(char *p, int i)
{
    float dir[4] __attribute__((aligned(16)));
    Ofs ofs __attribute__((aligned(16)));
    char *pq;
    char *lay = GetLayoutClass(B_0018AD78[i * 5]);
    char *q;
    char *w;
    Ofs t;
    char *pp;

    vecClear(p + 0x50);
    q = p + 0x60;
    vecClear(q);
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
    vecAdd((float *)(p + 0x40), *(float **)(lay + 0x134), (float *)&ofs);
    *(s128 *)(pq + 0x20) = *(s128 *)(p + 0x40);
    quatRotateVectorP(dir, (float *)*(int *)(lay + 0x13C), ZUnitVector);
    *(float *)(p + 0x34) = -dir[0];
    *(int *)(p + 0x38) = 0;
    *(float *)(p + 0x30) = dir[2];
    *(int *)(p + 0x3C) = 0;
    *(int *)(p + 0x18) = 0;
    *(float *)(pp + 0x1C) = iosGetATan2fExact(-dir[0], dir[2]);
    spawn_particles((Spawner *)p);
}

/* Picks a random point around the ripple and finds the water surface there. */
static int find_ripple_surface(char *p, int i)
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
    vecAdd(pos, (float *)(p + 0x20), ofs);
    d = 0.1f;
    y = *(float *)(p + 0x24);
    return GetWaterSurfacePositionY(out, pos, gcGlobalVar.waterFinder, y + d, y - d);
}

/* Builds the arrow water effect: 25 leaf-like ripple entries, the particle entries and the B_0018AD70 slots.
 * Loading the position through a union with pointer members keeps it after the w+8 store, reading the 0x1C pointer
 * before base is stored keeps it between the lq and the sq, and the do/while (0) gives the Original's store order. */
void arrowWaterInit(char *obj)
{
    s128 base;
    char *lp;
    char *w;
    char *ew;
    char *p;
    char *arr;
    char *end;
    char *q;
    char *ent;
    float f20;
    float f21;
    int n;
    int i;
    int k;
    char *e;

    n = 0x18;
    w = ((char *(*)(void))getSpecialEffectObjWork)();
    ew = w + 0x10;
    *(char **)(w + 4) = w + 0x170;
    *(char **)w = ew;
    init_effect_work((EditWork *)ew, obj);
    k = *(int *)(ew + 0xF4);
    arr = *(char **)(w + 4);
    end = arr + (k << 7);
    p = arr;
    *(char **)(w + 8) = end;
    {
        s128 pos = ((union { s128 q; char *p[4]; } *)(obj + 0x20))->q;

        lp = *(char **)(obj + 0x1C);
        base = pos;
    }
    f20 = *(float *)(lp + 0x34);
    f21 = *(float *)(lp + 0x38);
    do {
        AI_GetRandomCircleOfsXZ(p + 0x20, f20, f21);
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%1)\n"
                             :
                             : "r"(&base), "r"(p + 0x20)
                             : "memory");
        iosGetSinCosf(p + 0x30, iosGetRandom() * 6.2831854f);
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(p + 0x50) : "memory");
        q = p + 0x60;
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
        do {
            *(int *)(q + 0x18) = 1;
            n--;
            *(int *)(q + 0x14) = 0;
            *(int *)(q + 0x10) = 0;
            *(int *)(p + 8) = 0;
            *(int *)(p + 0xC) = 0;
            *(int *)(p + 0x14) = 0;
        } while (0);
        *(float *)(p + 0x10) = 1.0f;
        *(int *)(p + 0x18) = 0;
        {
            s128 t = *(s128 *)(p + 0x20);
            int hd;
            *(int *)(p + 4) = 0;
            *(s128 *)(p + 0x40) = t;
            hd = *(int *)w;
            __asm__("");
            *(int *)p = hd;
        }
        *(float *)(p + 8) = iosGetRandom();
        p += 0x80;
    } while (n >= 0);
    e = ew + 0x120;
    ent = end;
    i = 0;
    *(char **)(e + 4) = ent;
    if (*(int *)e > 0) {
        do {
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(ent) : "memory");
            *(int *)(ent + 0x38) = 0;
            *(int *)(ent + 0x20) = 0;
            *(int *)(ent + 0x24) = 0;
            *(int *)(ent + 0x28) = 0;
            *(int *)(ent + 0x30) = 0;
            *(int *)(ent + 0x2C) = 0;
            {
                int c = i < *(int *)e - 1;
                i++;
                if (c)
                    *(int *)(ent + 0x38) = (int)(ent + 0x40);
                else
                    *(int *)(ent + 0x38) = 0;
            }
            ent += 0x40;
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
void arrowWaterMain(char *obj)
{
    int *work = getSpecialEffectObjWork(obj);
    char *w = (char *)work[0];
    char *ripples = (char *)work[1];
    char *groups = (char *)work[2];
    char *d = getEditWorkInitData(*(int *)(*(char **)(obj + 0x1C) + 8));
    char *group = groups;
    char *ripple;
    int i;
    int j;

    WI(0x118) = 0;
    WI(0x11C) = 0;
    for (i = 0; i < WI(0xF4); i++) {
        if (isNew(i))
            start_ripple(ripples + i * 0x80, i);
    }
    collect_motion_nodes(obj, w, ripples);
    WF(0xFC) = DF(0x10);
    WF(0x100) = DF(0x14);
    WF(0x104) = DF(0x18);
    WF(0x108) = DF(0x1C);
    WF(0x10C) = DF(0x20);
    WF(0x110) = DF(0x24);
    /* Place one waiting ripple per frame, taking turns from the cursor at +0x150. */
    j = WI(0x150);
    for (i = 0; i < WI(0xF4); i++, j++) {
        if (j >= WI(0xF4))
            j = 0;
        if (B_0018AD70[j].on != 0 && B_0018AD70[j].needsPlace != 0) {
            B_0018AD70[j].needsPlace = find_ripple_surface(ripples + j * 0x80, j);
            WI(0x150) = j + 1;
            break;
        }
    }
    for (i = 0, ripple = ripples; i < WI(0xF4); i++, ripple += 0x80) {
        if (B_0018AD70[i].on != 0) {
            update_leaf(ripple);
            place_ripple_layout(ripple, i);
            WI(0x118)++;
        }
    }
    for (i = 0; i < WI(0x120); i++, group += 0x40)
        update_particle((WaveList *)(w + 0x120), (Wave *)group);
    draw_particles(obj, w, ripples, d, groups);
    {
        int k;

        for (k = 0; k < 25; k++) {
            B_0018AD70[k].prev = B_0018AD70[k].on;
            if (B_0018AD70[k].on != 0)
                B_0018AD70[k].t += gcGlobalVar.dt;
        }
    }
}

static inline char *dldResolveSize(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* Returns the work size of a fallen leaf effect. */
int getFallenLeafSize(int *obj)
{
    int *res = (int *)dldResolveSize((unsigned int *)&obj[7]);
    register int base __asm__("$5");
    int n;
    base = 0x170;
    n = obj[12] != 0 ? obj[15] : obj[10] * obj[11];
    base = (n << 7) + base;
    __asm__ volatile("" : "+r"(base));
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

int getArrowWaterSize(char *a)
{
    unsigned int *h = (unsigned int *)(a + 0x1C);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol)
                  ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
                  : 0;
    return (*(int *)(p + 8) << 6) + 0xDF0;
}
