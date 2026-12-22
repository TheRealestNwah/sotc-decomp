#include "gamecore/player_hang.h"

typedef HangVector Vec4;
typedef struct { char pad[0x38]; float h; float pad3C; } Probe;
typedef struct { float f[4]; } __attribute__((aligned(8))) V8;
typedef struct { int w[16]; Vec4 hit; } __attribute__((aligned(8))) Geo;
typedef struct { Vec4 a; Vec4 b; } Seg;

extern HangDef B_0018B748[];
extern HangScriptDef *ScriptCtrlDef_SCRPlayerBDirectSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerBackDirectionHang;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerDownDirectionHang;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerEdgeGripSub;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerFDirectSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerFrontDirectionHang;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerHandGripSub;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLDirectSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLFootGrip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLFootSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLHandGrip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLHandSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLHandSlipEdge;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerLeftDirectionHang;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRDirectSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRFootGrip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRFootSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRHandGrip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRHandSlip;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRHandSlipEdge;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerRightDirectionHang;
extern HangScriptDef *ScriptCtrlDef_SCRPlayerUpDirectionHang;
extern char **GetAnimationClass(void *);
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern char gcGlobalVar[];
extern const float RO_0017F670;
extern float iosGetTableCos(short);
extern float iosGetTableSin(short);
extern int *SkelFocusDef_PLAYER_FOOT_L_START, *SkelFocusDef_PLAYER_FOOT_L_END;
extern int *SkelFocusDef_PLAYER_FOOT_R_START, *SkelFocusDef_PLAYER_FOOT_R_END;
extern int *SkelFocusDef_PLAYER_HAND_L_START, *SkelFocusDef_PLAYER_HAND_L_END;
extern int *SkelFocusDef_PLAYER_HAND_R_START, *SkelFocusDef_PLAYER_HAND_R_END;
extern int *SkelFocusDef_PLAYER_HAND_SUB_START;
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
extern int IsGeoColStatus(void *, long, long);
extern int MotRootDyn_EDGEXZ;
extern int SCRGetCollision(void *, Vec4 *, Vec4 *, void *);
extern int SCRGetCollisionCallBack(char *, float *, float *, void *, long (*)(void *), int);
extern int _SCRGetCollisionTwoBoneRay3D(void *, int, int, void *, void *, long (*)(void *), void *);
/* EE passes floats in a separate register sequence. This argument order
   preserves the setup instructions for both the sweep and the wall probe. */
extern int charrootdyn_detectCharClimbableWall(float, float, void *, void *, int, void *, void *, void *, float, float);
extern long nico_GetGeometryPointerAttr(void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void *GetGeometryPointerObject(void *);
extern void AddTwoWayLinkNext(void *, void *);
extern void CharaCtrlResetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CopyGeometryPointer(void *, void *);
extern void DeleteTwoWayLink(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void InitTwoWayLink(void *, void *);
extern void isysGroupForExit(int, int);

static int func_00090408(void *geo, char *obj, int check);
static int func_00090560(HangDef *cfg0, void *geoA, void *geoB, int flags, void *obj);
static int func_000906D8(Vec4 *obj, Vec4 *outDir, void *chara, char *work, int *limObj);
static void func_00090F28(void *obj, GripWork *w, void *unused, float *dir);
static int func_000910B0(void *edge, void *hand, void *obj, char *item, int n);
static long func_00091AB8(void *surface);

static inline int isAttr4(void *geo) { long a = nico_GetGeometryPointerAttr(geo) & 4; return a != 0; }

static inline int isAttr1(void *geo) { return nico_GetGeometryPointerAttr(geo) & 1; }

static inline int notAttr2(void *geo) { long a = nico_GetGeometryPointerAttr(geo) & 2; return a == 0; }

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
    __asm__("" : "+r"(r) : "r"(geo));
    return r;
}

static inline int canHang(Geo *g, Vec4 *pos, char *work)
{
    char buf[0xA0];
    Vec4 copy;
    int ok;

    copy.q = g->hit.q;
    if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, g, 1, &copy,
                                            pos, work + 0xE20, 0.5f, 0.0f))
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
        __asm__ __volatile__("lqc2 vf5, 0(%2)\n"
                             "lqc2 vf6, 0(%1)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0(%0)"
                             : : "r"(&end), "r"(&d), "r"(&start) : "memory");
        if (count >= 0)
            hit = ClipCollisionDirectCallBackObjAry(&geo, &start, &end, grp, count, 0, 0, 0, 0, 0);
        else
            hit = ClipCollisionDirectCallBack(&geo, &start, &end, grp, 0, 0, 0, 0, 0);
        if (!hit)
            continue;
        __asm__ __volatile__("lqc2 vf5, 0(%1)\n"
                             "lqc2 vf6, 0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0"
                             : "=f"(dist) : "r"(&geo.hit), "r"(&start) : "$2");
        /* Keep the hit address in s1 across the climb check. */
        __asm__("" : : "r"(&geo.hit));
        ok = 0;
        if (best < 0.0f || dist < best)
            ok = 1;
        if (!ok)
            continue;
        if (!canHang(&geo, pos, work))
            continue;
        *out = geo;
        best = dist;
        __asm__ __volatile__("lqc2 vf5, 0(%0)\n"
                             "lqc2 vf6, 0(%1)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "sqc2 vf7, 0(%2)"
                             : : "r"(&geo.hit), "r"(&start), "r"(dir) : "memory");
    }
    return best;
}

