#include "gamecore/script_character.h"

extern ScriptCharacterGlobals gcGlobalVar;
extern ScriptVec4 IdentityQuaternion;
extern ScriptVec4 XUnitVector;
extern ScriptVec4 YUnitVector;
extern ScriptVec4 ZUnitVector;
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern char *GetScriptAnimationClass(void *);
extern char B_0018A680[];
extern char RO_0017D150[];
extern char ZeroPoint[];
extern char rootPtn[];
extern char st_collisionalias[];
extern char st_motionsyncanimation[];
extern float iosGetACosfExact(float x);
extern float iosGetATan2fExact(float, float);
extern int *DldSysUndefSymbol;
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

static void func_00044418(void);
static void func_00044888(void *object);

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
static void func_000420B8(TexAlphaAnim *p)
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

static void func_000421F8(char *o, float *vec)
{
    struct { s128 tmp; s128 frame; char pad[0x20]; s128 anim; char pad2[0x20]; s128 res; } v;
    int node;
    char *cls;
    char *fp;
    int *list;
    int n;
    int i;

    node = GetTwoWayLinkNext(o + 0x10C);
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
                         : "r"(vec), "r"(&v.tmp), "r"(o + 0x4F0), "r"(o + 0xA0), "r"(o + 0x4E0)
                         : "memory");
    while (node != 0) {
        cls = GetScriptAnimationClass((void *)GetTwoWayLinkData(node));
        if (cls != 0) {
            fp = o + 0x1C0;
            list = *(int **)(cls + 0x338);
            n = **(int **)(cls + 0x328);
            for (i = 0; --n != -1; i++) {
                int e = *list;

                list += 2;
                if (e != 0 && strcmp(*(char **)(GetLayoutClass((void *)e) + 0x130), RO_0017D150) == 0) {
                    GetObjectAnimationFloatFrame(&v.frame, *(int *)(cls + 0x334), i, *(float *)(fp + 8), *(float *)(fp + 0xC));
                    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vmul.xyz vf5, vf5, vf6\n"
                                         "sqc2 vf5, 0x0(%0)\n"
                                         :
                                         : "r"(&v.res), "r"(vec), "r"(&v.anim)
                                         : "memory");
                    SetLayoutClassScaleElem(o, &v.res, 1);
                    return;
                }
            }
        }
        node = GetTwoWayLinkNext((void *)node);
    }
    SetLayoutClassScaleElem(o, vec, 1);
}

static inline void vecMul(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

void nico_parentAndScaleSync(void)
{
    void *th = isysGetThisSubThread();
    ScriptCharacterWork *ch = (ScriptCharacterWork *)GetCharacterClass(th);
    ScriptLayout *lay = (ScriptLayout *)GetLayoutClass(th);
    void *parent = GetGeometryPointerObject(lay->geo);
    ScriptVector base;
    ScriptVector s;

    if (parent != 0)
        SendCharaMotionSyncStartMsg(th, parent);
    if (lay->parent != 0) {
        SCRSimpleExecCharaGeometry(th);
        SCRSimpleExecCharaGeometry(th);
    } else
        parent = 0;
    base.q = ch->scale.q;
    if (parent != 0) {
        ScriptLayout *my = (ScriptLayout *)GetLayoutClass(th);
        ScriptLayout *pl = (ScriptLayout *)GetLayoutClass(parent);

        for (;;) {
            vecMul(s.f, base.f, pl->scale.f);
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
    char *c;
    register float q __asm__("$f0");
    float inv;

    c = GetCharacterClass((void *)obj);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         :
                         : "r"(target), "r"(*(float **)(c + 0x134)), "r"(out)
                         : "memory");
    L.quat = *(s128 *)(c + 0x470);
    {
        register s128 *m0 __asm__("$2") = &L.m[0];
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(&L.quat), "r"(m0)
                         : "memory");
    }
    {
        register s128 *m3 __asm__("$3") = &L.m[3];
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m3));
    }
    {
        register s128 *m0 __asm__("$2") = &L.m[0];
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
    }
    *(int *)(out + 1) = 0;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(q)
                         : "r"(out)
                         : "$2", "memory");
    inv = 1.0f / q;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(inv)
                         : "memory");
}

