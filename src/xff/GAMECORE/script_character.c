#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "skeleton.h"
#include "control_class.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0_ext.h"
#include "gamecore/script_character.h"

extern ScriptVec4 IdentityQuaternion;
extern ScriptVec4 XUnitVector;
extern ScriptVec4 YUnitVector;
extern ScriptVec4 ZUnitVector;
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern ScriptAnimation *GetScriptAnimationClass(void *);
extern char B_0018A680[];
extern char RO_0017D150[];
extern char ZeroPoint[];
extern char rootPtn[];
extern char st_collisionalias[];
extern char st_motionsyncanimation[];
extern float iosGetACosfExact(float x);
extern float iosGetATan2fExact(float, float);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, void *);
extern int ExecObjectAnimation(void *, void *, float, float);
extern int GetCharacterClassMotionInterpNodeLastPosition(void *, void *, int);
extern int GetCharacterClassMotionInterpNodePosition(void *, void *, int);
extern int GetTwoWayLinkData(int);
extern int GetTwoWayLinkNext(void *);
extern int gStatGobjDispGflagChk(void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern int strcmp(const char *, const char *);
extern s128 All1Vector;
extern unsigned char D_0017A9A0[];
extern unsigned char D_0017A9A4[];
extern unsigned char RO_0017D138[];
extern void *CreateScriptAnimationSequence(ScriptLWSSetup *);
extern void *GAMEUTIL_get_first_obj(void *list);
extern void *GetGeometryPointerObject(void *);
extern void *_gcCreateChildScriptObj(void *, void *, void *, int, int, int, void *, void *);
extern void *get_main_cameraman_camera_obj(void);
extern void *initScriptCharObj(void *, void *, void *, int, void *, void *, void *, int);
extern void *iosMallocAlign(int, int, int);
extern void *isysGetThisSubThread(void);
extern void *texSearchMopByName(char *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CopyGeometryPointer(void *, void *);
extern void DeleteAllActiveScriptAnimationObj(void);
extern void FlushCollisionWork(void *);
extern void ForceParentLayoutObj(void *, void *);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern void GetEulerYXZFromQuaternion(float *, float *);
extern void GetEulerYXZFromQuaternionZHalfPI(float *, float *);
extern void GetGeometryPointerScale(void *, void *);
extern void GetMotionNodeQuaternionPos(ScriptVector *, void *, void *, int, int);
extern void GetObjectAnimationFloatFrame(void *, int, int, float, float);
extern void GetQuaternionByAxisDirZY(ScriptVector *, ScriptVector *, ScriptVector *);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);
extern void PlayScriptAnimationSequence(void *, int, int, int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void ResetCharacterObj4DDynamicsInfo(unsigned char *);
extern void SCRSimpleExecCharaGeometry(void *);
extern void SendCharaMotionSyncStartMsg(void *, void *);
extern void SetGeometryPointerNodePosState(void *, int, int, void *, void *);
extern void SetLayoutClassScaleElem(void *, void *, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
extern void UpdateLayoutClassParentGeometry(char *, int, int);
extern void UpdateLayoutClassParentSimpleGeometry(void *);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassSimpleGeometry(void *, float);
extern void _gameFlagCls(int);
extern void _gameFlagSet(int);
extern void allArrowRelease(void);
extern void gStatGobjDispGflagSet(void *);
extern void iosGetStabXZVector(float *out, float *v);
extern void isysSleepSubThread(void);
extern void scrRun(void);
extern void texScaleClutAlpha(void *, float);

static void lwsIgnorePauseThread(void);
static void reset4DDynamicsShiftCallBack(void *object);

/* Test each node's movement and the two cross-node paths.
   The fourth ray stores the start w first through a union to preserve
   the store order around the quadword copies and the stack argument. */

static inline int ray(void *out, ScriptRay *R, s128 *a, s128 *b, void *cb, void *f1, void *f2)
{
    int r;
    R->s = *a;
    R->e = *b;
    ((float *)&R->e)[3] = 1.0f;
    ((float *)&R->s)[3] = 1.0f;
    r = ClipCollisionDirectCallBack(R->g, &R->s, &R->e, cb, 0, 0, 0, f1, f2);
    if (r) {
        if (out)
            CopyGeometryPointer(out, R->g);
    }
    return r;
}

static inline int ray4(void *out, ScriptRay *R, s128 *a, s128 *b, void *cb, void *f1, void *f2)
{
    int r;
    R->s = *a;
    R->e = *b;
    ((union { s128 q; float f[4]; } *)&R->s)->f[3] = 1.0f;
    ((union { s128 q; float f[4]; } *)&R->e)->f[3] = 1.0f;
    r = ClipCollisionDirectCallBack(R->g, &R->s, &R->e, cb, 0, 0, 0, f1, f2);
    if (r) {
        if (out)
            CopyGeometryPointer(out, R->g);
    }
    return r;
}

int _SCRGetCollisionTwoBoneRay(void *out, int nodeB, int nodeA, void *cb, int chr, void *f1, void *f2)
{
    struct {
        s128 curB, curA, lastB, lastA;
        union {
            ScriptRay R[4];
            char res[0x50];
            } u;
    } L;
    char *cc = GetCharacterClass((void *)chr);

    if (!GetCharacterClassMotionInterpNodePosition(&L.curA, cc, nodeA))
        return 0;
    chr = 0;
    GetCharacterClassMotionInterpNodePosition(&L.curB, cc, nodeB);
    GetCharacterClassMotionInterpNodeLastPosition(&L.lastB, cc, nodeB);
    GetCharacterClassMotionInterpNodeLastPosition(&L.lastA, cc, nodeA);
    if (cb) {
        if (ray(out, &L.u.R[0], &L.lastB, &L.curB, cb, f1, f2)
            || ray(out, &L.u.R[1], &L.lastA, &L.curA, cb, f1, f2)
            || ray(out, &L.u.R[2], &L.lastB, &L.curA, cb, f1, f2)
            || ray4(out, &L.u.R[3], &L.lastA, &L.curB, cb, f1, f2))
            chr = 1;
    } else {
        cc += 0xE20;
        if (f1) {
            if (ClipCollisionFinderCallBack(L.u.res, &L.lastB, &L.curB, cc, f1, f2)
                || ClipCollisionFinderCallBack(L.u.res, &L.lastA, &L.curA, cc, f1, f2)
                || ClipCollisionFinderCallBack(L.u.res, &L.lastB, &L.curA, cc, f1, f2)
                || ClipCollisionFinderCallBack(L.u.res, &L.lastA, &L.curB, cc, f1, f2))
                chr = 1;
        } else {
            if (ClipCollisionFinder(L.u.res, &L.lastB, &L.curB, cc)
                || ClipCollisionFinder(L.u.res, &L.lastA, &L.curA, cc)
                || ClipCollisionFinder(L.u.res, &L.lastB, &L.curA, cc)
                || ClipCollisionFinder(L.u.res, &L.lastA, &L.curB, cc))
                chr = 1;
        }
        if (chr)
            CopyGeometryPointer(out, L.u.res);
    }
    return chr != 0;
}

/* The texture animation thread steps cur toward target by step, rescaling the
   texture's CLUT alpha each frame. The step == 0 case keeps its own texScaleClutAlpha
   call and shares only the busy store with the other paths. */
static void texAlphaAnimThread(TexAlphaAnim *p)
{
    void *mop = texSearchMopByName(p->name);

    if (p->step > 0.0f) {
        if (p->cur < p->target) {
            p->cur += p->step;
            while (!(p->cur > p->target)) {
                texScaleClutAlpha(mop, p->cur);
                scrRun();
                if (!(p->cur < p->target))
                    goto done;
                p->cur += p->step;
            }
            p->cur = p->target;
        }
    } else if (p->step < 0.0f) {
        if (p->cur > p->target) {
            p->cur += p->step;
            while (!(p->cur < p->target)) {
                texScaleClutAlpha(mop, p->cur);
                scrRun();
                if (!(p->cur > p->target))
                    goto done;
                p->cur += p->step;
            }
            p->cur = p->target;
        }
    } else {
        goto zero;
    }
done:
    texScaleClutAlpha(mop, p->cur);
    goto end;
zero:
    {
        float t = p->target;
        p->cur = t;
        texScaleClutAlpha(mop, t);
    }
end:
    p->busy = 0;
}

/* Scale a layout using the animation frame. The operand order keeps
   the vector argument on the stack across the link traversal. */

static void applyScaleAnimation(ObjCharacter *o, float *vec)
{
    struct { s128 tmp; s128 frame; char pad[0x20]; s128 anim; char pad2[0x20]; s128 res; } v;
    int node;
    ScriptAnimation *cls;
    char *fp;
    int *list;
    int n;
    int i;

    node = GetTwoWayLinkNext((char *)o + 0x10C);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(&v.tmp);
        EeReg o2 = EE_REG(o->motionShift);
        EeReg o3 = EE_REG(o->inverseScale);
        EeReg o4 = EE_REG(o->motionPos);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o1, 0x0), 5);
        vu0_load(5, EE_ADDR(o4, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o4, 0x0), 5);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o2, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf5, 0x0(%4)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%4)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(vec), "r"(&v.tmp), "r"(o->motionShift), "r"(o->inverseScale), "r"(o->motionPos)
                         : "memory");