static inline void setStatus(void *chara, Vec4 *o, Vec4 *pos, float y, Vec4 *res)
{
    HangScriptDef *def;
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
        int status = def->id;

        /* Keep the orientation pointer live through the status load. */
        __asm__("" : : "r"(res));
        CharaCtrlSetScriptCtrlStatus(chara, status);
    }
}

static inline void vecScale(float *out, float *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatMatrix(Vec4 *mm, Vec4 *quat, Vec4 *pos)
{
    register Vec4 *m __asm__("$2") = mm;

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
}

static inline void mulVec(Vec4 *out, Vec4 *m, Vec4 *v)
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

HangScriptDef *tryToCheckCollision6Dir(void *geo, Vec4 *pos, Vec4 *vec, char *work,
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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
        if (charrootdyn_detectCharClimbableWall(100.0f, *(float *)(work + 0xE34), buf, geo, 1, &copy,
                                                vec, work + 0xE20, 0.5f, 0.0f))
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

static int func_00090408(void *geo, char *obj, int check)
{
    char pos[0x10] __attribute__((aligned(16)));
    Probe probe __attribute__((aligned(16)));
    char hit[0x60] __attribute__((aligned(16)));
    int flag = 0;
    int s0, s2, v;

    GetGeometryPointerPosition(pos, geo);
    if (check != 0 &&
        charrootdyn_detectCharClimbableWall(1.3f, 0.55f, &probe, geo, 1, pos,
                                           *(void **)(obj + 0x134), obj + 0xE20, 0.5f, 0.0f) != 0) {
        if (probe.h < 0.55f && IsGeoColStatus(hit, 0x7C000000L, 0x18000000L) == 0 &&
            IsGeoColStatus(hit, 0xFE00L << 38, 0x9E00L << 38) == 0) {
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

/* Reuse flags for the surface classification so ret gets a separate copy. */
static int func_00090560(HangDef *cfg0, void *geoA, void *geoB, int flags, void *obj)
{
    register HangDef *cfg __asm__("$17") = cfg0;
    char pos[0x10] __attribute__((aligned(16)));
    char hit[0x40] __attribute__((aligned(16)));
    char *cc;
    char *h;
    int ret;

    cc = GetCharacterClass(obj);
    h = hit;
    ret = flags;
    if (GetCharacterClassMotionInterpNodePosition(pos, cc, cfg->end) != 0 &&
        _SCRGetCollisionTwoBoneRay3D(h, cfg->start, cfg->end, gcGlobalVar + 0x230, obj, func_00091AB8, 0) != 0) {
        flags = func_00090408(h, cc, cfg->checkWall);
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
static int func_000906D8(Vec4 *obj, Vec4 *outDir, void *chara, char *work, int *limObj)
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
    grp = gcGlobalVar + 0x230;
    pos = *(Vec4 **)(work + 0x134);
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
            __asm__ __volatile__("lqc2 vf5, 0(%0)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0(%0)"
                                 : : "r"(&dir) : "memory");
            {
                register char *input asm("$3") = work + 0x470;

                __asm__ __volatile__("lqc2 vf11, 0(%1)\n"
                                     "vsubw.x vf5, vf0, vf0w\n"
                                     "vmulx.xyz vf11, vf11, vf5x\n"
                                     "sqc2 vf11, 0(%0)"
                                     : : "r"(&up), "r"(input) : "memory");
            }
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
            {
                register s128 direction asm("$2") = dir.q;
                outDir->q = direction;
            }
            setStatus(chara, obj, pos, best.hit.f[1], &res);
        }
        return 1;
    }
fail:
    return 0;
}

static void func_00090F28(void *obj, GripWork *w, void *unused, float *dir)
{
    Vec4 hand;
    Vec4 end;
    Vec4 pos;
    Vec4 ofs;
    char geo[0x40];
    char *ch = GetCharacterClass(obj);

    GetCharacterClassMotionInterpNodePosition(hand.f, ch, SkelFocusDef_PLAYER_HAND_SUB_START[2]);
    if (w->valid != 0) {
        GetGeometryPointerPosition(pos.f, w->geo);
        if (pos.f[1] - 0.1f < hand.f[1])
            return;
    }
    vecScale(ofs.f, dir, 1.3f);
    vecAdd(end.f, hand.f, ofs.f);
    if (!SCRGetCollisionCallBack(geo, hand.f, end.f, gcGlobalVar + 0x230, func_00091AB8, 0))
        return;
    switch (func_00090408(geo, ch, 1)) {
    case 4:
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->id);
        w->grip |= 1;
        CopyGeometryPointer(w->edge, geo);
        break;
    case 2:
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->id);
        w->grip |= 2;
        CopyGeometryPointer(w->hand, geo);
        break;
    }
}

/* Transform each hang segment and cast a ray between its endpoints.
   The split copy of the first endpoint keeps the second endpoint stores first. */
static int func_000910B0(void *edge, void *hand, void *obj, char *item, int n)
{
    Vec4 m[4];
    Vec4 a;
    Vec4 b;
    Vec4 v[3];
    char col[0x40];
    char *ch;
    int r = 0;

    ch = GetCharacterClass(obj);
    quatMatrix(m, *(Vec4 **)(ch + 0x13C), *(Vec4 **)(ch + 0x134));
    while (n-- != 0) {
        {
            register float x asm("$f2") = ((float *)item)[0];
            v[1].f[0] = x;
        }
        v[1].f[1] = ((float *)item)[1];
        v[1].f[2] = ((float *)item)[2];
        v[1].f[3] = 1.0f;
        {
            long lo, hi;
            float a, b, c;
            lo = ((long *)&v[1])[0];
            a = ((float *)item)[3];
            b = ((float *)item)[4];
            c = ((float *)item)[5];
            hi = ((long *)&v[1])[1];
            v[2].f[0] = a;
            v[2].f[1] = b;
            v[2].f[2] = c;
            v[2].f[3] = 1.0f;
            __asm__ __volatile__("");
            ((long *)&v[0])[0] = lo;
            ((long *)&v[0])[1] = hi;
        }
        __asm__ __volatile__("");
        v[1] = v[2];
        mulVec(&a, m, &v[0]);
        mulVec(&b, m, &v[1]);
        if (SCRGetCollisionCallBack(col, a.f, b.f, gcGlobalVar + 0x230, func_00091AB8, 0)) {
            unsigned int *h = (unsigned int *)(item + 0x18);
            unsigned int v = *h;
            int off = v & 0x3FFFF;
            char *t = off != 0 ? *(char **)((char *)h - off) : 0;
            int *def = (t != 0 && t != (char *)DldSysUndefSymbol)
                ? (int *)(*(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)) : 0;

            if (def != 0) {
                if (IsGeoColStatus(col, 0x8000L << 31, 0x8000L << 31))
                    CharaCtrlSetScriptCtrlStatus(obj, def[1]);
            } else {
                int f = func_00090408(col, ch, 1);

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
void player_updateAttrStatusAndFindHangPosWithFallDown(void *obj, char *work, int noFall)
{
    Vec4 a;
    Vec4 b;
    char *cc;
    char *anim;
    char *lc;
    int done;
    int i;
    int r;
    HangDef *p;

    *(int *)(work + 0x60) = 0;
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerUpDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerDownDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRightDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLeftDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerFrontDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBackDirectionHang->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRHandSlipEdge->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLHandSlipEdge->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRDirectSlip->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLDirectSlip->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerFDirectSlip->id);
    CharaCtrlResetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerBDirectSlip->id);
    cc = GetCharacterClass(obj);
    if (*(int *)(cc + 0x438) == MotRootDyn_EDGEXZ) {
        if (cc[0xA94] == 0)
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerRHandSlipEdge->id);
        if (cc[0xA95] == 0)
            CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerLHandSlipEdge->id);
    }
    anim = *GetAnimationClass(obj);
    done = 0;
    if (anim != 0) {
        unsigned int *h = (unsigned int *)(anim + 0x14);
        unsigned int v = *h;
        char *res = dldResolve(h, v);
        if (res != 0) {
            *(int *)(work + 0x60) = func_000910B0(work + 0x70, work + 0xB0, obj, res, dldCount(h, v));
            r = 0;
            p = B_0018B748;
            i = 4;
            do {
                r = func_00090560(p++, 0, 0, r, obj);
            } while (--i);
            done = 1;
        }
    }
    if (!done) {
        char *p70 = work + 0x70;
        register int r2 asm("$2") = 0;
        HangDef *q = B_0018B748;
        char *pB0 = work + 0xB0;
        int k;
        k = 4;
        do {
            r2 = func_00090560(q, p70, pB0, r2, obj);
            q++;
            k--;
        } while (k);
        *(int *)(work + 0x60) = r2;
    }
    if (*(int *)(work + 0x60) & 1)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerEdgeGripSub->id);
    if (*(int *)(work + 0x60) & 2)
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRPlayerHandGripSub->id);
    if (*(int *)(work + 0x60) == 0 && noFall == 0) {
        int fall;
        int mode;
        int hit;
        char *c2 = GetCharacterClass(obj);
        fall = ControlMode_PLAYER_FALL;
        mode = *(int *)(c2 + 0x750);
        hit = 0;
        if (mode == fall || mode == ControlMode_PLAYER_JUMP || mode == ControlMode_PLAYER_RUN_FALL
            || mode == ControlMode_PLAYER_TUMBLE_FALL || mode == ControlMode_PLAYER_HANG_AFTER_FALL)
            hit = func_000906D8(&a, &b, obj, c2, (int *)work);
        if (hit)
            func_00090F28(obj, (GripWork *)work, &a, b.f);
    }
    lc = GetLayoutClass(obj);
    if (*(int *)(lc + 0x124) != 0) {
        char *geo = lc + 0xC0;
        if (*(int *)work != 0) {
            *(int *)work = 0;
            DeleteTwoWayLink(work + 0x50);
        }
        *(int *)work = 1;
        CopyGeometryPointer(work + 0x10, geo);
        AddTwoWayLinkNext(GetLayoutClass(GetGeometryPointerObject(geo)) + 0x118, work + 0x50);
    }
}

