/* MANAGER Source group func_0007E9B8 .. ExecScriptLwsOrientClass: the LWS orient object, which
   plays an LWS scene's object animation on a character's nodes and on the sub-objects it creates.

   func_0007E9B8 (static)       blends the root shift/rotation and node rotations of one additional
                                motion into the outputs. res is pinned to $a2 around
                                GetMotionNS_RootInfo so its move is scheduled first.
   func_0007EF00 (static)       for each active additional motion whose resource matches the key,
                                calls func_0007E9B8 with a 1/activeCount share. Real structs with
                                indexed loops give the table/n load order; &e->ref is taken before
                                the state test; the call sits in the inline applyEntry, whose
                                parameter order sets the f14/t2 order.
   func_0007F138 (static)       applies the motion's root-dynamics mode (XZ, XZFIT,
                                NOROOTDYNAMICS_VEL_XZSTAB or default) to the root quaternion and
                                position. The empty asm in mulRotF flushes cse so the temporary
                                address is rebuilt after the call; reading r->unk13C through a
                                union in the XZ case (alias set 0) keeps the vector copy's sd
                                ahead of it, as -fno-strict-aliasing did.
   func_0007F5A0 (static)       dispatches a sub-object geometry update by its geometry type.
   func_0007F9E8 (static)       blends a sub-object rotation toward IdentityQuaternion by type. The
                                dot product is the DOT4 macro so its "r"(&tmp) operand refers to the
                                inlined frame directly; lerp4Out's extra "r"(out) input is needed.
   func_0007FD80 (static)       applies the LWS orient animation to the object's nodes and
                                sub-objects. Empty asm after ext = resolve() and after transform()
                                fix local-alloc's live ranges; pins cc ($19), ext ($17), lay ($6,
                                re-read only in the quatMul case) and blend ($f21). It calls
                                func_0007F5A0 through UpdateGeoFn, with the floats after the
                                fifth argument.
   GetLwsOrientWorkSize         work size of the object, its nodes and its sub-objects.
   func_00080860 (static)       creates the layout object, light or wind/part/cam animation for
                                each sub-object and links it to the group. The asm "m"(param)
                                keeps the one/link/two stores in field order; dp is pinned to $23.
   InitLwsOrientObj             allocates the class work and sub-object work, then initialises the
                                character object and the sub-objects. info is pinned to $23.
   IsLwsOrientRootNode          whether the resource has a root node (type 14).
   GetLwsOrientNodeNum          the node count without the root node.
   GetLwsOrientInitMotionPtr    the initial motion's animation resource.
   GetMotKToMotP                a motion's animation resource, or 0.
   ExecScriptLwsOrientClass     runs func_0007FD80 and, within the distance limit, the anime
                                table infos, then the child group manager. */
#include "port.h"
#include "object_class.h"
#include "vu0_ext.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

#ifdef TARGET_PC
#define PORT_func_0007F5A0_1(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, int, int, float, float, int, int, int, int))func_0007F5A0)(a0, a1, a2, a3, a5, a6, a4, a7, a8, a9)
#else
#define PORT_func_0007F5A0_1 ((UpdateGeoFn)func_0007F5A0)
#endif

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

/* A node of an animation resource: type 14 is the root node. */
typedef struct { int type; int pad[2]; } ResEnt;
typedef struct { char pad0[0x10]; ResEnt *entries; int count; } AnimRes;

typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; int count; char *data; } DldTable;

typedef struct {
    int flag;
    int type;
    int param;
} SubDef;

/* A sub-object's work, 0x50 bytes. */
typedef struct {
    int layout;
    int sub;
    char pad8[8];
    Vec4 s;
    Vec4 t;
    Vec4 r;
    Vec4 q;
} SubWork;

static const signed char D_0013F8A0[0x40] = {
    0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 0,
    0, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
};
static int D_00136C08 = 1;

extern int DldSysUndefSymbol;
extern Vec4 IdentityQuaternion;
extern Vec4 ZeroPoint;
extern s128 ZeroVector;
extern int MotRootDyn_ADDITIONAL;
extern int MotRootDyn_XZ;
extern int MotRootDyn_XZFIT;
extern int MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB;
extern char XUnitVector[];
extern char ZUnitVector[];
extern char rootPtn[];
extern int ReparentChildObjects;