#endif
    while (node != 0) {
        cls = GetScriptAnimationClass((void *)GetTwoWayLinkData(node));
        if (cls != 0) {
            fp = o->anim;
            list = *(int **)&cls->objects;
            n = **(int **)&cls->sheet;
            for (i = 0; --n != -1; i++) {
                int e = *list;

                list += 2;
                if (e != 0 && strcmp(GetLayoutClass((void *)e)->name, RO_0017D150) == 0) {
                    GetObjectAnimationFloatFrame(&v.frame, cls->animation, i, *(float *)(fp + 8), *(float *)(fp + 0xC));
                    vu0_mul3(&v.res, vec, &v.anim);
                    SetLayoutClassScaleElem(o, &v.res, 1);
                    return;
                }
            }
        }
        node = GetTwoWayLinkNext((void *)node);
    }
    SetLayoutClassScaleElem(o, vec, 1);
}

void nico_parentAndScaleSync(void)
{
    void *th = isysGetThisSubThread();
    ObjCharacter *ch = GetCharacterClass(th);
    ObjLayout *lay = GetLayoutClass(th);
    void *parent = GetGeometryPointerObject(lay->parentPoint);
    ScriptVector base;
    ScriptVector s;

    if (parent != 0)
        SendCharaMotionSyncStartMsg(th, parent);
    if (lay->hasParent != 0) {
        SCRSimpleExecCharaGeometry(th);
        SCRSimpleExecCharaGeometry(th);
    } else
        parent = 0;
    base.q = *(s128 *)ch->scale;
    if (parent != 0) {
        ObjLayout *my = GetLayoutClass(th);
        ObjLayout *pl = GetLayoutClass(parent);

        for (;;) {
            vu0_mul3(s.f, base.f, pl->scale);
            SetLayoutClassScaleElem(my, s.f, 1);
            scrRun();
        }
    }
    for (;;)
        scrRun();
}