void player_initHangPointWork(char *w)
{
    HangDef defs[4] = {
        { SkelFocusDef_PLAYER_HAND_L_START[2], SkelFocusDef_PLAYER_HAND_L_END[2],
          ScriptCtrlDef_SCRPlayerLHandSlip->id, ScriptCtrlDef_SCRPlayerLHandGrip->id, 1, 1 },
        { SkelFocusDef_PLAYER_HAND_R_START[2], SkelFocusDef_PLAYER_HAND_R_END[2],
          ScriptCtrlDef_SCRPlayerRHandSlip->id, ScriptCtrlDef_SCRPlayerRHandGrip->id, 1, 1 },
        { SkelFocusDef_PLAYER_FOOT_L_START[2], SkelFocusDef_PLAYER_FOOT_L_END[2],
          ScriptCtrlDef_SCRPlayerLFootSlip->id, ScriptCtrlDef_SCRPlayerLFootGrip->id, 0, 0 },
        { SkelFocusDef_PLAYER_FOOT_R_START[2], SkelFocusDef_PLAYER_FOOT_R_END[2],
          ScriptCtrlDef_SCRPlayerRFootSlip->id, ScriptCtrlDef_SCRPlayerRFootGrip->id, 0, 0 },
    };
    int i;

    for (i = 3; i != -1; i--)
        B_0018B748[i] = defs[i];
    *(int *)(w + 0x60) = 0;
    InitTwoWayLink(w + 0x50, w);
    *(int *)w = 0;
}

void player_resetHangPointWork(char *p)
{
    if (*(int *)(p + 0x0) != 0) {
        *(int *)(p + 0x0) = 0;
        DeleteTwoWayLink(p + 0x50);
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

static long func_00091AB8(void *surface)
{
    unsigned long attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned long flags = attribute & (0xF800UL << 20);
    unsigned long kind;

    if (flags == (0xC000UL << 18) || flags == (0xA000UL << 19))
        return 0;
    if (flags != (0xA000UL << 18)) {
        kind = attribute & 0x7C000000;
        if (kind != 0x30000000 && kind != 0x34000000 && kind != 0x6C000000 && kind != 0x24000000 &&
            kind != 0x04000000 && kind != 0x64000000) {
            long r = (attribute & (0xF000UL << 30)) != (0x8000UL << 28);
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
        r = func_00090560(p++, a, b, r, c);
    } while (--i);
    return r;
}
