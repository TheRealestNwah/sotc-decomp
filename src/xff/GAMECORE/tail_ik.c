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
extern char *GetCharacterClass(int);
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

static inline void quatToMatrix(Vec4 *m, Vec4 *q)
{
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
                         : : "r"(m), "r"(q) : "memory");
}

static inline void setTrans(Vec4 *m, Vec4 *p)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(p) : "memory");
}

static inline void matInverse(Vec4 *dst, Vec4 *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(Vec4 *out, Vec4 *m, Vec4 *v)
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

static inline void normalize3(Vec4 *v)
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

static inline void scale3(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void scale4(Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void normalize4(Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void normalize4nc(Vec4 *v)
{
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
}

static inline void quatMul(Vec4 *out, Vec4 *a, Vec4 *b)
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

static inline float dot4(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp4(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void calcMatrix(TailCtrl *a)
{
    GetMotionMatrixOfTargetFromParent(a->unk8, a->unkC, a->unk10, a->unk4, a->unkB4, a->unkB8, a->unk14);
}

static inline void mkmat(float *mm, char *q, char *t)
{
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
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(mm), "r"(t));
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
    TailWork *t = *(TailWork **)(GetCharacterClass(chara) + 0x1118);
    float *lim = (float *)dldResolve(a->unk18);

    if (t->unk3C0 != 0) {
        if (((*(TailFlags **)(GetCharacterClass(chara) + 0x1C0))->unk68 >> 3) & 1) {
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
            __asm__("" : "+f"(one)); /* the 1.0f below is built again */
            pos->f[3] = one;
            quatToMatrix(m, prev);
            setTrans(m, pos);
            matInverse(inv, m);
            matApply(&v, inv, target);
            normalize3(&v);
            scale3(&v, -1.0f);
            v.f[3] = 1.0f;
            GetDifferencialQuaternionWithNoRegularize((Vec4 *)&qs, &v, &ZUnitVector, &YUnitVector);
            q = (Vec4 *)&qs;
            normalize4nc(q);
            limit = limit * 0.017453293f;
            GetLimitationQuaternion(&a->unk4[a->unk14], q, limit + limit);
            quatMul(ROT(t), ROT(t) - 1, &a->unk4[a->unk14]);
            normalize4(ROT(t));
            VEL(t).q = a->unk4[a->unk14].q;
            calcMatrix(a);
        } else {
            float ratio = t->unk3C8;

            if (0.0f < ratio) {
                Vec4 *node = &NODE(a);
                Vec4 *vel = &VEL(t);

                m[0].q = node->q;
                d.f = dot4(vel, &m[0]);
                if (d.i < 0)
                    scale4(&m[0], -1.0f);
                lerp4(node, vel, &m[0], ratio);
                normalize4(&a->unk4[a->unk14]);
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
    char *ik = *(char **)(GetCharacterClass(*obj) + 0x1118);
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
    __asm__("" : "+r"(nodeIndex) : "r"(vector));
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
                         : : "r"((char *)((*nodeIndex << 4) + (int)ik) + 0x290), "r"(L.mat), "r"(vector) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"((char *)((*nodeIndex << 4) + (int)ik) + 0x10) : "memory");
    nico_calcTailGenealogicalNodeNext((TailCtrl *)obj);
    *(int *)(nv + 0x3C0) = 1;
}
