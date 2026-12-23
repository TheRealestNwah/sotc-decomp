/* MANAGER script animation objects (0x87E40 to 0x91730): creating one from an animation definition, its nodes'
 * objects, lights, fog, wind, sounds and effects, playing its sequences frame by frame, and debug drawing of the
 * judge volumes. Needs -fno-strict-aliasing. */
#include "port.h"
#include "manager/script_animation.h"
#include "vu0_ext.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern int DldSysUndefSymbol;
extern ScriptAnimationGlobalBaseInfo info;
extern LayoutVec IdentityQuaternion;
extern LayoutVec ZeroPoint;
extern LayoutVec ZeroVector;
extern LayoutVec All1Vector;
extern LayoutVec XUnitVector;
extern LayoutVec YUnitVector;
extern LayoutVec ZUnitVector;
extern int CheckDamageLetter;
extern char rootPtn[];
extern char D_00136DA0[];
extern char D_00136DA4[];
extern char D_00136DA8[];
extern int *ScriptCtrlDef_SCRGflagOnStart;

extern int rand(void);
extern int printf(const char *, ...);
extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosResetCpuRapCounter(int);
extern void iosScaleMatrixV(void *, void *, void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosGetSinCosf(float *, float);
extern char *iosgluGetCameraContext(void);
extern void glBegin(int);
extern void glEnd(void);
extern void glVertex3f(float, float, float);
extern void glColor4f(float, float, float, float);
extern void glBlendFunc(int, int);
extern void glLoadMatrixf(void *);
extern void glEnable(int);
extern void glDisable(int);
extern int *GetGlDebugSw(void);
extern void DebugDispBox(void *, int);
extern int ClipPoint(void *, void *);

extern unsigned char *_isysCreateObj(void *, int, int, int, int, int);
extern void isysInitISYSLetterObj(unsigned char *);
extern void isysFlushISYSLetterObj(void *);
extern void isysSetObjImmediateDeleteFunc(unsigned char *, int);
extern void isysRequestDeleteObj(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);

extern void *GetTwoWayLinkNext(void *);
extern unsigned char *GetTwoWayLinkData(void *);
extern void ScanAllTwoWayLink(void *, void *, int);
extern int CheckLegalCollisionGP(void *);
extern void *GetGeometryPointerObject(void *);
extern int GetGeometryPointerObjectParentNodeId(void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, int, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern void ExchangeLWVector(void *, void *);
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern int ClipCollisionVariableXZSurface(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, int (*)(), int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);

extern char *GetCharacterClass(void *);
extern char *GetAnimationClass(void *);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void ReparentCharacterObj(void *);
extern int GetDamageClass(void *);
extern void ResetDamageClass(int);
extern void CheckLetter(void *, void *);
extern void SendDamageLetter(void *, int, int, LayoutVec *);
extern void SendDamageBoxLetter(void *, int, int, void *, void *, void *);
extern void SendDamageCylinderLetter(void *, int, int, void *, void *, void *);
extern void SendVolumeShapeDamageLetter(void *, int, int, int, void *, void *, float *, void *);

extern void EntryChildGroupManagerObj(void *, void *, void *);
extern void ExecChildGroupManagerObj(void *, void *);
extern void InitChildGroupManagerObj(unsigned char *);
extern void FlushChildGroupManagerObj(unsigned char *);
extern void GetClothDynamics(unsigned char *, float, float, int, int);
extern int GetScriptLayoutObjWorkSize(void *);
extern void InitScriptLayoutObj(unsigned char *, void *);
extern void FlushScriptLayoutObj(void *);
extern void FlushScriptLayoutObjImmediate(void *);
extern int GetJudgeVolumeClassWorkSize(int *);
extern void InitJudgeVolumeClass(void *, int *, void *);
extern void FlushJudgeVolumeClass(void *);
extern void FlushJudgeVolumeClassImmediate(void *);
extern char *GetJudgeVolumeClass(unsigned char *);
extern void **GetJudgeVolumeClassObjectGroup(char *, unsigned int *);
extern int EntryJudgeVolumeClassObjectGroup(void *, int, void *);
extern void SetJudgeVolumeInfo(void *, int, void *, void *, void *, void *, void *, float, float, float);
extern int CheckPositionInsideOfJudgeVolumeInfo(void *, void *);

extern void *initAnimDefSegOneElement(void *);
extern char *GetAnimationDefClass(void *);
extern ScriptAnimHolder *initAnimationObjResource(int *);
extern void InitAnimationClass(ScriptAnimClock *, void *);
extern void ResetAnimeFrameTableInfo(void *, void *, int);
extern void ExecAnimeTableInfo(void *, void *, float);
extern void GetAnimationClassCurrentInfoDirectResource(void *, void *, float, float);
extern void GetAnimationClassCurrentInfoWithOutsideLimit(void *, int, float, float);

extern unsigned char *initLayoutObj(char *, void *, void *, void *);
extern unsigned char *initScriptLwsorientObj(int, void *, void *, void *, int, void *, int, unsigned char *, int);
extern unsigned char *initScriptLayoutObj(void *, void *, void *, int, int, unsigned char *, int);
extern int add_object_animation_camera_region(void *, int, int);
extern void delete_object_animation_camera_region(void *);
extern void *fsEffectCreateSetScriptWithPlayMode(void *, unsigned char *, void *, signed char *);
extern int ExecEff();
extern int get_particle_camera_follow_attr_from_effect_id(int);
extern int KickParticleGetResourceId(void *);
extern int set_npe_blend_ratio_particle_emitter(int, int, float);
extern int set_generate_particle_flag(int, int, int);
extern int SequenceKickParticle();
extern int SequenceKickWind(int, ScriptWindGeometry *);
extern int SequenceKickWindBox(int, ScriptWindGeometry *);
extern int SequenceKickWindVolumeShape(int, ScriptWindGeometry *);
extern int SequenceKickCameraVibration(int, void *);
extern void seSetKeyOnOff(void *, int);
extern void *AddCollMan(void *, void *, int);
extern void *AddGlLightMan(void *, void *, int);
extern void *AddGaLightMan(void *, void *, int);
extern void DeleteCollMan(void *);
extern void DeleteGlobalLight(void *);
extern void DeleteGameLight(void *);
extern void SetFogColAvailableFlag(void *, int);
extern void SetGlobalLightAvailable(void *, int);
extern void SetGameLightAvailable(void *, int);
extern void ForceFogColFlagEnvelope(void *);
extern void ForceGlobalLightFlagEnvelope(void *);
extern void ForceGameLightFlagEnvelope(void *);
extern void GlobalLightConsistencyWorkGrp();
extern int IsEnvelopeFogType(void *);
extern int IsEnvelopeGlobalLightType(void *);
extern int IsEnvelopeDistantLightType(void *, void *);
extern int IsEnvelopeGameLightType(void *);
extern void UpdateFogCol(void *, void *);
extern void UpdateFogAnim(void *, void *);
extern void UpdateGlobalLightInRange(void *, void *);
extern void UpdateGlobalLightOutRange(void *, void *);
extern void UpdateGlobalLightAmbient(void *, void *);
extern void UpdateGlobalLightDistant(void *, void *);
extern void UpdateGameLight(void *, void *);
extern void UpdateClipGameLight(void *, void *);

static void func_00087E40(unsigned char *obj);
static void func_00087F68(unsigned char *obj);
static void func_00088258(unsigned char *obj);
static void func_00088678(unsigned char *obj, int sw);
static void func_00088858(ScriptAnimWork *work, float dt);
static void func_000895D8(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int state);
static int func_00089910(int childGroup, int effect, unsigned char *chr, unsigned char *obj, unsigned char *target,
                         int flag, void *coll, LayoutVec *quat, void *gp, float lengthSq);
static void updateWindGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                          int flag);
static void updateWindBoxGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                             int flag);
static void func_0008A6A8(ScriptAnimObjDef *def, unsigned char *obj, void *heap);
static void func_0008BE00(unsigned char *obj, float rate, float delta);
static int func_0008BF90(unsigned char *obj, float delta, float unused);
static void func_0008C5C0(int n, float range, float r, float step, float y);
static void func_0008C988(int n, float r0, float r1, float range, float y);
static void func_0008CC60(void *a0, void *a1, void *a2, float *size, float *color);
static void func_0008CDA0(float range, float scale, float step, int nlon, int nlat);
static void func_0008D058(float *color, float step, float A, float B);
static void func_0008D6D0(ScriptAnimWork *work, unsigned char *obj, unsigned char *chr, unsigned char *target,
                          int node, ObjectFrame *frame, int arg, ScriptAnimSubDef *kind, void *env, float t,
                          float dt);
static void updateParticleDissolveGeo(int childGroup, unsigned char *obj, unsigned char *chr,
                                      unsigned char *target, int node, LayoutVec *geo, unsigned char *follow,
                                      void *effect, int id, int flag,
                                      int (*kickfn)(int, unsigned char *, unsigned char *, int, void *),
                                      int (*toggle)(void *, int, int));
static void EntryScriptAnimationObjJudgeVolumeGroup(unsigned char *obj, void *volume);
static int func_00090C20(int (*cb)(), int handle, unsigned char *obj, unsigned char *a3, int childGroup,
                         unsigned char *node, int kind, void *rot, void *extra);
static int func_00090D28(unsigned char *obj, unsigned char *chr, unsigned char *target, LayoutVec *geo,
                         void *effect, int follow);
static int func_00090DC0(unsigned char *obj, unsigned char *chr, unsigned char *target, LayoutVec *geo,
                         void *effect, int follow);
static int func_00090E58(int handle, unsigned char *obj, int node);
static void func_00090EC0(unsigned char *obj, int arg, ScriptAnimWork *work, float t, float dt);
static void T_00091038(unsigned char *obj);
static void T_00091098(unsigned char *obj);
static void T_00091170(void *obj, void *group);
static int func_00091190(unsigned char *obj, LayoutVec *geo, void *effect, int follow);
static int func_000912A0(int childGroup, int effect, unsigned char *chr, unsigned char *obj,
                         unsigned char *target);
static int func_000913D0(int childGroup, int effect, unsigned char *chr, unsigned char *obj,
                         unsigned char *target);
static int func_00091500(void *surface);
static void func_00091540(void *object, int enabled);
static void func_00091688(unsigned char *obj, LayoutObjClass *layout);

/* The first half of a quaternion-and-position to matrix conversion: the three rotation rows. */
#define QUAT_ROWS_FROM(op)                                                                                         \
    "vaddw.xyz vf12, vf0, vf0w\n"                                                                                  \
    "lqc2 vf11, 0x0(" op ")\n"                                                                                    \
    "vmr32.w vf14, vf0\n"                                                                                          \
    "vmr32.w vf15, vf0\n"                                                                                          \
    "vmr32.w vf16, vf0\n"                                                                                          \
    "vopmula.xyz ACC, vf11, vf12\n"                                                                                \
    "vmadd.xyz vf11, vf0, vf0\n"                                                                                   \
    "vmadd.xyz vf10, vf11, vf12\n"                                                                                 \
    "vmul.xyz vf13, vf11, vf10\n"                                                                                  \
    "vopmula.xyz ACC, vf11, vf10\n"                                                                                \
    "vmaddw.xyz vf15, vf10, vf11w\n"                                                                               \
    "vmsubw.xyz vf16, vf10, vf11w\n"                                                                               \
    "vopmula.xyz ACC, vf13, vf12\n"                                                                                \
    "vmadd.xyz vf17, vf13, vf12\n"                                                                                 \
    "vopmula.xyz ACC, vf15, vf12\n"                                                                                \
    "vmadd.xyz vf15, vf0, vf0\n"                                                                                   \
    "vsub.xyz vf14, vf12, vf17\n"                                                                                  \
    "vmove.yz vf17, vf14\n"                                                                                        \
    "vmove.y vf14, vf16\n"                                                                                         \
    "vmove.y vf16, vf15\n"                                                                                         \
    "vmove.y vf15, vf17\n"                                                                                         \
    "vmove.z vf14, vf15\n"                                                                                         \
    "vmove.z vf15, vf16\n"                                                                                         \
    "vmove.z vf16, vf17\n"
#define QUAT_STORE_ASM QUAT_ROWS_FROM("%1") "sqc2 vf14, 0x0(%0)\nsqc2 vf15, 0x10(%0)\nsqc2 vf16, 0x20(%0)\n"
/* The last row: the position. */
#define QUAT_TRANS_ASM "lqc2 vf4, 0x0(%1)\nvmove.w vf4, vf0\nsqc2 vf4, 0x30(%0)\n"
#ifdef TARGET_PC
#define QUAT_MATRIX_ROWS(d, q) do { \
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3)); \
    vu0_load(11, (char *)(q)); \
    vu0_mr32(&VF(14), VU0_W, VF(0)); \
    vu0_mr32(&VF(15), VU0_W, VF(0)); \
    vu0_mr32(&VF(16), VU0_W, VF(0)); \
    vu0_opmula(VF(11), VF(12)); \
    vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0)); \
    vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12)); \
    vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10)); \
    vu0_opmula(VF(11), VF(10)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3)); \
    vu0_opmula(VF(13), VF(12)); \
    vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12)); \
    vu0_opmula(VF(15), VF(12)); \
    vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0)); \
    vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17)); \
    vu0_move(&VF(17), 6, VF(14)); \
    vu0_move(&VF(14), VU0_Y, VF(16)); \
    vu0_move(&VF(16), VU0_Y, VF(15)); \
    vu0_move(&VF(15), VU0_Y, VF(17)); \
    vu0_move(&VF(14), VU0_Z, VF(15)); \
    vu0_move(&VF(15), VU0_Z, VF(16)); \
    vu0_move(&VF(16), VU0_Z, VF(17)); \
    vu0_store((char *)(d), 14); \
    vu0_store((char *)(d) + 0x10, 15); \
    vu0_store((char *)(d) + 0x20, 16); \
} while (0)
#else
#define QUAT_MATRIX_ROWS(d, q) __asm__ __volatile__(QUAT_STORE_ASM : : "r"(d), "r"(q) : "memory")
#endif
#ifdef TARGET_PC
#define QUAT_MATRIX_TRANS(d, t) do { \
    vu0_load(4, (char *)(t)); \
    vu0_move(&VF(4), VU0_W, VF(0)); \
    vu0_store((char *)(d) + 0x30, 4); \
} while (0)
#else
#define QUAT_MATRIX_TRANS(d, t) __asm__ __volatile__(QUAT_TRANS_ASM : : "r"(d), "r"(t) : "memory")
#endif