extern void *memset(void *, int, unsigned int);
extern AnimRes *getAnimObjResource(void *);
extern char *GetScrLwsOriClass(void *);
extern ObjCharacter *GetCharacterClass(int);
extern ObjLayout *GetLayoutClass(int);
extern void getPosPQSAnimIntFrame(Vec4 *, int, int);
extern void GetMotionIntFrame(Vec4 *, int *, int, int);
extern void resourceRot(void *, void *, void *, int, int);
extern void GetMotionNS_RootInfo(void *, void *, AnimRes *, int, float, float, float);
extern void GetMotionNS_RootShiftInfo(void *, float, float, float, float, float, void *, AnimRes *, AnimRes *, int);
#ifdef TARGET_PC
#define GetMotionNS_RootShiftInfo(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, int, int, int, float, float, float, float, float))GetMotionNS_RootShiftInfo)(a0, a6, a7, a8, a9, a1, a2, a3, a4, a5)
#endif
extern void GetMotionNS_RootDirInfo(void *, AnimRes *, int, float);
extern void getMotionFloatFrame(Vec4 *, AnimRes *, int, float);
extern void DivQuaternion(Vec4 *, Vec4 *, Vec4 *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void kickParticle();
extern void particleOnOff();
extern void kickEffect();
extern void UpdateCharacterClassPastGeometry(char *);
extern void UpdateCharacterClassGeometry(char *);
extern void acceptMotionShiftFunc(int);
extern void GetCharaRootDynamics(int, int, int, int, void *, void *, float, float, float, float);
extern void GetCharaRootDynamicsAfter(char *, int, float, float);
extern void regularizeMatAry(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern int GetObjectAnimationFloatFrame(void *, AnimRes *, int, float, float);
extern void GetTRS_Onake_From_ObjectAnimation(void *, void *, void *, void *, void *);
extern void SetTRS_Onake_From_ObjectAnimation(void *, void *, void *, void *, void *);
extern void InterPOrObjectAnimation(void *, void *, void *, void *, void *, float);
extern int IsNonISysObjTypeRes(int);

/* The dld decode of a resource reference: the element of its table, or 0. */
static inline int resolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != (int *)DldSysUndefSymbol ? t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* func_0007E9B8 */

typedef struct {
    char pad0[0x34];
    int rot;
    char pad38[0x18];
    int res;
} AnimObj;

typedef struct {
    char pad0[8];
    float f8;
    float fC;
} FrameInfo;

static void func_0007E9B8(Vec4 *pos, Vec4 *rotOut, Vec4 *rots, FrameInfo *fi, AnimObj *obj, AnimObj *sub,
                          Vec4 *trans, Vec4 *root, Vec4 *out, int n, int idx, float t, float rs, float bt)
{
    Vec4 base;
    Vec4 diff;
    Vec4 rpos;
    Vec4 rrot;
    Vec4 q;
    AnimRes *res;
    int *src;
    char *node;
    int i;

    src = sub ? &sub->res : 0;
    {
        Vec4 cur[n];

        res = getAnimObjResource(&obj->res);
        node = (char *)res->entries + idx * 12;
        if (src) {
            { char *sn = (char *)getAnimObjResource(src)->entries + idx * 12; getPosPQSAnimIntFrame(&base, *(int *)(sn + 8), 0); }
            GetMotionIntFrame(cur, src, 0, n);
            resourceRot(cur, &base, 0, sub->rot, 0);
        } else {
            getPosPQSAnimIntFrame(&base, *(int *)(node + 8), 0);
            GetMotionIntFrame(cur, &obj->res, 0, n);
            resourceRot(cur, &base, 0, obj->rot, 0);
        }
        {
            Vec4 nxt[n];

            /* res pinned to $a2 so its move is scheduled first, like the Original. */
            {
                register AnimRes *r_ REGPIN("$6") = res;

                GetMotionNS_RootInfo(&rpos, &rrot, r_, idx, fi->f8, fi->fC, t);
            }
            getMotionFloatFrame(nxt, res, n, fi->f8);
            resourceRot(nxt, &rpos, &rrot, obj->rot, 0);
            vu0_sub4(&diff, &rpos, &base);
            for (i = 0; i < n; i++) {
                DivQuaternion(&nxt[i], &cur[i], &nxt[i]);
            }
            if (bt < 1.0f && D_00136C08) {
                vu0_lerp3(trans, &diff, trans, bt);
                diff.q = trans->q;
                for (i = 0; i < n; i++) {
                    union { float f; int i; } d;
                    q.q = out[i].q;
                    d.f = vu0_dot4(&nxt[i], &q);
                    if (d.i < 0) {
                        vu0_scale4(&q, &q, -1.0f);
                    }
                    vu0_lerp4(&out[i], &nxt[i], &q, bt);
                    vu0_normalize4To(&out[i], &out[i]);
                    nxt[i].q = out[i].q;
                }
            } else {
                trans->q = diff.q;
                for (i = 0; i < n; i++) {
                    ((Vec4 *)((i << 4) + (int)out))->q = ((Vec4 *)((i << 4) + (int)nxt))->q;
                }
            }
            root->q = rrot.q;
            if (rs < 1.0f) {
                vu0_scale3(&diff, trans, rs);
                vu0_scale3(&rrot, root, rs);
                for (i = 0; i < n; i++) {
                    union { float f; int i; } d;
                    Vec4 *po;
                    Vec4 *pn = (Vec4 *)((i << 4) + (int)nxt);
                    po = (Vec4 *)((i << 4) + (int)out);
                    q.q = IdentityQuaternion.q;
                    d.f = vu0_dot4(po, &q);
                    if (d.i < 0) {
                        vu0_scale4(&q, &q, -1.0f);
                    }
                    vu0_lerp4(pn, po, &q, rs);
                    vu0_normalize4To(pn, pn);
                }
            }
            if (pos) {
                vu0_add3(pos, pos, &diff);
            }
            if (rotOut) {
                vu0_add3(rotOut, rotOut, &rrot);
            }
            if (rots) {
                for (i = 0; i < n; i++) {
                    vu0_quatMul(&rots[i], &rots[i], &nxt[i]);
                }
            }
        }
    }
}

/* func_0007EF00 */

typedef struct Ref { char pad0[8]; unsigned int key; char pad1[0x1C]; unsigned int key2; char pad2[0x24]; char obj[4]; } Ref;
typedef struct Entry { char pad0[4]; Ref *ref; char pad1[0x3C]; int state; char pad2[0xC]; float f54; char pad3[8]; char v60[0x10]; char v70[0x10]; } Entry;
typedef struct W { char pad0[0x304]; int *arr; char pad1[4]; Entry *table; char pad2[0xEC]; int n; char pad3[0x18]; int share; } W;

static inline char *resourceData(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline void applyEntry(int arg0, int arg1, int arg2, Ref **rp, Ref *r, int t5, char *t2, char *t3, float f14, int e1, int e2, float scale, float inv)
{
    char *t1 = resourceData(&r->key2);
    if (r->obj != 0) {
        func_0007E9B8((Vec4 *)arg0, (Vec4 *)arg1, (Vec4 *)arg2, (FrameInfo *)rp, (AnimObj *)r, (AnimObj *)t1,
                      (Vec4 *)t2, (Vec4 *)t3, (Vec4 *)t5, e1, e2, scale, inv, f14);
    }
}

static void func_0007EF00(int arg0, int arg1, int arg2, W *w, char *key, int e1, float scale, int e2)
{
    Entry *e;
    int count = 0;
    int i;
    float inv;

    e = w->table;
    for (i = 0; i < w->n; i++, e++) {
        if (e->state != -2) {
            count++;
        }
    }
    if (count == 0) {
        return;
    }
    inv = 1.0f;
    if (w->share != 0) {
        inv = 1.0f / (float)count;
    }
    e = w->table;
    for (i = 0; i < w->n; i++, e++) {
        Ref **rp = &e->ref;
        if (e->state >= 0) {
            Ref *r = *rp;
            if (resourceData(&r->key) == key) {
                applyEntry(arg0, arg1, arg2, rp, r, w->arr[i], w->table[i].v60, w->table[i].v70, w->table[i].f54, e1, e2, scale, inv);
            }
        }
    }
}

/* func_0007F138 */

typedef union { s128 q; int i[4]; } IV;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;

typedef struct {
    char pad0[0x40];
    float unk40, unk44, unk48, unk4C;
    char pad50[0x30];
    s128 unk80;
    char pad90[0xA4];
    s128 *unk134;
    int pad138;
    s128 *unk13C;
} Root;

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline void quatRot(void *out, void *quat, void *vec)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(vec));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(vec), "r"(quat) : "memory");
#endif
}