int getDebugDispType(void)
{
    return 0;
}

int getDebugMotionStop(void)
{
    return 0;
}

int getDebugScrDataPrintf(void)
{
    return 0;
}

int getDebugHorseRoute(void)
{
    return 0;
}

int getDebugHorseBikko(void)
{
    return 0;
}

int getDebugParentAttrReset(void)
{
    return 0;
}

int getDebugTrigerPrintf(void)
{
    return 0;
}

int getDebugHorseInsurance(void)
{
    return 0;
}

int getDebugHorsePathVirtual(void)
{
    return 0;
}

int getDebugViewDisp(void)
{
    return 0;
}

int GetDebugDispType(void)
{
    return 0;
}

int GetDebugMotionStop(void)
{
    return 0;
}

int GetDebugScrDataPrintf(void)
{
    return 0;
}

int GetDebugViewDisp(void)
{
    return 0;
}

void *_SCRMallocAlign(int partition, int size, int alignment)
{
    return iosMallocAlign(partition, size, alignment);
}

void *SCRGetFirstObj(void *list)
{
    return GAMEUTIL_get_first_obj(list);
}

/* Transform the target displacement into the character's local frame,
   project it onto XZ and normalize it. Keep the zero store separate
   so the compiler recomputes the address of the matrix. */

void SCRGetTargetPosXZDirOnMyCtrlGeo(float *out, int obj, float *target)
{
    struct {
        s128 quat;
        s128 m[4];
        s128 pad[2];
    } L __attribute__((aligned(16)));
    ObjCharacter *c;
    register float q REGPIN("$f0");
    float inv;

    c = GetCharacterClass((void *)obj);
    vu0_sub4(out, target, c->worldPos);
    L.quat = *(s128 *)c->motionQuat;
    {
        register s128 *m0 REGPIN("$2") = &L.m[0];
    vu0_quatToRotation(m0, &L.quat);
    }
    {
        register s128 *m3 REGPIN("$3") = &L.m[3];
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(m3);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m3));
#endif
    }
    {
        register s128 *m0 REGPIN("$2") = &L.m[0];
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m0);
        EeReg o1 = EE_REG(out);
        EeReg r8 = {{0}};
        EeReg r9 = {{0}};
        EeReg r10 = {{0}};
        EeReg r11 = {{0}};
        EeReg r12 = {{0}};
        EeReg r13 = {{0}};
        EeReg r14 = {{0}};
        EeReg r15 = {{0}};
        vu0_load(24, EE_ADDR(o0, 0x30));
        vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
        vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
        ee_load(&r8, EE_ADDR(o0, 0x0), 16);
        ee_load(&r9, EE_ADDR(o0, 0x10), 16);
        ee_load(&r10, EE_ADDR(o0, 0x20), 16);
        r11 = vu0_qmfc2(0);
        r12 = ee_pextlw(r9, r8);
        r13 = ee_pextuw(r9, r8);
        r14 = ee_pextlw(r11, r10);
        r15 = ee_pextuw(r11, r10);
        r8 = ee_pcpyld(r14, r12);
        r9 = ee_pcpyud(r12, r14);
        r10 = ee_pcpyld(r15, r13);
        r11 = ee_pcpyud(r13, r15);
        vu0_qmtc2(24, r8);
        vu0_qmtc2(25, r9);
        vu0_qmtc2(26, r10);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
        vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
        vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
        vu0_add(&VF(29), VU0_W, VF(29), VF(0));
        vu0_store(EE_ADDR(o0, 0x0), 24);
        vu0_store(EE_ADDR(o0, 0x10), 25);
        vu0_store(EE_ADDR(o0, 0x20), 26);
        vu0_store(EE_ADDR(o0, 0x30), 29);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(14, EE_ADDR(o0, 0x0));
        vu0_load(15, EE_ADDR(o0, 0x10));
        vu0_load(16, EE_ADDR(o0, 0x20));
        vu0_load(17, EE_ADDR(o0, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o1, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf24, 0x30(%0)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%0)\n"
                         "lq $9, 0x10(%0)\n"
                         "lq $10, 0x20(%0)\n"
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
                         "lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "lqc2 vf15, 0x10(%0)\n"
                         "lqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf17, 0x30(%0)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%1)\n"
                         :
                         : "r"(m0), "r"(out)
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
#endif
    }
    *(int *)(out + 1) = 0;
    q = vu0_length3b(out);
    inv = 1.0f / q;
    vu0_mulBy3(out, inv);
}

static inline float vecLength(float *v)
{
    register float length REGPIN("$f0");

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
        EE_OUT(length, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(length) : "r"(v) : "$2");
#endif
    return length;
}

static inline void quatToMatrix(float *out, float *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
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
                         : : "r"(out), "r"(quat));
#endif
}

void SCRGetTargetObjXZDirOnMyCtrlGeo(float *out, void *self, void *target)
{
    float *pos = GetLayoutClass(target)->worldPos;
    ObjCharacter *chara = GetCharacterClass(self);
    ScriptVector q;
    ScriptVec4 m[4];
    ScriptVec4 pad[2];

    vu0_sub4(out, pos, chara->worldPos);
    q.q = *(u_long128 *)chara->motionQuat;
    quatToMatrix(m[0], q.f);
    vu0_clear(m[3]);
    vu0_invert(m[0], m[0]);
    vu0_apply(out, m[0], out);
    out[1] = 0;
    vu0_scale3(out, out, 1.0f / vecLength(out));
}

