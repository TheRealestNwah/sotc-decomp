#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "skeleton.h"
#include "script_ctrl_def.h"
#include "motion_class.h"
#include "gc_global.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/player_hang.h"

typedef HangVector Vec4;
typedef struct { char pad[0x38]; float h; float pad3C; } Probe;
typedef struct { float f[4]; } __attribute__((aligned(8))) V8;
typedef struct { int w[16]; Vec4 hit; } __attribute__((aligned(8))) Geo;
typedef struct { Vec4 a; Vec4 b; } Seg;

extern HangDef B_0018B748[];
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerBDirectSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerBackDirectionHang;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerDownDirectionHang;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerEdgeGripSub;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerFDirectSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerFrontDirectionHang;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerHandGripSub;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLDirectSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLFootGrip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLFootSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLHandGrip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLHandSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLHandSlipEdge;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerLeftDirectionHang;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRDirectSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRFootGrip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRFootSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRHandGrip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRHandSlip;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRHandSlipEdge;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerRightDirectionHang;
extern ScriptCtrlDef *ScriptCtrlDef_SCRPlayerUpDirectionHang;
extern MotionState *GetAnimationClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern const float RO_0017F670;
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern SkelFocusDef *SkelFocusDef_PLAYER_FOOT_L_START, *SkelFocusDef_PLAYER_FOOT_L_END;
extern SkelFocusDef *SkelFocusDef_PLAYER_FOOT_R_START, *SkelFocusDef_PLAYER_FOOT_R_END;
extern SkelFocusDef *SkelFocusDef_PLAYER_HAND_L_START, *SkelFocusDef_PLAYER_HAND_L_END;
extern SkelFocusDef *SkelFocusDef_PLAYER_HAND_R_START, *SkelFocusDef_PLAYER_HAND_R_END;
extern SkelFocusDef *SkelFocusDef_PLAYER_HAND_SUB_START;
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern int CheckCollisionInsideOfObjectBoundary(int, Vec4 *, float);
extern int ClipCollisionDirectCallBack(Geo *, Vec4 *, Vec4 *, void *, int, int, int, int, int);
extern int ClipCollisionDirectCallBackObjAry(Geo *, Vec4 *, Vec4 *, void *, int, int, int, int, int, int);
extern int ControlMode_PLAYER_FALL;
extern int ControlMode_PLAYER_HANG_AFTER_FALL;
extern int ControlMode_PLAYER_JUMP;
extern int ControlMode_PLAYER_RUN_FALL;
extern int ControlMode_PLAYER_TUMBLE_FALL;
extern int DldSysUndefSymbol;
extern int GetCharacterClassMotionInterpNodePosition(void *, void *, int);
extern int IsGeoColStatus(void *, EE_LONG, EE_LONG);
#ifdef TARGET_PC
#define IsGeoColStatus(a0, a1, a2) ((int (*)(int, int, int))IsGeoColStatus)(a0, a1, a2)
#endif
extern int MotRootDyn_EDGEXZ;
extern int SCRGetCollision(void *, Vec4 *, Vec4 *, void *);
extern int SCRGetCollisionCallBack(char *, float *, float *, void *, EE_LONG (*)(void *), int);
extern int _SCRGetCollisionTwoBoneRay3D(void *, int, int, void *, void *, EE_LONG (*)(void *), void *);
/* EE passes floats in a separate register sequence. This argument order
   preserves the setup instructions for both the sweep and the wall probe. */