static inline void quatRotF(void *out, void *quat, void *vec)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(vec));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_move(&VF(17), 6, VF(14));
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
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(vec), "r"(quat));
#endif
}

#define mulRotF(OUT, A, T, ANG, AX) { void *o_ = (OUT); void *a_ = (A); SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); ASM_BARRIER_VOLATILE("" : : "r"(a_)); vu0_quatMul(o_, a_, &T); }
#define mulRot(OUT, A, T, ANG, AX) { void *o_ = (OUT); void *a_ = (A); SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); vu0_quatMul(o_, a_, &T); }

static void func_0007F138(char *obj, Root *r, char *a2)
{
    V4 q;
    V4 t10;
    V4 t20;
    V4 t30;
    V4 t40;
    short rz;
    short rx;
    void *dyn;

    rz = *(float *)(obj + 0x728) * 32768.0f / 3.14159265f;
    rx = *(float *)(obj + 0x440) * 32768.0f / 3.14159265f;
    memset(&q, 0, 16);
    q.w = 1.0f;
    ((IV *)&r->unk40)->q = ((IV *)r->unk134)->q;
    dyn = dldElement((int *)(a2 + 8));
    if (dyn == (void *)MotRootDyn_XZ) {
        memset(&t30, 0, 16);
        t30.y = *(float *)(obj + 0x6D4);
        t20 = t30;
        mulRot(&r->unk80, ((union { s128 *p; int i; } *)&r->unk13C)->p, t30, rz, ZUnitVector);
        quatRotF(&t10, &r->unk80, &t20);
        r->unk40 += t10.x;
        r->unk48 += t10.z;
        r->unk44 -= *(float *)(obj + 0x6D4) - t10.y;
        mulRotF(&q, &q, t40, rz, ZUnitVector);
    } else if (dyn == (void *)MotRootDyn_XZFIT) {
    } else if (dyn == (void *)MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB) {
        mulRotF(&q, &q, t10, rx, XUnitVector);
        mulRotF(&q, &q, t20, rz, ZUnitVector);
        vu0_quatMul(&r->unk80, r->unk13C, &q);
    } else {
        mulRotF(&q, &q, t10, rz, ZUnitVector);
        r->unk80 = *r->unk13C;
    }
}

/* func_0007F5A0 */

typedef struct {
    int type;
    char pad4[0xC];
    char sub[1];
} GeoHeader;

typedef struct {
    int unk0;
    int unk4;
    int unk8;
} GeoRef;

typedef struct {
    int unk0;
    int unk4;
} GeoExtra;

typedef struct {
    char pad0[0x14];
    unsigned int flags;
} GeoOwner;

extern void updateObjectGeo(int, int, int, GeoHeader *, int, int, int, float);
#ifdef TARGET_PC
#define updateObjectGeo(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((void (*)(int, int, int, int, int, int, float, int))updateObjectGeo)(a0, a1, a2, a3, a4, a5, a7, a6)
#endif
extern void updateDamageGeo(int, int, int, GeoHeader *, int, int, float);
extern void updateWindGeo(int, int, int, GeoHeader *, int, int, float);
extern void updateWindBoxGeo(int, int, int, GeoHeader *, int, int, float);
extern void updateVolumeShapePQSGeo(int, int, int, GeoHeader *, int, int, int, float);
extern void updateSEGeo(int, int, int, int, int, void *, int, int);
extern void updateParticleGeo(int, int, int, int, int, void *, int, int, int, int, void *, void *, float);
extern void updateParticleDissolveGeo(int, int, int, int, int, void *, int, int, int, int, void *, void *, float);
extern void updateLWSTriggerGeo(int, int, int, int, int, GeoHeader *, int, int, float);
extern void updateLightGeo(int, int, int, GeoHeader *, int, float);
extern void updateGameLightGeo(void *, GeoHeader *, int);
extern void updateClipGameLightGeo(void *, GeoHeader *, int);
extern void updateCamVibGeo(int, int, int, void *, int, int, float);
extern int update_camera_region_geometry(int, int, int, GeoHeader *, int);