/* m = the matrix of rotation q and position t. The variants differ only in the registers gcc gives the operands. */
static inline void quatMatrix(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;

    QUAT_MATRIX_ROWS(dst0, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

/* Listing qq twice gives it the Original's register. */
static inline void quatMatrixTwice(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;

#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(qq));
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
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
    }
#else
    __asm__ __volatile__(QUAT_STORE_ASM : : "r"(dst), "r"(qq), "r"(qq) : "memory");
#endif
    QUAT_MATRIX_TRANS(dst, tt);
}

/* The work of a script animation object, 0 for any other object. */
static inline ScriptAnimWork *scriptWork(unsigned char *obj)
{
    return obj[8] == 0xD ? (ScriptAnimWork *)(obj + 0x20) : 0;
}

/* The same written with an if, which compiles differently. */
static inline ScriptAnimWork *scriptWorkIf(unsigned char *obj)
{
    if (obj[8] == 0xD) {
        return (ScriptAnimWork *)(obj + 0x20);
    }
    return 0;
}

/* Resolves a reference into another resource module: an encoded offset to the module and an index. */
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldModule *t = off != 0 ? *(DldModule **)((char *)h - off) : 0;

    return (t != 0 && t != (DldModule *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->stride
               : 0;
}

#define NODE_COORD(q, p, target, node)                                                                             \
    GetMotionNodeQuaternionPosToolCoord((Vec4 *)(q), (Vec4 *)(p), (int)(target), node, 1)

/* The rows are written through the copy of dst. */
static inline void quatMatrixCopy(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    void *qq = q;
    void *tt = t;

    QUAT_MATRIX_ROWS(dst, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

static void func_00087E40(unsigned char *obj)
{
    ScriptAnimWork *work = scriptWork(obj);
    ScriptAnimSub *sub = work->subs;
    ScriptAnimSubDef *def = work->header->subs;
    int i;

    i = work->header->n;
    while (i-- != 0) {
        if (!IsNonISysObjTypeRes(def->type)) {
            if (def->enabled != 0) {
                if (def->type < 0x2B) {
                    if (def->type >= 0x27)
                        delete_object_animation_camera_region(sub->child);
                }
                if (sub->env != 0) {
                    isysRequestDeleteObj(sub->env);
                    sub->env = 0;
                }
            }
        } else {
            switch (def->type) {
            case 0x18:
                if (sub->env != 0)
                    SetGlobalLightAvailable(sub->env, 0);
                break;
            case 0x1B:
            case 0x1C:
            case 0x21:
            case 0x22:
            case 0x23:
                if (sub->env != 0)
                    SetGameLightAvailable(sub->env, 0);
                break;
            }
        }
        def++;
        sub++;
    }
}

static void func_00087F68(unsigned char *obj)
{
    ScriptAnimWork *outer = scriptWork(obj);
    ScriptAnimWork *work;
    ScriptAnimHeader *hdr;
    int i;

    func_00087E40(obj);
    work = scriptWork(obj);
    hdr = work->header;
    for (i = 0; i < hdr->n; i++) {
        if (work->subs[i].child != 0) {
            isysRequestDeleteObj(work->subs[i].child);
            FlushLayoutObj(work->subs[i].child);
        }
    }
    if (work->cloths != 0) {
        iosFree(work->cloths);
        work->cloths = 0;
        work->clothCount = 0;
    }
    if (outer->volume != 0)
        FlushJudgeVolumeClassImmediate(outer->volume);
    FlushScriptLayoutObjImmediate(obj);
    FlushChildGroupManagerObj(obj);
    if (outer->def->flags.use.max)
        outer->def->flags.use.count--;
}

void SetScriptAnimationObjAccessSwitch(unsigned char *o, int sw)
{
    ScriptAnimWork *anim = scriptWorkIf(o);
    int i;
    int n;

    if (anim->playMode != 1 && SetLayoutObjAccessSwitchThisObjOnly(o, sw)) {
        ScriptAnimWork *a = scriptWorkIf(o);
        ScriptAnimHeader *res = a->header;
        i = 0;
        if (res->n > 0) {
            do {
                ScriptAnimSub *c = (ScriptAnimSub *)((i << 3) + (int)a->subs);
                int t = i * 12;

                if (c->child != 0) {
                    SetLayoutObjAccessSwitchThisObjOnly(c->child, sw);
                } else if (((ScriptAnimSubDef *)((char *)res->subs + t))->type == 0x11) {
                    if (c->env != 0)
                        SetFogColAvailableFlag(c->env, sw);
                }
                i++;
            } while (i < a->header->n);
        }
    }
    n = anim->header->n;
    for (i = 0; i < n; i++) {
        unsigned char *obj = anim->subs[i].child;

        if (obj != 0) {
            void *link;

            for (link = GetTwoWayLinkNext(&GetLayoutClass(obj)->childLink); link != 0;
                 link = GetTwoWayLinkNext(link)) {
                unsigned char *d = GetTwoWayLinkData(link);

                if (d[8] != 9)
                    SetLayoutObjAccessSwitch(d, sw);
            }
        }
    }
}

/* Switches the object and its nodes' objects on or off. */
static inline void setAccessSwitch(unsigned char *obj, int sw)
{
    ScriptAnimWork *work;
    ScriptAnimHeader *list;
    int i;

    if (SetLayoutObjAccessSwitchThisObjOnly(obj, sw) == 0)
        return;
    work = scriptWorkIf(obj);
    list = work->header;
    for (i = 0; i < work->header->n; i++) {
        if (work->subs[i].child != 0) {
            SetLayoutObjAccessSwitchThisObjOnly(work->subs[i].child, sw);
        } else {
            ScriptAnimSubDef *def = list->subs + i;

            if (def->type == 0x11) {
                if (work->subs[i].env != 0)
                    SetFogColAvailableFlag(work->subs[i].env, sw);
            }
        }
    }
}

static void func_00088258(unsigned char *obj)
{
    ScriptAnimWork *work = scriptWorkIf(obj);

    work->playMode = 1;
    work->sequence = -1;
    setAccessSwitch(obj, 0);
}

/* Fills in what a wind kick needs from the object's layout class. */
static inline ScriptWindGeometry *windGeometry(unsigned char *obj, ScriptWindGeometry *w, char *gp)
{
    ScriptWindGeometry *p = w;
    LayoutObjClass *layout = GetLayoutClass(obj);

    p->flag = &layout->accessSwitch;
    p->x8 = (float *)&layout->x40;
    p->xC = (float *)&layout->x40 + 1;
    p->x4 = (float *)&layout->x40 + 2;
    SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
    return p;
}

int StartAnimationSubObjInfinitePart(int childGroup, unsigned char *child, int arg, unsigned char *obj, int x4,
                                     int type, ObjectFrame *frame, int handle)
{
    int result = 0;
    ScriptWindGeometry wp;

    switch (type) {
    case 4:
        updateWindGeo(child, obj, 0, frame, handle, 1);
        result = SequenceKickWind(handle, windGeometry(child, &wp, wp.geometry));
        break;
    case 48:
        updateWindGeo(child, obj, 0, frame, handle, 1);
        result = SequenceKickWindBox(handle, windGeometry(child, &wp, wp.geometry));
        break;
    case 47:
        updateVolumeShapePQSGeo(child, obj, 0, frame, handle, 1, 0);
        result = SequenceKickWindVolumeShape(handle, windGeometry(child, &wp, wp.geometry));
        break;
    case 2:
        result = func_00090D28(child, obj, obj, (LayoutVec *)&frame->v10, (void *)handle, arg);
        break;
    case 45:
        result = func_00090DC0(child, obj, obj, (LayoutVec *)&frame->v10, (void *)handle, arg);
        break;
    case 7:
        updateCamVibGeo(child, obj, 0, (LayoutVec *)&frame->v10, handle, 1);
        result = func_00090E58(handle, child, 0);
        break;
    case 12:
        updateSEGeo(0, child, obj, obj, 0, (LayoutVec *)&frame->v10, handle, 1);
        result = func_00090C20(kickEffect, handle, child, obj, childGroup, child, 0, &IdentityQuaternion,
                               &ZeroPoint);
        break;
    case 39:
    case 40:
    case 41:
    case 42:
        update_camera_region_geometry(child, obj, 0, frame, type);
        add_object_animation_camera_region(child, handle, type);
        break;
    }
    return result;
}

static void func_00088678(unsigned char *obj, int sw)
{
    LayoutObjClass *cls = GetLayoutClass(obj);
    void *p;

    if (cls->hasParent != 0)
        p = GetGeometryPointerObject(cls->geometryPointer);
    else
        p = 0;
    if (p != 0)
        setAccessSwitch(obj, GetLayoutClass(p)->accessSwitch);
    else
        setAccessSwitch(obj, sw);
}

/* Puts a parented object back on its parent, tilted to the parent's surface if asked and there is one. */
static void func_00088858(ScriptAnimWork *work, float dt)
{
    LayoutObjClass *layout = &work->layout;
    void *ground;
    void *plane;
    LayoutObjClass *parent;
    float q[4] __attribute__((aligned(16)));
    s128 *rq;

    if (!layout->hasParent)
        return;
    ground = 0;
    if (work->x367) {
        if (!CheckLegalCollisionGP(work->layout.geometryPointer)) {
            parent = GetLayoutClass(GetGeometryPointerObject(work->layout.geometryPointer));
            if (parent->hasParent && CheckLegalCollisionGP(parent->geometryPointer))
                ground = parent->geometryPointer;
        }
    }
    if (ground) {
        plane = GetGeometryPointerSurfacePlane(ground);
        rq = layout->quat;
        GetDifferencialQuaternionWithNoRegularize(q, plane, &YUnitVector, &ZUnitVector);
        vu0_quatMul(rq, q, rq);
        vu0_normalize4(rq);
        GetGeometryPointerPosition(layout->worldPos, ground);
    } else {
        UpdateLayoutClassParentGeometry(layout, ZeroVector.f, ZeroVector.f);
    }
    UpdateLayoutClassSimpleGeometry(layout, dt);
}

static inline float sequenceStart(ScriptAnimHeader *hdr, int seq)
{
    if (seq >= hdr->sequenceCount)
        return -1.0f;
    return hdr->sequences[seq];
}

/* Starts every enabled sub-object animation at frame 0 and switches the lights on. */
static inline void startSubObjs(unsigned char *obj, int arg)
{
    ObjectFrame frame;
    ScriptAnimWork *cls = scriptWorkIf(obj);
    ObjectAnimation *animation = cls->animation;
    ScriptAnimHeader *hdr = cls->header;
    ScriptAnimSub *sub = cls->subs;
    ScriptAnimSubDef *def = hdr->subs;
    int n = hdr->n;
    int i = 0;

    while (n-- != 0) {
        if (def->enabled != 0) {
            unsigned char *id = sub->child;
            int param = def->param;

            GetObjectAnimationFloatFrame(&frame, animation, i, 0.0f, 0.0f);
            sub->env = (void *)StartAnimationSubObjInfinitePart(cls->childGroup, id, arg, obj, 0, def->type, &frame,
                                                                param);
        }
        switch (def->type) {
        case 0x18:
            if (sub->env != 0)
                SetGlobalLightAvailable(sub->env, 1);
            break;
        case 0x1B:
        case 0x1C:
        case 0x21:
        case 0x22:
        case 0x23:
            if (sub->env != 0)
                SetGameLightAvailable(sub->env, 1);
            break;
        }
        i++;
        def++;
        sub++;
    }
}

/* Never referenced; the Original's .rodata has these 16 zero bytes here. */
static const LayoutVec RO_00140160 = {.f = {0.0f, 0.0f, 0.0f, 0.0f}};

/* Starts sequence seq (-1: the whole animation) of a script animation object. Mode 1 stops it instead, mode 7
 * starts at the sequence's end (for playing backwards) and mode 3 also runs the definition's play callback.
 * func_00088258 has to be defined in this file: it decides a delay slot here. */
int PlayScriptAnimationSequence(unsigned char *obj, int arg, int seq, int mode)
{
    ScriptAnimWork *cls;
    ScriptAnimHeader *hdr;
    ObjectAnimation *animation;

    func_00087E40(obj);
    cls = scriptWorkIf(obj);
    hdr = cls->header;
    animation = cls->animation;
    cls->still = GetLayoutClass(obj)->hasParent == 0 && animation->frames < 3;
    cls->x369 = 0;
    if (mode != 1) {
        ScriptAnimClock *anim;

        func_00088678(obj, 1);
        cls->playMode = mode;
        cls->sequence = seq;
        anim = &cls->clock;
        if (mode == 7) {
            if (seq < 0)
                anim->frame = animation->frames - 1;
            else
                anim->frame = sequenceStart(hdr, seq + 1);
            anim->lastFrame = anim->frame;
        } else if (seq < 0) {
            anim->lastFrame = anim->frame = 0.0f;
        } else {
            if (seq >= hdr->sequenceCount)
                return -2;
            anim->lastFrame = anim->frame = hdr->sequences[cls->sequence];
        }
        ResetAnimeFrameTableInfo(anim->table, dldElement(&cls->def->frameTable), 0);
        startSubObjs(obj, arg);
        if (cls->x365 != 0) {
            func_00088858(cls, 1.0f);
            func_00090EC0(obj, arg, cls, 0.0f, 1.0f);
        }
        if (mode == 3 && hdr->res->onPlay != 0)
            hdr->res->onPlay(obj);
        return 0;
    }
    func_00088258(obj);
    return -1;
}

/* Scales and places a layout object from a node of the target; offq and offv are the offset from the node. */
static inline void calcNodeCoordObject(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                       void *offq, LayoutObjClass *lc, LayoutVec *g)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutVec sc;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        mtx = &m;
        NODE_COORD(&q, &p, target, node);
        quatMatrix(&m, &q, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    ASM_BARRIER("");
    vu0_apply(pos, mtx, offv);
    vu0_mul3(&sc, &GetLayoutClass(target)->scale, g + 2);
    SetLayoutClassScaleElem(lc, &sc, 1);
}

/* The $2 clobber keeps gcc from making the mode branch likely. */
static inline int isVisibleClipped(void *pos, int mode)
{
    int vis = 1;
    int clip = ClipPoint(pos, iosgluGetCameraContext() + 0x5A0);

    if (mode == 2) {
        ASM_BARRIER("" : : : "$2");
        if (clip != 0)
            vis = 0;
    } else {
        int below = mode < 3;

        ASM_BARRIER("" : : "r"(below));
        return 1;
    }
    return vis;
}

void updateObjectGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int unused4,
                     int unused5, float dt, int flag)
{
    LayoutVec *g = (LayoutVec *)&frame->v10;
    LayoutObjClass *tl = GetLayoutClass(target);
    LayoutObjClass *lc = GetLayoutClass(obj);
    void *e;

    SetLayoutObjAccessSwitch(obj, tl->accessSwitch);
    UpdateLayoutClassPastSimpleGeometry(lc);
    {
        void *offq = &frame->v20;
        LayoutVec *offv = (LayoutVec *)&frame->v10;
        s128 *rot = lc->quat;
        LayoutVec *pos = lc->worldPos;

        calcNodeCoordObject(offv, pos, rot, target, node, offq, lc, g);
    }
    UpdateLayoutClassSimpleGeometry(lc, dt);
    if (lc->model != 0)
        lc->model->x244 = g[3].f[0];
    if (lc->collision != 0) {
        if (flag == 0) {
            if (lc->collisionEnable != 0) {
                if (0.0f < g[3].f[0]) {
                    lc->collisionEnable = 0;
                    EntryChildGroupManagerObj(target, &lc->childLink, T_00091170);
                }
            } else if (g[3].f[0] == 0.0f) {
                lc->collisionEnable = 1;
            }
        } else {
            lc->collisionEnable = 1;
        }
        FlushCollisionWork(obj);
    } else {
        *(s128 *)lc->vel = ZeroVector.q;
    }
    if ((lc->x1B7 = *(unsigned char *)&g[3].f[2]) == 0)
        goto skip;
    {
        int mode = lc->x1B6;
        ((LayoutVec *)&lc->x40)->q = g->q;
        ((LayoutVec *)&lc->x40)->f[0] = -((LayoutVec *)&lc->x40)->f[0];
        ((LayoutVec *)&lc->x40)->f[2] = -((LayoutVec *)&lc->x40)->f[2];
        lc->x80 = g[1].q;
        e = tl->worldPos;
        SetLayoutObjAccessSwitch(obj, isVisibleClipped(e, mode));
    }
skip:
    if ((lc->x1B6 = *(unsigned char *)&g[3].f[1]) != 0)
        lc->x80 = g[1].q;
}

/* The same matrix and transform with the locals in the caller's buffer m (m[4] and m[5] are q and p). */
static inline void calcNodeCoordBuf(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                    void *offq, LayoutVec *m)
{
#define nq m[4]
#define np m[5]
    void *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &nq.q;
        mtx = m;
        NODE_COORD(&nq, &np, target, node);
        quatMatrixCopy(mtx, &nq, &np);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}
#undef nq
#undef np

/* Places a particle object: follows either the camera-attached parent (follow) or a node of the target, rebuilds its
 * matrix, then starts or stops the effect. The callbacks return int, which is why the Original never loads their
 * address into $v0. */
void updateParticleGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                       LayoutVec *geo, unsigned char *follow, void *effect, int id, int flag,
                       int (*kickfn)(int, unsigned char *, unsigned char *, int, void *),
                       int (*toggle)(void *, int, int))
{
    LayoutVec w[7];
    LayoutObjClass *tl = GetLayoutClass(target);
    LayoutObjClass *lc = GetLayoutClass(obj);

    if (*(int *)&geo[3] != 0 && follow != 0) {
        LayoutObjClass *ol = GetLayoutClass(follow);
        int a = get_particle_camera_follow_attr_from_effect_id(id);

        if (a == 2 || a == 3)
            vu0_quatMul(lc->quat, ol->quat, &geo[1]);
        if (a == 1 || a == 3) {
            vu0_scale3(&w[0], geo, -1.0f);
            vu0_apply(lc->worldPos, ol->matrices, &w[0]);
        }
        if (!isVisibleClipped(tl->worldPos, *(int *)&geo[3]))
            return;
    } else {
        LayoutVec *pos;
        s128 *rot = lc->quat;

        pos = lc->worldPos;
        calcNodeCoordBuf(geo, pos, rot, target, node, &geo[1], &w[1]);
    }
    quatMatrixCopy(lc->matrices, lc->quat, lc->worldPos);
    {
        LayoutVec *sc = &lc->scale;
        signed char *f = (signed char *)&geo[2];

        if (flag != 0) {
            if (toggle != 0) {
                if (0.5f < sc->f[0]) {
                    if (f[1] == 0)
                        toggle(effect, id, 0);
                } else {
                    if (f[1] != 0)
                        toggle(effect, id, 1);
                }
            }
        } else if (f[0] != 0) {
            register LayoutVec *iq REGPIN("$17");
            register LayoutVec *zp REGPIN("$18");
            register LayoutVec *qq;
            {
                LayoutVec *t = &w[5];

                ASM_BARRIER("" : "+r"(t));
                qq = &w[4];
                SetQuaternionByAxisRotateVWithNoRegularize(t, -0x8000, &XUnitVector);
                ASM_BARRIER("");
            }
            iq = &IdentityQuaternion;
            ASM_BARRIER("" : "+r"(iq));
            zp = &ZeroPoint;
            ASM_BARRIER("" : "+r"(zp));
            vu0_quatMul(qq, iq, &w[5]);
            SetGeometryPointerNodePosState(&w[0], obj, 0, qq, zp);
            kickfn(id, chr, target, childGroup, &w[0]);
        }
        sc->q = (f[1] != 0 ? &All1Vector : &ZeroPoint)->q;
    }
}

static inline void quatMatrixNode(void *dst0, void *q, void *t)
{
    register void *dst REGPIN("$2") = dst0;
    void *qq = q;
    register void *tt REGPIN("$3") = t;

    QUAT_MATRIX_ROWS(dst, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

static inline void quatMatrixBox(void *dst0, void *q, void *t)
{
    register void *dst REGPIN("$2") = dst0;
    register void *qq REGPIN("$3") = q;
    register void *tt REGPIN("$4") = t;

    QUAT_MATRIX_ROWS(dst, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

static inline void calcNodeCoordBox(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                    void *offq, LayoutVec *m)
{
    LayoutVec q;
    LayoutVec p;
    void *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        mtx = m;
        NODE_COORD(quat, &p, target, node);
        quatMatrixNode(m, quat, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}

/* A half turn about X. */
static inline void rotateX(LayoutVec *q)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, -0x8000, &XUnitVector);
}

/* Updates a volume shape geometry's layout object: places it at its node with the geometry's offset scaled by the
 * target's scale, turns it half a revolution about X, rebuilds its matrix and stores its scale and state. */
static void func_000895D8(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int state)
{
    register LayoutObjClass *lc REGPIN("$17") = GetLayoutClass(obj);
    LayoutVec *scale = &All1Vector;
    LayoutVec off;
    LayoutVec m[4];

    if (target != 0) {
        LayoutObjClass *t = GetLayoutClass(target);

        if (t != 0)
            scale = &t->scale;
    }
    vu0_mul3(&off, &frame->v10, scale);
    {
        s128 *rot = lc->quat;
        LayoutVec *pos = lc->worldPos;

        calcNodeCoordBox(&off, pos, rot, target, node, &frame->v20, m);
    }
    {
        s128 *rot = lc->quat;

        /* reuses m: the half turn is built after the node matrix is applied */
        rotateX(m);
        vu0_quatMul(rot, rot, m);
    }
    quatMatrixBox(lc->matrices, lc->quat, lc->worldPos);
    vu0_mul3(&lc->scale, &frame->v30, scale);
    *(int *)lc->pastPos = 2;
    ((int *)lc->pastPos)[1] = state;
    ((LayoutVec *)&lc->x40)->f[0] = 1.0f;
}

static inline void quatPosMatrix(void *m, void *q, void *p)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
        vu0_load(4, (char *)(p));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__(QUAT_STORE_ASM
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(p) : "memory");
#endif
}

/* A direction of rotation q: its local X axis. */
static inline void localDirX(void *out, void *quaternion)
{
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(quaternion));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_add(&VF(6), VU0_Y, VF(0), vu0_bc(VF(6), 0));
        vu0_sub(&VF(6), VU0_X, VF(0), vu0_bc(VF(5), 1));
        vu0_sub(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 2));
        vu0_add(&VF(6), VU0_Z, VF(8), vu0_bc(VF(8), 3));
        vu0_sub(&VF(6), VU0_W, VF(6), VF(6));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(0), 3));
        vu0_store((char *)(out), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubz.x vf6, vf7, vf7z\n"
        "vaddx.y vf6, vf0, vf6x\n"
        "vsuby.x vf6, vf0, vf5y\n"
        "vsubz.x vf6, vf6, vf5z\n"
        "vaddw.z vf6, vf8, vf8w\n"
        "vsub.w vf6, vf6, vf6\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.x vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%0)\n"
        : : "r"(out), "r"(quaternion) : "memory");
#endif
}

