#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/tail_ik.h"

typedef union { s128 q; int i[4]; } U128;

typedef struct {
    char pad0[0x30];
    U128 pos;
} TailBone;

typedef struct {
    char pad0[0x190];
    float unk190;
} GlobalVar;

typedef struct {
    char pad0[0x68];
    unsigned int unk68;
} TailFlags;

typedef struct {
    Vec4 rot[0x14];
    Vec4 vel[0x14];
    Vec4 pos[0x14];
    int unk3C0;
    int unk3C4;
    float unk3C8;
} TailWork;

typedef struct { long long x, y; } Pair;

typedef float FVec4[4] __attribute__((aligned(16)));

typedef struct {
    char pad0[0x1C0];
    TailFlags *unk1C0;
    char pad1C4[0x1118 - 0x1C4];
    TailWork *tail;
} CharacterClass;

extern GlobalVar gcGlobalVar;
extern int D_0017B8C4; /* the tail node being handled */
extern int *DldSysUndefSymbol;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern Pair RO_00181790;
extern ObjCharacter *GetCharacterClass(int);
extern void GetMotionMatrixOfTargetFromRoot(Vec4 (*)[4], Vec4 *, int, Vec4 *, int, int, int);
extern void GetMotionMatrixOfTargetFromParent(Vec4 (*)[4], Vec4 *, int, Vec4 *, int, int, int);
extern void GetDifferencialQuaternionWithNoRegularize(Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern void GetLimitationQuaternion(Vec4 *, Vec4 *, float);

/* The node entries, with the index added first as in the Original. */
#define NODE(a) (*(Vec4 *)(((a)->unk14 << 4) + (int)(a)->unk4))
#define ROT(t) (D_0017B8C4 + (t)->rot)
#define VEL(t) (*(Vec4 *)((D_0017B8C4 << 4) + (int)(t) + 0x140))

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void normalize4nc(Vec4 *v)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        vu0_load(14, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 15);
    }
#else
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v));
#endif
}

static inline void calcMatrix(TailCtrl *a)
{
    GetMotionMatrixOfTargetFromParent(a->unk8, a->unkC, a->unk10, a->unk4, a->unkB4, a->unkB8, a->unk14);
}

static inline void mkmat(float *mm, char *q, char *t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(mm);
        EeReg o1 = EE_REG(q);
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
                         : : "r"(mm), "r"(q) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(mm);
        EeReg o1 = EE_REG(t);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(mm), "r"(t));
#endif
}

void nico_calcTailGenealogicalNodeHead(TailCtrl *a)
{
    int chara = a->chara;
    TailWork *t = ((CharacterClass *)GetCharacterClass(chara))->tail;
    TailFlags **f = &((CharacterClass *)GetCharacterClass(chara))->unk1C0;
    int *p = &D_0017B8C4;

    *p = 0;
    t->pos[0].q = ((TailBone *)a->unk8)[a->unk14].pos.q;
    ((U128 *)(*p * 16 + (int)t))->q = ((U128 *)a->unkC)[a->unk14].q;
    t->vel[*p].q = ((U128 *)a->unk4)[a->unk14].q;
    GetMotionMatrixOfTargetFromRoot(a->unk8, a->unkC, a->unk10, a->unk4, a->unkB4, a->unkB8, a->unk14);
    if (((*f)->unk68 >> 3) & 1) {
        t->unk3C4 = 1;
        t->unk3C8 = 1.0f;
    } else {
        if (0.0f < t->unk3C8) {
            t->unk3C8 = t->unk3C8 - gcGlobalVar.unk190 / 3.0f;
            t->unk3C8 = (0.0f <= t->unk3C8) ? t->unk3C8 : 0.0f;
        }
        t->unk3C4 = 0;
    }
    D_0017B8C4++;
}

/* Bends the tail of the character in a at the next node (D_0017B8C4): with the character's flag set the node turns
 * towards the target position from its parent, at most *lim degrees either way; otherwise it eases from the stored
 * rotation by unk3C8, or takes the motion's own. Needs -fno-strict-aliasing (config/ee_cflags.json). */