float SCRGetXZAngle(float *v)
{
    return iosGetATan2fExact(v[0], v[2]);
}

float SCRGetYZAngle(float *v)
{
    return iosGetATan2fExact(v[1], v[2]);
}

/* The control input of a character. A pointer to it held in a variable compiles differently. */
#define CONTROL(chr) ((CharaControl *)((ObjCharacter *)(chr))->control)

void SCRCharaTurn(void *o, float t)
{
    float v = CONTROL(GetCharacterClass(o))->prev.x * 0.9f;
    t = t * 0.1f;
    CONTROL(GetCharacterClass(o))->prev.x = v + t;
}

void SCRCharaTurnDirectInput(void *actor, float fparg0)
{
    CONTROL(GetCharacterClass(actor))->prev.x = fparg0;
}

void SCRPlayableCharaTurnDirectInput(void *actor, float fparg0)
{
    void *character;

    character = GetCharacterClass(actor);
    CONTROL(character)->now.x = fparg0;
    CONTROL(character)->now.flags = CONTROL(character)->now.flags | 0x40000;
}

void SCRCharaAccel(void *actor, int control, float delta)
{
    void *character;

    character = GetCharacterClass(actor);
    if (CONTROL(character)->prev.on38 != 0) {
        CONTROL(character)->prev.hold3C += delta;
        if (CONTROL(character)->prev.trigger34 != 0) {
            CONTROL(character)->prev.trigger34 = 0;
        }
    } else {
        *(volatile int *)&CONTROL(character)->prev.trigger34 = 1;
        *(volatile float *)&CONTROL(character)->prev.hold3C = 0.0f;
        *(volatile int *)&CONTROL(character)->prev.on38 = 1;
    }
    CONTROL(character)->prev.mode = control;
    if ((float)control == 0.0f) {
        CONTROL(character)->prev.y = -1.0f;
    }
}

void SCRCharaDead(void *actor)
{
    void *character;

    character = GetCharacterClass(actor);
    CONTROL(character)->prev.flags = CONTROL(character)->prev.flags | 0x200;
}

void SCRCharaStand(void *actor)
{
    char *cls;

    cls = GetCharacterClass(actor);
    *(int *)&CONTROL(cls)->prev.y = 0;
    CONTROL(cls)->prev.mode = 0;
    *(int *)&CONTROL(cls)->prev.hold3C = 0;
    CONTROL(cls)->prev.on38 = 0;
    CONTROL(cls)->prev.trigger34 = 0;
}

void SCRGetCharNodePos(void *c, void *pos, int *node)
{
    ScriptVector q;
    GetMotionNodeQuaternionPos(&q, c, pos, node[2], 1);
}

void SCRGetRoot(s128 *out, unsigned char *object)
{
    *out = *(s128 *)GetLayoutClass(object)->worldPos;
}

void SCRGetDir(float *out, void *o)
{
    char *q = (char *)((ObjCharacter *)GetCharacterClass(o))->motionQuat;
    vu0_axisZ(out, q);
}

float SCRGetAngle(float *from, float *dir, float *to)
{
    float d[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    float angle;

    float dot;
    float result;

    vu0_sub4(d, to, from);
    iosGetStabXZVector(d, d);
    dot = vu0_dot3(d, dir);
    vu0_cross(cross, d, dir);
    angle = iosGetACosfExact(dot);
    result = -angle;
    if (cross[1] < 0.0f) {
        result = angle;
    }
    return result;
}

void SCRSetCharaMotionPlaySpeedRatioDirect(void *actor, float fparg0)
{
    GetCharacterClass(actor)->motionSpeed = fparg0;
}

void SCRGetLocalDirZ(void *output, void *actor)
{
    GAMEUTIL_get_local_directionZ(output, actor);
}

void SCRRequestMotionDirect(void *actor, int *request)
{
    if (request != 0)
        CharaCtrlSetScriptCtrlStatus(actor, request[1]);
}

int SCRSetRootScaleRatio(void *actor, float ratio)
{
    ObjCharacter *character = GetCharacterClass(actor);
    if (character != 0) {
        character->rootScale = ratio;
        return 1;
    }
    return 0;
}

int SCRSetCharaRootTurnScaleRatio(void *actor, float ratio)
{
    ObjCharacter *character = GetCharacterClass(actor);
    if (character != 0) {
        character->rootTurnScale = ratio;
        return 1;
    }
    return 0;
}

int _SCRPlayLWS(int id, int a, int b, int e)
{
    ScriptLWSSetup s;
    void *o;

    s.id = id;
    s.ptn = rootPtn;
    s.b = a;
    s.c = b;
    s.e = e;
    s.g = 1;
    s.h = -1;
    s.a = 0;
    s.d = 0;
    s.func = 0;
    s.f = 0;
    o = CreateScriptAnimationSequence(&s);
    if (o != 0) {
        PlayScriptAnimationSequence(o, 0, -1, 3);
        ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.gameDelta, gcGlobalVar.gameRate);
    }
    return 1;
}

int _SCRSetupLWSWithTargetNodeParent(int id, int e, int *def)
{
    ScriptLWSSetup s;

    SetGeometryPointerNodePosState(B_0018A680, e, def[2], IdentityQuaternion, ZeroPoint);
    s.id = id;
    s.ptn = rootPtn;
    s.a = (int)B_0018A680;
    s.b = (int)ZeroPoint;
    s.c = (int)IdentityQuaternion;
    s.e = e;
    s.g = 1;
    s.h = -1;
    s.d = 0;
    s.func = 0;
    s.f = 0;
    return (int)CreateScriptAnimationSequence(&s);
}