static inline void cameraRegion(int obj, int target, GeoHeader *geo)
{
    update_camera_region_geometry(obj, target, 0, geo, geo->type);
}

static void func_0007F5A0(int obj, int target, GeoHeader *geo, int d, float unused, float f, GeoRef *ref,
                          GeoExtra *ex, int arg, GeoOwner *owner)
{
    switch (geo->type) {
    case 1:
    case 5:
        updateObjectGeo(obj, target, 0, geo, d, ref->unk8, (owner->flags >> 1) & 1, f);
        break;
    case 3:
    case 10:
    case 13:
        updateDamageGeo(obj, target, 0, geo, ref->unk8, geo->type, f);
        break;
    case 4:
        updateWindGeo(obj, target, 0, geo, ref->unk8, ref->unk0, f);
        break;
    case 48:
        updateWindBoxGeo(obj, target, 0, geo, ref->unk8, ref->unk0, f);
        break;
    case 47:
        updateVolumeShapePQSGeo(obj, target, 0, geo, ref->unk8, ref->unk0, 0, f);
    case 12:
        updateSEGeo(0, obj, target, target, 0, geo->sub, ref->unk8, ref->unk0);
        break;
    case 2:
        updateParticleGeo(0, obj, target, target, 0, geo->sub, d, ex->unk4, ref->unk8, ref->unk0, kickParticle,
                          particleOnOff, f);
        break;
    case 45:
        updateParticleDissolveGeo(0, obj, target, target, 0, geo->sub, d, ex->unk4, ref->unk8, ref->unk0,
                                  kickParticle, particleOnOff, f);
        break;
    case 11:
        updateParticleGeo(0, obj, target, target, 0, geo->sub, d, ex->unk4, ref->unk8, ref->unk0, kickEffect, 0, f);
        break;
    case 38:
        updateLWSTriggerGeo(0, obj, target, target, 0, geo, arg, d, f);
        break;
    case 9:
        updateLWSTriggerGeo(0, obj, target, target, 0, geo, ref->unk8, d, f);
        break;
    case 6:
        updateLightGeo(obj, target, 0, geo, ref->unk8, f);
        break;
    case 27:
    case 28:
        updateGameLightGeo(GetLayoutClass(target), geo, ex->unk4);
        break;
    case 33:
    case 34:
    case 35:
        updateClipGameLightGeo(GetLayoutClass(target), geo, ex->unk4);
        break;
    case 7:
        updateCamVibGeo(obj, target, 0, geo->sub, ref->unk8, ref->unk0, f);
        break;
    case 39:
    case 40:
    case 41:
    case 42:
        cameraRegion(obj, target, geo);
        break;
    }
}

/* func_0007F9E8 */

#ifdef TARGET_PC
#define DOT4(r, a, b) do { \
    int g2[4] = {0}; \
    vu0_load(14, (char *)(a)); \
    vu0_load(15, (char *)(b)); \
    vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(15)); \
    vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1)); \
    vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2)); \
    vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3)); \
    __builtin_memcpy(g2, &VF(15), 16); \
    { int t_ = (int)(g2[0]); \
    { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; } \
    } \
} while (0)
#else
#define DOT4(r, a, b) __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n" \
                         "lqc2 vf15, 0x0(%2)\n" \
                         "vmul.xyzw vf15, vf14, vf15\n" \
                         "vaddy.x vf15, vf15, vf15y\n" \
                         "vaddz.x vf15, vf15, vf15z\n" \
                         "vaddw.x vf15, vf15, vf15w\n" \
                         "qmfc2.ni $2, vf15\n" "mtc1 $2, %0\n" \
                         : "=f"(r) : "r"(a), "r"(b) : "$2")
#endif

static inline void lerp4Out(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t), "r"(out) : "$8", "memory");
#endif
}

typedef struct Blend {
    int type;
    char pad4[0x1C];
    Vec4 rot;
} Blend;

static inline void quatInterp(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } d;

    tmp.q = b->q;
    DOT4(d.f, a, &tmp);
    if (d.i < 0)
        vu0_scale4(&tmp, &tmp, -1.0f);
    lerp4Out(out, a, &tmp, t);
    vu0_normalize4To(out, out);
}

static void func_0007F9E8(Blend *b, float t)
{
    switch (b->type) {
    case 1:
    case 5:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 4:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 7:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 2:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
    case 45:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 11:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 9:
    case 38:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    case 6:
        quatInterp(&b->rot, &b->rot, &IdentityQuaternion, t);
        break;
    }
}

/* func_0007FD80 */

typedef struct {
    int h;
    int h2;
    float f8, fC, f10, f14;
} MotInfo;

static inline int resolve2(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int r = 0;

    if (t != 0 && t != (int *)DldSysUndefSymbol) {
        r = t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    }
    return r;
}

static inline AnimRes *motRes(int h)
{
    AnimRes *r = 0;

    if (h != 0 && h + 0x50 != 0) {
        r = getAnimObjResource((void *)(h + 0x50));
    }
    return r;
}

static inline void transform(void *out, void *quat, void *pos, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(quat));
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
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quat), "r"(pos), "r"(v) : "memory");
#endif
}

/* func_0007FD80 calls func_0007F5A0 with its floats after the fifth argument (EABI passes them in
   $f12/$f13 wherever they sit), which places the float moves where the Original has them. */
typedef void (*UpdateGeoFn)(int, int, void *, void *, void *, float, float, void *, int, int);
#define UPDATE_GEO PORT_func_0007F5A0_1