void nico_calcTailGenealogicalNodeNext(TailCtrl *a)
{
    Vec4 m[4];
    Vec4 inv[4];
    Vec4 v;
    s128 qs;
    union {
        float f;
        int i;
    } d;
    int chara = a->chara;
    TailWork *t = *(TailWork **)((char *)GetCharacterClass(chara) + 0x1118);
    float *lim = (float *)dldResolve(a->unk18);

    if (t->unk3C0 != 0) {
        if (((*(TailFlags **)(GetCharacterClass(chara)->anim))->unk68 >> 3) & 1) {
            Vec4 *rot;
            Vec4 *target;
            Vec4 *pos;
            Vec4 *prev;
            Vec4 *q;
            float limit;
            float one;

            calcMatrix(a);
            rot = ROT(t);
            target = rot + 0x29;
            prev = rot - 1;
            pos = rot + 0x28;
            limit = *lim;
            pos->q = a->unk8[a->unk14][3].q;
            one = 1.0f;
            ASM_BARRIER("" : "+f"(one)); /* the 1.0f below is built again */
            pos->f[3] = one;
            vu0_quatToRotation(m, prev);
            vu0_setTrans(m, pos);
            vu0_invert(inv, m);
            vu0_apply(&v, inv, target);
            vu0_unit3(&v);
            vu0_mulBy3(&v, -1.0f);
            v.f[3] = 1.0f;
            GetDifferencialQuaternionWithNoRegularize((Vec4 *)&qs, &v, &ZUnitVector, &YUnitVector);
            q = (Vec4 *)&qs;
            normalize4nc(q);
            limit = limit * 0.017453293f;
            GetLimitationQuaternion(&a->unk4[a->unk14], q, limit + limit);
            vu0_quatMul(ROT(t), ROT(t) - 1, &a->unk4[a->unk14]);
            vu0_normalize4(ROT(t));
            VEL(t).q = a->unk4[a->unk14].q;
            calcMatrix(a);
        } else {
            float ratio = t->unk3C8;

            if (0.0f < ratio) {
                Vec4 *node = &NODE(a);
                Vec4 *vel = &VEL(t);

                m[0].q = node->q;
                d.f = vu0_dot4(vel, &m[0]);
                if (d.i < 0)
                    vu0_mulBy4(&m[0], -1.0f);
                vu0_lerp4(node, vel, &m[0], ratio);
                vu0_normalize4(&a->unk4[a->unk14]);
                calcMatrix(a);
            } else {
                VEL(t).q = a->unk4[a->unk14].q;
            }
            t->pos[D_0017B8C4].q = a->unk8[a->unk14][3].q;
            ROT(t)->q = a->unkC[a->unk14].q;
        }
    } else {
        t->pos[D_0017B8C4].q = a->unk8[a->unk14][3].q;
        ROT(t)->q = a->unkC[a->unk14].q;
        VEL(t).q = a->unk4[a->unk14].q;
    }
    D_0017B8C4++;
}

int getSizeTailIKWork(void)
{
    return 0x3D0;
}

void initTailIKWork(int a, int b, char *p)
{
    *(int *)(p + 0x3C0) = 0;
    *(int *)(p + 0x3C8) = 0;
    *(int *)(p + 0x3C4) = 0;
}

void nico_calcTailGenealogicalNodeTail(int *obj)
{
    struct { FVec4 mat[4]; Pair v; } L;
    char *ik = *(char **)((char *)GetCharacterClass(*obj) + 0x1118);
    char *nv;
    int *nodeIndex;
    Pair *vector;
    float *m = L.mat[0];

    L.v = RO_00181790;
    nv = ik;
    mkmat(m, (char *)((D_0017B8C4 << 4) + (int)ik), (char *)((D_0017B8C4 << 4) + (int)ik) + 0x280);
    nodeIndex = &D_0017B8C4;
    vector = &L.v;
    /* Prepare the vector address before reloading the node index. */
    ASM_BARRIER("" : "+r"(nodeIndex) : "r"(vector));
    vu0_apply((char *)((*nodeIndex << 4) + (int)ik) + 0x290, L.mat, vector);
    vu0_clear((char *)((*nodeIndex << 4) + (int)ik) + 0x10);
    nico_calcTailGenealogicalNodeNext((TailCtrl *)obj);
    *(int *)(nv + 0x3C0) = 1;
}