extern int charrootdyn_detectCharClimbableWall(float, float, void *, void *, int, void *, void *, void *, float, float);
#ifdef TARGET_PC
#define charrootdyn_detectCharClimbableWall(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, float, float, float, float))charrootdyn_detectCharClimbableWall)(a2, a3, a4, a5, a6, a7, a0, a1, a8, a9)
#endif
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);
extern void *GetGeometryPointerObject(void *);
extern void AddTwoWayLinkNext(void *, void *);
extern void CharaCtrlResetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CopyGeometryPointer(void *, void *);
extern void DeleteTwoWayLink(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void InitTwoWayLink(void *, void *);
extern void isysGroupForExit(int, int);

static int hangSurfaceKind(void *geo, char *obj, int check);
static int checkHangBoneRay(HangDef *cfg0, void *geoA, void *geoB, int flags, void *obj);
static int searchHang8Dir(Vec4 *obj, Vec4 *outDir, void *chara, char *work, int *limObj);
static void checkSubHandGrip(void *obj, GripWork *w, void *unused, float *dir);
static int checkHangSegments(void *edge, void *hand, void *obj, char *item, int n);
static EE_LONG hangColJudge(void *surface);

static inline int isAttr4(void *geo) { EE_LONG a = nico_GetGeometryPointerAttr(geo) & 4; return a != 0; }

static inline int isAttr1(void *geo) { return nico_GetGeometryPointerAttr(geo) & 1; }

static inline int notAttr2(void *geo) { EE_LONG a = nico_GetGeometryPointerAttr(geo) & 2; return a == 0; }

static inline int isClimb(void *geo)
{
    int r = 0;
    if (isAttr4(geo) || (isAttr1(geo) && notAttr2(geo)))
        r = 1;
    return r;
}

static inline int isHigher(float y, float *best)
{
    if (y < *best) {
        *best = y;
        return 1;
    }
    return 0;
}

static inline int isClimbForFall(void *geo)
{
    int r = 0;
    if (isAttr4(geo) || (isAttr1(geo) && notAttr2(geo)))
        r = 1;
    /* Keep the result in s2 across the geometry attribute checks. */
    ASM_BARRIER("" : "+r"(r) : "r"(geo));
    return r;
}

static inline int canHang(Geo *g, Vec4 *pos, char *work)
{
    char buf[0xA0];
    Vec4 copy;
    int ok;

    copy.q = g->hit.q;
    if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, g, 1, &copy,
                                            pos, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
        ok = 1;
    else
        ok = isClimbForFall(g);
    return ok;
}

static inline float search(Vec4 *pos, float off, Vec4 *lim, int count, void *grp, char *work, Geo *out, Vec4 *dir)
{
    Geo geo;
    Vec4 start;
    V8 d;
    Vec4 end;
    float best = -1.0f;
    float dist;
    int i;
    int n = 8;

    start.q = pos->q;
    start.f[1] = start.f[1] + off;
    if (lim && lim->f[1] - 0.099999996f < start.f[1])
        return best;
    for (i = 0; i < n; i++) {
        short a = (i << 16) / n;
        int hit, ok;
        end.f[0] = iosGetTableSin(a) * 2.0f;
        end.f[1] = 0.0f;
        end.f[2] = iosGetTableCos(a) * 2.0f;
        end.f[3] = 0.0f;
        d = *(V8 *)&end;
        vu0_add3(&end, &start, &d);
        if (count >= 0)
            hit = ClipCollisionDirectCallBackObjAry(&geo, &start, &end, grp, count, 0, 0, 0, 0, 0);
        else
            hit = ClipCollisionDirectCallBack(&geo, &start, &end, grp, 0, 0, 0, 0, 0);
        if (!hit)
            continue;
        dist = vu0_distSq(&geo.hit, &start);
        /* Keep the hit address in s1 across the climb check. */
        ASM_BARRIER("" : : "r"(&geo.hit));
        ok = 0;
        if (best < 0.0f || dist < best)
            ok = 1;
        if (!ok)
            continue;
        if (!canHang(&geo, pos, work))
            continue;
        *out = geo;
        best = dist;
        vu0_sub4(dir, &geo.hit, &start);
    }
    return best;
}

static inline void setStatus(void *chara, Vec4 *o, Vec4 *pos, float y, Vec4 *res)
{
    ScriptCtrlDef *def;
    float ry = res->f[1];

    o->q = pos->q;
    o->f[1] = y;
    def = ScriptCtrlDef_SCRPlayerLeftDirectionHang;
    if (ry > 0.70699996f)
        def = ScriptCtrlDef_SCRPlayerUpDirectionHang;
    else if (ry < -0.70699996f)
        def = ScriptCtrlDef_SCRPlayerDownDirectionHang;
    else if (res->f[2] > 0.70699996f)
        def = ScriptCtrlDef_SCRPlayerFrontDirectionHang;
    else if (res->f[2] < -0.70699996f)
        def = ScriptCtrlDef_SCRPlayerBackDirectionHang;
    else if (res->f[0] > 0.70699996f)
        def = ScriptCtrlDef_SCRPlayerRightDirectionHang;
    {
        int status = def->status;

        /* Keep the orientation pointer live through the status load. */
        ASM_BARRIER("" : : "r"(res));
        CharaCtrlSetScriptCtrlStatus(chara, status);
    }
}

static inline void quatMatrix(Vec4 *mm, Vec4 *quat, Vec4 *pos)
{
    register Vec4 *m REGPIN("$2") = mm;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(quat);
        EeReg o2 = EE_REG(pos);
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
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(quat), "r"(pos) : "memory");
#endif
}