/* Empty asms order the call setup: XUnitVector and 0x4000 first, then IdentityQuaternion (tied to n so it isn't
 * loaded earlier), then &tq. The rotation pointer is read before SetQuaternionByAxisRotateVWithNoRegularize so it
 * lives in s1. geo[4] is read into a temporary first (the lq lands in the branch delay slot) and stored after the
 * first asm, behind a memory barrier, so the IdentityQuaternion lui follows the sq. */
static int func_00089910(int childGroup, int effect, unsigned char *chr, unsigned char *obj, unsigned char *target,
                         int flag, void *coll, LayoutVec *quat, void *gp, float lengthSq)
{
    LayoutVec geo[5];
    LayoutVec tq;
    LayoutVec gp2[4];
    ScriptCharView *cc;
    LayoutObjClass *lc;
    float *st;
    void *surf;
    void *plane;
    s128 *rot;
    int hit;

    cc = (ScriptCharView *)GetCharacterClass(chr);
    if (cc != 0) {
        hit = 0;
        lc = GetLayoutClass(obj);
        st = lc->scale.f;
        if (lengthSq > 9.99999902e-05f) {
            surf = cc->surfaces + cc->collision;
            if (ClipCollisionVariableXZSurface(geo, coll, gp, surf)) {
                {
                    LayoutVec *iq;
                    s128 g4 = geo[4].q;
                    LayoutVec *t = &tq;
                    void *xa = &XUnitVector;
                    int n = 0x4000;

                    ASM_BARRIER("" : "+r"(xa), "+r"(n));
                    lc->worldPos->q = g4;
                    ASM_BARRIER("" ::: "memory");
                    iq = &IdentityQuaternion;
                    ASM_BARRIER("" : "+r"(iq) : "r"(n));
                    ASM_BARRIER("" : "+r"(t) : "r"(iq));
                    rot = lc->quat;
                    SetQuaternionByAxisRotateVWithNoRegularize(t, n, xa);
                    vu0_quatMul(rot, iq, &tq);
                }
                hit = 1;
            } else if (flag == 0) {
                if (ClipCollisionDirectCallBack(geo, coll, gp, surf, 0, 0, 0, func_00091500, 0)) {
                    plane = GetGeometryPointerSurfacePlane(geo);
                    localDirX(&tq, quat);
                    hit = 1;
                    GetPlaneFittingVector(&tq, plane, &tq);
                    GetQuaternionByAxisDirZY(lc->quat, plane, &tq);
                    GetGeometryPointerPosition(lc->worldPos, geo);
                }
            }
        }
        if (hit) {
            quatPosMatrix(lc->matrices, lc->quat, lc->worldPos);
            if (*st != 1.0f) {
                SetGeometryPointerNodePosState(gp2, obj, 0, &IdentityQuaternion, &ZeroPoint);
                ForceParentLayoutObj(obj, (char *)geo);
                ExecEff(effect, obj, target, childGroup, gp2);
                *st = 1.0f;
            }
        } else if (*st == 1.0f) {
            ForceDeleteLayoutObjChildLink(obj);
            *st = 0.0f;
        }
    }
    return 0;
}

static inline void quatMatrixPinQ(void *dst0, void *q, void *t)
{
    register void *dst REGPIN("$3") = dst0;
    register void *qq REGPIN("$2") = q;
    register void *tt REGPIN("$4") = t;

    QUAT_MATRIX_ROWS(dst, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

/* Fills in the wind geometry at w[1] and kicks the emitter. */
static inline void kickWind(unsigned char *obj, int handle, LayoutVec *w)
{
    ScriptWindGeometry *p;
    LayoutObjClass *layout;

    p = (ScriptWindGeometry *)&w[1];
    layout = GetLayoutClass(obj);
    p->flag = &layout->accessSwitch;
    ((ScriptWindGeometry *)&w[1])->x8 = (float *)&layout->x40;
    ((ScriptWindGeometry *)&w[1])->xC = (float *)&layout->x40 + 1;
    ((ScriptWindGeometry *)&w[1])->x4 = (float *)&layout->x40 + 2;
    SetGeometryPointerNodePosState(&w[2], obj, 0, &IdentityQuaternion, &ZeroPoint);
    SequenceKickWind(handle, p);
}

/* Places a wind emitter's layout at its target node, applies the X flip and the scale, and kicks the emitter. The
 * m/q/p and kick locals share one 6-quadword buffer w. Its address goes through an opaque copy (wp) so the
 * axis-rotation call rebuilds it from $sp. */
static void updateWindGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                          int flag)
{
    LayoutVec v;
    LayoutVec w[6];
    register LayoutObjClass *lc REGPIN("$19") = GetLayoutClass(obj);
    LayoutVec *scale = &All1Vector;
    LayoutVec *wp;

    if (target != 0) {
        LayoutObjClass *l = GetLayoutClass(target);

        if (l != 0)
            scale = &l->scale;
    }
    vu0_mul3(&v, &frame->v10, scale);
    {
        register s128 *rot REGPIN("$18");
        LayoutVec *pos;

        rot = lc->quat;
        ASM_BARRIER("" : "+r"(rot));
        pos = lc->worldPos;
        calcNodeCoordBuf(&v, pos, rot, target, node, &frame->v20, w);
        wp = w;
        ASM_BARRIER("" : "+r"(wp));
    }
    {
        register LayoutVec *axis REGPIN("$6") = &XUnitVector;
        register LayoutVec *arg REGPIN("$4");
        void *q;

        ASM_BARRIER("" : : "r"(axis));
        arg = w;
        q = lc->quat;
        SetQuaternionByAxisRotateVWithNoRegularize(arg, -0x8000, axis);
        vu0_quatMul(q, q, wp);
    }
    vu0_mul3(&lc->x40, &frame->v30, scale);
    quatMatrixPinQ(lc->matrices, lc->quat, lc->worldPos);
    if (flag == 0 && *(char *)&frame->f40)
        kickWind(obj, handle, w);
}

/* d.xyz = a.xyz * b.xyz, with d and a in $2 and $3. */
static inline void vecMulPinned(void *dst0, void *a0, void *b)
{
    register void *dst REGPIN("$2") = dst0;
    register void *a REGPIN("$3") = a0;

    vu0_mul3(dst, a, b);
}

static inline void kickWindBox(unsigned char *obj, int handle, LayoutVec *w)
{
    ScriptWindGeometry *p;
    LayoutObjClass *layout;

    p = (ScriptWindGeometry *)&w[1];
    layout = GetLayoutClass(obj);
    p->flag = &layout->accessSwitch;
    ((ScriptWindGeometry *)&w[1])->x8 = (float *)&layout->x40;
    ((ScriptWindGeometry *)&w[1])->xC = (float *)&layout->x40 + 1;
    ((ScriptWindGeometry *)&w[1])->x4 = (float *)&layout->x40 + 2;
    SetGeometryPointerNodePosState(&w[2], obj, 0, &IdentityQuaternion, &ZeroPoint);
    SequenceKickWindBox(handle, p);
}

/* The same as updateWindGeo for a wind box, with the box's scale. */
static void updateWindBoxGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                             int flag)
{
    LayoutVec v;
    LayoutVec w[6];
    LayoutVec *g = (LayoutVec *)&frame->v10;
    register LayoutObjClass *lc REGPIN("$17") = GetLayoutClass(obj);
    LayoutVec *scale = &All1Vector;
    LayoutVec *wp;

    if (target != 0) {
        LayoutObjClass *l = GetLayoutClass(target);

        if (l != 0)
            scale = &l->scale;
    }
    vu0_mul3(&v, g, scale);
    {
        register s128 *rot REGPIN("$19");
        LayoutVec *pos;

        rot = lc->quat;
        ASM_BARRIER("" : "+r"(rot));
        pos = lc->worldPos;
        {
            void *oq = &frame->v20;

            calcNodeCoordBuf(&v, pos, rot, target, node, oq, w);
            wp = w;
            ASM_BARRIER("" : "+r"(wp));
        }
    }
    {
        register LayoutVec *axis REGPIN("$6") = &XUnitVector;
        register LayoutVec *arg REGPIN("$4");
        void *q;

        ASM_BARRIER("" : : "r"(axis));
        arg = w;
        q = lc->quat;
        SetQuaternionByAxisRotateVWithNoRegularize(arg, -0x8000, axis);
        vu0_quatMul(q, q, wp);
    }
    {
        LayoutVec *e = g + 4;
        LayoutVec *d = &lc->scale;

        vecMulPinned(d, e, scale);
        vu0_scale3(d, d, 2.0f);
    }
    ((LayoutVec *)&lc->x40)->q = g[2].q;
    ((LayoutVec *)&lc->x40)->f[1] = ((LayoutVec *)&lc->x40)->f[1] / (((LayoutVec *)&lc->x40)->f[0] * 0.5f);
    ((LayoutVec *)&lc->x40)->f[1] = ((LayoutVec *)&lc->x40)->f[1] / g[4].f[1];
    quatMatrixPinQ(lc->matrices, lc->quat, lc->worldPos);
    if (flag == 0 && *(char *)&g[3])
        kickWindBox(obj, handle, w);
}

static inline void calcNode(void *out, unsigned char *target, int node, LayoutVec *v)
{
    LayoutMatrix m;
    LayoutVec p;
    LayoutVec q;
    LayoutMatrix *mtx;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node > 0 && !(node & 0x10000)) {
        mtx = l->nodes + node;
    } else {
        mtx = &m;
        NODE_COORD(&q, &p, target, node);
        quatMatrix(&m, &q, &p);
    }
    vu0_apply(out, mtx, v);
}