static inline void vecSub(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(float *v)
{
    register float length asm("$f0");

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
    return length;
}

static inline void vecScale(float *out, float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2 %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}
static inline void quatToMatrix(float *out, float *quat)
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
                         : : "r"(out), "r"(quat));
}

static inline void matSetIdentityRow(float *row)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n"
                         : : "r"(row) : "memory");
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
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

static inline void matApply(float *out, float *m, float *v)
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

void SCRGetTargetObjXZDirOnMyCtrlGeo(float *out, void *self, void *target)
{
    float *pos = *(float **)(GetLayoutClass(target) + 0x134);
    char *chara = GetCharacterClass(self);
    ScriptVector q;
    ScriptVec4 m[4];
    ScriptVec4 pad[2];

    vecSub(out, pos, *(float **)(chara + 0x134));
    q.q = *(u_long128 *)(chara + 0x470);
    quatToMatrix(m[0], q.f);
    matSetIdentityRow(m[3]);
    matInverse(m[0], m[0]);
    matApply(out, m[0], out);
    out[1] = 0;
    vecScale(out, out, 1.0f / vecLength(out));
}

float SCRGetXZAngle(float *v)
{
    return iosGetATan2fExact(v[0], v[2]);
}

float SCRGetYZAngle(float *v)
{
    return iosGetATan2fExact(v[1], v[2]);
}

void SCRCharaTurn(void *o, float t)
{
    float v = *(float *)(GetCharacterClass(o) + 0x7E8) * 0.9f;
    t = t * 0.1f;
    *(float *)(GetCharacterClass(o) + 0x7E8) = v + t;
}

void SCRCharaTurnDirectInput(void *actor, float fparg0)
{
    (*(float *)((char *)(GetCharacterClass(actor)) + 0x7E8)) = fparg0;
}

void SCRPlayableCharaTurnDirectInput(void *actor, float fparg0)
{
    void *temp_v0;

    temp_v0 = GetCharacterClass(actor);
    (*(float *)((char *)(temp_v0) + 0x768)) = fparg0;
    (*(long *)((char *)(temp_v0) + 0x7D8)) = (long) ((*(long *)((char *)(temp_v0) + 0x7D8)) | 0x40000);
}

void SCRCharaAccel(void *actor, int control, float delta)
{
    void *character;

    character = GetCharacterClass(actor);
    if (*(int *)((char *)character + 0x818) != 0) {
        *(float *)((char *)character + 0x81C) += delta;
        if (*(int *)((char *)character + 0x814) != 0) {
            *(int *)((char *)character + 0x814) = 0;
        }
    } else {
        *(volatile int *)((char *)character + 0x814) = 1;
        *(volatile float *)((char *)character + 0x81C) = 0.0f;
        *(volatile int *)((char *)character + 0x818) = 1;
    }
    *(int *)((char *)character + 0x7EC) = control;
    if ((float)control == 0.0f) {
        *(float *)((char *)character + 0x7E4) = -1.0f;
    }
}

void SCRCharaDead(void *actor)
{
    void *temp_v0;

    temp_v0 = GetCharacterClass(actor);
    (*(long *)((char *)(temp_v0) + 0x858)) = (long) ((*(long *)((char *)(temp_v0) + 0x858)) | 0x200);
}

void SCRCharaStand(void *actor)
{
    char *cls;

    cls = GetCharacterClass(actor);
    *(int *)(cls + 0x7E4) = 0;
    *(int *)(cls + 0x7EC) = 0;
    *(int *)(cls + 0x81C) = 0;
    *(int *)(cls + 0x818) = 0;
    *(int *)(cls + 0x814) = 0;
}