static void func_0007FD80(int obj, float f1, float f2, void *a1)
{
    char anim[0x60];
    Vec4 pos;
    Vec4 rot;
    Vec4 v80;
    Vec4 v90;
    Vec4 vA0;
    Vec4 vB0;
    char *sc;
    register char *cc REGPIN("$19");
    MotInfo *mi;
    char *lws;
    AnimRes *res;
    SubDef *sd;
    SubWork *w;
    int idx;
    int n;
    int found;
    int set;
    register int ext REGPIN("$17");
    char *mat;
    int i;
    register int lay REGPIN("$6");
    register float blend REGPIN("$f21");

    sc = GetScrLwsOriClass((void *)obj);
    {
        char *info = *(char **)(sc + 0x11F8);

        res = 0;
        cc = GetCharacterClass(obj);
        mi = (MotInfo *)(((ObjCharacter *)cc)->anim);
        sd = *(SubDef **)(info + 0x54);
        w = *(SubWork **)(sc + 0x1200);
    }
    if (mi->h != 0 && mi->h + 0x50 != 0) {
        res = getAnimObjResource((void *)(mi->h + 0x50));
    }
    *(s128 *)(cc + 0x9E0) = ZeroVector;
    idx = -1;
    n = *(int *)(*(char **)(sc + 0x11F8) + 0x30);
    found = 0;
    UpdateCharacterClassPastGeometry(cc);
    if (mi->h == 0) {
        goto end;
    }
    *(int *)(cc + 0x578) = mi->h;
    lws = (char *)mi->h;
    {
        char *r = lws + 0x50;

        if (r == 0) {
            goto end;
        }
    }
    {
        int doit = 1;

        if (((*(unsigned int *)(lws + 0x68) >> 26) & 3) == 3) {
            if (*(signed char *)(cc + 0x360) != 0 && (int)lws != mi->h2) {
                *(int *)(sc + 0x1214) = 0;
            }
            if (*(int *)(sc + 0x1214) < 2) {
                *(int *)(sc + 0x1214) += 1;
            } else {
                doit = 0;
            }
        }
        if (doit) {
            ext = resolve((unsigned int *)(lws + 8));
            ASM_BARRIER_VOLATILE("");
            if (*(int *)(*(char **)(sc + 0x11F8) + 0x34) != 0) {
                int h2 = mi->h2;

                if (h2 == 0) {
                    goto done;
                }
                for (i = 0; i < res->count; i++) {
                    ResEnt *e = &res->entries[i];
                    if (e->type == 0xE) {
                        idx = i;
                        break;
                    }
                }
                if (*(signed char *)(cc + 0x360) != 0) {
                    GetMotionNS_RootShiftInfo(&pos, mi->f8, mi->fC, mi->f10, mi->f14, f2, &rot, res, motRes(h2), idx);
                } else {
                    GetMotionNS_RootInfo(&pos, &rot, res, idx, mi->f8, mi->fC, f2);
                }
            } else {
                vu0_clear(&pos);
#ifdef TARGET_PC
                {
                    __builtin_memset((char *)(&rot), 0, 16);
                }
#else
                __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(&rot) : "memory");
#endif
            }
            resourceRot((void *)((ObjCharacter *)cc)->motionQuats, &pos, &rot, *(int *)(lws + 0x34), 0);
            vu0_mul3(&pos, &pos, ((ObjCharacter *)cc)->scale);
            vu0_mul3(&rot, &rot, ((ObjCharacter *)cc)->scale);
            vu0_scale3(&rot, &rot, *(float *)(cc + 0x570));
            vu0_scale4(cc + 0x9E0, &rot, f1);
            if (!((*(unsigned int *)(lws + 0x68) >> 26) & 1)) {
                if (*(int *)(cc + 0x438) != 0) {
                    unsigned int fl = *(unsigned int *)(lws + 0x68);
                    int a = 0;

                    if ((fl >> 19) & 1) {
                        a = *(int *)(cc + 0xE3C) != 0;
                    }
                    GetCharaRootDynamics(obj, ext, a, (fl >> 20) & 1, &pos, &rot, *(float *)(lws + 0x70),
                                         D_00136C08 != 0 ? ((ObjCharacter *)cc)->interpRatio : 1.0f, f1, f2);
                }
            }
            func_0007F138(cc, (Root *)cc, lws);
            if (((ObjCharacter *)cc)->additionCount > 0) {
                char *e = (char *)((ObjCharacter *)cc)->additions;

                for (i = 0; i < ((ObjCharacter *)cc)->additionCount; i++, e += 0x80) {
                    int *pp = (int *)(e + 4);

                    if (*(int *)(e + 0x44) >= 0 && resolve((unsigned int *)(*pp + 8)) == MotRootDyn_ADDITIONAL) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
                    Vec4 *m = (Vec4 *)((ObjCharacter *)cc)->blendQuats;
                    int k;

                    for (i = 0; i < *(int *)(*(char **)(sc + 0x11F8) + 0x30); i++, m++) {
                        vu0_clear(m);
                    }
                    k = *(int *)(*(char **)(sc + 0x11F8) + 0x30);
                    func_0007EF00((int)(((ObjCharacter *)cc)->position), (int)&v80, (int)(Vec4 *)((ObjCharacter *)cc)->blendQuats, (W *)cc,
                                  (char *)MotRootDyn_ADDITIONAL, k, f2, k);
                }
            }
            ((Vec4 *)(((ObjCharacter *)cc)->motionQuat))->q = ((Vec4 *)((ObjCharacter *)cc)->worldQuat)->q;
            if (*(int *)(*(char **)(sc + 0x11F8) + 0x34) != 0) {
                GetMotionNS_RootDirInfo(&v80, res, idx, mi->f8);
                vu0_quatMul(((ObjCharacter *)cc)->motionQuat, ((ObjCharacter *)cc)->motionQuat, &v80);
            }
            vu0_scale3(&v80, &pos, -1.0f);
            transform(((ObjCharacter *)cc)->baseRoot, (void *)((ObjCharacter *)cc)->worldQuat, (void *)((ObjCharacter *)cc)->worldPos, &v80);
            ASM_BARRIER_VOLATILE("");
            if (!((*(unsigned int *)(lws + 0x68) >> 26) & 1)) {
                GetCharaRootDynamicsAfter(cc, ext, f1, f2);
                *(int *)(cc + 0x438) = ext;
            }
            set = 0;
            regularizeMatAry((void *)((ObjCharacter *)cc)->blendQuats, 1);
            blend = ((ObjCharacter *)cc)->interpRatio;
            mat = (char *)((ObjCharacter *)cc)->blendQuats;
            if (blend < 1.0f) {
                *(char *)(cc + 0x533) = 0;
            }
            UpdateLayoutClassSimpleGeometry(cc, f2);
            for (i = 0; i < n; i++, w++, sd++, mat += 0x10) {
                GetObjectAnimationFloatFrame(anim, res, i, mi->f8, mi->fC);
                if (D_0013F8A0[*(int *)anim] != 0) {
                    GetTRS_Onake_From_ObjectAnimation(anim, &v80, &v90, &vA0, &vB0);
                    if (vA0.f[1] >= 49990.0f) {
                        set = 1;
                        SetTRS_Onake_From_ObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q);
                    }
                }
                if (set == 0 && blend < 1.0f) {
                    InterPOrObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q, blend);
                    vu0_normalize4To(&w->t, &w->t);
                }
                if (*(float *)(sc + 0x1218) != 1.0f) {
                    func_0007F9E8((Blend *)anim, *(float *)(sc + 0x1218));
                }
                if ((lay = w->layout) != 0) {
                    if (found) {
                        char *a = anim;

                        switch (*(int *)a) {
                        case 1:
                        case 2:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 9:
                        case 11:
                        case 38:
                        case 45:
                            vu0_quatMul(a + 0x20, a + 0x20, mat);
                            lay = w->layout;
                            break;
                        }
                    }
                    UPDATE_GEO(lay, obj, anim, a1, sd, f1, f2, w, resolve2((unsigned int *)(lws + 0xC8)),
                               *(int *)(sc + 0x11FC));
                } else if (IsNonISysObjTypeRes(sd->type) != 0) {
                    UPDATE_GEO(w->layout, obj, anim, a1, sd, f1, f2, w, resolve((unsigned int *)(lws + 0xC8)),
                               *(int *)(sc + 0x11FC));
                }
                if (set == 0) {
                    GetTRS_Onake_From_ObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q);
                }
            }
            *(int *)(cc + 0x344) = *(int *)(cc + 0x158);
            *(int *)(cc + 0x348) = *(int *)(cc + 0x154);
            *(char *)(cc + 0x533) = 1;
        }
        UpdateCharacterClassGeometry(cc);
        acceptMotionShiftFunc(obj);
    }