int _SCRSetupLWS(int id, int a, int b, int c, int e)
{
    ScriptLWSSetup s;

    s.id = id;
    s.ptn = rootPtn;
    s.a = a;
    s.b = b;
    s.c = c;
    s.e = e;
    s.g = 1;
    s.h = -1;
    s.d = 0;
    s.func = 0;
    s.f = 0;
    return (int)CreateScriptAnimationSequence(&s);
}

int _SCRSetupLWSIgnorePauseSetStackSize(int id, int a, int b, int c, int e, int h)
{
    ScriptLWSSetup s;

    s.id = id;
    s.ptn = rootPtn;
    s.a = a;
    s.b = b;
    s.c = c;
    s.e = e;
    s.func = lwsIgnorePauseThread;
    s.g = 1;
    s.h = h;
    s.d = 0;
    s.f = 0;
    return (int)CreateScriptAnimationSequence(&s);
}

int _SCRSetupLWSIgnorePause(int id, int a, int b, int c, int e)
{
    ScriptLWSSetup s;
    int none = -1;

    s.id = id;
    s.ptn = rootPtn;
    s.a = a;
    s.b = b;
    s.c = c;
    s.e = e;
    s.func = lwsIgnorePauseThread;
    s.g = 1;
    s.h = none;
    s.d = 0;
    s.f = 0;
    return (int)CreateScriptAnimationSequence(&s);
}

int _SCRSetupLWSSetScriptSetStackSize(int id, int a, int b, int c, int e, void *func, int h)
{
    ScriptLWSSetup s;

    s.id = id;
    s.ptn = rootPtn;
    s.a = a;
    s.b = b;
    s.c = c;
    s.e = e;
    s.func = func;
    s.g = 1;
    s.h = h;
    s.d = 0;
    s.f = 0;
    return (int)CreateScriptAnimationSequence(&s);
}

void _SCRStartLWS(void *o, int a, int b, int *done)
{
    if (o == 0)
        return;
    PlayScriptAnimationSequence(o, 0, a, b);
    if (done != 0) {
        *(int *)&GetScriptAnimationClass(o)->done = (int)done;
        *done = 0;
    }
    ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.gameDelta, gcGlobalVar.gameRate);
}

void _SCRStartLWSIgnorePause(void *o, int a, int b, int *done)
{
    if (o == 0)
        return;
    PlayScriptAnimationSequence(o, 0, a, b);
    if (done != 0) {
        *(int *)&GetScriptAnimationClass(o)->done = (int)done;
        *done = 0;
    }
    ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.realDelta, gcGlobalVar.realRate);
}

static inline int setGeometry(void *object, void *parent, ScriptVector *position, ScriptVector *quaternion)
{
    ObjLayout *layout;
    if (parent)
        ForceParentLayoutObj(object, parent);
    layout = GetLayoutClass(object);
    ((ScriptVector *)layout->worldPos)->q = position->q;
    ((ScriptVector *)layout->worldQuat)->q = quaternion->q;
    if (layout->hasParent) {
        ((ScriptVector *)(layout->localQuat))->q = quaternion->q;
        ((ScriptVector *)(layout->localPos))->q = position->q;
        UpdateLayoutClassParentSimpleGeometry(layout);
    }
    UpdateLayoutClassSimpleGeometry(layout, 0.0f);
    return 1;
}

int SCRSetLWSGeometryWithNoParentChange(void *object, ScriptVector *position, ScriptVector *quaternion)
{
    return setGeometry(object, 0, position, quaternion);
}

int SCRSetLWSGeometry(void *object, void *parent, ScriptVector *position, ScriptVector *quaternion)
{
    return setGeometry(object, parent, position, quaternion);
}

int SCRSetLWSGeometryWithZY(void *object, void *parent, ScriptVector *position, ScriptVector *z, ScriptVector *y)
{
    ScriptVector quaternion;
    GetQuaternionByAxisDirZY(&quaternion, z, y);
    return setGeometry(object, parent, position, &quaternion);
}

static inline int getCollision(void *out, s128 *a, s128 *b, int d, int e, int f)
{
    ScriptVector va;
    ScriptVector vb;
    char buf[0x50] __attribute__((aligned(16)));
    int r;

    va.q = *a;
    va.f[3] = 1.0f;
    vb.q = *b;
    vb.f[3] = 1.0f;
    r = ClipCollisionDirectCallBack(buf, va.f, vb.f, (void *)d, 0, 0, 0, (void *)e, (void *)f);
    if (r != 0 && out != 0)
        CopyGeometryPointer(out, buf);
    return r;
}

int SCRGetCollision(void *out, s128 *a, s128 *b, int d)
{
    return getCollision(out, a, b, d, 0, 0);
}

int SCRGetCollisionCallBack(void *out, s128 *a, s128 *b, int d, int e, int f)
{
    ScriptVector va;
    ScriptVector vb;
    char buf[0x50] __attribute__((aligned(16)));
    int r;

    va.q = *a;
    va.f[3] = 1.0f;
    vb.q = *b;
    vb.f[3] = 1.0f;
    r = ClipCollisionDirectCallBack(buf, va.f, vb.f, (void *)d, 0, 0, 0, (void *)e, (void *)f);
    if (r != 0 && out != 0)
        CopyGeometryPointer(out, buf);
    return r;
}

/* Probe the current positions only. The direct path writes both
   homogeneous coordinates through a union before testing the ray. */

