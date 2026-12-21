/* Fall-down hang search for the player: collects the collision objects around
 * the character, sweeps eight directions twice (0.5 below the position, then
 * level) for the closest climbable hit, builds the hang orientation from the hit
 * direction and sets the matching direction-hang script status.
 *
 * Parked: 10 diffs, same size. Draft from the dropped N.c (31): setStatus reads
 * res->f[1] into a local before copying the position, which gives the
 * Original's compare-before-copy order (31 -> 24). The distance asm moves the
 * result through $2 itself (qmfc2 + mtc1 into an "=f" output, like the vdist
 * helpers elsewhere; 24 -> 18). Remaining: &end/&start are hoisted in the other
 * order at each sweep's loop setup (listing &end first in the vadd asm fixes the
 * order but swaps &start with isClimb's r, 38) and a few $a0/$v1 choices in
 * the tail. Sending both failure exits to one shared return 0 gives the
 * second sweep's bc1fl with $v0 = 0 in its delay slot (18 -> 17).
 * CharaCtrlSetScriptCtrlStatus takes two arguments (as its other callers pass),
 * so the position stores go through obj itself with no $a2 pin (17 -> 10).
 * -fno-strict-aliasing: worse. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float f[4]; } __attribute__((aligned(8))) V8;
typedef struct { int w[16]; Vec4 hit; } __attribute__((aligned(8))) Geo;

extern char gcGlobalVar[];
extern int *ScriptCtrlDef_SCRPlayerBackDirectionHang;
extern int *ScriptCtrlDef_SCRPlayerFrontDirectionHang;
extern int *ScriptCtrlDef_SCRPlayerRightDirectionHang;
extern int *ScriptCtrlDef_SCRPlayerLeftDirectionHang;
extern int *ScriptCtrlDef_SCRPlayerDownDirectionHang;
extern int *ScriptCtrlDef_SCRPlayerUpDirectionHang;
extern void GetGeometryPointerPosition(Vec4 *, void *);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern int CheckCollisionInsideOfObjectBoundary(int, Vec4 *, float);
extern float iosGetTableSin(short);
extern float iosGetTableCos(short);
extern int ClipCollisionDirectCallBackObjAry(Geo *, Vec4 *, Vec4 *, void *, int, int, int, int, int, int);
extern int ClipCollisionDirectCallBack(Geo *, Vec4 *, Vec4 *, void *, int, int, int, int, int);
extern int charrootdyn_detectCharClimbableWall(void *, void *, int, Vec4 *, float, float, float, float, Vec4 *, void *);
extern long nico_GetGeometryPointerAttr(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);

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

static inline int canHang(Geo *g, Vec4 *pos, char *work)
{
    char buf[0xA0];
    Vec4 copy;
    int ok;

    copy.q = g->hit.q;
    if (charrootdyn_detectCharClimbableWall(buf, g, 1, &copy, 100.0f, *(float *)(work + 0xE34), 0.5f, 0.0f, pos, work + 0xE20))
        ok = 1;
    else
        ok = isClimb(g);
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
        __asm__ __volatile__("lqc2 vf5, 0(%0)
lqc2 vf6, 0(%1)
vadd.xyz vf5, vf5, vf6
sqc2 vf5, 0(%2)" : : "r"(&start), "r"(&d), "r"(&end) : "memory");
        if (count >= 0)
            hit = ClipCollisionDirectCallBackObjAry(&geo, &start, &end, grp, count, 0, 0, 0, 0, 0);
        else
            hit = ClipCollisionDirectCallBack(&geo, &start, &end, grp, 0, 0, 0, 0, 0);
        if (!hit)
            continue;
        __asm__ __volatile__("lqc2 vf5, 0(%1)
lqc2 vf6, 0(%2)
vsub.xyzw vf7, vf5, vf6
vmul.xyz vf7, vf7, vf7
vaddy.x vf7, vf7, vf7y
vaddz.x vf7, vf7, vf7z
qmfc2.ni $2, vf7
mtc1 $2, %0" : "=f"(dist) : "r"(&geo.hit), "r"(&start) : "$2");
        ok = 0;
        if (best < 0.0f || dist < best)
            ok = 1;
        if (!ok)
            continue;
        if (!canHang(&geo, pos, work))
            continue;
        *out = geo;
        best = dist;
        __asm__ __volatile__("lqc2 vf5, 0(%0)
lqc2 vf6, 0(%1)
vsub.xyzw vf7, vf5, vf6
sqc2 vf7, 0(%2)" : : "r"(&geo.hit), "r"(&start), "r"(dir) : "memory");
    }
    return best;
}

static inline void setStatus(void *chara, Vec4 *o, Vec4 *pos, float y, Vec4 *res)
{
    int *def;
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
    CharaCtrlSetScriptCtrlStatus(chara, def[1]);
}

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
        __asm__ __volatile__("lqc2 vf5, 0(%0)
vmul.xyz vf7, vf5, vf5
vmulax.w ACC, vf0, vf7x
vmadday.w ACC, vf0, vf7y
vmaddz.w vf7, vf0, vf7z
vrsqrt Q, vf0w, vf7w
vwaitq
vmulq.xyz vf5, vf5, Q
sqc2 vf5, 0(%0)" : : "r"(&dir) : "memory");
        __asm__ __volatile__("lqc2 vf11, 0(%1)
vsubw.x vf5, vf0, vf0w
vmulx.xyz vf11, vf11, vf5x
sqc2 vf11, 0(%0)" : : "r"(&up), "r"(work + 0x470) : "memory");
        __asm__ __volatile__("lqc2 vf8, 0(%1)
vaddw.xyz vf12, vf0, vf0w
lqc2 vf11, 0(%2)
vmr32.w vf14, vf0
vmr32.w vf15, vf0
vmr32.w vf16, vf0
vopmula.xyz ACC, vf11, vf12
vmadd.xyz vf11, vf0, vf0
vmadd.xyz vf10, vf11, vf12
vmul.xyz vf13, vf11, vf10
vopmula.xyz ACC, vf11, vf10
vmaddw.xyz vf15, vf10, vf11w
vmsubw.xyz vf16, vf10, vf11w
vopmula.xyz ACC, vf13, vf12
vmadd.xyz vf17, vf13, vf12
vopmula.xyz ACC, vf15, vf12
vmadd.xyz vf15, vf0, vf0
vsub.xyz vf14, vf12, vf17
vmove.yz vf17, vf14
vmove.y vf14, vf16
vmove.y vf16, vf15
vmove.y vf15, vf17
vmove.z vf14, vf15
vmove.z vf15, vf16
vmove.z vf16, vf17
vmulax.xyzw ACC, vf14, vf8x
vmadday.xyzw ACC, vf15, vf8y
vmaddaz.xyzw ACC, vf16, vf8z
vmaddw.xyzw vf10, vf0, vf8w
sqc2 vf10, 0(%0)" : : "r"(&res), "r"(&dir), "r"(&up) : "memory");
        outDir->q = dir.q;
        setStatus(chara, obj, pos, best.hit.f[1], &res);
    }
    return 1;
    }
fail:
    return 0;
}
#endif