static inline void quatMatrixPinP(void *dst0, void *q, void *t)
{
    void *dst = dst0;
    register void *qq REGPIN("$3") = q;
    register void *tt REGPIN("$4") = t;

    QUAT_MATRIX_ROWS(dst0, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

/* Sets up a geometry pointer at the object, turned half a revolution about X from q. */
static inline void setNodePos(void *gp, unsigned char *obj, LayoutVec *q, LayoutVec *p)
{
    LayoutVec rq;
    LayoutVec rot;
    LayoutVec *r = &rq;

    SetQuaternionByAxisRotateVWithNoRegularize(&rot, -0x8000, &XUnitVector);
    vu0_quatMul(r, q, &rot);
    SetGeometryPointerNodePosState(gp, obj, 0, r, p);
}

void updateSEGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                 LayoutVec *geo, int handle, int flag)
{
    LayoutObjClass *lc = GetLayoutClass(obj);
    register LayoutVec *o REGPIN("$20") = lc->worldPos;

    /* The pins keep the Original register choice. */
    calcNode(o, target, node, geo);
    quatMatrixPinP(lc->matrices, lc->quat, lc->worldPos);
    if (flag) {
        char *g = (char *)(geo + 1);
        char b0 = g[0];
        char b2 = g[2];

        if (b0 && b2)
            ScanAllTwoWayLink(&lc->childLink, func_00091540, g[1]);
        else if (b2)
            ScanAllTwoWayLink(&lc->childLink, func_00091540, 0);
        else if (b0)
            ScanAllTwoWayLink(&lc->childLink, func_00091540, 1);
    } else if (((char *)geo)[0x10]) {
        char gp[0x40];

        setNodePos(gp, obj, &IdentityQuaternion, &ZeroPoint);
        kickEffect(handle, chr, target, childGroup, gp);
    }
}

typedef struct {
    char b[0x40];
} GeometryPointer;

/* What a layout object is created with. */
typedef struct {
    int x0, x4, x8, xC, x10, x14;
    float x18;
    int x1C;
    void *geo;
    int x24, x28, x2C, x30, x34, x38;
} LayoutParam;

/* The empty asm keeps cse from folding the float conversion's shift into this one (as in GetMotionStretchRatio). */
static inline float stretchRatio(ObjectAnimation *animation)
{
    float ratio = 1.0f;
    unsigned int stretch = *(unsigned int *)&animation->frames >> 20;

    ASM_BARRIER("" : "+r"(stretch));
    if (stretch != 0)
        ratio = stretch * (1.0f / 4096.0f);
    return ratio;
}

static inline void setRatio(ScriptAnimClock *anim, ObjectAnimation *animation)
{
    float ratio = stretchRatio(animation);

    anim->ratio = ratio;
    anim->inverseRatio = 1.0f / ratio;
}

/* updateLayoutGeo without its path for other nodes, whose locals m, q and p still take up the frame. */
static inline void placeLayoutNode(LayoutObjClass *layout, unsigned char *target, int node, ObjectFrame *frame,
                                   float dt)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutVec s;
    void *pos;
    void *quat;
    s128 *rot;
    LayoutVec *out;
    LayoutObjClass *l;
    s128 *nq;
    LayoutMatrix *mtx;

    UpdateLayoutClassPastSimpleGeometry(layout);
    rot = layout->quat;
    pos = &frame->v10;
    out = layout->worldPos;
    quat = &frame->v20;
    l = GetLayoutClass(target);
    nq = l->nodeQuats + node;
    mtx = l->nodes + node;
    vu0_quatMul(rot, nq, quat);
    vu0_normalize4(rot);
    vu0_apply(out, mtx, pos);
    vu0_mul3(&s, &GetLayoutClass(target)->scale, &frame->v30);
    SetLayoutClassScaleElem(layout, &s, 1);
    UpdateLayoutClassSimpleGeometry(layout, dt);
}

static inline void setParam(LayoutParam *p, GeometryPointer *geo, int x2C)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->xC = 0;
    p->x10 = 0;
    p->x14 = 0;
    p->geo = geo;
    p->x1C = 1;
    p->x18 = 0.0f;
    p->x24 = 0;
    p->x28 = 0;
    p->x2C = x2C;
    p->x30 = 0;
    p->x34 = 2;
    p->x38 = 0;
}

static inline void startEffect(void *heap, unsigned char *obj, int *effect, ScriptAnimWork *cls)
{
    if (effect != 0 && dldElement(effect) != 0) {
        signed char *playMode = &cls->playMode;

        fsEffectCreateSetScriptWithPlayMode(heap, obj, dldElement(effect), playMode);
    }
}

/* Sets up a script animation object: its class, its judge volumes and effect, and a layout object, light or fog
 * collision for each node of the object animation, then starts the first sequence. */
static void func_0008A6A8(ScriptAnimObjDef *def, unsigned char *obj, void *heap)
{
    ScriptAnimWork *cls = scriptWork(obj);
    ScriptAnimHeader *hdr;
    LayoutObjClass *layout;
    int n;
    ObjectAnimation *animation;
    void *volume;
    int i;
    int *ref;
    void *judge;
    int j;
    int mode;
    GeometryPointer geo;
    LayoutParam param;

    hdr = (ScriptAnimHeader *)GetAnimationDefClass(initAnimDefSegOneElement(def->def));
    cls->header = hdr;
    layout = GetLayoutClass(obj);
    n = hdr->n;
    ref = &def->def->volume;
    judge = dldElement(ref);
    animation = initAnimationObjResource(&hdr->res->animation)->animation;
    cls->holder = initAnimationObjResource(&hdr->res->animation);
    cls->animation = animation;
    cls->playCount = 0;
    cls->x365 = def->xBC.byte;
    if (judge != 0) {
        cls->volume = iosMallocAlign(*(void **)obj, 0xC, 4);
        InitJudgeVolumeClass(cls->volume, ref, *(void **)obj);
    } else {
        cls->volume = 0;
    }
    cls->subs = iosMallocAlign(*(void **)obj, n * 8, 4);
    cls->def = def->def;
    InitAnimationClass(&cls->clock, 0);
    setRatio(&cls->clock, animation);
    cls->x344 = def->xA8;
    cls->done = 0;
    cls->clothCount = 0;
    cls->geometryOverride = 0;
    cls->geometryOverrideArg = 0;
    cls->childGroup = 0;
    cls->x367 = (def->def->flags.word >> 13) & 1;
    cls->motSyncSlot = -1;
    startEffect(heap, obj, &cls->def->effect, cls);
    volume = cls->volume;
    SetGeometryPointerNodePosState(&geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
    setParam(&param, &geo, 0);
    for (i = 0; i < n; i++) {
        unsigned char *child = 0;
        ObjectFrame frame;
        int type = hdr->subs[i].type;

        GetObjectAnimationFloatFrame(&frame, animation, i, 0.0f, 0.0f);
        cls->subs[i].env = 0;
        switch (type) {
        case 1:
        case 5:
            if (hdr->subs[i].param != 0) {
                int id = hdr->subs[i].param;

                if (id & 0x80000000) {
                    ScriptLwsDef *lws = (ScriptLwsDef *)(id & 0x3FFFFFFF);
                    ObjectFrame f;

                    GetObjectAnimationFloatFrame(&f, animation, i, 0.0f, 0.0f);
                    child = initLayoutObj("scranim_lwsori_parent", heap, 0, &param);
                    updateObjectGeo(child, obj, 0, &f, 0, 0, 0.0f, 0);
                    {
                        LayoutParam p;
                        GeometryPointer g;
                        unsigned char *sub;
                        ScriptLayoutSubDef *e;

                        SetGeometryPointerNodePosState(&g, child, 0, &IdentityQuaternion, &ZeroPoint);
                        setParam(&p, &g, 1);
                        sub = initScriptLwsorientObj(info.x10, heap, lws, &p, info.x1C, info.x4, info.x18, obj, 1);
                        isysAddGroupWithLinkParam(sub, info.lwsGroup, 0, 0);
                        e = dldElement(&lws->def);
                        if (e->group != 5)
                            isysAddGroupWithLinkParam(sub, &info.groups[e->group], 0, 0);
                        if (lws->flags & 1)
                            info.initLws(sub);
                        GetLayoutClass(child)->collisionGroup =
                            GetTwoWayLinkData(GetTwoWayLinkNext(&GetLayoutClass(child)->childLink));
                    }
                } else if (id & 0x40000000) {
                    ScriptLayoutSubDef *lay = (ScriptLayoutSubDef *)(id & 0x3FFFFFFF);
                    ObjectFrame f;

                    GetObjectAnimationFloatFrame(&f, animation, i, 0.0f, 0.0f);
                    child = initLayoutObj("scranim_sclay_parent", heap, 0, &param);
                    updateObjectGeo(child, obj, 0, &f, 0, 0, 0.0f, 0);
                    {
                        LayoutParam p;
                        GeometryPointer g;
                        unsigned char *sub;

                        SetGeometryPointerNodePosState(&g, child, 0, &IdentityQuaternion, &ZeroPoint);
                        setParam(&p, &g, 1);
                        sub = initScriptLayoutObj(heap, lay, &p, 0, info.x1C, obj, 1);
                        if (lay->group != 5)
                            isysAddGroupWithLinkParam(sub, &info.groups[lay->group], 0, 0);
                    }
                } else {
                    child = initLayoutObj("scranim_subobj", heap, (void *)id, &param);
                }
                if (child != 0) {
                    LayoutObjClass *l = GetLayoutClass(child);

                    if (l->collision != 0) {
                        placeLayoutNode(l, obj, 0, &frame, 0.0f);
                        placeLayoutNode(l, obj, 0, &frame, 0.0f);
                    }
                    if (l->hasCloth != 0)
                        cls->clothCount++;
                }
            }
            break;
        case 14:
            child = initLayoutObj("scranim_subobj_root", heap, 0, &param);
            break;
        case 9:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_other", heap, 0, &param);
                GetLayoutClass(child)->scale.q = layout->scale.q;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
            if (hdr->subs[i].param != 0)
                child = initLayoutObj("scranim_subobj", heap, 0, &param);
            break;
        case 30:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_waterenter", heap, 0, &param);
                GetLayoutClass(child)->scale.q = All1Vector.q;
            }
            break;
        case 29:
        case 31:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_waterrel/col", heap, 0, &param);
                GetLayoutClass(child)->scale.q = ZeroVector.q;
            }
            break;
        case 15:
        case 16:
        case 18:
        case 19:
        case 20:
        case 21:
        case 32:
            cls->subs[i].env = AddCollMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].env != 0)
                ForceFogColFlagEnvelope(cls->subs[i].env);
            break;
        case 17:
            vu0_quatMul(&frame.v20, layout->quat, &frame.v20);
            vu0_apply(&frame.v10, layout->matrices, &frame.v10);
            cls->subs[i].env = AddCollMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].env != 0)
                ForceFogColFlagEnvelope(cls->subs[i].env);
            break;
        case 24:
            vu0_quatMul(&frame.v20, layout->quat, &frame.v20);
            vu0_apply(&frame.v10, layout->matrices, &frame.v10);
            /* fall through */
        case 22:
        case 23:
        case 25:
        case 26:
            cls->subs[i].env = AddGlLightMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].env != 0)
                ForceGlobalLightFlagEnvelope(cls->subs[i].env);
            break;
        case 27:
        case 28:
        case 33:
        case 34:
        case 35:
            cls->subs[i].env = AddGaLightMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].env != 0)
                ForceGameLightFlagEnvelope(cls->subs[i].env);
            break;
        }
        if (child != 0 && def->group != 0)
            isysAddGroupWithLinkParam(child, def->group, 0, 0);
        cls->subs[i].child = child;
    }
    if (volume != 0)
        EntryScriptAnimationObjJudgeVolumeGroup(obj, volume);
#ifdef TARGET_PC
    ((void (*)(void *))GlobalLightConsistencyWorkGrp)(0); /* never read */
#else
    GlobalLightConsistencyWorkGrp();
#endif
    if (cls->clothCount != 0) {
        unsigned char **out = cls->cloths = iosMallocAlign(heap, cls->clothCount * 4, 4);
        int k = 0;

        for (j = 0; j < n; j++) {
            unsigned char *child = cls->subs[j].child;

            if (child != 0 && GetLayoutClass(child)->hasCloth != 0)
                out[k++] = child;
        }
    } else {
        cls->cloths = 0;
    }
    mode = def->second != 0 ? hdr->playMode2 : hdr->playMode;
    if (def->play != 0) {
        /* Pinned: loads hdr into $a0 before the test, whose delay slot it fills. */
        ScriptAnimHeader *h = hdr;

        if (mode != 1) {
            PlayScriptAnimationSequence(obj, def->playArg, h->start != 0 ? h->start - h->sequences : -1, mode);
            return;
        }
    }
    func_00087E40(obj);
    func_00088258(obj);
}

unsigned char *CreateScriptAnimationObj(void *heap, int extra, ScriptAnimObjDef *sd)
{
    unsigned char *obj;
    int size = GetScriptLayoutObjWorkSize(sd);
    int *ref = &sd->def->volume;

    if (dldElement(ref) != 0)
        size = size + GetJudgeVolumeClassWorkSize(ref) + 0x3F;
    size = size + ((ScriptAnimHeader *)GetAnimationDefClass(initAnimDefSegOneElement(sd->def)))->n * 8 + 0x33;
    obj = _isysCreateObj(heap, 0xD, 0x390, extra + size, (int)T_00091038, 0x10);
    if (obj == 0)
        return 0;
    {
        ScriptAnimDef *d;

        isysInitISYSLetterObj(obj);
        isysSetObjImmediateDeleteFunc(obj, (int)T_00091098);
        d = sd->def;
        if (d->flags.use.max != 0) {
            if (d->flags.use.max == d->flags.use.count) {
                unsigned int newest = 0;
                register int type REGPIN("$22");
                void *oldest = 0;
                void *last = 0;
                void **g;

                g = isysGroupForFirst(info.group, 0);
                if (g != 0) {
                    type = 0xD;
                    do {
                        ScriptAnimWork *cls;

                        last = *g;
                        cls = ((unsigned char *)last)[8] != type ? 0 : (ScriptAnimWork *)((unsigned char *)last + 0x20);
                        if (cls->def == d && (unsigned int)cls->playCount >= newest) {
                            newest = cls->playCount;
                            oldest = last;
                        }
                    } while ((g = isysGroupForNext(g, 0)) != 0);
                }
                if (last != 0)
                    isysGroupForExit(last, 0);
                isysRequestDeleteObj(oldest);
            }
            d->flags.use.count++;
        }
        InitScriptLayoutObj(obj, sd);
        InitChildGroupManagerObj(obj);
        func_0008A6A8(sd, obj, heap);
        func_00088678(obj, GetLayoutClass(obj)->accessSwitch);
    }
    return obj;
}

void *CreateScriptAnimationSequence(ScriptAnimSeqParam *p)
{
    ScriptAnimObjDef arg;
    ScriptAnimObjDef c;
    void *obj;
    int *res;
    int t;

    memset(&c.layout, 0, sizeof(c.layout));
    res = p->def;
    t = p->x1C;
    c.layout.name = (char *)*res;
    c.layout.nodeCount = 1;
    c.layout.parent = p->parent;
    c.layout.offset = p->pos;
    c.layout.quat = p->quat;
    c.layout.scale = p->link;
    c.layout.modelFlags = 7;
    if (t == 0)
        t = info.x18;
    c.x7C = t;
    c.x84 = p->x28 < 0 ? 0x800 : p->x28;
    c.x88 = info.x1C;
    c.x8C = (int)p->obj;
    c.group = info.x4;
    c.xA8 = info.x8;
    c.def = (ScriptAnimDef *)res;
    c.xBC.word = p->x24;
    c.x80 = 0;
    c.x90 = 0;
    c.x94 = 0;
    c.x98 = 0;
    c.x9C = 0;
    c.xA0 = 0;
    c.play = 0;
    c.playArg = 0;
    c.second = 0;
    arg = c;
    obj = CreateScriptAnimationObj(p->heap, 0, &arg);
    if (obj == 0)
        return 0;
    isysAddGroupWithLinkParam(obj, info.x4, 0, 0);
    isysAddGroupWithLinkParam(obj, info.group, 0, 0);
    return obj;
}