done:;
end:;
}

/* GetLwsOrientWorkSize */

typedef struct {
    char pad0[0x38];
    unsigned int pad38_0 : 6;
    unsigned int flag6 : 1;
    unsigned int pad38_7 : 25;
    char pad3C[0x14];
    int flags;
} LwsClass;

typedef struct {
    int pad0;
    int count4;
    char pad8[0x74];
    int res;
    char pad80[0x14];
    int n94;
    int n98;
    char pad9C[0x7C];
    LwsClass *cls;
    char pad11C[0xC];
    int n128;
    int pad12C;
    int hasE;
} LwsObj;

extern int GetLayoutObjWorkSize(LwsObj *);
extern int GetCalcNumObjWorkSize(int, int, int, int, int);

int GetLwsOrientWorkSize(LwsObj *o)
{
    AnimRes *r;
    int n;
    int i;
    int size;
    int k;
    int m;

    r = getAnimObjResource((void *)(o->res + 0x50));
    o->hasE = 0;
    n = r->count;
    for (i = 0; i < n; i++) {
        ResEnt *e = &r->entries[i];
        if (e->type == 0xE) {
            o->hasE = 1;
            break;
        }
    }
    o->n128 = n;
    if (o->hasE != 0)
        o->n128 = n - 1;
    if (o->n98 != 0)
        o->count4 = n;
    size = GetLayoutObjWorkSize(o) + 0x33;
    m = o->n98;
    if (o->cls->flags & 1)
        k = o->n94 != 0 ? o->n94 * 4 : 0;
    else
        k = o->n94;
    return size + GetCalcNumObjWorkSize(n, 0, m, k, o->cls->flag6) + o->n128 * 0x50u + 0x33;
}

/* func_00080860 */

typedef struct {
    int pad0[7];
    int one;
    void *geo;
    int link;
    int pad28[3];
    int two;
    int pad38;
} LayoutParam;

extern void SetGeometryPointerNodePosState(void *, void *, int, Vec4 *, Vec4 *);
extern int initLayoutObj(char *, void *, int, LayoutParam *);
extern void updateLayoutGeo(char *, void *, int, void *, float);
extern int StartAnimationSubObjInfinitePart(int, int, int, void *, int, int, void *, int);
extern int AddGaLightMan(int *, void *, int);
extern void ForceGameLightFlagEnvelope(int);
extern int isysAddGroupWithLinkParam(int, int, int, int);