static inline int ray3D(void *out, ScriptRay *R, s128 *a, s128 *b, void *cb, void *f1, void *f2)
{
    int r;

    R->s = *a;
    R->e = *b;
    ((union { s128 q; float f[4]; } *)&R->s)->f[3] = 1.0f;
    ((union { s128 q; float f[4]; } *)&R->e)->f[3] = 1.0f;
    r = ClipCollisionDirectCallBack(R->g, &R->s, &R->e, cb, 0, 0, 0, f1, f2);
    if (r) {
        if (out)
            CopyGeometryPointer(out, R->g);
    }
    return r;
}

int _SCRGetCollisionTwoBoneRay3D(void *out, int nodeB, int nodeA, void *cb, int chr, void *f1, void *f2)
{
    struct {
        s128 curB;
        s128 curA;
        union {
            ScriptRay R;
            char res[0x50];
        } u;
    } L;
    char *cc = GetCharacterClass((void *)chr);

    if (!GetCharacterClassMotionInterpNodePosition(&L.curA, cc, nodeA))
        return 0;
    chr = 0;
    GetCharacterClassMotionInterpNodePosition(&L.curB, cc, nodeB);
    if (cb) {
        if (ray3D(out, &L.u.R, &L.curB, &L.curA, cb, f1, f2))
            chr = 1;
    } else {
        void *k = ((ObjCharacter *)cc)->finder;

        if (f1) {
            if (ClipCollisionFinderCallBack(L.u.res, &L.curB, &L.curA, k, f1, f2))
                chr = 1;
        } else {
            if (ClipCollisionFinder(L.u.res, &L.curB, &L.curA, k))
                chr = 1;
        }
        if (chr)
            CopyGeometryPointer(out, L.u.res);
    }
    return chr != 0;
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

static inline int charaCollision(int a, int ch, float *p0, float *p1)
{
    ObjCharacter *c = GetCharacterClass((void *)ch);

    return c ? ClipCollisionFinder((void *)a, p0, p1, c->finder) : 0;
}

static inline void charaMatrix(float *m, char *c)
{
    quatPosToMatrix(m, ((ObjLayout *)c)->worldQuat, ((ObjLayout *)c)->worldPos);
}

int _SCRGetCharaCollision(int a, int ch, float *p0, float *p1)
{
    ScriptVec4 m[4];
    ScriptVec4 v0;
    ScriptVec4 v1;
    char *c;

    c = GetCharacterClass((void *)ch);
    if (c == 0)
        return 0;
    charaMatrix(m[0], c);
    vu0_apply(v0, m[0], p0);
    vu0_apply(v1, m[0], p1);
    return charaCollision(a, ch, v0, v1);
}

void _SCRRequestDamageReaction(void *obj, int *status, float x, float y, float z, float deg)
{
    ObjLayout *l = GetLayoutClass(obj);
    char *c;
    char *v;
    ScriptVector dir;

    dir.f[0] = x;
    dir.f[1] = y;
    dir.f[2] = z;
    dir.f[3] = 0.0f;
    *(s128 *)l->vel = dir.q;
    c = GetCharacterClass(obj);
    vu0_cross(l->dynamics + 0x40, l->vel, &YUnitVector);
    v = l->dynamics + 0x40;
    vu0_unit3(v);
    *(float *)(l->dynamics + 0x50) = deg * 0.017453293f;
    vu0_clear(c + 0x4B0);
    c[0x529] = 1;
    if (status != 0)
        CharaCtrlSetScriptCtrlStatus(obj, status[1]);
}

unsigned char *SCRGetGetGeometryPointerLegalParentObj(void *g)
{
    unsigned char *o = GetGeometryPointerObject(g);
    if (o != 0 && o[8] == 0xA) {
        ObjLayout *l = GetLayoutClass(o);
        if (l->hasParent != 0) {
            unsigned char *p = GetGeometryPointerObject(l->parentPoint);
            if (p[8] == 0xD || p[8] == 0x16)
                o = p;
        }
    }
    return o;
}

void *SCRCreateScriptCharObj(void *a, char *param)
{
    char *list = &gcGlobalVar.grp280;
    void *obj;

    *(int *)(param + 0x1C) = 1;
    *(int *)(param + 0x10) = 1;
    *(int *)(param + 0x2C) = 1;
    obj = initScriptCharObj(rootPtn, a, param, 4, list, st_collisionalias, st_motionsyncanimation, 1);
    if (obj != 0) {
        isysAddGroupWithLinkParam(obj, list + 4, 0, 0);
        isysAddGroupWithLinkParam(obj, list - 0x10, 0, 0);
    }
    return obj;
}

int SCRDeleteAllActiveScriptAnimationObj(void)
{
    allArrowRelease();
    DeleteAllActiveScriptAnimationObj();
    return 0;
}

/* Apply heading, pitch and bank relative to the rest orientation.
   The empty constraints keep each rotation buffer live across its call. */
void _setNodeHPBIllegal(int idx, char *obj, char *base, float *q, float h, float p, float b)
{
    struct { ScriptVec4 a; ScriptVec4 neg; ScriptVec4 c; ScriptVec4 r1; ScriptVec4 r2; ScriptVec4 r3; } L;
    float *cur = (float *)(base + idx * 16);
    char *node;
    ASM_BARRIER("" : "+r"(cur));
    { char *nb = (char *)((Skeleton *)obj)->nodes; ASM_BARRIER("" : "+r"(nb)); node = nb + idx * 64; }

    if (((SkeletonNode *)node)->parent >= 0) {
        q = IdentityQuaternion;
    }
    vu0_quatMul(L.a, q, ((SkeletonNode *)node)->quat);
    vu0_quatConj(L.neg, L.a);
    vu0_quatMul(L.c, L.neg, cur);
    *(s128 *)cur = *(s128 *)L.a;
    {
        short a1 = (short)(h * 182.04444f);
        float *p1;
        p1 = L.r1;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, YUnitVector);
        ASM_BARRIER("" : "+r"(p1));
        vu0_quatMul(cur, cur, L.r1);
    }
    {
        short a2 = (short)(-p * 182.04444f);
        float *p1;
        p1 = L.r2;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a2, XUnitVector);
        ASM_BARRIER("" : "+r"(p1));
        vu0_quatMul(cur, cur, L.r2);
    }
    {
        short a3 = (short)(b * 182.04444f);
        float *p1;
        p1 = L.r3;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a3, ZUnitVector);
        ASM_BARRIER("" : "+r"(p1));
        vu0_quatMul(cur, cur, L.r3);
    }
    vu0_quatMul(cur, cur, L.c);
}