typedef struct {
    float x, y, z, w;
} FVec;

static inline void spinY(LayoutVec *out, LayoutVec *in, short angle)
{
    LayoutVec r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, angle, &YUnitVector);
    vu0_quatMul(out, in, &r);
}

/* Starts the script animation ("LWS") a definition names on a geometry point: optionally spun at random about Y,
 * attached to the point's object or placed at the point facing along its surface, then in step with the character's
 * animation or added to a group. */
void *kickLWS(ScriptLwsDef *def, int unused, unsigned char *obj, int anim, void *group, void *gp)
{
    LayoutVec q;
    void *link = 0;
    void *s;

    memset(&q, 0, 16);
    q.f[3] = 1.0f;
    /* volatile: otherwise gcse shares this read with the later tests, which the Original does not. */
    if ((*(volatile unsigned int *)&def->flags >> 10) & 1) {
        if (!CheckLegalCollisionGP(gp)) {
            void *o = GetGeometryPointerObject(gp);

            if (o)
                link = &GetLayoutClass(o)->scale;
        }
    }
    if ((def->flags >> 14) & 1) {
        spinY(&q, &q, -(rand() << 16) >> 16);
    }
    if ((def->flags >> 9) & 1) {
        ScriptAnimSeqParam p = (ScriptAnimSeqParam){(int *)def, rootPtn, gp, 0, &q, link, obj, 0, 0, 1, -1};

        s = CreateScriptAnimationSequence(&p);
    } else {
        FVec unused1; /* Never used; it takes the first free stack slot like the Original's. */
        FVec rot;
        FVec pos;
        LayoutVec dir;
        int have = 0;

        if ((def->flags >> 13) & 1) {
            if (CheckLegalCollisionGP(gp)) {
                have = 1;
                dir.q = ZUnitVector.q;
            } else {
                LayoutObjClass *lc = GetLayoutClass(GetGeometryPointerObject(gp));

                if (lc->hasParent) {
                    void *g = lc->geometryPointer;

                    if (CheckLegalCollisionGP(g)) {
                        gp = g;
                        vu0_axisY(&dir, (LayoutVec *)lc->quat);
                        have = 1;
                    }
                }
            }
        }
        if (have)
            GetQuaternionByAxisDirZY(&rot, &dir, GetGeometryPointerSurfacePlane(gp));
        else
            GetGeometryPointerQuaternion(&rot, gp);
        vu0_quatMul(&rot, &rot, &q);
        GetGeometryPointerPosition(&pos, gp);
        {
            ScriptAnimSeqParam p = (ScriptAnimSeqParam){(int *)def, rootPtn, 0, &pos, &rot, link, obj, 0, 0, 1, -1};

            s = CreateScriptAnimationSequence(&p);
        }
    }
    if (s) {
        int linked = 0;
        int add;

        if ((def->flags >> 12) & 1) {
            ScriptCharView *cls = (ScriptCharView *)GetCharacterClass(obj);

            if (cls) {
                float t;

                PlayScriptAnimationSequence(s, anim, -1, 4);
                t = ((ScriptAnimClock *)GetAnimationClass(obj))->frame;
                ((ScriptAnimClock *)GetAnimationClass(s))->frame = t;
                isysAddGroupWithLinkParam(s, cls->group, 0, 0);
                linked = 1;
            }
        }
        add = group && ((def->flags >> 11) & 1);
        if (!linked)
            PlayScriptAnimationSequence(s, anim, -1, def->mode);
        else if (add)
            isysAddGroupWithLinkParam(s, group, 0, 0);
    }
    return s;
}

static void func_0008BE00(unsigned char *obj, float rate, float delta)
{
    ScriptAnimWork *w = scriptWorkIf(obj);
    int idx = w->sequence;
    ScriptAnimClock *anim = &w->clock;
    ScriptAnimHeader *list = w->header;
    ObjectAnimation *res = w->animation;
    int cnt;
    register float r REGPIN("$f3") = rate;
    register float d REGPIN("$f2") = delta;

    /* The idx < 0 path passes the incoming rate and delta; the others pass the pinned copies. */
    ASM_BARRIER("" : "+f"(r), "+f"(d));
    if (idx < 0) {
        GetAnimationClassCurrentInfoDirectResource(anim, res, rate, delta);
    } else {
        float f = -1.0f;
        int i = idx + 1;

        if (i < list->sequenceCount)
            f = list->sequences[i];
        if (f < 0.0f || (float)(res->frames - 1) <= f) {
            GetAnimationClassCurrentInfoDirectResource(anim, res, r, d);
        } else {
            GetAnimationClassCurrentInfoWithOutsideLimit(anim, (int)f, r, d);
        }
    }
    if (anim->ended != 0)
        ResetAnimeFrameTableInfo(anim->table, dldElement(&w->def->frameTable), 0);
    else
        ExecAnimeTableInfo(anim->table, obj, anim->frame * anim->inverseRatio);
    cnt = w->playCount;
    if (cnt != -1)
        w->playCount = cnt + 1;
}

static int func_0008BF90(unsigned char *obj, float delta, float unused)
{
    ScriptAnimWork *w = scriptWorkIf(obj);
    int ret = 0;
    float rate = 30.0f;
    ScriptAnimClock *anim;
    ScriptAnimHeader *list;
    LayoutObjClass *lc;
    void *geo;
    int *link;

    list = w->header;
    lc = GetLayoutClass(obj);
    anim = &w->clock;
    if (lc->hasParent != 0)
        geo = GetGeometryPointerObject(lc->geometryPointer);
    else
        geo = 0;
    if (geo != 0 && ((w->def->flags.word >> 8) & 1)) {
        ScriptCharView *cc = (ScriptCharView *)GetCharacterClass(geo);

        if (cc != 0) {
            float s = cc->x524;
            ScriptCharPlayback *a = &cc->playback;
            ScriptCharMotion *m = a->motion;
            float k = a->x1C;
            float t;

            if (m != 0) {
                register float x REGPIN("$f0") = (float)m->x5C;
                t = x * cc->x374;
            } else {
                register float x REGPIN("$f0") = cc->x374;
                t = x * 30.0f;
            }
            rate = t * k * s;
        }
    }
    anim->lastFrame = anim->frame;
    switch (w->playMode) {
    case 2:
    case 7:
        break;
    default:
        func_0008BE00(obj, rate, delta);
        break;
    case 3:
    case 4:
    case 6:
        func_0008BE00(obj, rate, delta);
        if (anim->ended != 0) {
            float f = (float)(w->animation->frames - 1);

            anim->lastFrame = f;
            anim->frame = f;
            switch (w->playMode) {
            case 3: {
                void (*fn)(unsigned char *);

                ret = 1;
                fn = list->res->onEnd;
                if (fn != 0)
                    fn(obj);
                break;
            }
            case 4:
                w->playMode = 2;
                break;
            default:
                func_00088258(obj);
                break;
            }
        }
        break;
    }
    link = w->done;
    if (link != 0)
        *link = anim->ended;
    return ret;
}

/* The .rodata's four white or unit vectors; the second is never referenced. */
static const LayoutVec RO_00140330 = {.f = {1.0f, 1.0f, 1.0f, 1.0f}};
static const LayoutVec RO_00140340 = {.f = {1.0f, 1.0f, 1.0f, 1.0f}};
static const ScriptDebugColor RO_00140350 = {{1.0f, 1.0f, 1.0f, 1.0f}};
static const ScriptDebugColor RO_00140360 = {{1.0f, 1.0f, 1.0f, 1.0f}};

static inline void quatMatrixPin2(void *dst0, void *q, void *t)
{
    register void *tt REGPIN("$2") = t;
    void *qq = q;
    void *dst = dst0;

    QUAT_MATRIX_ROWS(dst0, qq);
    QUAT_MATRIX_TRANS(dst, tt);
}

/* Sends the damage letter of a damage geometry entry: a point for type 3, else a box or a cylinder. */
int updateDamageGeo(unsigned char *self, unsigned char *obj, int node, ObjectFrame *frame, int power, int type)
{
    LayoutVec size;
    LayoutMatrix m;
    LayoutVec a;
    LayoutVec b;
    LayoutVec v;
    LayoutVec *scale = &All1Vector;
    int ret = 0;
    LayoutMatrix *mtx;
    LayoutObjClass *l;
    float *sf;

    if (obj) {
        l = GetLayoutClass(obj);
        if (l)
            scale = &l->scale;
    }
    if (type == 3) {
        LayoutVec *pos = (LayoutVec *)&frame->v10;

        if (((float *)pos)[5] > 0.001f) {
            LayoutVec *out;

            vu0_mul3(&size, &frame->v20, scale);
            out = GetLayoutClass(self)->worldPos;
            sf = size.f;
            {
                LayoutMatrix *mtx;
                LayoutObjClass *l = GetLayoutClass(obj);

                if (node > 0 && !(node & 0x10000)) {
                    mtx = l->nodes + node;
                } else {
                    mtx = &m;
                    {
                        register LayoutVec *bp REGPIN("$4") = &b;

                        ASM_COPY(bp, bp);
                        NODE_COORD(bp, &a, obj, node);
                    }
                    ASM_BARRIER_VOLATILE("" : : "r"(mtx));
                    quatMatrix(mtx, &b, &a);
                }
                vu0_apply(out, mtx, pos);
            }
            v.q = out->q;
            v.f[3] = sf[1] * 0.5f;
            ret = 1;
            SendDamageLetter(obj, info.x8, power, &v);
        }
    } else {
        LayoutVec *pos = (LayoutVec *)&frame->v10;

        if (((float *)pos)[9] > 0.001f) {
            s128 *oq;
            LayoutVec *op;
            LayoutVec *gq;
            s128 *nq;
            LayoutVec *sz;

            vu0_mul3(&size, &frame->v30, scale);
            sz = &size;
            {
                LayoutObjClass *la = GetLayoutClass(self);

                op = la->worldPos;
                gq = (LayoutVec *)&frame->v20;
                oq = la->quat;
            }
            l = GetLayoutClass(obj);
            if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
                nq = l->nodeQuats + node;
                mtx = l->nodes + node;
            } else {
                nq = &a.q;
                NODE_COORD(nq, &b, obj, node);
                mtx = &m;
                ASM_BARRIER_VOLATILE("" : : "r"(mtx));
                quatMatrixPin2(mtx, nq, &b);
            }
            vu0_quatMul(oq, nq, gq);
            vu0_normalize4To(oq, oq);
            vu0_apply(op, mtx, pos);
            if (type != 10) {
                if (type == 13)
                    SendDamageBoxLetter(obj, info.x8, power, op, oq, sz);
            } else
                SendDamageCylinderLetter(obj, info.x8, power, op, oq, sz);
            ret = 1;
        }
    }
    return ret;
}

static inline void sincosTo(LayoutVec *v, float a)
{
    iosGetSinCosf(v->f, a);
}

/* One vertex of a circle of radius r about Y, at height y. */
static inline void vtxArc(float ang, float r, float y)
{
    LayoutVec v;

    iosGetSinCosf(v.f, ang);
    vu0_scale3(&v, &v, r);
    glVertex3f(v.f[1], y, v.f[0]);
}

/* Draws an arc band: two line strips at heights y and -y over [-range, range], then the vertical lines between them.
 * The second strip has its loop written out because the Original sets its vector's address before glBegin. */
static void func_0008C5C0(int n, float range, float r, float step, float y)
{
    float t1, t3;
    float dt;
    float lo;

    glBegin(2);
    for (t1 = -range; t1 < range; t1 += step)
        vtxArc(t1, r, y);
    vtxArc(range, r, y);
    glEnd();
    lo = -y;
    {
        LayoutVec v;
        LayoutVec *p = &v;

        glBegin(2);
        for (t1 = -range; t1 < range; t1 += step) {
            sincosTo(&v, t1);
            vu0_scale3(p, p, r);
            glVertex3f(v.f[1], lo, v.f[0]);
        }
    }
    vtxArc(range, r, lo);
    glEnd();
    dt = 3.1415926f / (float)n;
    glBegin(1);
    for (t3 = 0.0f; t3 < range; t3 += dt) {
        vtxArc(t3, r, y);
        vtxArc(t3, r, lo);
    }
    vtxArc(range, r, y);
    vtxArc(range, r, lo);
    for (t3 = 0.00001f; t3 < range; t3 += dt) {
        vtxArc(-t3, r, y);
        vtxArc(-t3, r, lo);
    }
    vtxArc(-range, r, y);
    vtxArc(-range, r, lo);
    glEnd();
}

static inline void vtxBand(float *v, float ang, float r, float y)
{
    float *p;
    iosGetSinCosf(v, ang);
    p = v;
    vu0_mulBy3(p, r);
    glVertex3f(v[1], y, v[0]);
}

/* The same with the angle and the scale set up as the Original has them. */
static inline void vtxBand2(float *v, float ang, float r, float y)
{
    /* Sets $f12 before the jal, as the Original does. */
    float *p;
    float a2 = ang;
    ASM_BARRIER_VOLATILE("" : "+f"(a2));
    iosGetSinCosf(v, a2);
    /* the scale goes through a hoisted copy; the call rebuilds &v */
    p = v;
    ASM_BARRIER("" : : "r"(p));
    vu0_mulBy3(p, r);
    glVertex3f(v[1], y, v[0]);
}

static void func_0008C988(int n, float r0, float r1, float range, float y)
{
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float e[4] __attribute__((aligned(16)));
    float f[4] __attribute__((aligned(16)));
    float t, dt;

    glBegin(1);
    vtxBand(a, range, r0, y);
    vtxBand(b, range, r1, y);
    vtxBand(c, -range, r0, y);
    vtxBand(d, -range, r1, y);
    vtxBand(e, 0.0f, r0, y);
    vtxBand(f, 0.0f, r1, y);
    glEnd();
    dt = 3.1415926f / (float)n;
    glBegin(1);
    for (t = 0.0f; t < range; t += dt) {
        vtxBand(a, t, r0, y);
        vtxBand2(b, t, r1, y);
    }
    for (t = 0.00001f; t < range; t += dt) {
        vtxBand(a, -t, r0, y);
        vtxBand2(b, -t, r1, y);
    }
    glEnd();
}

/* 0x1.41b2f4p-2f is pi / 10, rounded the way the original data has it. */
static void func_0008CC60(void *a0, void *a1, void *a2, float *size, float *color)
{
    iosDlPushLayer(0x17);
    glColor4f(color[0], color[1], color[2], color[3]);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(1);
    glVertex3f(0.0f, 0.0f, 1.0f);
    glVertex3f(0.0f, 0.0f, size[0]);
    glEnd();
    func_0008C5C0(2, size[1] * 0.5f, 1.0f, 0x1.41b2f4p-2f, 1.0f);
    func_0008C5C0(2, size[1] * 0.5f, size[0], 0x1.41b2f4p-2f, 1.0f);
    func_0008C988(2, 1.0f, size[0], size[1] * 0.5f, 1.0f);
    func_0008C988(2, 1.0f, size[0], size[1] * 0.5f, -1.0f);
    iosDlPopLayer();
}