void SCRGetCharNodePos(void *c, void *pos, int *node)
{
    ScriptVector q;
    GetMotionNodeQuaternionPos(&q, c, pos, node[2], 1);
}

void SCRGetRoot(s128 *out, unsigned char *object)
{
    *out = **(s128 **)(GetLayoutClass(object) + 0x134);
}

void SCRGetDir(float *out, void *o)
{
    char *q = GetCharacterClass(o) + 0x470;
    __asm__ __volatile__("lqc2 vf04, 0(%1)\n"
                         "vmul.xyzw vf05, vf04, vf04\n"
                         "vmr32.xyzw vf06, vf04\n"
                         "vmul.xyzw vf07, vf06, vf04\n"
                         "vmr32.xyzw vf06, vf06\n"
                         "vmul.xyzw vf08, vf06, vf04\n"
                         "vsubx.z vf06, vf00, vf05x\n"
                         "vsuby.z vf06, vf06, vf05y\n"
                         "vaddw.y vf06, vf07, vf07w\n"
                         "vsuby.x vf06, vf08, vf08y\n"
                         "vsub.w vf06, vf00, vf00\n"
                         "vadd.w vf05, vf00, vf00\n"
                         "vmulw.xyz vf06, vf06, vf05w\n"
                         "vaddw.z vf06, vf06, vf00w\n"
                         "sqc2 vf06, 0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vecSubXYZW(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecDot(float *a, float *b)
{
    float dot;
    float result;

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

static inline void vecCross(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

float SCRGetAngle(float *from, float *dir, float *to)
{
    float d[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    float angle;

    float dot;
    float result;

    vecSubXYZW(d, to, from);
    iosGetStabXZVector(d, d);
    dot = vecDot(d, dir);
    vecCross(cross, d, dir);
    angle = iosGetACosfExact(dot);
    result = -angle;
    if (cross[1] < 0.0f) {
        result = angle;
    }
    return result;
}

void SCRSetCharaMotionPlaySpeedRatioDirect(void *actor, float fparg0)
{
    (*(float *)((char *)(GetCharacterClass(actor)) + 0x524)) = fparg0;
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
    char *character = GetCharacterClass(actor);
    if (character != 0) {
        *(float *)(character + 0x570) = ratio;
        return 1;
    }
    return 0;
}

int SCRSetCharaRootTurnScaleRatio(void *actor, float ratio)
{
    char *character = GetCharacterClass(actor);
    if (character != 0) {
        *(float *)(character + 0x574) = ratio;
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
        ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.animA, gcGlobalVar.scale);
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
    s.func = func_00044418;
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
    s.func = func_00044418;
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
        *(int *)(GetScriptAnimationClass(o) + 0x348) = (int)done;
        *done = 0;
    }
    ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.animA, gcGlobalVar.scale);
}

void _SCRStartLWSIgnorePause(void *o, int a, int b, int *done)
{
    if (o == 0)
        return;
    PlayScriptAnimationSequence(o, 0, a, b);
    if (done != 0) {
        *(int *)(GetScriptAnimationClass(o) + 0x348) = (int)done;
        *done = 0;
    }
    ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.ignorePauseA, gcGlobalVar.ignorePauseB);
}

static inline int setGeometry(void *object, void *parent, ScriptVector *position, ScriptVector *quaternion)
{
    char *layout;
    if (parent)
        ForceParentLayoutObj(object, parent);
    layout = GetLayoutClass(object);
    (*(ScriptVector **)(layout + 0x134))->q = position->q;
    (*(ScriptVector **)(layout + 0x13C))->q = quaternion->q;
    if (*(void **)(layout + 0x124)) {
        ((ScriptVector *)(layout + 0x60))->q = quaternion->q;
        ((ScriptVector *)(layout + 0x70))->q = position->q;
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
        void *k = cc + 0xE20;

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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline int charaCollision(int a, int ch, float *p0, float *p1)
{
    char *c = GetCharacterClass((void *)ch);

    return c ? ClipCollisionFinder((void *)a, p0, p1, c + 0xE20) : 0;
}

static inline void charaMatrix(float *m, char *c)
{
    quatPosToMatrix(m, *(float **)(c + 0x13C), *(float **)(c + 0x134));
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
    matApply(v0, m[0], p0);
    matApply(v1, m[0], p1);
    return charaCollision(a, ch, v0, v1);
}

void _SCRRequestDamageReaction(void *obj, int *status, float x, float y, float z, float deg)
{
    char *l = GetLayoutClass(obj);
    char *c;
    char *v;
    ScriptVector dir;

    dir.f[0] = x;
    dir.f[1] = y;
    dir.f[2] = z;
    dir.f[3] = 0.0f;
    *(s128 *)(l + 0x30) = dir.q;
    c = GetCharacterClass(obj);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(*(char **)(l + 0x19C) + 0x40), "r"(l + 0x30), "r"(&YUnitVector) : "memory");
    v = *(char **)(l + 0x19C) + 0x40;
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
    *(float *)(*(char **)(l + 0x19C) + 0x50) = deg * 0.017453293f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(c + 0x4B0) : "memory");
    c[0x529] = 1;
    if (status != 0)
        CharaCtrlSetScriptCtrlStatus(obj, status[1]);
}

unsigned char *SCRGetGetGeometryPointerLegalParentObj(void *g)
{
    unsigned char *o = GetGeometryPointerObject(g);
    if (o != 0 && o[8] == 0xA) {
        char *l = GetLayoutClass(o);
        if (*(int *)(l + 0x124) != 0) {
            unsigned char *p = GetGeometryPointerObject(l + 0xC0);
            if (p[8] == 0xD || p[8] == 0x16)
                o = p;
        }
    }
    return o;
}

void *SCRCreateScriptCharObj(void *a, char *param)
{
    char *list = gcGlobalVar.objectLinks + 0x10;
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

static inline void qmul(float *dst, float *a, float *b)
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
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Apply heading, pitch and bank relative to the rest orientation.
   The empty constraints keep each rotation buffer live across its call. */
void _setNodeHPBIllegal(int idx, char *obj, char *base, float *q, float h, float p, float b)
{
    struct { ScriptVec4 a; ScriptVec4 neg; ScriptVec4 c; ScriptVec4 r1; ScriptVec4 r2; ScriptVec4 r3; } L;
    float *cur = (float *)(base + idx * 16);
    char *node;
    __asm__("" : "+r"(cur));
    { char *nb = *(char **)(obj + 8); __asm__("" : "+r"(nb)); node = nb + idx * 64; }

    if (*(int *)(node + 0x38) >= 0) {
        q = IdentityQuaternion;
    }
    qmul(L.a, q, (float *)(node + 0x20));
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(L.a), "r"(L.neg) : "memory");
    qmul(L.c, L.neg, cur);
    *(s128 *)cur = *(s128 *)L.a;
    {
        short a1 = (short)(h * 182.04444f);
        float *p1;
        p1 = L.r1;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a1, YUnitVector);
        __asm__("" : "+r"(p1));
        qmul(cur, cur, L.r1);
    }
    {
        short a2 = (short)(-p * 182.04444f);
        float *p1;
        p1 = L.r2;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a2, XUnitVector);
        __asm__("" : "+r"(p1));
        qmul(cur, cur, L.r2);
    }
    {
        short a3 = (short)(b * 182.04444f);
        float *p1;
        p1 = L.r3;
        SetQuaternionByAxisRotateVWithNoRegularize(p1, -a3, ZUnitVector);
        __asm__("" : "+r"(p1));
        qmul(cur, cur, L.r3);
    }
    qmul(cur, cur, L.c);
}

