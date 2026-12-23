/* nico_beard: the beard chain update. nico_BeardNext steps one node: it resolves the
   beard parameters, moves the node toward its rest direction under gravity and wind,
   casts the collision rays (func_00125128 with the func_00125278 callback) and stores
   the corrected node quaternion. nico_BeardLast runs it for the last node, then moves
   the chain's tip work to the end of that node's bone. Built with -fno-strict-aliasing:
   nico_BeardNext's Original keeps the int store to D_0017B8C0 ahead of the float
   parameter loads, which gcc only does when the two may alias. */

#include "gamecore/nico_beard.h"

extern GlobalVar gcGlobalVar;
extern int D_0017B8BC;
extern int D_0017B8C0;
extern Vec4 B_001A5B40;
extern const F4 RO_00181750;
extern int DldSysUndefSymbol;
extern CharacterClass *GetCharacterClass(int);
extern char *GetLayoutClass(int);
extern int GetLayoutParentObj(char *);
extern char **GetAnimationClass(int);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, int, int, int, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
static void func_00125128(Vec4 *p, void *hit, float radius, Vec4 *n, BeardWork *bw, BeardWork *next, float len, Vec4 *from,
                          Vec4 *to);
extern long *GetCollisionDBAttributeAdr(void *);
static int func_00125278();
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern float iosGetACosfExact(float);
extern float adjustAnglePI(float);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern int GetLimitationQuaternion(void *, void *, float);
extern void GetMotionMatrix(char *, Vec4 *, char *, Vec4 *, int, int);
extern void GetMotionNodeQuaternionPos(float *, float *, int, int, int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void vsub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vsub3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vmul3(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void vzero(void *d)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

static inline void normalize3(void *v)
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

static inline float length3(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void normalize4(void *v)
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

static inline void quatDirY(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline void quatDirZ(void *d, void *q)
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
                         : : "r"(d), "r"(q) : "memory");
}

static inline void quatMul(void *d, void *a, void *b)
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

#define BONE_SCALE(arg) ((float *)(*(char **)((arg)->unk10 + 8) + (arg)->index * 0x40 + 0x10))

static inline void vecSubXYZ(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vecScaleXYZ(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecZero(float *dst)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(dst) : "memory");
}

/* Updates the beard chain's root node. */
void nico_BeardTop(BeardArg *arg)
{
    BeardWork *beard = GetCharacterClass(arg->chara)->beard;
    float *pos = (float *)&beard->pos;

    D_0017B8BC = 0;
    if (beard->initialized) {
        vecSubXYZ(beard->vel.f, (float *)(arg->matrices + arg->index * 0x40 + 0x30), pos);
        vecScaleXYZ(beard->vel.f, beard->vel.f, gcGlobalVar.unk194);
    } else {
        vecZero(beard->vel.f);
        beard->initialized = 1;
    }
    beard->pos.q = ((Vec4 *)(arg->matrices + arg->index * 0x40 + 0x30))->q;
    beard->unk10.q = arg->unkC[arg->index].q;
    beard->unk20.q = arg->unk4[arg->index].q;
    { int *p = &D_0017B8BC; D_0017B8C0 = 0; (*p)++; }
}

void nico_BeardNext(BeardArg *arg)
{
    struct {
        F4 ro;          /* sp10 */
        Vec4 tgt;       /* sp20 */
        Vec4 a30;
        Vec4 a40;
        Vec4 a50;
        Vec4 a60;
        Vec4 dir;       /* sp70 */
        Vec4 a80;
        Vec4 a90;
        Vec4 aA0;
        Vec4 aB0;
        Vec4 aC0;
        Vec4 aD0;
        Vec4 aE0;
        Vec4 aF0;
        Vec4 a100;
        Vec4 a110;
        Vec4 hit[5];    /* sp120 */
    } L;
    int chara = arg->chara;
    BeardWork *base = GetCharacterClass(chara)->beard;
    BeardParam *prm = (BeardParam *)dldResolve(arg->unk18);
    BeardWork *bw;
    BeardWork *prev;
    BeardWork *next;
    float s4;
    float s8;
    float limit;
    float r;
    float rb;
    float len;
    float len2;
    int hit;
    void *cb;
    Vec4 *q;
    Vec4 *dir;

    bw = base + D_0017B8BC;
    L.ro = RO_00181750;
    prev = bw - 1;
    next = bw + 1;
    s4 = prm->unk4;
    s8 = prm->unk8;
    limit = prm->unkC;
    if (bw->initialized) {
        vsub3(&bw->vel, arg->matrices + arg->index * 0x40 + 0x30, &bw->pos);
        scale3(&bw->vel, &bw->vel, gcGlobalVar.unk194);
        bw->vel.f[3] = 1.0f;
        bw->pos.q = ((Vec4 *)(arg->matrices + arg->index * 0x40 + 0x30))->q;
        vsub(&L.a30, &bw->pos, &next->pos);
        normalize3(&L.a30);
        scale3(&L.a30, &L.a30, s4);
        scale3(&L.a40, &L.ro, s4);
        vadd3(&L.a50, &L.a30, &L.a40);
        scale3(&L.a60, &next->vel, s8);
        vadd3(&L.a50, &L.a50, &L.a60);
        scale3(&L.a50, &L.a50, gcGlobalVar.unk190);
        if (D_0017B8C0)
            vadd3(&L.a50, &L.a50, &B_001A5B40);
        vadd3(&L.tgt, &L.a50, &next->pos);
        D_0017B8C0 = 0;
        dir = &L.dir;
        r = prm->unk10;
        if (r != 0.0f) {
            float d = 3.0f;

            hit = 0;
            vsub(dir, &L.tgt, &bw->pos);
            normalize3(dir);
            scale3(&L.tgt, dir, length3(BONE_SCALE(arg)));
            vmul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len = length3(&L.tgt);
            vadd3(&L.tgt, &L.tgt, &bw->pos);
            quatDirY(&L.aC0, &bw->unk10);
            scale3(&L.aC0, &L.aC0, -1.0f);
            scale3(&L.aA0, &L.aC0, d);
            vadd3(&L.aA0, &L.aA0, &L.tgt);
            scale3(&L.aB0, &L.aC0, -r);
            vadd3(&L.aB0, &L.aB0, &L.tgt);
            L.aA0.f[3] = 1.0f;
            L.aB0.f[3] = 1.0f;
            if (GetLayoutParentObj(GetLayoutClass(chara)))
                hit = ClipCollisionDirectCallBackOneObj(&L.aD0, &L.aA0, &L.aB0,
                    GetCharacterClass(GetLayoutParentObj(GetLayoutClass(chara)))->unk5B4, 0, 0, 0, 0);
            if (hit)
                func_00125128(&L.tgt, &L.aD0, r, &L.aC0, bw, next, len, &L.aA0, &L.aB0);
            else
                __asm__ __volatile__("");
        }

        rb = prm->unk14;
        if (rb != 0.0f) {
            float d = 3.0f;
            float r2;

            {
                char *an;
                r2 = rb;
                an = *GetAnimationClass(chara);
                cb = 0;
                if (!(((*(unsigned int *)(an + 0x68)) >> 8) & 1))
                    cb = func_00125278;
            }
            vsub(dir, &L.tgt, &bw->pos);
            normalize3(dir);
            scale3(&L.tgt, dir, length3(BONE_SCALE(arg)));
            vmul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len2 = length3(&L.tgt);
            vadd3(&L.tgt, &L.tgt, &bw->pos);
            quatDirY(&L.aF0, &bw->unk10);
            scale3(&L.aD0, &L.aF0, d);
            vadd3(&L.aD0, &L.aD0, &L.tgt);
            scale3(&L.aE0, &L.aF0, -rb);
            vadd3(&L.aE0, &L.aE0, &L.tgt);
            L.aD0.f[3] = 1.0f;
            L.aE0.f[3] = 1.0f;
            if (ClipCollisionDirectCallBack(L.hit, &L.aD0, &L.aE0, gcGlobalVar.unk238, 0, 0, 0, cb, 0))
                func_00125128(&L.tgt, L.hit, rb, &L.aF0, bw, next, len2, &L.aD0, &L.aE0);

            vsub(dir, &L.tgt, &bw->pos);
            normalize3(dir);
            scale3(&L.tgt, dir, length3(BONE_SCALE(arg)));
            vmul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len2 = length3(&L.tgt);
            vadd3(&L.tgt, &L.tgt, &bw->pos);
            scale3(&L.aE0, dir, r2);
            vadd3(&L.aE0, &L.aE0, &L.tgt);
            L.aE0.f[3] = 1.0f;
            if (ClipCollisionDirectCallBack(L.hit, bw, &L.aE0, gcGlobalVar.unk238, 0, 0, 0, cb, 0))
                func_00125128(&L.tgt, L.hit, rb, &L.aF0, bw, next, len2, &bw->pos, &L.aE0);
        }

        vsub(dir, &L.tgt, &bw->pos);
        normalize3(dir);
        scale3(dir, dir, -1.0f);
        L.dir.f[3] = 1.0f;
        quatDirY(&L.a80, &prev->unk10);
        GetQuaternionByAxisDirZY(&L.a90, dir, &L.a80);
        DivQuaternion(&arg->unk4[arg->index], &L.a90, &prev->unk10);
        normalize4(&arg->unk4[arg->index]);
        SetQuaternionByAxisRotateV(&arg->unk4[arg->index], (int)(adjustAnglePI(iosGetACosfExact(arg->unk4[arg->index].f[3]) * 2.0f) * 32768.0f / 3.1415926f), &arg->unk4[arg->index]);
        normalize4(&arg->unk4[arg->index]);
        DivQuaternion(&L.a100, &arg->unk4[arg->index], &bw->unk20);
        normalize4(&L.a100);
        SetQuaternionByAxisRotateV(&L.a100, (int)(adjustAnglePI(iosGetACosfExact(L.a100.f[3]) * 2.0f) * 32768.0f / 3.1415926f), &L.a100);
        normalize4(&arg->unk4[arg->index]);
        GetLimitationQuaternion(&L.a100, &L.a100, limit * 0.017453293f * 2.0f * gcGlobalVar.unk190);
        quatMul(&arg->unk4[arg->index], &bw->unk20, &L.a100);
        normalize4(&arg->unk4[arg->index]);
        if (GetLimitationQuaternion(&arg->unk4[arg->index], &arg->unk4[arg->index], prm->unk0 * 0.017453293f * 2.0f))
            vzero(&bw->unk30);
        normalize4(&arg->unk4[arg->index]);
        GetMotionMatrix(arg->matrices, arg->unkC, arg->unk10, arg->unk4, arg->unkB4, arg->unkB8);
    } else {
        vzero(&bw->vel);
        bw->pos.q = ((Vec4 *)(arg->matrices + arg->index * 0x40 + 0x30))->q;
        vzero(&bw->unk30);
        bw->initialized = 1;
    }
    bw->unk10.q = arg->unkC[arg->index].q;
    bw->unk20.q = arg->unk4[arg->index].q;
    D_0017B8BC++;
}

void nico_BeardLast(BeardArg *arg)
{
    int chara = arg->chara;
    BeardWork *beard = GetCharacterClass(chara)->beard;
    Vec4 t;
    Vec4 q;
    Vec4 pos;

    nico_BeardNext(arg);
    beard += D_0017B8BC;
    GetMotionNodeQuaternionPos(q.f, pos.f, chara, arg->index, 1);
    quatDirZ(t.f, q.f);
    scale3(t.f, t.f, length3(BONE_SCALE(arg)));
    vmul3(t.f, t.f, GetLayoutClass(chara) + 0x90);
    vadd3(t.f, t.f, pos.f);
    if (beard->initialized) {
        vsub3(beard->vel.f, t.f, beard->pos.f);
        scale3(beard->vel.f, beard->vel.f, gcGlobalVar.unk194);
        beard->vel.f[3] = 1.0f;
    } else {
        vzero(beard->vel.f);
        beard->initialized = 1;
    }
    beard->pos.q = t.q;
}

static inline float vecDot(float *a, float *b)
{
    float dot;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

static inline void normalizeTo(float *dst, float *src)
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

/* Moves the node out of the surface it hit (normal n) and back to its distance from the node before. */
static void func_00125128(Vec4 *p, void *hit, float radius, Vec4 *n, BeardWork *bw, BeardWork *next, float len, Vec4 *from,
                          Vec4 *to)
{
    Vec4 tmp;
    Vec4 nd;
    float dot;

    D_0017B8C0 = 1;
    vsub3(&B_001A5B40, p, next);
    normalizeTo(nd.f, B_001A5B40.f);
    dot = vecDot(nd.f, n->f);
    scale3(&B_001A5B40, n, length3(&B_001A5B40) * -__builtin_fabsf(dot));
    B_001A5B40.f[3] = 1.0f;
    scale3(&tmp, n, radius);
    vadd3((char *)hit + 0x40, (char *)hit + 0x40, &tmp);
    vsub3(p, (char *)hit + 0x40, bw);
    normalizeTo(p->f, p->f);
    scale3(p, p, len);
    vadd3(p, p, bw);
    p->f[3] = 1.0f;
}

static int func_00125278(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x64000000;
}