static void func_0008CDA0(float range, float scale, float step, int nlon, int nlat)
{
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float e[4] __attribute__((aligned(16)));
    float t, p, dt, dt2;

    dt = 3.1415926f / (float)nlon;
    for (t = 0.0f; t < 3.1415926f; t += dt) {
        iosGetSinCosf(a, t);
        glBegin(2);
        for (p = -range; p < range; p += step) {
            iosGetSinCosf(b, p);
            vu0_mulBy3(b, scale);
            glVertex3f(a[1] * b[1], a[0] * b[1], b[0]);
        }
        iosGetSinCosf(b, range);
        vu0_mulBy3(b, scale);
        glVertex3f(a[1] * b[1], a[0] * b[1], b[0]);
        glEnd();
    }
    iosGetSinCosf(b, range);
    glBegin(2);
    for (p = 0.0f; p <= 6.2831852f; p += step) {
        float s;
        iosGetSinCosf(c, p);
        s = scale * b[1];
        vu0_mulBy3(c, s);
        glVertex3f(c[0], c[1], scale * b[0]);
    }
    glEnd();
    dt2 = 3.1415926f / (float)nlat;
    for (t = 0.0f; t < range; t += dt2) {
        iosGetSinCosf(d, t);
        vu0_mulBy3(d, scale);
        glBegin(2);
        for (p = 0.0f; p <= 6.2831852f; p += step) {
            iosGetSinCosf(e, p);
            glVertex3f(e[0] * d[1], e[1] * d[1], d[0]);
        }
        glEnd();
    }
}

/* Passes iosGetSinCosf's arguments so the call rebuilds the vector's address. */
static inline void sc2(float x, float *o)
{
    iosGetSinCosf(o, x);
}

/* Debug draw of a circle sweep: two axis lines, two spheres and one line per quarter turn. */
static void func_0008D058(float *color, float step, float A, float B)
{
    float ang;
    float sc[4] __attribute__((aligned(16)));
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));

    iosDlPushLayer(0x17);
    glColor4f(color[0], color[1], color[2], color[3]);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(1);
    glVertex3f(0.0f, 0.0f, B);
    glVertex3f(0.0f, 0.0f, A);
    glEnd();
    func_0008CDA0(step, A, 0.31415922f, 2, 4);
    func_0008CDA0(step, B, 0.31415922f, 2, 4);
    ang = 0.0f;
    do {
        iosGetSinCosf(sc, ang);
        sc2(step, a);
        glBegin(1);
        vu0_scale3(b, a, A);
        vu0_scale3(c, a, B);
        ang += 1.5707963f;
        glVertex3f(sc[1] * c[1], sc[0] * c[1], c[0]);
        glVertex3f(sc[1] * b[1], sc[0] * b[1], b[0]);
        glEnd();
    } while (ang < 6.2831853f);
    iosDlPopLayer();
}

/* The operands go straight into the asm, without copies. */
static inline void quatMatrixDirect(void *dst, void *q, void *t)
{
    QUAT_MATRIX_ROWS(dst, q);
    QUAT_MATRIX_TRANS(dst, t);
}

void DebugDispVolumeShapeColor(ScriptJudgeVolume *shape, float *color)
{
    LayoutVec m[4];
    float size[2];

    if (*GetGlDebugSw() == 0)
        return;
    quatMatrixDirect(m, &shape->quat, shape);
    iosScaleMatrixV(m, m, &shape->scale);
    glLoadMatrixf(m);
    glEnable(3);
    glEnable(7);
    glDisable(8);
    size[0] = shape->values[1];
    size[1] = shape->values[0];
    switch (shape->type) {
    case 0:
        func_0008CC60(shape, &shape->quat, &shape->scale, size, color);
        break;
    case 1:
        func_0008D058(color, size[1] * 0.5f, 1.0f, size[0]);
        break;
    case 2:
        DebugDispBox(m, 0);
        break;
    }
}

/* calcNodeCoordBuf for a volume shape: the node's matrix comes from the world matrices, and the empty asm gives pos
 * a register instead of offq. */
static inline void calcNodeCoordShape(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                      void *offq)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->matrices + node;
    } else {
        quat = &q.q;
        mtx = &m;
        NODE_COORD(&q, &p, target, node);
        quatMatrixCopy(mtx, &q, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
    ASM_BARRIER("" : : "r"(pos));
}

/* Places a volume shape from its geometry entry: turns it half a revolution about Y, scales it by the target, and
 * takes the coordinates of a target node. The empty asms keep gq and g on their own sides of the calls. */
void updateVolumeShapePQSGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int handle,
                             int flag, void (*cb)(unsigned char *, LayoutObjClass *))
{
    LayoutVec r;
    LayoutVec v;
    LayoutVec *scale = &All1Vector;
    LayoutObjClass *lc;
    void *gq;
    LayoutVec *g;

    if (target != 0) {
        LayoutObjClass *l = GetLayoutClass(target);

        if (l != 0)
            scale = &l->scale;
    }
    {
        register unsigned char *a REGPIN("$4") = obj;

        ASM_BARRIER("" : "+r"(a));
        gq = &frame->v20;
        lc = GetLayoutClass(a);
    }
    SetQuaternionByAxisRotateVWithNoRegularize(&r, -0x8000, &YUnitVector);
    ASM_BARRIER("" : "+r"(frame));
    g = (LayoutVec *)&frame->v10;
    vu0_quatMul(&lc->rootQuat, gq, &r);
    vu0_mul3(&v, g, scale);
    ExchangeLWVector(&lc->localPos, &v);
    {
        void *offq = &lc->rootQuat;
        LayoutVec *offv = &v;
        s128 *rot = lc->quat;
        LayoutVec *pos = lc->worldPos;

        calcNodeCoordShape(offv, pos, rot, target, node, offq);
    }
    {
        void *size = &lc->scale;

        ASM_BARRIER("" : "+r"(size));
        vu0_mul3(size, g + 2, scale);
        vu0_scale3(size, size, 0.5f);
    }
    lc->x40 = g[3].q;
    *(int *)lc->pastPos = *(int *)&g[4];
    ((int *)lc->pastPos)[1] = handle;
    if (flag == 0 && cb != 0)
        cb(target, lc);
}

/* out = v turned by q and moved by t. */
static inline void quatTransform(void *out, void *q, void *t, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(t));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
                         : : "r"(t), "r"(v));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
    }
#else
    __asm__ __volatile__(QUAT_ROWS_FROM("%0") : : "r"(q));
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out));
#endif
}

/* Places something relative to a node of the target. */
static inline void placeOnNode(s128 *rot, LayoutVec *pos, unsigned char *target, int node, void *offq, void *offv)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        NODE_COORD(quat, &p, target, node);
        mtx = &m;
        quatMatrix(mtx, quat, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}

/* The same, but the matrix pointer is set before the call, as case 29 needs. */
static inline void findOnNode(LayoutVec *rot, LayoutVec *pos, unsigned char *target, int node, void *offq,
                              void *offv)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        mtx = &m;
        NODE_COORD(quat, &p, target, node);
        quatMatrixTwice(mtx, quat, &p);
    }
    vu0_quatMul(rot, quat, offq);
    ASM_BARRIER("" : : "r"(quat)); /* gives quat the saved register the Original uses */
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}

static inline void camVibOnNode(unsigned char *obj, unsigned char *target, int node, LayoutVec *geo, int res,
                                int mode)
{
    LayoutObjClass *lc = GetLayoutClass(obj);
    LayoutVec *pos = lc->worldPos;
    LayoutObjClass *l = GetLayoutClass(target);
    LayoutMatrix *mtx;

    if (node > 0 && !(node & 0x10000)) {
        mtx = l->nodes + node;
    } else {
        LayoutMatrix m;
        LayoutVec p;
        LayoutVec q;

        mtx = &m;
        NODE_COORD(&q, &p, target, node);
        quatMatrix(mtx, &q, &p);
    }
    vu0_apply(pos, mtx, geo);
    quatMatrixTwice(lc->matrices, lc->quat, lc->worldPos);
    if (mode == 0 && *(signed char *)&geo[2]) {
        int gp[16];

        SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
        SequenceKickCameraVibration(res, gp);
    }
}

/* Turns the layout half a revolution about X. */
static inline void turnAround(LayoutObjClass *lc)
{
    LayoutVec r;
    void *rot = lc->quat;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, -0x8000, &XUnitVector);
    vu0_quatMul(rot, rot, &r);
}

static inline void updateNodeGeoA(int work, int res, unsigned char *chr, unsigned char *obj, unsigned char *target,
                                  int node, LayoutVec *geo)
{
    LayoutObjClass *lc = GetLayoutClass(obj);

    placeOnNode(lc->quat, lc->worldPos, target, node, geo + 1, geo);
    turnAround(lc);
    quatMatrixTwice(lc->matrices, lc->quat, lc->worldPos);
    func_000912A0(work, res, chr, obj, target);
}

static inline void updateNodeGeoB(int work, int res, unsigned char *chr, unsigned char *obj, unsigned char *target,
                                  int node, LayoutVec *geo)
{
    LayoutObjClass *lc = GetLayoutClass(obj);

    placeOnNode(lc->quat, lc->worldPos, target, node, geo + 1, geo);
    turnAround(lc);
    quatMatrixTwice(lc->matrices, lc->quat, lc->worldPos);
    func_000913D0(work, res, chr, obj, target);
}

static inline void updateNodeGeoC(int work, int res, int flag, unsigned char *chr, unsigned char *obj,
                                  unsigned char *target, int node, LayoutVec *geo)
{
    LayoutVec pos;
    LayoutVec tip;
    LayoutVec rot;
    float size;

    findOnNode(&rot, &pos, target, node, geo + 1, geo);
    quatTransform(&tip, &rot, &pos, geo + 2);
    size = vu0_lengthSq3(geo + 2);
    func_00089910(work, res, chr, obj, target, flag, &pos, &rot, &tip, size);
}

static inline void updateLWSGeo(int work, int res, unsigned char *chr, unsigned char *obj, unsigned char *target,
                                int node, ObjectFrame *frame, int arg)
{
    LayoutObjClass *lc = GetLayoutClass(obj);

    placeOnNode(lc->quat, lc->worldPos, target, node, &frame->v20, &frame->v10);
    quatMatrixTwice(lc->matrices, lc->quat, lc->worldPos);
    if (*(signed char *)&frame->v30 && res) {
        int gp[16];

        SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
        kickLWS((ScriptLwsDef *)res, (int)chr, target, arg, (void *)work, gp);
    }
}

static inline void updateSimpleGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame)
{
    LayoutObjClass *lc = GetLayoutClass(obj);

    placeOnNode(lc->quat, lc->worldPos, target, node, &frame->v20, &frame->v10);
}

static inline void updateChildGeo(unsigned char *obj, unsigned char *target, ObjectFrame *frame)
{
    void *offset = &frame->v10;
    LayoutObjClass *t = GetLayoutClass(target);
    LayoutObjClass *lc = GetLayoutClass(obj);

    vu0_quatMul(lc->quat, t->quat, &frame->v20);
    vu0_apply(lc->worldPos, t->matrices, offset);
    SetLayoutClassScaleElem(lc, (LayoutVec *)&frame->v30, 1);
}

static inline void updateFogColGeo(void *env, unsigned char *target, void *geo)
{
    LayoutObjClass *lc = GetLayoutClass(target);

    if (env && (IsEnvelopeFogType(env) || lc->hasParent))
        UpdateFogCol(env, geo);
}

/* Turns a light's or fog's own place into world coordinates. */
static inline void toWorld(LayoutObjClass *l, ObjectFrame *frame)
{
    vu0_quatMul(&frame->v20, l->quat, &frame->v20);
    vu0_apply(&frame->v10, l->matrices, &frame->v10);
}

static inline void placeScaled(s128 *rot, LayoutVec *pos, LayoutVec *out, unsigned char *target, int node,
                               void *offq, void *offv, LayoutVec *size)
{
    placeOnNode(rot, pos, target, node, offq, offv);
    out->q = size->q;
}

static inline void updateScaledGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int kind)
{
    LayoutVec pos;
    LayoutVec size;
    LayoutVec scale = RO_00140330;
    LayoutObjClass *lc = GetLayoutClass(obj);

    if (target != 0) {
        LayoutObjClass *l = GetLayoutClass(target);

        if (l != 0)
            scale.q = l->scale.q;
    }
    switch (kind) {
    case 39:
    case 40:
    case 41:
    case 42:
        pos.q = frame->v10.q;
        vu0_mul3(&size, &frame->v30, &scale);
        placeScaled(lc->quat, lc->worldPos, &lc->scale, target, node, &frame->v20, &pos, &size);
        break;
    }
}

/* Applies one frame of a layout animation node: moves, sounds, effects, fog or lights, by the frame's type. env is
 * the fog or light object of the types that have one. */
static void func_0008D6D0(ScriptAnimWork *work, unsigned char *obj, unsigned char *chr, unsigned char *target,
                          int node, ObjectFrame *frame, int arg, ScriptAnimSubDef *kind, void *env, float t,
                          float dt)
{
    int type = frame->type;
    LayoutObjClass *lc;

    switch (type) {
    case 1:
        updateObjectGeo(obj, target, node, frame, arg, kind->param, dt, 0);
        break;
    case 3:
    case 10:
    case 13:
        updateDamageGeo(obj, target, node, frame, kind->param, type);
        break;
    case 11: {
        unsigned int link = *(unsigned int *)&kind->enabled;

        if (link & 0x10000) {
            unsigned char *source = work->subs[link >> 17].child;
            int shown = GetLayoutClass(source)->scale.f[0] == 1.0f;

            updateParticleGeo(work->childGroup, obj, shown ? source : 0, target, node, (LayoutVec *)&frame->v10,
                              (unsigned char *)arg, 0, kind->param, kind->enabled, kickEffect, 0);
        } else {
            updateParticleGeo(work->childGroup, obj, chr, target, node, (LayoutVec *)&frame->v10,
                              (unsigned char *)arg, 0, kind->param, kind->enabled, kickEffect, 0);
        }
        break;
    }
    case 5:
        updateObjectGeo(obj, target, node, frame, arg, kind->param, dt, 0);
        if (kind->param < 0 && 0.5f < frame->f40) {
            void *rider = GetLayoutClass(obj)->collisionGroup;

            if (rider) {
                int gp[16];

                SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
                ForceParentLayoutObj(rider, (char *)gp);
                UpdateLayoutClassParentGeometry(GetLayoutClass(rider), ZeroPoint.f, ZeroPoint.f);
                CharaCtrlSetOutsideScriptCtrlStatus(rider, ScriptCtrlDef_SCRGflagOnStart[1]);
            }
        }
        break;
    case 43:
        updateVolumeShapePQSGeo(obj, target, node, frame, kind->param, kind->enabled, func_00091688);
        break;
    case 46:
        func_000895D8(obj, target, node, frame, kind->param);
        break;
    case 4:
        updateWindGeo(obj, target, node, frame, kind->param, kind->enabled);
        break;
    case 48:
        updateWindBoxGeo(obj, target, node, frame, kind->param, kind->enabled);
        break;
    case 44:
    case 47:
        updateVolumeShapePQSGeo(obj, target, node, frame, kind->param, kind->enabled, 0);
        break;
    case 7:
        camVibOnNode(obj, target, node, (LayoutVec *)&frame->v10, kind->param, kind->enabled);
        break;
    case 12:
        updateSEGeo(work->childGroup, obj, chr, target, node, (LayoutVec *)&frame->v10, kind->param, kind->enabled);
        break;
    case 2:
        updateParticleGeo(0, obj, chr, target, node, (LayoutVec *)&frame->v10, (unsigned char *)arg, env,
                          kind->param, kind->enabled, kickParticle, particleOnOff);
        break;
    case 45: {
        LayoutVec *place = (LayoutVec *)&frame->v10;
        int mode = kind->enabled;
        int res = kind->param;

        updateParticleGeo(0, obj, chr, target, node, place, (unsigned char *)arg, env, res, mode, kickParticle,
                          particleOnOff);
        if (env)
            set_npe_blend_ratio_particle_emitter(res, KickParticleGetResourceId(env), place[4].f[0]);
        break;
    }
    case 30:
        updateNodeGeoA(work->childGroup, kind->param, chr, obj, target, node, (LayoutVec *)&frame->v10);
        break;
    case 31:
        updateNodeGeoB(work->childGroup, kind->param, chr, obj, target, node, (LayoutVec *)&frame->v10);
        break;
    case 29:
        updateNodeGeoC(work->childGroup, kind->param, kind->flag, chr, obj, target, node, (LayoutVec *)&frame->v10);
        break;
    case 9:
        updateLWSGeo(work->childGroup, kind->param, chr, obj, target, node, frame, arg);
        break;
    case 6:
        updateSimpleGeo(obj, target, node, frame);
        break;
    case 14:
        updateChildGeo(obj, target, frame);
        break;
    case 15:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
        updateFogColGeo(env, target, &frame->v10);
        break;
    case 17:
        lc = GetLayoutClass(target);
        if (env && IsEnvelopeFogType(env)) {
            toWorld(lc, frame);
            UpdateFogAnim(env, frame);
        }
        break;
    case 22:
    case 23:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || lc->hasParent))
            UpdateGlobalLightInRange(env, frame);
        break;
    case 24:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || lc->hasParent)) {
            toWorld(lc, frame);
            UpdateGlobalLightOutRange(env, frame);
        }
        break;
    case 25:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGlobalLightType(env) || lc->hasParent))
            UpdateGlobalLightAmbient(env, frame);
        break;
    case 26:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeDistantLightType(env, frame) || lc->hasParent))
            UpdateGlobalLightDistant(env, frame);
        break;
    case 27:
    case 28:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGameLightType(env) || lc->hasParent)) {
            toWorld(lc, frame);
            UpdateGameLight(env, frame);
        }
        break;
    case 33:
    case 34:
    case 35:
        lc = GetLayoutClass(target);
        if (env && (IsEnvelopeGameLightType(env) || lc->hasParent)) {
            toWorld(lc, frame);
            UpdateClipGameLight(env, frame);
        }
        break;
    case 39:
    case 40:
    case 41:
    case 42:
        updateScaledGeo(obj, target, node, frame, type);
        break;
    case 8:
    case 32:
        break;
    }
}