/* Sets one node's rotation from heading/pitch/bank offsets applied to its
   rotation relative to q (identity when the node has a parent).
   rr is assigned in both arms of the parent test: that keeps cse from
   replacing it with $sp at the call, so it stays live in $t1 like the
   Original. The empty asm keeps the out copy ahead of the argument setup. */
void _setNodeHPB(int idx, char *obj, char *base, float *q, int halfPi, float h, float p, float b)
{
    struct { ScriptVec4 r; ScriptVec4 q10; ScriptVec4 e; ScriptVec4 neg; } L;
    float *qq = L.q10;
    float *cur = (float *)(base + idx * 16);
    float *rr;
    char *node = (char *)((Skeleton *)obj)->nodes + idx * 64;
    float *out;

    if (((SkeletonNode *)node)->parent < 0) {
        rr = L.r;
    } else {
        rr = L.r;
        q = IdentityQuaternion;
    }
    *(s128 *)L.q10 = *(s128 *)q;
    vu0_quatConj(L.neg, qq);
    vu0_quatMul(rr, L.neg, cur);
    out = cur;
    ASM_BARRIER("");
    if (halfPi)
        GetEulerYXZFromQuaternionZHalfPI(L.e, rr);
    else
        GetEulerYXZFromQuaternion(L.e, rr);
    L.e[1] += h * 0.017453292519943295f;
    L.e[0] += 0.017453292519943295f * -p;
    L.e[2] += b * 0.017453292519943295f;
    GetQuaternionByEulerYXZ(L.r, L.e[0], L.e[1], L.e[2]);
    vu0_quatMul(out, qq, L.r);
    vu0_normalize4(out);
}

/* Rotate each node relative to q, then apply the scaled, rotated offset.
   The scalar quaternion temporaries keep the calls' stack addresses separate.
   Pin y across the loop and take both pointers before writing the offset
   so all four stores stay stack-relative. */
void _setRootXYZHPB(char *obj, char *base, float *q, float *pos, float *scale, float x, float y0, float z, float h, float p, float b)
{
    register float y REGPIN("$f25") = y0;
    ScriptVec4 neg, c;
    s128 r1, r2, r3;
    s128 *src;
    float *out;
    char *nodes = (char *)((Skeleton *)obj)->nodes;
    int idx = 0;

    vu0_quatConj(neg, q);
    do {
        float *cur = (float *)(base + idx * 16);
        vu0_quatMul(c, neg, cur);
        *(s128 *)cur = *(s128 *)q;
        {
            short a1 = (short)(h * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r1, -a1, YUnitVector);
            vu0_quatMul(cur, cur, (float *)&r1);
        }
        {
            short a2 = (short)(-p * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r2, -a2, XUnitVector);
            vu0_quatMul(cur, cur, (float *)&r2);
        }
        {
            short a3 = (short)(b * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r3, -a3, ZUnitVector);
            vu0_quatMul(cur, cur, (float *)&r3);
        }
        vu0_quatMul(cur, cur, c);
        vu0_normalize4(cur);
    } while ((idx = ((SkeletonNode *)nodes)[idx].sibling) >= 0);
    out = (float *)&r1;
    src = &r1;
    out[3] = 0.0f;
    out[0] = -x;
    out[2] = -z;
    out[1] = y;
    vu0_mul3(out, (float *)src, scale);
    vu0_quatRotate((float *)&r2, q, (float *)&r1);
    vu0_add3(pos, pos, (float *)&r2);
}

float getexpressiondatapoint(int arg0, int arg1)
{
    return (*(float *)((char *)(((arg1 * 0x10) + arg0)) + 4));
}

int setGameFlagForGameObj(void *obj)
{
    char *g = GetLayoutClass(obj) != 0 ? (char *)GetLayoutClass(obj)->releaseArg : 0;

    if (dldResolve((unsigned int *)(g + 0x10)) != 0) {
        gStatGobjDispGflagSet(dldResolve((unsigned int *)(g + 0x10)));
        return 1;
    }
    return 0;
}

int chkGameFlagForGameObj(void *obj)
{
    char *g = GetLayoutClass(obj) != 0 ? (char *)GetLayoutClass(obj)->releaseArg : 0;

    if (dldResolve((unsigned int *)(g + 0x10)) != 0) {
        return gStatGobjDispGflagChk(dldResolve((unsigned int *)(g + 0x10)));
    }
    return 0;
}

void bootTexAlphaAnim(void *parent, int *st, float a, float b)
{
    *(float *)&st[3] = b;
    *(float *)&st[2] = a;
    if (st[0] == 0) {
        st[0] = 1;
        _gcCreateChildScriptObj(texAlphaAnimThread, st, rootPtn, 0x4000, 0, 4, RO_0017D138, parent);
        st = 0;
    }
}