static void func_00080860(void *obj, int *def, char *cls, void *tail, char *info, int *def2, char *cc, int n)
{
    char geo[0x40];
    char anim[0x60];
    LayoutParam param;
    int base;
    char *res;
    ObjLayout *lc;
    SubDef *sd;
    SubWork *w;
    int i = 0;
    register int *dp REGPIN("$23");

    SetGeometryPointerNodePosState(geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
    dp = def;
    base = dp[31];
    res = (char *)getAnimObjResource((void *)(base + 0x50));
    lc = GetLayoutClass((int)obj);
    param.one = 1;
    param.link = def2[21];
    param.two = 2;
    /* Keeps the one/link/two stores in field order, like the Original. */
    ASM_BARRIER_VOLATILE("" : : "m"(param));
    param.pad0[0] = 0;
    param.pad0[1] = 0;
    param.pad0[2] = 0;
    param.pad0[3] = 0;
    param.geo = geo;
    param.pad0[4] = 0;
    param.pad0[5] = 0;
    param.pad0[6] = 0;
    param.pad28[0] = 0;
    param.pad28[1] = 0;
    param.pad28[2] = 0;
    param.pad38 = 0;
    {
        register s128 *src REGPIN("$3") = (s128 *)lc->worldPos;
        register s128 *dst REGPIN("$4") = *(s128 **)(cls + 0x11F8);
        register s128 t REGPIN("$2");

#ifdef TARGET_PC
        {
            { __typeof__((t) + 0) d_; __builtin_memcpy(&d_, (char *)(src), 16); t = d_; }
            { __typeof__((t) + 0) s_ = (t); __builtin_memcpy((char *)(dst), &s_, 16); }
        }
#else
        __asm__ volatile("lq %0, 0(%1)\n\tsq %0, 0(%2)" : "=&r"(t) : "r"(src), "r"(dst));
#endif
    }
    {
        s128 t;

#ifdef TARGET_PC
        {
            { __typeof__((t) + 0) d_; __builtin_memcpy(&d_, &(*(s128 *)(cc + 0x470)), 16); t = d_; }
        }
#else
        __asm__ volatile("lq %0, %1" : "=r"(t) : "m"(*(s128 *)(cc + 0x470)) : "memory");
#endif
#ifdef TARGET_PC
        {
            { __typeof__((t) + 0) s_ = (t); __builtin_memcpy(&(*(s128 *)(*(char **)(cls + 0x11F8) + 0x20)), &s_, 16); }
        }
#else
        __asm__ volatile("sq %1, %0" : "=m"(*(s128 *)(*(char **)(cls + 0x11F8) + 0x20)) : "r"(t));
#endif
    }
    sd = *(SubDef **)(info + 0x54);
    w = *(SubWork **)(cls + 0x1200);
    if (n > 0) {
        for (; i < n; i++, w++, sd++) {
            int *ent;

            w->sub = 0;
            ent = (int *)(*(int *)(res + 0x10) + i * 12);
            GetObjectAnimationFloatFrame(anim, getAnimObjResource((void *)(dp[31] + 0x50)), i, 0.0f, 0.0f);
            switch (sd->type = *ent) {
            case 1:
            case 5:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj", rootPtn, sd->param, &param);
                    updateLayoutGeo(GetLayoutClass(w->layout), obj, 0, anim, 0.0f);
                }
                break;
            case 38:
                w->layout = initLayoutObj("lwsori_subobj_sprit", rootPtn, 0, &param);
                break;
            case 3:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_damage", rootPtn, 0, &param);
                }
                break;
            case 13:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_dam_box", rootPtn, 0, &param);
                }
                break;
            case 10:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_dam_cylinder", rootPtn, 0, &param);
                }
                break;
            case 9:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_lws_trigger", rootPtn, 0, &param);
                    *(s128 *)GetLayoutClass(w->layout)->scale = *(s128 *)lc->scale;
                }
                break;
            case 6:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_light", rootPtn, 0, &param);
                }
                break;
            case 11:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_effect", rootPtn, 0, &param);
                }
                break;
            case 12:
                if (sd->param != 0) {
                    w->layout = initLayoutObj("lwsori_subobj_se", rootPtn, 0, &param);
                }
                break;
            case 2:
            case 4:
            case 7:
            case 39:
            case 40:
            case 41:
            case 42:
            case 45:
            case 47:
            case 48:
                if (sd->param != 0) {
                    int l = initLayoutObj("lwsori_subobj_wind/part/cam", rootPtn, 0, &param);

                    w->layout = l;
                    if (sd->flag != 0) {
                        w->sub = StartAnimationSubObjInfinitePart(0, l, 0, obj, 0, sd->type, anim, sd->param);
                    }
                }
                break;
            case 27:
            case 28:
            case 33:
            case 34:
            case 35: {
                int m = AddGaLightMan(ent, anim, sd->param);

                w->sub = m;
                if (lc->hasParent != 0 && m != 0) {
                    ForceGameLightFlagEnvelope(m);
                }
                break;
            }
            }
            if (w->layout != 0) {
                func_0007F5A0(w->layout, (int)obj, (GeoHeader *)anim, 0, 1.0f, 1.0f, (GeoRef *)sd, (GeoExtra *)w,
                              resolve((unsigned int *)(base + 0xC8)), *(GeoOwner **)(cls + 0x11FC));
                isysAddGroupWithLinkParam(w->layout, dp[73], 0, 0);
                GetTRS_Onake_From_ObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q);
            }
        }
    }
}

/* InitLwsOrientObj */

typedef union { float f; int i; } FI;
typedef struct LwsDef {
    int q[3][4];
    int count;
    int extra;
    FI scale;
    char pad3C[4];
} LwsDef;

extern LwsDef *GetScriptLwsOrientDefinfo(int);
extern void *iosMallocAlign(int, int, int);
extern void iosUnitMatrix(void *);
extern void CharacterClassMalloc(int, char *, int, int);
extern void _isysCreateSubMsgQueue(void *, void *, int, int);
extern void InitCharacterObj(unsigned char *, int *);

