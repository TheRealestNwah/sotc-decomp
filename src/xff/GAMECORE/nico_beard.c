/* nico_beard: the beard chain update. nico_BeardNext steps one node: it resolves the
   beard parameters, moves the node toward its rest direction under gravity and wind,
   casts the collision rays (pushBeardNodeOut with the beardColJudge callback) and stores
   the corrected node quaternion. nico_BeardLast runs it for the last node, then moves
   the chain's tip work to the end of that node's bone. Built with -fno-strict-aliasing:
   nico_BeardNext's Original keeps the int store to D_0017B8C0 ahead of the float
   parameter loads, which gcc only does when the two may alias. */

#include "port.h"
#include "vu0.h"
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
static void pushBeardNodeOut(Vec4 *p, void *hit, float radius, Vec4 *n, BeardWork *bw, BeardWork *next, float len,
                             Vec4 *from,
                             Vec4 *to);
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
static int beardColJudge();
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

#define BONE_SCALE(arg) ((float *)(*(char **)((arg)->unk10 + 8) + (arg)->index * 0x40 + 0x10))

/* Updates the beard chain's root node. */
void nico_BeardTop(BeardArg *arg)
{
    BeardWork *beard = GetCharacterClass(arg->chara)->beard;
    float *pos = (float *)&beard->pos;

    D_0017B8BC = 0;
    if (beard->initialized) {
        vu0_sub3(beard->vel.f, (float *)(arg->matrices + arg->index * 0x40 + 0x30), pos);
        vu0_scale3(beard->vel.f, beard->vel.f, gcGlobalVar.unk194);
    } else {
        vu0_clear(beard->vel.f);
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
        vu0_sub3(&bw->vel, arg->matrices + arg->index * 0x40 + 0x30, &bw->pos);
        vu0_scale3(&bw->vel, &bw->vel, gcGlobalVar.unk194);
        bw->vel.f[3] = 1.0f;
        bw->pos.q = ((Vec4 *)(arg->matrices + arg->index * 0x40 + 0x30))->q;
        vu0_sub4(&L.a30, &bw->pos, &next->pos);
        vu0_unit3(&L.a30);
        vu0_scale3(&L.a30, &L.a30, s4);
        vu0_scale3(&L.a40, &L.ro, s4);
        vu0_add3(&L.a50, &L.a30, &L.a40);
        vu0_scale3(&L.a60, &next->vel, s8);
        vu0_add3(&L.a50, &L.a50, &L.a60);
        vu0_scale3(&L.a50, &L.a50, gcGlobalVar.unk190);
        if (D_0017B8C0)
            vu0_add3(&L.a50, &L.a50, &B_001A5B40);
        vu0_add3(&L.tgt, &L.a50, &next->pos);
        D_0017B8C0 = 0;
        dir = &L.dir;
        r = prm->unk10;
        if (r != 0.0f) {
            float d = 3.0f;

            hit = 0;
            vu0_sub4(dir, &L.tgt, &bw->pos);
            vu0_unit3(dir);
            vu0_scale3(&L.tgt, dir, vu0_length3(BONE_SCALE(arg)));
            vu0_mul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len = vu0_length3(&L.tgt);
            vu0_add3(&L.tgt, &L.tgt, &bw->pos);
            vu0_axisY(&L.aC0, &bw->unk10);
            vu0_scale3(&L.aC0, &L.aC0, -1.0f);
            vu0_scale3(&L.aA0, &L.aC0, d);
            vu0_add3(&L.aA0, &L.aA0, &L.tgt);
            vu0_scale3(&L.aB0, &L.aC0, -r);
            vu0_add3(&L.aB0, &L.aB0, &L.tgt);
            L.aA0.f[3] = 1.0f;
            L.aB0.f[3] = 1.0f;
            if (GetLayoutParentObj(GetLayoutClass(chara)))
                hit = ClipCollisionDirectCallBackOneObj(&L.aD0, &L.aA0, &L.aB0,
                    GetCharacterClass(GetLayoutParentObj(GetLayoutClass(chara)))->unk5B4, 0, 0, 0, 0);
            if (hit)
                pushBeardNodeOut(&L.tgt, &L.aD0, r, &L.aC0, bw, next, len, &L.aA0, &L.aB0);
            else
                ASM_BARRIER_VOLATILE("");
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
                    cb = beardColJudge;
            }
            vu0_sub4(dir, &L.tgt, &bw->pos);
            vu0_unit3(dir);
            vu0_scale3(&L.tgt, dir, vu0_length3(BONE_SCALE(arg)));
            vu0_mul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len2 = vu0_length3(&L.tgt);
            vu0_add3(&L.tgt, &L.tgt, &bw->pos);
            vu0_axisY(&L.aF0, &bw->unk10);
            vu0_scale3(&L.aD0, &L.aF0, d);
            vu0_add3(&L.aD0, &L.aD0, &L.tgt);
            vu0_scale3(&L.aE0, &L.aF0, -rb);
            vu0_add3(&L.aE0, &L.aE0, &L.tgt);
            L.aD0.f[3] = 1.0f;
            L.aE0.f[3] = 1.0f;
            if (ClipCollisionDirectCallBack(L.hit, &L.aD0, &L.aE0, gcGlobalVar.unk238, 0, 0, 0, cb, 0))
                pushBeardNodeOut(&L.tgt, L.hit, rb, &L.aF0, bw, next, len2, &L.aD0, &L.aE0);

            vu0_sub4(dir, &L.tgt, &bw->pos);
            vu0_unit3(dir);
            vu0_scale3(&L.tgt, dir, vu0_length3(BONE_SCALE(arg)));
            vu0_mul3(&L.tgt, &L.tgt, GetLayoutClass(chara) + 0x90);
            len2 = vu0_length3(&L.tgt);
            vu0_add3(&L.tgt, &L.tgt, &bw->pos);
            vu0_scale3(&L.aE0, dir, r2);
            vu0_add3(&L.aE0, &L.aE0, &L.tgt);
            L.aE0.f[3] = 1.0f;
            if (ClipCollisionDirectCallBack(L.hit, bw, &L.aE0, gcGlobalVar.unk238, 0, 0, 0, cb, 0))
                pushBeardNodeOut(&L.tgt, L.hit, rb, &L.aF0, bw, next, len2, &bw->pos, &L.aE0);
        }

        vu0_sub4(dir, &L.tgt, &bw->pos);
        vu0_unit3(dir);
        vu0_scale3(dir, dir, -1.0f);
        L.dir.f[3] = 1.0f;
        vu0_axisY(&L.a80, &prev->unk10);
        GetQuaternionByAxisDirZY(&L.a90, dir, &L.a80);
        DivQuaternion(&arg->unk4[arg->index], &L.a90, &prev->unk10);
        vu0_normalize4(&arg->unk4[arg->index]);
        SetQuaternionByAxisRotateV(&arg->unk4[arg->index], (int)(adjustAnglePI(iosGetACosfExact(arg->unk4[arg->index].f[3]) * 2.0f) * 32768.0f / 3.1415926f), &arg->unk4[arg->index]);
        vu0_normalize4(&arg->unk4[arg->index]);
        DivQuaternion(&L.a100, &arg->unk4[arg->index], &bw->unk20);
        vu0_normalize4(&L.a100);
        SetQuaternionByAxisRotateV(&L.a100, (int)(adjustAnglePI(iosGetACosfExact(L.a100.f[3]) * 2.0f) * 32768.0f / 3.1415926f), &L.a100);
        vu0_normalize4(&arg->unk4[arg->index]);
        GetLimitationQuaternion(&L.a100, &L.a100, limit * 0.017453293f * 2.0f * gcGlobalVar.unk190);
        vu0_quatMul(&arg->unk4[arg->index], &bw->unk20, &L.a100);
        vu0_normalize4(&arg->unk4[arg->index]);
        if (GetLimitationQuaternion(&arg->unk4[arg->index], &arg->unk4[arg->index], prm->unk0 * 0.017453293f * 2.0f))
            vu0_clear(&bw->unk30);
        vu0_normalize4(&arg->unk4[arg->index]);
        GetMotionMatrix(arg->matrices, arg->unkC, arg->unk10, arg->unk4, arg->unkB4, arg->unkB8);
    } else {
        vu0_clear(&bw->vel);
        bw->pos.q = ((Vec4 *)(arg->matrices + arg->index * 0x40 + 0x30))->q;
        vu0_clear(&bw->unk30);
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
    vu0_axisZ(t.f, q.f);
    vu0_scale3(t.f, t.f, vu0_length3(BONE_SCALE(arg)));
    vu0_mul3(t.f, t.f, GetLayoutClass(chara) + 0x90);
    vu0_add3(t.f, t.f, pos.f);
    if (beard->initialized) {
        vu0_sub3(beard->vel.f, t.f, beard->pos.f);
        vu0_scale3(beard->vel.f, beard->vel.f, gcGlobalVar.unk194);
        beard->vel.f[3] = 1.0f;
    } else {
        vu0_clear(beard->vel.f);
        beard->initialized = 1;
    }
    beard->pos.q = t.q;
}

/* Moves the node out of the surface it hit (normal n) and back to its distance from the node before. */
static void pushBeardNodeOut(Vec4 *p, void *hit, float radius, Vec4 *n, BeardWork *bw, BeardWork *next, float len,
                             Vec4 *from,
                             Vec4 *to)
{
    Vec4 tmp;
    Vec4 nd;
    float dot;

    D_0017B8C0 = 1;
    vu0_sub3(&B_001A5B40, p, next);
    vu0_normalize3(nd.f, B_001A5B40.f);
    dot = vu0_dot3(nd.f, n->f);
    vu0_scale3(&B_001A5B40, n, vu0_length3(&B_001A5B40) * -__builtin_fabsf(dot));
    B_001A5B40.f[3] = 1.0f;
    vu0_scale3(&tmp, n, radius);
    vu0_add3((char *)hit + 0x40, (char *)hit + 0x40, &tmp);
    vu0_sub3(p, (char *)hit + 0x40, bw);
    vu0_normalize3(p->f, p->f);
    vu0_scale3(p, p, len);
    vu0_add3(p, p, bw);
    p->f[3] = 1.0f;
}

static int beardColJudge(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x64000000;
}