static inline Seg mkSeg(float *p)
{
    Seg s;

    s.a.f[0] = p[0];
    s.a.f[1] = p[1];
    s.a.f[2] = p[2];
    s.a.f[3] = 1.0f;
    s.b.f[0] = p[3];
    s.b.f[1] = p[4];
    s.b.f[2] = p[5];
    s.b.f[3] = 1.0f;
    return s;
}

static inline char *dldResolve(unsigned int *h, unsigned int v)
{
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

static inline int dldCount(unsigned int *h, unsigned int v)
{
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[3] : 0;
}

ScriptCtrlDef *tryToCheckCollision6Dir(void *geo, Vec4 *pos, Vec4 *vec, char *work,
                                        Vec4 *src, Vec4 *tbl, void *extra, float off)
{
    char buf[0xA0];
    Vec4 copy;
    Vec4 p;
    float best = RO_0017F670;
    float y;

    vec->q = src->q;
    y = vec->f[1] + off;
    vec->f[1] = y;
    tbl[0].f[1] = y;
    tbl[1].f[1] = y;
    tbl[2].f[1] = y;
    tbl[3].f[1] = y;
    tbl[4].f[1] = y;
    tbl[5].f[1] = y;
    if (SCRGetCollision(geo, vec, &tbl[5], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerBackDirectionHang;
        }
    }
    if (SCRGetCollision(geo, vec, &tbl[4], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerFrontDirectionHang;
        }
    }
    if (SCRGetCollision(geo, vec, &tbl[3], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerRightDirectionHang;
        }
    }
    if (SCRGetCollision(geo, vec, &tbl[2], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerLeftDirectionHang;
        }
    }
    if (SCRGetCollision(geo, vec, &tbl[1], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerDownDirectionHang;
        }
    }
    if (SCRGetCollision(geo, vec, &tbl[0], extra)) {
        int ok;
        GetGeometryPointerPosition(pos, geo);
        copy.q = pos->q;
        if (charrootdyn_detectCharClimbableWall(100.0f, ((ObjCharacter *)work)->finderRadius, buf, geo, 1, &copy,
                                                vec, ((ObjCharacter *)work)->finder, 0.5f, 0.0f))
            ok = 1;
        else
            ok = isClimb(geo);
        if (ok) {
            GetGeometryPointerPosition(&p, geo);
            if (isHigher(-p.f[1], &best))
                return ScriptCtrlDef_SCRPlayerUpDirectionHang;
        }
    }
    return 0;
}

static int hangSurfaceKind(void *geo, char *obj, int check)
{
    char pos[0x10] __attribute__((aligned(16)));
#ifdef TARGET_PC
    /* One buffer, as the PS2's frame laid them out: the wall query writes past
     * the probe into the geometry pointer after it. */
    struct { Probe probe; char hit[0x60]; } found __attribute__((aligned(16)));
#define probe found.probe
#define hit found.hit
#else
    Probe probe __attribute__((aligned(16)));
    char hit[0x60] __attribute__((aligned(16)));
#endif
    int flag = 0;
    int s0, s2, v;

    GetGeometryPointerPosition(pos, geo);
    if (check != 0 &&
        charrootdyn_detectCharClimbableWall(1.3f, 0.55f, &probe, geo, 1, pos,
                                           ((ObjCharacter *)obj)->worldPos,
                                           ((ObjCharacter *)obj)->finder, 0.5f, 0.0f) != 0) {
        if (probe.h < 0.55f && IsGeoColStatus(hit, 0x7C000000LL, 0x18000000LL) == 0 &&
            IsGeoColStatus(hit, 0xFE00LL << 38, 0x9E00LL << 38) == 0) {
            CopyGeometryPointer(geo, hit);
            flag = 4;
        }
    }
    s0 = IsGeoColStatus(geo, 2, 2);
    s2 = IsGeoColStatus(geo, 4, 4);
    v = IsGeoColStatus(geo, 1, 1);
    if (s0 != 0) goto one;
    if (s2 != 0) goto two;
    if (v != 0) goto two;
one:
    flag |= 1;
    goto done;
two:
    flag |= 2;
done:
    return flag;
}
#ifdef TARGET_PC
#undef probe
#undef hit
#endif

/* Reuse flags for the surface classification so ret gets a separate copy. */
static int checkHangBoneRay(HangDef *cfg0, void *geoA, void *geoB, int flags, void *obj)
{
    register HangDef *cfg REGPIN("$17") = cfg0;
    char pos[0x10] __attribute__((aligned(16)));
    char hit[0x40] __attribute__((aligned(16)));
    char *cc;
    char *h;
    int ret;

    cc = GetCharacterClass(obj);
    h = hit;
    ret = flags;
    if (GetCharacterClassMotionInterpNodePosition(pos, cc, cfg->end) != 0 &&
        _SCRGetCollisionTwoBoneRay3D(h, cfg->start, cfg->end, &gcGlobalVar.collisionGroups[OBJ_PLAYER], obj,
                                     hangColJudge, 0) != 0) {
        flags = hangSurfaceKind(h, cc, cfg->checkWall);
        if (flags & 4) {
            if (cfg->grip >= 0)
                CharaCtrlSetScriptCtrlStatus(obj, cfg->grip);
            if (geoA != 0 && cfg->copyHit != 0) {
                CopyGeometryPointer(geoA, h);
                ret |= 1;
            }
        }
        if (flags & 2) {
            if (cfg->grip >= 0)
                CharaCtrlSetScriptCtrlStatus(obj, cfg->grip);
            if (geoB != 0 && cfg->copyHit != 0) {
                CopyGeometryPointer(geoB, h);
                ret |= 2;
            }
        }
        if (flags & 1) {
            if (cfg->slip >= 0)
                CharaCtrlSetScriptCtrlStatus(obj, cfg->slip);
        }
    }
    return ret;
}

/* Search eight directions below the player, then at player height.
   Keep the closest climbable hit and set its directional hang status. */
static int searchHang8Dir(Vec4 *obj, Vec4 *outDir, void *chara, char *work, int *limObj)
{
    int list[0x20];
    Vec4 limPos;
    Geo best;
    Vec4 dir;
    Vec4 *pos;
    void *grp;
    void *arg;
    int flag;
    int *e;
    int last;
    int *p;
    int n, ov, count;
    float b;

    flag = *limObj;
    if (flag)
        GetGeometryPointerPosition(&limPos, limObj + 4);
    grp = &gcGlobalVar.collisionGroups[OBJ_PLAYER];
    pos = (Vec4 *)((ObjCharacter *)work)->worldPos;
    p = list;
    e = isysGroupForFirst(grp, 0);
    n = 0;
    ov = 0;
    last = 0;
    while (e) {
        last = *e;
        if (CheckCollisionInsideOfObjectBoundary(last, pos, 2.0f)) {
            if (n >= 0x20) {
                ov = 1;
                break;
            }
            *p++ = last;
            n++;
        }
        e = isysGroupForNext(e, 0);
    }
    if (last)
        isysGroupForExit(last, 0);
    count = ov ? -1 : n;
    if (count != 0) {
        arg = count < 0 ? grp : list;
        b = search(pos, -0.5f, flag ? &limPos : 0, count, arg, work, &best, &dir);
        if (!(0.0f < b)) {
            b = search(pos, 0.0f, flag ? &limPos : 0, count, arg, work, &best, &dir);
            if (!(0.0f < b))
                goto fail;
        }
        {
            Vec4 res;
            Vec4 up;
            vu0_unit3(&dir);
            {
                register char *input REGPIN("$3") = work + 0x470;

#ifdef TARGET_PC
                {
                    EeReg o0 = EE_REG(&up);
                    EeReg o1 = EE_REG(input);
                    vu0_load(11, EE_ADDR(o1, 0));
                    vu0_sub(&VF(5), VU0_X, VF(0), vu0_bc(VF(0), 3));
                    vu0_mul(&VF(11), VU0_XYZ, VF(11), vu0_bc(VF(5), 0));
                    vu0_store(EE_ADDR(o0, 0), 11);
                }
#else
                __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                                     "vsubw.x vf5, vf0, vf0w\n"
                                     "vmulx.xyz vf11, vf11, vf5x\n"
                                     "sqc2 vf11, 0(%0)"
                                     : : "r"(&up), "r"(input) : "memory");
#endif
            }
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(&res);
                EeReg o1 = EE_REG(&dir);
                EeReg o2 = EE_REG(&up);
                vu0_load(8, EE_ADDR(o1, 0));
                vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
                vu0_load(11, EE_ADDR(o2, 0));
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
                vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
                vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
                vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
                vu0_store(EE_ADDR(o0, 0), 10);
            }
#else
            __asm__ __volatile__("lqc2 vf8, 0(%1)\n"
                                 "vaddw.xyz vf12, vf0, vf0w\n"
                                 "lqc2 vf11, 0(%2)\n"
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
                                 "sqc2 vf10, 0(%0)"
                                 : : "r"(&res), "r"(&dir), "r"(&up) : "memory");
#endif
            {
                register s128 direction REGPIN("$2") = dir.q;
                outDir->q = direction;
            }
            setStatus(chara, obj, pos, best.hit.f[1], &res);
        }
        return 1;
    }
