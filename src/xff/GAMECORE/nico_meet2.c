#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Meet2 head IK Source group: nico_Meet2Main and its collision callback meet2ColJudge, in
   Original order.

   nico_Meet2Main: meeting-event head IK step. Blends the head toward the target over the
   parameter's interpolation, casts a collision ray with the meet2ColJudge callback, and on a
   hit builds the corrected orientation from the hit normal and clamps its euler angles. The
   second ray passes a70 through a pointer assigned in the argument list (a70p), the parent
   index is read twice instead of kept in a local, and cond is masked in a separate statement;
   together these give the Original's hit = 0 placement and flags register.

   meet2ColJudge: accepts every collision surface whose attribute class is not 0x30000000. */
#include "port.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec;

typedef struct {
    float rx, ry, rz;
    int pad;
    int init;
    int active;
    float blend;
} MeetEnt;

typedef struct {
    float scale;
    float time;
    float dist;
    float deg;
    int flag10;
    int flag14;
} MeetParam;

typedef struct {
    int obj;
    Vec *quats;
    void *p8;
    void *pC;
    char *skel;
    int idx;
    unsigned int *param;
    char pad1C[0x98];
    void *pB4;
    void *pB8;
} MeetWork;

extern char gcGlobalVar[];
extern int *DldSysUndefSymbol;
extern Vec ZUnitVector;
extern char *GetCharacterClass(int);
extern char **GetAnimationClass(int);
extern char *GetLayoutClass(int);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void GetMotionMatrixOfTargetFromParent(void *, void *, void *, void *, void *, void *, int);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int, int);
extern int ClipCollisionDirectCallBackDoubleSide(void *, void *, void *, void *, int, int, int, int, int (*)(void *), int);
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
static int meet2ColJudge(void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);

#define GV(o) (*(float *)(gcGlobalVar + (o)))

static inline float vlen(void *v)
{
    float d;

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v);
        EeReg r2 = {{0}};
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
#endif
    return d;
}