/* Node types 0xF-0x1C and 0x20-0x23 update even without an object. */
static inline int isKind(int v)
{
    switch (v) {
    case 0xF ... 0x1C:
    case 0x20 ... 0x23:
        return 1;
    }
    return 0;
}

int ExecObjectAnimation(unsigned char *obj, int arg, float t, float dt)
{
    ObjectFrame frame;
    int ret;
    ScriptAnimWork *cls = scriptWork(obj);
    int d;

    iosResetCpuRapCounter(1);
    d = GetDamageClass(obj);
    ret = 0;
    ResetDamageClass(d);
    CheckLetter(obj, &CheckDamageLetter);
    if (t != 0.0f && cls->playMode != 1) {
        void (*cb)(unsigned char *, int);

        ret = func_0008BF90(obj, t, dt);
        func_00088858(cls, dt);
        cb = cls->geometryOverride;
        if (cb != 0) {
            cb(obj, cls->geometryOverrideArg);
            UpdateLayoutClassSimpleGeometry(&cls->layout, dt);
        }
        if (cls->still == 0 || cls->x369 == 0) {
            ScriptAnimHeader *h = cls->header;
            ScriptAnimClock *fp = &cls->clock;
            int n = h->n;
            float f0 = fp->frame;
            float f1 = fp->lastFrame;
            ScriptAnimSubDef *kind = h->subs;
            ObjectAnimation *anim = cls->animation;
            ScriptAnimSub *e = cls->subs;
            int i;

            for (i = 0; i < n; i++) {
                unsigned char *id = e->child;

                if (id != 0 || isKind(kind->type)) {
                    GetObjectAnimationFloatFrame(&frame, anim, i, f0, f1);
                    func_0008D6D0(cls, id, obj, obj, 0, &frame, arg, kind, e->env, t, dt);
                }
                e++;
                kind++;
            }
            ExecChildGroupManagerObj(obj, ReparentChildObjects);
            cls->x369 = 1;
        }
        {
            if (cls->clothCount != 0) {
                unsigned char **p = cls->cloths;
                int cnt = cls->clothCount;

                while (cnt--) {
                    unsigned char *o = *p++;
                    LayoutObjClass *lc = GetLayoutClass(o);

                    GetLayoutClassWindGeometry(lc, lc->vel);
                    GetClothDynamics(o, t, dt, 1, 0);
                }
            }
        }
    }
    return ret;
}

int ExecMotionSyncAnimation(unsigned char *obj, int arg, float t, float dt)
{
    ObjectFrame buf;
    ScriptAnimWork *cls;
    LayoutObjClass *lay;
    ScriptAnimClock *fr;
    ScriptAnimHeader *h;
    ObjectAnimation *anim;

    if (t == 0.0f)
        return 0;

    ResetDamageClass(GetDamageClass(obj));
    CheckLetter(obj, &CheckDamageLetter);
    cls = scriptWork(obj);
    lay = &cls->layout;
    fr = &cls->clock;
    h = cls->header;
    anim = cls->animation;
    if (lay->hasParent != 0) {
        unsigned char *geom = GetGeometryPointerObject(cls->layout.geometryPointer);
        int nodeId = GetGeometryPointerObjectParentNodeId(cls->layout.geometryPointer);
        int ci = cls->motSyncSlot;
        char *ac;
        unsigned char *parent;
        int node;
        int cnt;
        int i;
        ScriptAnimSub *e;

        if (ci < 0)
            ac = GetAnimationClass(geom);
        else
            ac = ((ScriptCharView *)GetCharacterClass(geom))->animations + ci * 0x80 + 4;
        parent = 0;
        node = -1;
        if (nodeId > 0) {
            GetMotionNodeQuaternionPos((Vec4 *)lay->quat, (Vec4 *)lay->worldPos, (int)geom, nodeId, 1);
            quatMatrixTwice(lay->matrices, lay->quat, lay->worldPos);
            ASM_BARRIER(""); /* one more instruction of live range, for the Original's registers */
            parent = obj;
            node = 0;
        }
        fr->frame = ((ScriptAnimClock *)ac)->frame;
        cnt = h->n;
        e = cls->subs;
        i = 0;
        while (cnt--) {
            unsigned char *id = e->child;

            if (id != 0) {
                if (nodeId < 0) {
                    node = GetObjectAnimationParentNodeId(anim, i);
                    parent = geom;
                }
                GetObjectAnimationFloatFrame(&buf, anim, i, fr->frame, fr->lastFrame);
                func_0008D6D0(cls, id, geom, parent, node, &buf, arg, h->subs + i, e->env, t, dt);
            }
            i++;
            e++;
        }
        fr->lastFrame = fr->frame;
    }
    return 0;
}

void SetScriptAnimationGlobalBaseInfo(ScriptAnimationGlobalBaseInfo *source)
{
    info = *source;
}

void *GetScriptAnimationGlobalBaseInfo(void)
{
    return &info;
}

int GetScriptAnimationWindParam(WindParam *out, ScriptWindGeometry *source)
{
    char *geometry = source->geometry;
    LayoutObjClass *layout;

    out->unk0 = *source->flag;
    out->power = *source->x4;
    out->radius = *source->x8 * 0.5f;
    out->range = *source->xC * 0.5f;
    GetGeometryPointerQuaternion(&out->rot, geometry);
    GetGeometryPointerPosition(&out->pos, geometry);
    layout = GetLayoutClass(GetGeometryPointerObject(geometry));
    ((LayoutVec *)&out->size)->q = layout->scale.q;
    return out->unk0;
}

void CopyScriptAnimationWindParam(EE_LONG *dst, EE_LONG *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
}

void CopyScriptAnimationWindGeometryPointer(ScriptWindGeometryCopy *dst, ScriptWindGeometryCopy *src)
{
    *dst = *src;
}

void *getLWSDebugMode(void)
{
    return D_00136DA0;
}

char *GetScriptAnimationClass(unsigned char *p)
{
    if (p[0x8] != 0xD) {
        return 0;
    }
    return (char *)p + 0x20;
}

void *SetScriptAnimationSinglePlay(ScriptAnimSeqParam *param)
{
    void *s = CreateScriptAnimationSequence(param);

    if (s != 0)
        PlayScriptAnimationSequence(s, param->x20, -1, 3);
    return s;
}

int SetScriptAnimationObjGeometryOverrideCallBackFunc(unsigned char *p, void (*func)(unsigned char *, int), int arg)
{
    ScriptAnimWork *c = p[8] != 0xD ? 0 : (ScriptAnimWork *)(p + 0x20);

    if (c->geometryOverride != 0)
        goto fail;
    c->geometryOverride = func;
    c->geometryOverrideArg = arg;
    return 1;
fail:
    return 0;
}

void SetScriptAnimationObjChildEntryGroup(unsigned char *p, int group)
{
    ScriptAnimWork *c = p[8] != 0xD ? 0 : (ScriptAnimWork *)(p + 0x20);

    c->childGroup = group;
}

static inline void applyMatrixTwice(void *d, void *m, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 0x10);
        vu0_load(16, (char *)(m) + 0x20);
        vu0_load(17, (char *)(m) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store((char *)(d), 10);
    }
#else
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
                         : : "r"(d), "r"(m), "r"(v), "r"(v) : "memory");
#endif
}

static inline void nodeCoord(LayoutVec *q, LayoutVec *p, unsigned char *target, int node)
{
    NODE_COORD(q, p, target, node);
}

/* Places a layout object from its geometry entry, relative to a node of the target, and scales it by the target.
 * geo[1] is the position, geo[2] the rotation and geo[3] the scale. */
void updateLayoutGeo(LayoutObjClass *lc, unsigned char *target, int node, LayoutVec *geo, float dt)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutVec s;
    LayoutVec *pos = geo + 1;
    LayoutVec *rot = geo + 2;
    LayoutMatrix *mtx;
    s128 *outRot;
    LayoutVec *outPos;
    LayoutObjClass *l;

    UpdateLayoutClassPastSimpleGeometry(lc);
    outRot = lc->quat;
    outPos = lc->worldPos;
    l = GetLayoutClass(target);
    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        geo = (LayoutVec *)(l->nodeQuats + node);
        mtx = l->nodes + node;
    } else {
        geo = &q;
        mtx = &m;
        nodeCoord(geo, &p, target, node);
        quatMatrix(&m, geo, &p);
    }
    vu0_quatMul(outRot, geo, rot);
    vu0_normalize4To(outRot, outRot);
    applyMatrixTwice(outPos, mtx, pos);
    vu0_mul3(&s, &GetLayoutClass(target)->scale, pos + 2);
    SetLayoutClassScaleElem(lc, &s, 1);
    UpdateLayoutClassSimpleGeometry(lc, dt);
}

static inline void kickCamVib(unsigned char *obj, int handle)
{
    char gp[0x40];

    SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
    SequenceKickCameraVibration(handle, gp);
}

void updateCamVibGeo(unsigned char *obj, unsigned char *target, int node, LayoutVec *geo, int handle, int flag)
{
    /* The pins keep the Original register choice. */
    register LayoutObjClass *lc REGPIN("$18") = GetLayoutClass(obj);

    calcNode(lc->worldPos, target, node, geo);
    quatMatrixPinQ(lc->matrices, lc->quat, lc->worldPos);
    if (!flag && ((char *)geo)[0x20])
        kickCamVib(obj, handle);
}

/* quat and mtx take their defaults inside the else arm (both, in that order), which puts the mtx copy in the bltz
 * delay slot like the Original. */
static inline void calcNodeCoordLWS(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                    void *offq)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        mtx = &m;
        NODE_COORD(quat, &p, target, node);
        quatMatrix(&m, quat, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}

void updateLWSTriggerGeo(int childGroup, unsigned char *obj, unsigned char *chr, unsigned char *target, int node,
                         LayoutVec *geo, int def, int arg)
{
    LayoutVec *g = geo;
    register LayoutObjClass *lc REGPIN("$18") = GetLayoutClass(obj);
    s128 *rot = lc->quat;
    LayoutVec *pos = lc->worldPos;

    calcNodeCoordLWS(g + 1, pos, rot, target, node, g + 2);
    quatMatrixPinQ(lc->matrices, lc->quat, lc->worldPos);
    if (*(char *)&g[3] && def) {
        char gp[0x40];

        SetGeometryPointerNodePosState(gp, obj, 0, &IdentityQuaternion, &ZeroPoint);
        kickLWS((ScriptLwsDef *)def, (int)chr, target, arg, (void *)childGroup, gp);
    }
}

static inline void quatMatrixPinLight(void *dst0, void *q, void *t)
{
    register void *dst REGPIN("$3") = dst0;
    register void *tt REGPIN("$2") = t;

    QUAT_MATRIX_ROWS(dst0, q);
    QUAT_MATRIX_TRANS(dst, tt);
}

static inline void calcNodeCoordLight(s128 *rot, LayoutVec *pos, void *offq, void *offv, unsigned char *target,
                                      int node)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        mtx = &m;
        NODE_COORD(quat, &p, target, node);
        quatMatrixPinLight(&m, &q, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
}

/* Updates a light's rotation and position from a target node's coordinates plus the light's offsets. */
void updateLightGeo(unsigned char *obj, unsigned char *target, int node, ObjectFrame *light)
{
    LayoutObjClass *lc = GetLayoutClass(obj);

    calcNodeCoordLight(lc->quat, lc->worldPos, &light->v20, &light->v10, target, node);
}

static void updateParticleDissolveGeo(int childGroup, unsigned char *obj, unsigned char *chr,
                                      unsigned char *target, int node, LayoutVec *geo, unsigned char *follow,
                                      void *effect, int id, int flag,
                                      int (*kickfn)(int, unsigned char *, unsigned char *, int, void *),
                                      int (*toggle)(void *, int, int))
{
    updateParticleGeo(childGroup, obj, chr, target, node, geo, follow, effect, id, flag, kickfn, toggle);
    if (effect != 0)
        set_npe_blend_ratio_particle_emitter(id, KickParticleGetResourceId(effect), geo[4].f[0]);
}

static inline void calcNodeCoordRegion(LayoutVec *offv, LayoutVec *pos, s128 *rot, unsigned char *target, int node,
                                       void *offq, LayoutVec *dst, LayoutVec *src)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutMatrix *mtx;
    s128 *quat;
    LayoutObjClass *l = GetLayoutClass(target);

    if (node >= 0 && (node <= 0 || !(node & 0x10000))) {
        quat = l->nodeQuats + node;
        mtx = l->nodes + node;
    } else {
        quat = &q.q;
        NODE_COORD(&q, &p, target, node);
        mtx = &m;
        quatMatrixPinLight(mtx, &q, &p);
    }
    vu0_quatMul(rot, quat, offq);
    vu0_normalize4To(rot, rot);
    vu0_apply(pos, mtx, offv);
    dst->q = src->q;
}

void update_camera_region_geometry(unsigned char *obj, unsigned char *target, int node, ObjectFrame *frame, int type)
{
    LayoutVec v;
    LayoutVec s;
    LayoutVec scale = RO_00140330;
    LayoutObjClass *lc;

    lc = GetLayoutClass(obj);
    if (target != 0) {
        LayoutObjClass *l = GetLayoutClass(target);

        if (l != 0)
            scale.q = l->scale.q;
    }
    switch (type) {
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
        v.q = frame->v10.q;
        vu0_mul3(&s, &frame->v30, &scale);
        calcNodeCoordRegion(&v, lc->worldPos, lc->quat, target, node, &frame->v20, &lc->scale, &s);
        break;
    }
}

int kickEffect(int id, unsigned char *b, unsigned char *c, int d, void *gp)
{
#ifdef TARGET_PC
    ((void (*)(int, void *, void *, int, void *))ExecEff)(id, b, c, d, gp);
    return 0;
#else
    return ExecEff(id, b, c, d);
#endif
}

int kickParticle(int id, unsigned char *b, unsigned char *c, int d, void *gp)
{
    return SequenceKickParticle(id, gp);
}

int particleOnOff(void *effect, int id, int on)
{
    if (effect == 0)
        return 0;
    return set_generate_particle_flag(id, KickParticleGetResourceId(effect), on);
}