fail:
    return 0;
}

static void checkSubHandGrip(void *obj, GripWork *w, void *unused, float *dir)
{
    Vec4 hand;
    Vec4 end;
    Vec4 pos;
    Vec4 ofs;
    char geo[0x40];
    char *ch = GetCharacterClass(obj);

    GetCharacterClassMotionInterpNodePosition(hand.f, ch, SkelFocusDef_PLAYER_HAND_SUB_START->node);
    if (w->valid != 0) {
        GetGeometryPointerPosition(pos.f, w->geo);
        if (pos.f[1] - 0.1f < hand.f[1])
            return;
    }
    vu0_scale3(ofs.f, dir, 1.3f);
    vu0_add3(end.f, hand.f, ofs.f);
    if (!SCRGetCollisionCallBack(geo, hand.f, end.f, &gcGlobalVar.collisionGroups[OBJ_PLAYER], hangColJudge, 0))
        return;
    switch (hangSurfaceKind(geo, ch, 1)) {
    case 4:
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->status);
        w->grip |= 1;
        CopyGeometryPointer(w->edge, geo);
        break;
    case 2:
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->status);
        w->grip |= 2;
        CopyGeometryPointer(w->hand, geo);
        break;
    }
}

/* Transform each hang segment and cast a ray between its endpoints.
   The split copy of the first endpoint keeps the second endpoint stores first. */