static inline void qnorm(float *q)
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
                         : : "r"(q) : "memory");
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
    char *node = *(char **)(obj + 8) + idx * 64;
    float *out;

    if (*(int *)(node + 0x38) < 0) {
        rr = L.r;
    } else {
        rr = L.r;
        q = IdentityQuaternion;
    }
    *(s128 *)L.q10 = *(s128 *)q;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(qq), "r"(L.neg) : "memory");
    qmul(rr, L.neg, cur);
    out = cur;
    __asm__("");
    if (halfPi)
        GetEulerYXZFromQuaternionZHalfPI(L.e, rr);
    else
        GetEulerYXZFromQuaternion(L.e, rr);
    L.e[1] += h * 0.017453292519943295f;
    L.e[0] += 0.017453292519943295f * -p;
    L.e[2] += b * 0.017453292519943295f;
    GetQuaternionByEulerYXZ(L.r, L.e[0], L.e[1], L.e[2]);
    qmul(out, qq, L.r);
    qnorm(out);
}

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

static inline void vmul3(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* Rotate each node relative to q, then apply the scaled, rotated offset.
   The scalar quaternion temporaries keep the calls' stack addresses separate.
   Pin y across the loop and take both pointers before writing the offset
   so all four stores stay stack-relative. */
void _setRootXYZHPB(char *obj, char *base, float *q, float *pos, float *scale, float x, float y0, float z, float h, float p, float b)
{
    register float y asm("$f25") = y0;
    ScriptVec4 neg, c;
    s128 r1, r2, r3;
    s128 *src;
    float *out;
    char *nodes = *(char **)(obj + 8);
    int idx = 0;

    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(q), "r"(neg) : "memory");
    do {
        float *cur = (float *)(base + idx * 16);
        qmul(c, neg, cur);
        *(s128 *)cur = *(s128 *)q;
        {
            short a1 = (short)(h * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r1, -a1, YUnitVector);
            qmul(cur, cur, (float *)&r1);
        }
        {
            short a2 = (short)(-p * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r2, -a2, XUnitVector);
            qmul(cur, cur, (float *)&r2);
        }
        {
            short a3 = (short)(b * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r3, -a3, ZUnitVector);
            qmul(cur, cur, (float *)&r3);
        }
        qmul(cur, cur, c);
        qnorm(cur);
    } while ((idx = *(int *)(nodes + idx * 64 + 0x34)) >= 0);
    out = (float *)&r1;
    src = &r1;
    out[3] = 0.0f;
    out[0] = -x;
    out[2] = -z;
    out[1] = y;
    vmul3(out, (float *)src, scale);
    quatRotateVector((float *)&r2, q, (float *)&r1);
    vadd3(pos, pos, (float *)&r2);
}