#define DEF ((LwsDef *)*(int *)(cls + 0x11F8))
static inline int resolveRef(int *ref)
{
    int r = *ref & 0x3FFFF;
    int *b = r ? *(int **)((char *)ref - r) : 0;
    return (b && b != (int *)DldSysUndefSymbol) ? b[4] : 0;
}

int InitLwsOrientObj(unsigned char *obj, int *def)
{
    int heap;
    int n;
    char *cls;
    char *cc;
    int *ref;
    register LwsDef *info REGPIN("$23");
    void *tail;
    int *w;
    int i;

    ref = (int *)def[71];
    heap = *(int *)obj;
    n = def[74];
    cls = GetScrLwsOriClass(obj);
    cc = cls + 0x70;
    info = GetScriptLwsOrientDefinfo(*(int *)(resolveRef(ref + 4) + 0x28));
    *(int *)(cls + 0x11F8) = (int)info;
    tail = (char *)info + 0x3C;
    *(int **)(cls + 0x1200) = iosMallocAlign(*(int *)obj, n * 0x50, 0x10);
    w = *(int **)(cls + 0x1200);
    DEF->count = n;
    DEF->extra = def[76];
    DEF->scale.f = ((FI *)&def[75])->f;
    ((FI *)(cls + 0x1218))->f = 1.0f;
    vu0_clear(DEF->q[0]);
    vu0_clear(DEF->q[1]);
    vu0_clear(DEF->q[2]);
    {
        int cnt;
        LwsDef *d = DEF;
        cnt = d->count + (d->extra != 0);
        *(int *)(cls + 0x11FC) = def[71];
        *(int *)(cc + 0x354) = 0;
        *(int *)(cc + 0x358) = 0;
        CharacterClassMalloc(heap, cc, cnt, 0);
    }
    for (i = 0; i < n; i++) {
        iosUnitMatrix(*(void **)(cc + 0x2D8));
        *w = 0;
        w += 20;
    }
    *(int *)(cc + 0x300) = 0;
    _isysCreateSubMsgQueue(cc + 0x10D0, iosMallocAlign(heap, 0x300, 4), 0x60, 8);
    if (!def[38]) {
        def[1] = 1;
    } else {
        def[1] = n;
    }
    InitCharacterObj(obj, def);
    {
        LwsDef *d = *(LwsDef **)(cls + 0x11F8);
        if (d->extra) {
            *(int *)(cc + 0x378) = d->count;
        }
    }
    *(int *)(cls + 0x1224) = -1;
    *(int *)(cls + 0x1220) = -1;
    *(int *)(cls + 0x121C) = -1;
    func_00080860(obj, def, cls, tail, (char *)info, def, cc, n);
    return 1;
}

int IsLwsOrientRootNode(AnimRes *root)
{
    ResEnt *nodes;
    int i;
    int found = 0;
    int *type;
    for (i = 0; i < root->count; i++) {
        nodes = root->entries;
        type = &nodes[i].type;
        if (*type == 14) {
            found = 1;
            break;
        }
    }
    return found;
}

int GetLwsOrientNodeNum(AnimRes *orient)
{
    int count = orient->count;
    int found = 0;
    int i;
    for (i = 0; i < count; ++i) {
        int offset = ((i << 1) + i) << 2;
        ResEnt *node = (ResEnt *)((char *)orient->entries + offset);
        if (node->type == 14) {
            found = 1;
            break;
        }
    }
    return count - found;
}

int GetLwsOrientInitMotionPtr(char *p, int a)
{
    return (int)getAnimObjResource(*(char **)(p + 0x7C) + 0x50);
}

typedef struct {
    char pad[0x50];
    unsigned int resource;
} MotionK;

int GetMotKToMotP(MotionK *motion)
{
    if (motion != 0) {
        if (&motion->resource == 0)
            return 0;
        return (int)getAnimObjResource(&motion->resource);
    }
    return 0;
}

/* ExecScriptLwsOrientClass */

extern int **GetAnimationClass(void);
extern void ExecAnimeTableInfo(char *, int, float);
extern void ExecChildGroupManagerObj(int, void *);

int ExecScriptLwsOrientClass(int obj, void *a1, float *pos, float f1, float f2)
{
    int result = 0;
    float r;
    float lim;
    ObjCharacter *chr;
    ObjCharacter *c1;
    char *q;
    int i;

#ifdef TARGET_PC
    if (((int **(*)(int))GetAnimationClass)(obj)[9] != 0) {
#else
    if (GetAnimationClass()[9] != 0) {
#endif
        return 0;
    }
    if (*(signed char *)((char *)GetCharacterClass(obj) + 0x2B4) != 0) {
        return 0;
    }
    if (f1 != 0.0f) {
        func_0007FD80(obj, f1, f2, a1);
    }
    c1 = GetCharacterClass(obj);
    lim = *(float *)(*(char **)((char *)c1 + 0x1140) + 0x3C);
    if (0.0f <= lim) {
        float d;
        float lim2 = lim * lim;

        d = vu0_distSq(pos, c1->worldPos);
        if (d < lim2) {
            chr = GetCharacterClass(obj);
            q = (char *)chr + 0x1C0;
            ExecAnimeTableInfo((char *)chr + 0x1F0, obj, *(float *)(q + 8) * *(float *)(q + 0x2C));
            for (i = 0; i < chr->additionCount; i++) {
                char *e = (char *)chr->additions + (i << 7);
                char *q2;

                if (*(int *)(e + 0x44) >= 0) {
                    q2 = e + 4;
                    ExecAnimeTableInfo(e + 0x34, obj, *(float *)(q2 + 8) * *(float *)(q2 + 0x2C));
                }
            }
        }
    }
    ExecChildGroupManagerObj(obj, &ReparentChildObjects);
    return 1;
}