static int checkHangSegments(void *edge, void *hand, void *obj, char *item, int n)
{
    Vec4 m[4];
    Vec4 a;
    Vec4 b;
    Vec4 v[3];
    char col[0x40];
    ObjCharacter *ch;
    int r = 0;

    ch = GetCharacterClass(obj);
    quatMatrix(m, (Vec4 *)ch->worldQuat, (Vec4 *)ch->worldPos);
    while (n-- != 0) {
        {
            register float x REGPIN("$f2") = ((float *)item)[0];
            v[1].f[0] = x;
        }
        v[1].f[1] = ((float *)item)[1];
        v[1].f[2] = ((float *)item)[2];
        v[1].f[3] = 1.0f;
        {
            EE_LONG lo, hi;
            float a, b, c;
            lo = ((EE_LONG *)&v[1])[0];
            a = ((float *)item)[3];
            b = ((float *)item)[4];
            c = ((float *)item)[5];
            hi = ((EE_LONG *)&v[1])[1];
            v[2].f[0] = a;
            v[2].f[1] = b;
            v[2].f[2] = c;
            v[2].f[3] = 1.0f;
            ASM_BARRIER_VOLATILE("");
            ((EE_LONG *)&v[0])[0] = lo;
            ((EE_LONG *)&v[0])[1] = hi;
        }
        ASM_BARRIER_VOLATILE("");
        v[1] = v[2];
        vu0_apply(&a, m, &v[0]);
        vu0_apply(&b, m, &v[1]);
        if (SCRGetCollisionCallBack(col, a.f, b.f, &gcGlobalVar.collisionGroups[OBJ_PLAYER], hangColJudge, 0)) {
            unsigned int *h = (unsigned int *)(item + 0x18);
            unsigned int v = *h;
            int off = v & 0x3FFFF;
            char *t = off != 0 ? *(char **)((char *)h - off) : 0;
            int *def = (t != 0 && t != (char *)DldSysUndefSymbol)
                ? (int *)(*(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)) : 0;

            if (def != 0) {
                if (IsGeoColStatus(col, 0x8000LL << 31, 0x8000LL << 31))
                    CharaCtrlSetScriptCtrlStatus(obj, def[1]);
            } else {
                int f = hangSurfaceKind(col, ch, 1);

                if (f & 4) {
                    r |= 1;
                    CopyGeometryPointer(edge, col);
                }
                if (f & 2) {
                    r |= 2;
                    CopyGeometryPointer(hand, col);
                }
            }
        }
        item += 0x20;
    }
    return r;
}