static inline char *dldParam(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void nico_Meet2Main(MeetWork *w)
{
    struct {
        Vec dirY;    /* 0x10 */
        Vec pos;     /* 0x20 */
        Vec toolq;   /* 0x30 */
        Vec tgt;     /* 0x40 */
        Vec q;       /* 0x50 */
        Vec dirZ;    /* 0x60 */
        Vec a70;
        Vec a80;
        Vec col;     /* 0x90 */
        Vec m[3];    /* 0xA0 */
        Vec hit;     /* 0xD0 */
        Vec dq;      /* 0xE0 */
        Vec aF0;
        Vec e0;      /* 0x100 */
        Vec e1;      /* 0x110 */
    } L;
    MeetParam *P;
    int obj;
    int **pp;
    char **anim;
    int idx;
    MeetEnt *E;
    int node;
    int idx64;
    int o16;
    char *nodes;
    float len;
    Vec *a70p;
    int cond;
    unsigned int flags;
    int hit;
    float lim;
    float d;
    float x;

    obj = w->obj;
    P = (MeetParam *)dldParam(w->param);
    pp = *(int ***)(GetCharacterClass(obj) + 0x1118);
    anim = GetAnimationClass(obj);
    idx = w->idx;
    E = (MeetEnt *)((char *)*pp + idx * 32);
    idx64 = idx << 6;
    node = *(int *)((char *)(idx64 + (int)*(char **)(w->skel + 8)) + 0x38);
    if (0.0f < E->blend) {
        if (0.0f < P->time)
            E->blend = E->blend - GV(0x190) / P->time;
        else
            E->blend = 0.0f;
        {
            float f = E->blend;
            if (!(0.0f <= f))
                f = 0.0f;
            E->blend = f;
        }
    }
    o16 = idx << 4;
    if (0.0f < E->blend) {
        GetEulerYXZFromQuaternion(&L.pos, (Vec *)((char *)w->quats + o16));
        x = E->rx * E->blend + L.pos.f[0] * (1.0f - E->blend);
        GetQuaternionByEulerYXZ((Vec *)((char *)w->quats + o16), x, L.pos.f[1], L.pos.f[2]);
    } else {
        ASM_BARRIER_VOLATILE("" : : : "memory");
    }
    GetMotionMatrixOfTargetFromParent(w->p8, w->pC, w->skel, w->quats, w->pB4, w->pB8, node);
    GetMotionMatrixOfTargetFromParent(w->p8, w->pC, w->skel, w->quats, w->pB4, w->pB8, w->idx);
    if (E->init == 0) {
        E->init = 1;
        goto end;
    }
    GetMotionNodeQuaternionPos(&L.q, &L.pos, obj, idx, 0);
    vu0_axisZ(&L.dirZ, &L.q);
    vu0_axisY(&L.dirY, &L.q);
    nodes = *(char **)(w->skel + 8);
    if (*(int *)((char *)(idx64 + (int)nodes) + 0x30) >= 0)
        vu0_scale3(&L.dirZ, &L.dirZ, vlen(nodes + *(int *)((char *)(idx64 + (int)nodes) + 0x30) * 64 + 0x10));
    else
        vu0_scale3(&L.dirZ, &L.dirZ, vlen(nodes + idx64 + 0x10));
    vu0_mul3(&L.dirZ, &L.dirZ, GetLayoutClass(obj) + 0x90);
    len = vlen(&L.dirZ);
    vu0_add3(&L.tgt, &L.dirZ, &L.pos);
    L.tgt.f[3] = 1.0f;
    hit = 0;
    ASM_BARRIER("" : "+r"(hit));
    GetMotionNodeQuaternionPosToolCoord(&L.toolq, &L.dirZ, obj, node, 0);
    flags = *(unsigned int *)(*anim + 0x68);
    cond = flags >> 3;
    cond = cond & 1;
    if (P->flag10 != 0 && ((flags >> 1) & 1))
        cond = 0;
    if (cond) {
        int r;
        vu0_scale3(&L.a70, &L.dirY, P->scale);
        vu0_add3(&L.a70, &L.a70, &L.tgt);
        vu0_scale3(&L.a80, &L.dirY, -P->dist);
        vu0_add3(&L.a80, &L.a80, &L.tgt);
        L.a70.f[3] = 1.0f;
        L.a80.f[3] = 1.0f;
        if (P->flag14 != 0)
            r = ClipCollisionDirectCallBackDoubleSide(&L.col, &L.a80, &L.a70, gcGlobalVar + 0x264, 1, 0, 0, 0,
                                                      meet2ColJudge, 0);
        else
            r = ClipCollisionDirectCallBackDoubleSide(&L.col, &L.a80, a70p = &L.a70, gcGlobalVar + 0x238, 1, 0, 0, 0,
                                                      meet2ColJudge, 0);
        if (r) {
            hit = 1;
            vu0_scale3(&L.dq, &L.dirY, P->dist);
            vu0_add3(&L.hit, &L.hit, &L.dq);
            vu0_sub3(&L.tgt, &L.hit, &L.pos);
            vu0_unit3(&L.tgt);
            vu0_scale3(&L.tgt, &L.tgt, len);
            vu0_add3(&L.tgt, &L.tgt, &L.pos);
            L.tgt.f[3] = 1.0f;
        }
    }
    if (hit) {
        {
            Vec *c = &L.col;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(c);
                vu0_store(EE_ADDR(o0, 0x0), 0);
            }
#else
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(c) : "memory");
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(c);
                EeReg o1 = EE_REG(&L.tgt);
                EeReg o2 = EE_REG(&L.pos);
                vu0_load(5, EE_ADDR(o1, 0x0));
                vu0_load(6, EE_ADDR(o2, 0x0));
                vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                vu0_store(EE_ADDR(o0, 0x0), 7);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(c), "r"(&L.tgt), "r"(&L.pos) : "memory");
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(c);
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
                vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
                vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
                vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
                vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
                vu0_store(EE_ADDR(o0, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : "+r"(c) : : "memory");
#endif
        }
        L.col.f[3] = 1.0f;
        {
            Vec *out = L.m;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(out);
                EeReg o1 = EE_REG(&L.toolq);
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
            __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : "+r"(out) : "r"(&L.toolq) : "memory");
#endif
        }
        vu0_clear(&L.hit);
        vu0_invert(L.m, L.m);
        vu0_apply(&L.col, L.m, &L.col);
        vu0_scale3(&L.col, &L.col, -1.0f);
        vu0_apply(&L.aF0, L.m, &L.dirY);
        GetDifferencialQuaternionWithNoRegularize(&L.dq, &L.col, &ZUnitVector, &ZUnitVector);
        vu0_normalize4(&L.dq);
        lim = P->deg * 0.0174532930f * GV(0x190);
        GetEulerYXZFromQuaternion(&L.e0, (Vec *)((char *)w->quats + o16));
        GetEulerYXZFromQuaternion(&L.e1, &L.dq);
        x = L.e1.f[0];
        d = x - L.e0.f[0];
        if (lim < d)
            x = L.e0.f[0] + lim;
        else if (d < -lim)
            x = L.e0.f[0] - lim;
        GetQuaternionByEulerYXZ((Vec *)((char *)w->quats + o16), x, L.e0.f[1], L.e0.f[2]);
        E->active = 1;
        E->blend = 1.0f;
    } else {
        if (E->active != 0)
            E->blend = 1.0f;
        E->active = 0;
    }
end:
    GetEulerYXZFromQuaternion(E, (Vec *)((char *)w->quats + o16));
}

static int meet2ColJudge(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x30000000;
}