void *GetScriptAnimationObjChildObjWithName(unsigned char *object, const char *name)
{
    ScriptAnimWork *animation = scriptWorkIf(object);
    int *counts = &animation->header->n;
    int i = 0;

    if (*counts > 0) {
        int offset = 0;

        do {
            ObjectAnimationNode *entry = (ObjectAnimationNode *)(offset + (int)animation->animation->nodes);

            if (strcmp((char *)entry->x4, name) == 0)
                return animation->subs[i].child;
            offset += 12;
            ++i;
        } while (i < *counts);
    }
    return 0;
}

void updateGameLightGeo(LayoutObjClass *obj, ObjectFrame *frame, void *light)
{
    if (light == 0)
        return;
    if (IsEnvelopeGameLightType(light) == 0 && obj->hasParent == 0)
        return;
    {
        void *q = &frame->v20;

        vu0_quatMul(q, obj->quat, q);
    }
    {
        void *p = &frame->v10;

        vu0_apply(p, obj->matrices, p);
    }
    UpdateGameLight(light, frame);
}

void updateClipGameLightGeo(LayoutObjClass *obj, ObjectFrame *frame, void *light)
{
    if (light == 0)
        return;
    if (IsEnvelopeGameLightType(light) == 0 && obj->hasParent == 0)
        return;
    {
        void *q = &frame->v20;

        vu0_quatMul(q, obj->quat, q);
    }
    {
        void *p = &frame->v10;

        vu0_apply(p, obj->matrices, p);
    }
    UpdateClipGameLight(light, frame);
}

int IsNonISysObjTypeRes(int t)
{
    switch (t) {
    case 15 ... 28:
    case 32 ... 35:
        return 1;
    }
    return 0;
}

void SubCallDeleteFuncNonISysObjTypeRes(void *o, int type)
{
    /* Stand-in: the Original's .rodata has an unused "%s: %s\n" here. Where its source used it is a guess. */
    if (0)
        printf("%s: %s\n", "", "");
    switch (type) {
    case 15:
    case 16:
        break;
    case 17:
        DeleteCollMan(o);
        break;
    case 24:
        DeleteGlobalLight(o);
        break;
    case 27:
    case 28:
    case 33:
    case 34:
    case 35:
        DeleteGameLight(o);
        o = 0;
        break;
    }
}

static void EntryScriptAnimationObjJudgeVolumeGroup(unsigned char *object, void *volume)
{
    ScriptAnimWork *script = scriptWork(object);
    ScriptAnimHeader *resource = script->header;
    int count = resource->n;
    ScriptAnimSubDef *entry = resource->subs;
    int index;

    for (index = 0; index < count; index++) {
        void *child = script->subs[index].child;

        if (child != 0 && (entry->type == 0x2C || entry->type == 0x2E))
            EntryJudgeVolumeClassObjectGroup(volume, entry->param - 1, child);
        entry++;
    }
}

int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(void *info, unsigned char *object, void *pos)
{
    char tmp[0x60];
    LayoutObjClass *c = GetLayoutClass(object);
    void *v0, *v1, *v2;

    if (info == 0) {
        info = tmp;
    }
    v0 = &c->scale;
    v1 = &c->localPos;
    v2 = &c->rootQuat;
    if (c == 0) {
        return 0;
    }
    SetJudgeVolumeInfo(info, *(int *)c->pastPos, c->worldPos, c->quat, v0, v1, v2, ((float *)&c->x40)[1],
                       ((float *)&c->x40)[0], ((float *)&c->x40)[2]);
    return CheckPositionInsideOfJudgeVolumeInfo(info, pos);
}

int ScriptAnimationObjOfJudgeVolumeObject(void *info, unsigned char *object)
{
    LayoutObjClass *layout = GetLayoutClass(object);

    if (layout == 0) {
        return 0;
    }
    SetJudgeVolumeInfo(info, *(int *)layout->pastPos, layout->worldPos, layout->quat, &layout->scale,
                       &layout->localPos, &layout->rootQuat, ((float *)&layout->x40)[1],
                       ((float *)&layout->x40)[0], ((float *)&layout->x40)[2]);
    return 1;
}

void GetScriptAnimationSubObjectWithTypeFiltering(unsigned char *object, int type,
                                                  void (*callback)(void *, void *), void *context)
{
    ScriptAnimWork *animation = scriptWork(object);
    ScriptAnimHeader *resource = animation->header;
    ScriptAnimSub *child = animation->subs;
    ScriptAnimSubDef *entry = resource->subs;
    int remaining;

    for (remaining = resource->n; --remaining != -1; ++entry, ++child) {
        if ((type < 0 || entry->type == type) && child->child != 0)
            callback(child->child, context);
    }
}

void SetScariptAnimationObjMotSyncSlotId(unsigned char *p, int slot)
{
    ScriptAnimWork *c = p[8] != 0xD ? 0 : (ScriptAnimWork *)(p + 0x20);

    c->motSyncSlot = slot;
}

void DebugDispVolumeShape(ScriptJudgeVolume *shape)
{
    ScriptDebugColor color = RO_00140350;

    DebugDispVolumeShapeColor(shape, color.values);
}

/* Draws every judge volume of the actor's group. */
static inline void debugVolumeAll(unsigned char *actor, unsigned int *attribute, float *color)
{
    void **head = GetJudgeVolumeClassObjectGroup(GetJudgeVolumeClass(actor), attribute);

    if (*GetGlDebugSw() != 0) {
        ScriptJudgeVolume volume;
        void **group = isysGroupForFirst(head, 0);
        void *last = 0;

        while (group != 0) {
            last = *group;
            if (ScriptAnimationObjOfJudgeVolumeObject(&volume, last))
                DebugDispVolumeShapeColor(&volume, color);
            group = isysGroupForNext(group, 0);
        }
        if (last != 0)
            isysGroupForExit(last, 0);
    }
}

void DebugDispVolumeAll(unsigned char *actor, unsigned int *attribute)
{
    ScriptDebugColor color = RO_00140360;

    debugVolumeAll(actor, attribute, color.values);
}

void DebugDispVolumeAllColor(unsigned char *actor, unsigned int *attribute, float *color)
{
    void **head = GetJudgeVolumeClassObjectGroup(GetJudgeVolumeClass(actor), attribute);

    if (*GetGlDebugSw() != 0) {
        ScriptJudgeVolume volume;
        void **group = isysGroupForFirst(head, 0);
        void *last = 0;

        while (group != 0) {
            last = *group;
            if (ScriptAnimationObjOfJudgeVolumeObject(&volume, last))
                DebugDispVolumeShapeColor(&volume, color);
            group = isysGroupForNext(group, 0);
        }
        if (last != 0)
            isysGroupForExit(last, 0);
    }
}

void DeleteAllActiveScriptAnimationObj(void)
{
    void **iterator;
    unsigned char *object = 0;

    for (iterator = isysGroupForFirst(info.group, 0); iterator != 0; iterator = isysGroupForNext(iterator, 0)) {
        ScriptAnimWork *animation;
        int state;

        object = *iterator;
        animation = scriptWorkIf(object);
        state = animation->playMode;
        if (state >= 3) {
            if ((state < 5 || state == 6) && (animation->def->flags.half.x16 & 1)) {
                if (animation->done)
                    *animation->done = 1;
                isysRequestDeleteObj(object);
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
}

float GetScriptAnimationObjResourcePlayTime(unsigned char *obj)
{
    ScriptAnimWork *o;
    ObjectAnimation *res;
    float scale;
    unsigned int rate;

    o = scriptWork(obj);
    res = o->animation;
    scale = 1.0f;
    rate = *(unsigned int *)&res->frames;
    rate >>= 20;
    if (rate != 0) {
        scale = (float)rate * 0.000244140625f;
    }
    return (float)(res->frames - 1) * 0.033333331346511841f / scale;
}

static int func_00090C20(int (*cb)(), int handle, unsigned char *obj, unsigned char *a3, int childGroup,
                         unsigned char *node, int kind, void *rot, void *extra)
{
    char state[0x40] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    void *v2;
    int v1;
    float *pq = q;
    float flip[4] __attribute__((aligned(16)));

    v2 = flip;
    SetQuaternionByAxisRotateVWithNoRegularize(v2, -0x8000, &XUnitVector);
    v2 = (void *)handle;
    vu0_quatMul(q, rot, flip);
    SetGeometryPointerNodePosState(state, node, kind, pq, extra);
    v1 = childGroup;
    return cb(v2, obj, a3, v1, state);
}

static int func_00090D28(unsigned char *obj, unsigned char *chr, unsigned char *target, LayoutVec *geo,
                         void *effect, int follow)
{
    updateParticleGeo(0, obj, chr, target, 0, geo, (unsigned char *)follow, 0, (int)effect, 1, kickParticle, 0);
    return func_00091190(obj, geo, effect, follow);
}

static int func_00090DC0(unsigned char *obj, unsigned char *chr, unsigned char *target, LayoutVec *geo,
                         void *effect, int follow)
{
    updateParticleDissolveGeo(0, obj, chr, target, 0, geo, (unsigned char *)follow, 0, (int)effect, 1, kickParticle,
                              0);
    return func_00091190(obj, geo, effect, follow);
}

static int func_00090E58(int handle, unsigned char *obj, int node)
{
    float m[16];

    SetGeometryPointerNodePosState(m, obj, node, &IdentityQuaternion, &ZeroPoint);
    return SequenceKickCameraVibration(handle, m);
}

void *getLWSDebugMode2(void)
{
    return D_00136DA4;
}

void *getExternalLWSFlag(void)
{
    return D_00136DA8;
}

static void func_00090EC0(unsigned char *obj, int arg, ScriptAnimWork *cls, float t, float dt)
{
    ObjectFrame frame;
    ScriptAnimHeader *h = cls->header;
    ScriptAnimClock *fp = &cls->clock;
    int n = h->n;
    float f0 = fp->frame;
    float f1 = fp->lastFrame;
    ScriptAnimSubDef *kind = h->subs;
    ObjectAnimation *anim = cls->animation;
    ScriptAnimSub *e = cls->subs;
    int i;

    for (i = 0; i < n; i++) {
        unsigned char *id = e->child;

        if (id != 0 || isKind(kind->type)) {
            GetObjectAnimationFloatFrame(&frame, anim, i, f0, f1);
            func_0008D6D0(cls, id, obj, obj, 0, &frame, arg, kind, e->env, t, dt);
        }
        e++;
        kind++;
    }
    ExecChildGroupManagerObj(obj, ReparentChildObjects);
}

static void T_00091038(unsigned char *o)
{
    ScriptAnimWork *w = scriptWork(o);

    FlushScriptLayoutObj(o);
    if (w->volume) {
        FlushJudgeVolumeClass(w->volume);
        w->volume = 0;
    }
    isysFlushISYSLetterObj(o);
}

static void T_00091098(unsigned char *owner)
{
    ScriptAnimWork *work;
    ScriptAnimSub *slot;
    ScriptAnimSubDef *e;
    int n;

    func_00087F68(owner);
    work = scriptWork(owner);
    slot = work->subs;
    e = work->header->subs;
    n = work->header->n;
    while (n-- != 0) {
        if (slot->env != 0) {
            switch (e->type) {
            case 15:
            case 16:
                break;
            case 17:
                DeleteCollMan(slot->env);
                break;
            case 24:
                DeleteGlobalLight(slot->env);
                break;
            case 27:
            case 28:
            case 33:
            case 34:
            case 35:
                DeleteGameLight(slot->env);
                break;
            }
            slot->env = 0;
        }
        e++;
        slot++;
    }
}

static void T_00091170(void *obj, void *group)
{
    isysAddGroupWithLinkParam(obj, group, 0, 0);
}

/* The empty asm on qp makes gcc recompute &q after the first call (the Original keeps &r, &IdentityQuaternion and
 * &ZeroPoint in s0-s2 instead). */
static int func_00091190(unsigned char *obj, LayoutVec *geo, void *effect, int follow)
{
    char m[0x40] __attribute__((aligned(16)));
    LayoutVec r;
    LayoutVec q;
    LayoutVec *qp;
    LayoutVec *rp = &r;
    LayoutVec *iq = &IdentityQuaternion;
    LayoutVec *zp = &ZeroPoint;
    int flag;
    int p;

    qp = &q;
    SetQuaternionByAxisRotateVWithNoRegularize(qp, -0x8000, &XUnitVector);
    ASM_BARRIER("" : "+r"(qp));
    vu0_quatMul(rp, iq, &q);
    SetGeometryPointerNodePosState(m, obj, 0, rp, zp);
    p = kickParticle((int)effect, obj, 0, 0, m);
    flag = ((char *)geo)[0x21];
    if (p != 0)
        set_generate_particle_flag((int)effect, KickParticleGetResourceId((void *)p), flag);
    return p;
}

static int func_000912A0(int childGroup, int effect, unsigned char *chr, unsigned char *obj, unsigned char *target)
{
    ScriptCharView *cc = (ScriptCharView *)GetCharacterClass(chr);

    if (cc != 0) {
        LayoutObjClass *lay = GetLayoutClass(obj);

        if (CheckUnderVariableXZSurface(0, lay->worldPos, lay->worldPos, cc->surfaces + cc->surface)) {
            if (lay->scale.f[0] < 0.5f) {
                char geo[0x40];

                SetGeometryPointerNodePosState(geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
                ExecEff(effect, chr, target, childGroup, geo);
                lay->scale.q = All1Vector.q;
            }
        } else if (0.5f < lay->scale.f[0]) {
            lay->scale.q = ZeroVector.q;
        }
    }
    return 0;
}

static int func_000913D0(int childGroup, int effect, unsigned char *chr, unsigned char *obj, unsigned char *target)
{
    ScriptCharView *cc = (ScriptCharView *)GetCharacterClass(chr);

    if (cc != 0) {
        LayoutObjClass *lay = GetLayoutClass(obj);

        if (CheckUnderVariableXZSurface(0, lay->worldPos, lay->worldPos, cc->surfaces + cc->surface)) {
            if (lay->scale.f[0] < 0.5f)
                lay->scale.q = All1Vector.q;
        } else if (0.5f < lay->scale.f[0]) {
            char geo[0x40];

            SetGeometryPointerNodePosState(geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
            ExecEff(effect, chr, target, childGroup, geo);
            lay->scale.q = ZeroVector.q;
        }
    }
    return 0;
}

static int func_00091500(void *surface)
{
    return (*GetCollisionDBAttributeAdr(surface) & 0xF80000000) != 0x800000000;
}

static void func_00091540(void *object, int enabled)
{
    seSetKeyOnOff(object, enabled);
}

float GetMotionResourceTime(ObjectAnimation *res, float fps)
{
    float scale;
    unsigned int rate;

    scale = 1.0f;
    rate = *(unsigned int *)&res->frames;
    rate >>= 20;
    if (rate != 0) {
        scale = (float)rate * 0.000244140625f;
    }
    return (float)(res->frames - 1) * (1.0f / fps) / scale;
}

void UpdateOutRangeLightGeo(LayoutObjClass *c, ObjectFrame *light, void *l2)
{
    if (l2 != 0) {
        vu0_quatMul(&light->v20, c->quat, &light->v20);
        vu0_apply(&light->v10, c->matrices, &light->v10);
        UpdateGlobalLightOutRange(l2, light);
    }
}

static void func_00091688(unsigned char *obj, LayoutObjClass *w)
{
    float *d = w->scale.f;

    if (0.001f < d[1])
        SendVolumeShapeDamageLetter(obj, info.x8, ((int *)w->pastPos)[1], ((int *)w->pastPos)[0], w->worldPos,
                                    w->quat, d, &w->x40);
}

void ReparentChildObjects(unsigned char *o)
{
    if (GetLayoutClass(o) != 0 && GetCharacterClass(o) != 0) {
        ReparentCharacterObj(o);
        o = 0;
    }
}