/* Check the four limb definitions and try a fall hang if neither grip is active. */
void player_updateAttrStatusAndFindHangPosWithFallDown(void *obj, GripWork *work, int noFall)
{
    Vec4 a;
    Vec4 b;
    char *cc;
    MotionDef *anim;
    ObjLayout *lc;
    int done;
    int i;
    int r;
    HangDef *p;

    work->grip = 0;
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerUpDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerDownDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRightDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLeftDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerFrontDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBackDirectionHang->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRHandSlipEdge->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLHandSlipEdge->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRDirectSlip->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLDirectSlip->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerFDirectSlip->status);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBDirectSlip->status);
    cc = GetCharacterClass(obj);
    if (((ObjCharacter *)cc)->rootDyn == MotRootDyn_EDGEXZ) {
        if (cc[0xA94] == 0)
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRHandSlipEdge->status);
        if (cc[0xA95] == 0)
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLHandSlipEdge->status);
    }
    anim = GetAnimationClass(obj)->motion;
    done = 0;
    if (anim != 0) {
        unsigned int *h = &anim->hangPoints;
        unsigned int v = *h;
        char *res = dldResolve(h, v);
        if (res != 0) {
            work->grip = checkHangSegments(work->edge, work->hand, obj, res, dldCount(h, v));
            r = 0;
            p = B_0018B748;
            i = 4;
            do {
                r = checkHangBoneRay(p++, 0, 0, r, obj);
            } while (--i);
            done = 1;
        }
    }
    if (!done) {
        char *p70 = work->edge;
        register int r2 REGPIN("$2") = 0;
        HangDef *q = B_0018B748;
        char *pB0 = work->hand;
        int k;
        k = 4;
        do {
            r2 = checkHangBoneRay(q, p70, pB0, r2, obj);
            q++;
            k--;
        } while (k);
        work->grip = r2;
    }
    if (work->grip & 1)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->status);
    if (work->grip & 2)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->status);
    if (work->grip == 0 && noFall == 0) {
        int fall;
        int mode;
        int hit;
        ObjCharacter *c2 = GetCharacterClass(obj);
        fall = ControlMode_PLAYER_FALL;
        mode = c2->controlMode;
        hit = 0;
        if (mode == fall || mode == ControlMode_PLAYER_JUMP || mode == ControlMode_PLAYER_RUN_FALL
            || mode == ControlMode_PLAYER_TUMBLE_FALL || mode == ControlMode_PLAYER_HANG_AFTER_FALL)
            hit = searchHang8Dir(&a, &b, obj, c2, (int *)work);
        if (hit)
            checkSubHandGrip(obj, work, &a, b.f);
    }
    lc = GetLayoutClass(obj);
    if (lc->hasParent != 0) {
        char *geo = lc->parentPoint;
        if (work->valid != 0) {
            work->valid = 0;
            DeleteTwoWayLink(work->link);
        }
        work->valid = 1;
        CopyGeometryPointer(work->geo, geo);
        AddTwoWayLinkNext((char *)GetLayoutClass(GetGeometryPointerObject(geo)) + 0x118, work->link);
    }
}

