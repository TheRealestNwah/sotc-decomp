/* Fall-down hang search for the player: collects the collision objects around
 * the character, sweeps eight directions twice (0.5 below the position, then
 * level) for the closest climbable hit, builds the hang orientation from the hit
 * direction and sets the matching direction-hang script status.
 */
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
    {
        int status = def[1];

        /* Keep the orientation pointer live through the status load. */
        __asm__("" : : "r"(res));
        CharaCtrlSetScriptCtrlStatus(chara, status);
    }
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