#ifdef TARGET_PC
#define VU_QUAT_NORMALIZE(q) \
    { EeReg o0 = EE_REG(q); \
        vu0_load(14, EE_ADDR(o0, 0x0)); \
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14)); \
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1)); \
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2)); \
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3)); \
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]); \
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg()); \
        vu0_store(EE_ADDR(o0, 0x0), 15); }
#else
#define VU_QUAT_NORMALIZE(q) \
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n" \
                         "vmul.xyzw vf15, vf14, vf14\n" \
                         "vaddy.x vf15, vf15, vf15y\n" \
                         "vaddz.x vf15, vf15, vf15z\n" \
                         "vaddw.x vf15, vf15, vf15w\n" \
                         "vrsqrt Q, vf0w, vf15x\n" \
                         "vwaitq\n" \
                         "vmulq.xyzw vf15, vf14, Q\n" \
                         "sqc2 vf15, 0x0(%0)\n" \
                         : : "r"(q) : "memory")
#endif

void nico_weaponUpdateGeometry(char *c)
{
    s128 *one;

    UpdateLayoutClassPastSimpleGeometry(c);
    UpdateLayoutClassParentGeometry(c, 0, 0);
    {
        register float *rq REGPIN("$3") = ((ObjLayout *)c)->worldQuat;
        VU_QUAT_NORMALIZE(rq);
    }
    if (((ObjLayout *)c)->hasParent != 0) {
        GetGeometryPointerScale(((ObjLayout *)c)->scale, ((ObjLayout *)c)->parentPoint);
    } else {
        one = &All1Vector;
        *(s128 *)((ObjLayout *)c)->scale = *one;
    }
    UpdateLayoutClassSimpleGeometry(c, gcGlobalVar.gameRate);
}

void *getBosstatusDispMode(void)
{
    return D_0017A9A0;
}

static void lwsIgnorePauseThread(void)
{
    void *th = isysGetThisSubThread();

    while (!ExecObjectAnimation(th, get_main_cameraman_camera_obj(), gcGlobalVar.realDelta, gcGlobalVar.realRate))
        isysSleepSubThread();
}

void *getBoneCollisionDebugMode(void)
{
    return D_0017A9A4;
}

void SCRSetScriptKeyToWallObject(void *a, unsigned int *h)
{
    char *cls = GetCharacterClass(a);

    if (((ClimbInfo *)((ObjCharacter *)cls)->edgeInfo)->wall != 0) {
        void *o = GetGeometryPointerObject(((ClimbInfo *)((ObjCharacter *)cls)->edgeInfo)->wallPoint);

        if (o != 0) {
            unsigned int v = *h;
            int off = v & 0x3FFFF;
            char *t = off != 0 ? *(char **)((char *)h - off) : 0;
            char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;

            CharaCtrlSetOutsideScriptCtrlStatus(o, *(int *)(p + 4));
        }
    }
}

void nico_optBoneParentScaleUpdateScript(void)
{
    void *th = isysGetThisSubThread();
    ObjLayout *c = GetLayoutClass(th);
    s128 *one = &All1Vector;
    GcGlobalVar *g = &gcGlobalVar;

    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(c);
        UpdateLayoutClassParentGeometry(c, 0, 0);
        {
            register float *rq REGPIN("$3") = c->worldQuat;
            VU_QUAT_NORMALIZE(rq);
        }
        if (c->hasParent != 0) {
            GetGeometryPointerScale(c->scale, c->parentPoint);
        } else {
            *(s128 *)c->scale = *one;
        }
        UpdateLayoutClassSimpleGeometry(c, g->gameRate);
        FlushCollisionWork(th);
        scrRun();
    }
}

void nico_updatescript(void)
{
    void *t = isysGetThisSubThread();
    char *l = GetLayoutClass(t);
    GcGlobalVar *g = &gcGlobalVar;
    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(l);
        UpdateLayoutClassParentGeometry(l, 0, 0);
        UpdateLayoutClassSimpleGeometry(l, g->gameRate);
        FlushCollisionWork(t);
        scrRun();
    }
}

void SCRSetMyOwnGameFlag(void *a)
{
    unsigned int *h = (unsigned int *)((char *)GetLayoutClass(a)->releaseArg + 0x10);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p != 0)
        _gameFlagSet(*(int *)(p + 8));
}

void SCRResetMyOwnGameFlag(void *a)
{
    unsigned int *h = (unsigned int *)((char *)GetLayoutClass(a)->releaseArg + 0x10);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p != 0)
        _gameFlagCls(*(int *)(p + 8));
}

void SCRResetCharacterObj4DDynamicsInfo(void *character)
{
    RequestCharacterMotionShiftFunc(character, &reset4DDynamicsShiftCallBack);
}

void nico_demoCharaScaleSync(void)
{
    ObjCharacter *c = GetCharacterClass(isysGetThisSubThread());
    s128 s = *(s128 *)c->scale;
    for (;;) {
        applyScaleAnimation(c, (float *)&s);
        scrRun();
    }
}

void nico_parentSync(void)
{
    void *t = isysGetThisSubThread();
    ObjLayout *l = GetLayoutClass(t);
    void *g = GetGeometryPointerObject(l->parentPoint);
    if (g != 0)
        SendCharaMotionSyncStartMsg(t, g);
    if (l->hasParent != 0) {
        SCRSimpleExecCharaGeometry(t);
        SCRSimpleExecCharaGeometry(t);
    }
    for (;;)
        scrRun();
}

static void reset4DDynamicsShiftCallBack(void *object)
{
    ResetCharacterObj4DDynamicsInfo(object);
}