float getexpressiondatapoint(int arg0, int arg1)
{
    return (*(float *)((char *)(((arg1 * 0x10) + arg0)) + 4));
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

int setGameFlagForGameObj(void *obj)
{
    char *g = GetLayoutClass(obj) != 0 ? *(char **)(GetLayoutClass(obj) + 0x1A4) : 0;

    if (dldResolve((unsigned int *)(g + 0x10)) != 0) {
        gStatGobjDispGflagSet(dldResolve((unsigned int *)(g + 0x10)));
        return 1;
    }
    return 0;
}

int chkGameFlagForGameObj(void *obj)
{
    char *g = GetLayoutClass(obj) != 0 ? *(char **)(GetLayoutClass(obj) + 0x1A4) : 0;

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
        _gcCreateChildScriptObj(func_000420B8, st, rootPtn, 0x4000, 0, 4, RO_0017D138, parent);
        st = 0;
    }
}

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

void nico_weaponUpdateGeometry(char *c)
{
    s128 *one;

    UpdateLayoutClassPastSimpleGeometry(c);
    UpdateLayoutClassParentGeometry(c, 0, 0);
    {
        register float *rq __asm__("$3") = *(float **)(c + 0x13C);
        VU_QUAT_NORMALIZE(rq);
    }
    if (*(int *)(c + 0x124) != 0) {
        GetGeometryPointerScale(c + 0x90, c + 0xC0);
    } else {
        one = &All1Vector;
        *(s128 *)(c + 0x90) = *one;
    }
    UpdateLayoutClassSimpleGeometry(c, gcGlobalVar.scale);
}