void player_initHangPointWork(GripWork *w)
{
    HangDef defs[4] = {
        { SkelFocusDef_PLAYER_HAND_L_START->node, SkelFocusDef_PLAYER_HAND_L_END->node,
          ScriptCtrlDef_SCRPlayerLHandSlip->status, ScriptCtrlDef_SCRPlayerLHandGrip->status, 1, 1 },
        { SkelFocusDef_PLAYER_HAND_R_START->node, SkelFocusDef_PLAYER_HAND_R_END->node,
          ScriptCtrlDef_SCRPlayerRHandSlip->status, ScriptCtrlDef_SCRPlayerRHandGrip->status, 1, 1 },
        { SkelFocusDef_PLAYER_FOOT_L_START->node, SkelFocusDef_PLAYER_FOOT_L_END->node,
          ScriptCtrlDef_SCRPlayerLFootSlip->status, ScriptCtrlDef_SCRPlayerLFootGrip->status, 0, 0 },
        { SkelFocusDef_PLAYER_FOOT_R_START->node, SkelFocusDef_PLAYER_FOOT_R_END->node,
          ScriptCtrlDef_SCRPlayerRFootSlip->status, ScriptCtrlDef_SCRPlayerRFootGrip->status, 0, 0 },
    };
    int i;

    for (i = 3; i != -1; i--)
        B_0018B748[i] = defs[i];
    w->grip = 0;
    InitTwoWayLink(w->link, w);
    w->valid = 0;
}

void player_resetHangPointWork(GripWork *p)
{
    if (p->valid != 0) {
        p->valid = 0;
        DeleteTwoWayLink(p->link);
    }
}

int checkdist(float *d, void *g)
{
    float p[4] __attribute__((aligned(16)));
    float y;
    GetGeometryPointerPosition(p, g);
    y = -p[1];
    if (y < *d) {
        *d = y;
        return 1;
    }
    return 0;
}

static EE_LONG hangColJudge(void *surface)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG kind;

    if (flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19))
        return 0;
    if (flags != (0xA000ULL << 18)) {
        kind = attribute & 0x7C000000;
        if (kind != 0x30000000 && kind != 0x34000000 && kind != 0x6C000000 && kind != 0x24000000 &&
            kind != 0x04000000 && kind != 0x64000000) {
            EE_LONG r = (attribute & (0xF000ULL << 30)) != (0x8000ULL << 28);
            if (kind != 0x68000000)
                return r;
        }
    }
    return 0;
}

int attrStatusUpdate(void *a, void *b, void *c)
{
    int r = 0;
    HangDef *p = B_0018B748;
    int i = 4;
    do {
        r = checkHangBoneRay(p++, a, b, r, c);
    } while (--i);
    return r;
}