void *getBosstatusDispMode(void)
{
    return D_0017A9A0;
}

static void func_00044418(void)
{
    void *th = isysGetThisSubThread();

    while (!ExecObjectAnimation(th, get_main_cameraman_camera_obj(), gcGlobalVar.ignorePauseA, gcGlobalVar.ignorePauseB))
        isysSleepSubThread();
}

void *getBoneCollisionDebugMode(void)
{
    return D_0017A9A4;
}

void SCRSetScriptKeyToWallObject(void *a, unsigned int *h)
{
    char *cls = GetCharacterClass(a);

    if (*(int *)(cls + 0xF3C) != 0) {
        void *o = GetGeometryPointerObject(cls + 0xEF0);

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
    char *c = GetLayoutClass(th);
    s128 *one = &All1Vector;
    ScriptCharacterGlobals *g = &gcGlobalVar;

    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(c);
        UpdateLayoutClassParentGeometry(c, 0, 0);
        {
            register float *rq __asm__("$3") = *(float **)(c + 0x13C);
            VU_QUAT_NORMALIZE(rq);
        }
        if (*(int *)(c + 0x124) != 0) {
            GetGeometryPointerScale(c + 0x90, c + 0xC0);
        } else {
            *(s128 *)(c + 0x90) = *one;
        }
        UpdateLayoutClassSimpleGeometry(c, g->scale);
        FlushCollisionWork(th);
        scrRun();
    }
}

void nico_updatescript(void)
{
    void *t = isysGetThisSubThread();
    char *l = GetLayoutClass(t);
    ScriptCharacterGlobals *g = &gcGlobalVar;
    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(l);
        UpdateLayoutClassParentGeometry(l, 0, 0);
        UpdateLayoutClassSimpleGeometry(l, g->scale);
        FlushCollisionWork(t);
        scrRun();
    }
}

void SCRSetMyOwnGameFlag(void *a)
{
    unsigned int *h = (unsigned int *)(*(char **)(GetLayoutClass(a) + 0x1A4) + 0x10);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p != 0)
        _gameFlagSet(*(int *)(p + 8));
}

void SCRResetMyOwnGameFlag(void *a)
{
    unsigned int *h = (unsigned int *)(*(char **)(GetLayoutClass(a) + 0x1A4) + 0x10);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p != 0)
        _gameFlagCls(*(int *)(p + 8));
}

void SCRResetCharacterObj4DDynamicsInfo(void *character)
{
    RequestCharacterMotionShiftFunc(character, &func_00044888);
}

void nico_demoCharaScaleSync(void)
{
    char *c = GetCharacterClass(isysGetThisSubThread());
    s128 s = *(s128 *)(c + 0x90);
    for (;;) {
        func_000421F8(c, (float *)&s);
        scrRun();
    }
}

void nico_parentSync(void)
{
    void *t = isysGetThisSubThread();
    char *l = GetLayoutClass(t);
    void *g = GetGeometryPointerObject(l + 0xC0);
    if (g != 0)
        SendCharaMotionSyncStartMsg(t, g);
    if (*(int *)(l + 0x124) != 0) {
        SCRSimpleExecCharaGeometry(t);
        SCRSimpleExecCharaGeometry(t);
    }
    for (;;)
        scrRun();
}

static void func_00044888(void *object)
{
    ResetCharacterObj4DDynamicsInfo(object);
}
