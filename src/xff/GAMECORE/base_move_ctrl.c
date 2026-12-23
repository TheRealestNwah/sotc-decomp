#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Base move work shared by the character move controls: the reachable-position search, wall and curve
 * collision probes, stop/speed helpers and the wall judge callback. Needs -fno-strict-aliasing
 * (config/ee_cflags.json). */
#include "port.h"
#include "object_class.h"
#include "gamecore/base_move_ctrl.h"
#include "vu0.h"

typedef struct Link { int obj; } Link;

typedef struct {
    Vec4 m[4];
    float lim;
} WallJudge;

typedef struct {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
    int x18;
    char pad[0x14];
} MotionPredict;

typedef struct {
    char pad0[0xE];
    unsigned short type;
    char pad10[4];
    float speed;
} LineData;

typedef struct {
    char pad0[0x16];
    short line;
    char pad18[4];
    int idx;
} PathPoint;

extern Vec4 YUnitVector;
extern Vec4 ZDirVector;
extern char ZeroPoint[];
extern struct {
    char pad[0x190];
    float dt;
} gcGlobalVar;
extern const float chkTime2Int;
extern float RO_001813E8;
extern const float RO_001813EC;
extern int *ScriptCtrlDef_SCRSlowDown;
extern int *ScriptCtrlDef_SCRStop;
extern char pathJudgeFunc[];

extern void *memset(void *, int, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern float iosGetSinf(float);
extern float iosGetCosf(float);
extern void iosGetLengthPointToLine(void *, void *, void *, void *);
#ifdef TARGET_PC
#define iosGetLengthPointToLine(a0, a1, a2, a3) \
    ((float (*)(int, int, int, int))iosGetLengthPointToLine)(a0, a1, a2, a3)
#endif
extern void iosApplyRotMatrix(void *, void *, void *);
extern void iosRotMatrixY(void *, float);
extern void StabilizeToYRotQuaternion(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern int CheckCollisionInsideOfObjectBoundary(int, void *, float);
extern void *isysGetThisSubThread(void);
extern Link *isysGroupForFirst(int, int);
extern Link *isysGroupForNext(Link *, int);
extern void isysGroupForExit(int, int);
extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(int);
extern int getPassageWork(int, int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void *getColiGroupByUserPathWork(void *);
extern void *getPathColiGroupByType(int);
extern int getPathColiGroup(int);
extern void *getRealColJudgeFunc(void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, void *);
extern int ClipCollisionDirectCallBackObjAry(void *, void *, void *, int *, int, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackDoubleSide(void *, Vec4 *, Vec4 *, int, int, int, int, int, void *, int);
extern int ClipCollisionFinderWithKeepSlopeLimitCB(void *, void *, void *, void *, float, int, void *, int, void *);
#ifdef TARGET_PC
#define ClipCollisionFinderWithKeepSlopeLimitCB(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, int, float))ClipCollisionFinderWithKeepSlopeLimitCB)(a0, a1, a2, a3, a5, a6, a7, a8, a4)
#endif
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern void *GetCollisionDBPlane(void *);
extern float GetPlaneSlopeDegree(void *);
extern void glColor4f(float, float, float, float);
extern int PredictMotionOrientByScriptCtrl(int PS2_IMPLICIT(, int));
extern void PredictMotionChangeState(MotionPredict *, int, int);
extern void analyzeMotionProperty(int, int, int, int, int, float, float);
extern float calcAngleTime(float angle, float a, float b, float c);
extern float calcMoveAngle(int, float, float, float, float);
extern float calcProgRotRatio(float, float, float, float, float);
extern LineData *getLineDataByAreaIdx(int, short, int);
extern const float RO_001813F0;
static int clearObstaclePoint(char *p);

static int chkAttainWay(char *obj, float *out, float *rot, char *l, float r, float *m, float *dir, s128 *pos,
                        float *end);

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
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
    }
#else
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
                         : : "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
#endif
    vu0_setTrans(out, pos);
}

static inline float rootf(float x)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG((float)(x));
        o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o0.f[0]));
        EE_OUT(x, o0);
    }
#else
    __asm__ __volatile__("sqrt.s %0, %0" : "+f"(x));
#endif
    return x;
}

/* Collects the objects whose boundary touches the ball; -1 when there are more than max. */
static inline int collect(int *objs, int max, int group, void *ball, float radius)
{
    int count = 0;
    int over = 0;
    int obj = 0;
    Link *g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        obj = g->obj;
        if (CheckCollisionInsideOfObjectBoundary(obj, ball, radius) != 0) {
            if (count >= max) {
                over = 1;
                break;
            }
            *objs++ = obj;
            count++;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    return over != 0 ? -1 : count;
}

static const float RO_001813C8[8] = { 0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 135.0f, -135.0f, 180.0f };

/* Finds a position from which the character can reach target: straight ahead (or straight back when there is a judge volume behind), then at the eight turn angles, starting from the one that worked last time. Sets *turned when it had to try the angles. */
int calcAttainPosForAttainRange(BaseMoveWork *w, int *turned, void *out, void *rot, Vec4 *target, int level, int wide)
{
    char *path = *(char **)&w->path;
    char *range = path + 0x3E0;
    char *volume = *(char **)((char *)(((char *)w->state)) + 0x24);
    char *lay = *(char **)&w->layout;
    char *judge = *(char **)&w->obj;
    float half = 0.0f;
    Vec4 inv[4];
    Vec4 m[4];
    Vec4 pos;
    Vec4 dir;
    Vec4 q;
    int i;
    int turn;

    *turned = 0;
    if (*(float *)((char *)range + 0x18) < 2.3561943f)
        half = (*(float *)((char *)range + 0x10) + *(float *)((char *)range + 0x14)) * 0.5f;
    else if (__builtin_fabsf(*(float *)((char *)range + 8)) < 0.1f && __builtin_fabsf(*(float *)((char *)range + 0)) < 0.1f)
        return 0;
    q.q = *(s128 *)*(char **)((char *)lay + 0x13C);
    if (level != 0)
        StabilizeToYRotQuaternion(&q);
    if ((__builtin_fabsf(*(float *)((char *)range + 0)) < 0.1f && *(int *)((char *)path + 0x40) == -1) || *(int *)((char *)path + 0xA8) != 0) {
        quatToMatrix(m, &q, *(char **)((char *)lay + 0x134));
        vu0_invert((float *)inv, (float *)m);
        vu0_apply((float *)&pos, (float *)inv, (float *)target);
        if (*(int *)((char *)path + 0xA8) == 0) {
            if (pos.v.z < 0.0f && volume != 0) {
                char work[0x60] __attribute__((aligned(16)));

                vu0_scale3(&dir, &pos, -1.0f);
                dir.v.y = 0.0f;
                dir.v.w = 1.0f;
                vu0_normalize3(&dir, &dir);
                if (chkAttainWay(path, out, rot, lay, half, (float *)m, (float *)&dir, (s128 *)&pos, (float *)target) != 0 &&
                    CheckPositionInsideOfJudgeVolumeObject(work, judge, volume, out) != 0)
                    return 1;
            }
            dir.q = pos.q;
        } else {
            iosApplyRotMatrix(&dir, inv, path + 0xB0);
        }
        *(int *)&dir.v.y = 0;
        dir.v.w = 1.0f;
        vu0_normalize3(&dir, &dir);
        if (chkAttainWay(path, out, rot, lay, half, (float *)m, (float *)&dir, (s128 *)&pos, (float *)target) != 0)
            return 1;
        if (*(int *)((char *)path + 0xA8) != 0)
            return 1;
        if (wide == 0)
            return 1;
    }
    *turned = 1;
    quatToMatrix(m, &q, path + 0x50);
    vu0_invert((float *)inv, (float *)m);
    vu0_apply((float *)&pos, (float *)inv, (float *)target);
    dir.q = pos.q;
    *(int *)&dir.v.y = 0;
    dir.v.w = 1.0f;
    vu0_normalize3(&dir, &dir);
    turn = *(int *)((char *)path + 0x40);
    if (turn < 0)
        turn = 0;
    for (i = 0; i < 8; i++) {
        Vec4 work[4];
        Vec4 d2;

        iosRotMatrixY(work, RO_001813C8[turn] * 0.017453293f);
        vu0_apply((float *)&d2, (float *)work, (float *)&dir);
        if (chkAttainWay(path, out, rot, lay, half, (float *)m, (float *)&d2, (s128 *)&pos, (float *)target) != 0) {
            *(int *)((char *)path + 0x40) = turn;
            return 1;
        }
        turn++;
        turn &= 7;
    }
    return 0;
}

void calcAttainRangeData(char *out, char *in, int flag)
{
    *(long long *)(out + 0x0) = *(long long *)(in + 0x0);
    *(long long *)(out + 0x8) = *(long long *)(in + 0x8);
    *(long long *)(out + 0x10) = *(long long *)(in + 0x10);
    *(long long *)(out + 0x18) = *(long long *)(in + 0x18);
    if (((union { long long l; float f; } *)(out + 0x18))->f < 2.3561943f) {
        struct { float q[4]; float p[4]; float d[4]; } L;
        float dist;
        float half;
        float one = 1.0f;
        register float lo REGPIN("$f3") = *(float *)(out + 0x10);
        float hi = *(float *)(out + 0x14);

        ((int *)L.p)[0] = 0;
        ((int *)L.p)[1] = 0;
        L.p[3] = one;
        L.p[2] = (lo + hi) * 0.5f;
        half = (hi - lo) * 0.5f;
        L.d[0] = -iosGetSinf(*(float *)(out + 0x18));
        ((int *)L.d)[1] = 0;
        L.d[2] = iosGetCosf(*(float *)(out + 0x18));
        L.d[3] = one;
        iosGetLengthPointToLine(L.q, ZeroPoint, L.d, L.p);
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(L.q);
            EeReg o2 = EE_REG(L.p);
            EeReg r2 = {{0}};
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_load(6, EE_ADDR(o2, 0x0));
            vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(dist, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vsqrt Q, vf7w\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(dist) : "r"(L.q), "r"(L.p) : "$2", "memory");
#endif
        if (dist < half)
            half = dist;
        *(float *)(out + 0x14) = half;
        *(float *)(out + 0x18) = 3.14159274f;
        *(int *)(out + 0x10) = 0;
    }
    {
        float s;
        float a = *(float *)(out + 0x14);
        float b;
        if (flag != 0) {
            s = 0.7f;
            b = *(float *)(out + 0x10);
        } else {
            s = 0.7999999523162842f;
            b = *(float *)(out + 0x10);
        }
        *(float *)(out + 0x10) = b * s;
        *(float *)(out + 0x14) = a * s;
        ASM_BARRIER_VOLATILE("" : : : "memory");
    }
    *(int *)(out + 0x0) = 0;
    *(int *)(out + 0x8) = 0;
}

/* Static wall check for calcAttainPosForAttainRange: offsets the position back along dir by the body
 * radius, moves it into the layout's space and tests the way there with the slope-limited finder and
 * the user-path and path-type collision groups. */
static int chkAttainWay(char *obj, float *out, float *rot, char *l, float r, float *m, float *dir, s128 *pos,
                        float *end)
{
    Vec4 ax;
    Vec4 p;
    Vec4 q;
    Vec4 a;
    Vec4 b;
    char hit[0x50];
    char hit2[0x30];
    Vec4 e;
    Vec4 lm[4];
    WallJudge j;
    ObjCharacter *cls;
    float *o = (float *)(obj + 0x3E0);

    p.q = *pos;
    GetQuaternionByAxisDirZY(&q, dir, &YUnitVector);
    vu0_axisX(&ax, &q);
    vu0_scale3(&a, dir, -(o[2] + r));
    vu0_scale3(&b, &ax, -o[0]);
    vu0_add3(&p, &p, &a);
    vu0_add3(&p, &p, &b);
    vu0_apply(out, m, &p);
    iosApplyRotMatrix(rot, m, dir);
    cls = GetCharacterClass(isysGetThisSubThread());
    j.lim = *(float *)((char *)cls + 0x400) * 57.29578f;
    quatToMatrix(lm, *(void **)(l + 0x13C), *(void **)(l + 0x134));
    vu0_invert(j.m, lm);
    vu0_apply(&p, j.m, out);
    e.q = p.q;
    e.f[1] = 0.0f;
    vu0_apply(&e, lm, &e);
    if (ClipCollisionFinderWithKeepSlopeLimitCB(hit2, *(void **)(l + 0x134), &e, cls->finder,
                                                *(float *)((char *)cls + 0x3E4) + cls->sphere[2] + 1.0f, 0,
                                                moveCtrlWallJudgeFunc, 0, &j) ||
        ClipCollisionDirectCallBack(hit, *(void **)(l + 0x134), &e, getColiGroupByUserPathWork(obj), 0, 0, 0,
                                    moveCtrlWallJudgeFunc, &j) ||
        ClipCollisionDirect(hit, *(void **)(l + 0x134), &e, getPathColiGroupByType(*(int *)(obj + 0x3C50))) ||
        ClipCollisionDirect(hit, &e, end, getPathColiGroupByType(*(int *)(obj + 0x3C50))))
        return 0;
    return 1;
}

/* Matched (176 words). Curve collision probe: builds the layout's forward axis A from its quaternion (+0x13C, VU0 block), the side vector B = normalise(A x YUnitVector) * f12, scales A by the owner's +0x3E4 reach, forms four ray start points (position + A, position, position + A, position) and four end points (start + B, start + B, start - B, start - B) in one frame struct, casts the four rays (ClipCollisionDirectCallBack with the layout group and getRealColJudgeFunc, w = 1.0 in both endpoints) and returns 1 when all four hit, 3 when the first two hit, 2 when the last two hit, else 0.
   What the match needs: the loop declares its two array bases and the 1.0 inside the body and adds the w offset to the index first (woff), so the store addresses and the call-argument addresses are separate single-use sums and gcc leaves them unreduced; the hit-flag pointer is a copy (s2 = h0) made after i = 0, which puts it in $s2 ahead of i and o; the duplicate "r"(q) operand on the SUB asm gives &L.B the higher local priority ($s0); the empty asm after the +0x3E4 load and the destination-first asm operands are from the park. */
int chkCurveCollision(BaseMoveWork *o, float f12)
{
    struct {
        Vec4 A;
        Vec4 B;
        Vec4 p[8];
        int hitf[4];
        char hit[0x50];
    } L __attribute__((aligned(16)));
    int *s2;
    int *h0;
    int i;
    int bits;
    void *g;
    float k;

    vu0_axisZ(&L.A, *(char **)(*(char **)&o->layout + 0x13C));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.A);
        EeReg o1 = EE_REG(&YUnitVector);
        EeReg o2 = EE_REG(&L.B);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(7), VF(6), VF(5));
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7));
        vu0_store(EE_ADDR(o2, 0x0), 7);
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o2, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(&L.A), "r"(&YUnitVector), "r"(&L.B)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(f12));
        o0 = o1;
        EE_OUT(bits, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f12));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.B);
        EeReg o1 = EE_REG(bits);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(&L.B), "r"(bits)
                         : "memory");
#endif
    k = *(float *)(((char *)o->chr) + 0x3E4);
    ASM_BARRIER_VOLATILE("");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(k));
        o0 = o1;
        EE_OUT(bits, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(k));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.A);
        EeReg o1 = EE_REG(bits);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(&L.A), "r"(bits)
                         : "memory");
#endif
    h0 = L.hitf;
    memset(h0, 0, 0x10);
#ifdef TARGET_PC
#define SUB(d, p0, q) { EeReg o0 = EE_REG(d); \
        EeReg o1 = EE_REG(p0); \
        EeReg o2 = EE_REG(q); \
        vu0_load(5, EE_ADDR(o1, 0x0)); \
        vu0_load(6, EE_ADDR(o2, 0x0)); \
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store(EE_ADDR(o0, 0x0), 5); }
#else
#define SUB(d, p0, q) __asm__ __volatile__("lqc2 vf5, 0x0(%1)\nlqc2 vf6, 0x0(%2)\nvsub.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%0)\n" : : "r"(d), "r"(p0), "r"(q), "r"(q) : "memory")
#endif
    vu0_add3(&L.p[0], *(char **)(*(char **)&o->layout + 0x134), &L.A);
    L.p[1].q = **(s128 **)(*(char **)&o->layout + 0x134);
    vu0_add3(&L.p[2], *(char **)(*(char **)&o->layout + 0x134), &L.A);
    L.p[3].q = **(s128 **)(*(char **)&o->layout + 0x134);
    vu0_add3(&L.p[4], &L.p[0], &L.B);
    vu0_add3(&L.p[5], &L.p[1], &L.B);
    SUB(&L.p[6], &L.p[2], &L.B);
    SUB(&L.p[7], &L.p[3], &L.B);
    i = 0;
    s2 = h0;
    do {
        float w = 1.0f;
        char *P = (char *)&L.p[0];
        char *Q = (char *)&L.p[4];
        int off = i * 16;
        int woff = off + 0xC;
        i++;
        *(float *)(P + woff) = w;
        *(float *)(Q + woff) = w;
        g = getColiGroupByUserPathWork(*(char **)&o->path);
        if (ClipCollisionDirectCallBack(L.hit, P + off, Q + off, g, 0, 0, 0, getRealColJudgeFunc(*(char **)&o->path), 0) != 0)
            *s2 = 1;
        s2++;
    } while (i < 4);
    if (L.hitf[0] != 0) {
        if (L.hitf[1] != 0 && L.hitf[2] != 0 && L.hitf[3] != 0)
            return 1;
        if (L.hitf[0] != 0 && L.hitf[1] != 0)
            return 3;
    }
    if (L.hitf[2] != 0 && L.hitf[3] != 0)
        return 2;
    return 0;
}

/* Casts three rays ahead of the character (centre and both sides, width apart) and reports which hit a wall steeper than the climbable slope: 0 none, 1 all three or only the centre, 2 the last side, 3 the first. With width 0 only the first ray counts. */
int chkEstimatCollisionCore(BaseMoveWork *w, int check, void *target, float range, float angle, float width)
{
    Vec4 dir;
    Vec4 side;
    Vec4 from[3];
    Vec4 to[3];
    Vec4 step;
    int hit[3];
    char geom[0x50] __attribute__((aligned(16)));
    int objs[32];
    Vec4 ball;
    float len = range + *(float *)((char *)(((char *)w->chr)) + 0x3E4);
    float limit;
    float slope;
    float half;
    float radius;
    int count;
    int i;

    if (check != 0 && !(len <= vu0_dist3(target, *(char **)((char *)(*(char **)&w->layout) + 0x134))))
        goto none;
    vu0_axisZ(&dir, *(char **)((char *)(*(char **)&w->layout) + 0x13C));
    vu0_cross(&side, &dir, &YUnitVector);
    vu0_normalize3(&side, &side);
    vu0_scale3(&side, &side, width);
    memset(hit, 0, 0xC);
    limit = iosGetCosf(angle);
    slope = *(float *)((char *)(((char *)w->chr)) + 0x400) * 57.295780f;
    vu0_scale3(&step, &dir, len);
    from[0].q = *(s128 *)*(char **)((char *)(*(char **)&w->layout) + 0x134);
    from[1].q = *(s128 *)*(char **)((char *)(*(char **)&w->layout) + 0x134);
    from[2].q = *(s128 *)*(char **)((char *)(*(char **)&w->layout) + 0x134);
    vu0_add3(&from[0], &from[0], &side);
    vu0_sub3(&from[2], &from[2], &side);
    vu0_add3(&to[0], &from[0], &step);
    vu0_add3(&to[1], &from[1], &step);
    vu0_add3(&to[2], &from[2], &step);
    half = len * 0.5f;
    radius = rootf(width * width + half * half);
    vu0_scale3(&ball, &dir, len * 0.5f);
    vu0_add3(&ball, &ball, *(char **)((char *)(*(char **)&w->layout) + 0x134));
    ball.v.w = 1.0f;
    count = collect(objs, 32, getColiGroupByUserPathWork(*(char **)&w->path), &ball, radius * 1.05f);
    for (i = 0; i < 3; i++) {
        int r = 0;
        if (count > 0)
            r = ClipCollisionDirectCallBackObjAry(geom, &from[i], &to[i], objs, count, 0, 0, 0, getRealColJudgeFunc(*(char **)&w->path), 0);
        else if (count < 0)
            r = ClipCollisionDirectCallBack(geom, &from[i], &to[i], getColiGroupByUserPathWork(*(char **)&w->path), 0, 0, 0, getRealColJudgeFunc(*(char **)&w->path), 0);
        if (r != 0) {
            Vec4 n;
            Vec4 *plane = GetGeometryPointerSurfacePlane(geom);

            n.q = plane->q;
            *(int *)&n.v.y = 0;
            vu0_normalize3(&n, &n);
            if (slope <= __builtin_fabsf(GetPlaneSlopeDegree(plane))) {
                if (-limit > vu0_dot3(&n, &dir)) {
                    glColor4f(0.0f, 0.0f, 1.0f, 1.0f);
                    hit[i] = 1;
                }
            }
        }
    }
    if (width == 0.0f)
        return hit[0];
    if (hit[0] != 0 && hit[1] != 0 && hit[2] != 0)
        return 1;
    if (hit[0] != 0)
        return 3;
    if (hit[2] != 0)
        return 2;
    if (hit[1] != 0)
        return 1;
none:
    return 0;
}

void _setExecBaseMoveWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 4)) = arg1;
}
void _setStopCtrlModeBaseMoveWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x20)) = arg1;
}
int _getStopCtrlModeBaseMoveWork(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x20));
}
void _setBackVolumeBaseMoveWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x24)) = arg1;
}
void _setSlideVolumeBaseMoveWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x28)) = arg1;
}
int _resetBaseMoveWork(int a, char *p)
{
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x24) = 0;
    return clearObstaclePoint(p);
}
int _sendStopKeyMoveWork(void *o, int *w, int slow)
{
    ObjCharacter *c = GetCharacterClass(o);

    if (w[1] != 0)
        return 0;
    if (c->controlMode == w[8])
        return 1;
    if (slow != 0)
        CharaCtrlSetScriptCtrlStatus(o, ScriptCtrlDef_SCRSlowDown[1]);
    else
        CharaCtrlSetScriptCtrlStatus(o, ScriptCtrlDef_SCRStop[1]);
    return 0;
}
int _compPassagePos(char **p)
{
    char *q = p[3];
    if (q == 0)
        goto no;
    if (memcmp(p[0] + 0x10, q, 12) != 0)
        return 1;
no:
    return 0;
}
int _getExecBaseMoveWork(void *arg0)
{
    return (*(int *)((char *)(arg0) + 4));
}
void _setAttainFlagBaseMoveWork(int *arg0, int arg1)
{
    *arg0 = arg1;
}

void _initBaseMoveTmpWork(int obj, BaseMoveWork *w, int *state, int path)
{
    MoveInfo *move;
    Character *chr;

    w->obj = obj;
    w->state = state;
    w->path = path;
    w->passage0 = getPassageWork(path, 0);
    w->passage1 = getPassageWork(path, 1);
    w->chr = (Character *)GetCharacterClass((void *)obj);
    w->layout = GetLayoutClass(obj);
    chr = w->chr;
    move = &chr->move;
    w->move = move;
    w->xA4 = move->param->angle * 0.0174532924f;
    w->xA8 = chr->x72C * 0.0174532924f;
    w->xAC = move->x1C;
    w->xB0 = 1.0f / (chr->x374 * move->x1C * chr->x524);
    w->xB4 = chr->x574;
    w->xB8 = chr->x570;
    w->dt = gcGlobalVar.dt;
    if (w->dt > chkTime2Int)
        w->dt = chkTime2Int;
    *state = 0;
}

int analyzeMotionPropertyFromKey2(char *obj, int a1, int a2, int a3, int t0)
{
    int new_var;
    MotionPredict p;
    int r = PredictMotionOrientByScriptCtrl(*(int *)(obj + 8) PS2_IMPLICIT(, a1));
    register int v REGPIN("$6") = r; /* the Original copies the result into $a2 before the branch */

    ASM_BARRIER_VOLATILE("" : : "r"(v));
    do {
        if (r != 0) {
            p.x0 = 0;
            p.x4 = 0;
            p.x14 = 0;
            p.x18 = 0;
            PredictMotionChangeState(&p, *(int *)(obj + 8), v);
            if (p.x14 != 0) {
                new_var = t0;
                analyzeMotionProperty(*(int *)(obj + 8), p.x14, a2, a3, new_var, *(float *)(obj + 0xB0), 0.0f);
                return p.x14;
            }
        }
    } while (0);
    return 0;
}

void estimateAttainPos2(char *attain, float *out, float time)
{
    void *target = *(void **)(*(char **)(attain + 4) + 0x94);

    if (target != 0) {
        ObjCharacter *chara = GetCharacterClass(target);
        vu0_scale3(out, chara->vel, time);
        vu0_add4(out, out, chara->worldPos);
    } else {
        *(s128 *)out = **(s128 **)(attain + 0xC);
    }
    out[3] = 1.0f;
}

float calcTurnTime2(BaseMoveWork *obj, float angle)
{
    return calcAngleTime(angle, obj->xA8, obj->xA4,
                         *(float *)(*((char **)obj->move) + 0x78));
}

float calcMoveTurnAngle2(BaseMoveWork *p, float a)
{
    return calcMoveAngle(0, a, p->xA8, *(float *)(*((char **)p->move) + 0x78), RO_001813E8);
}

float calcProgRotRatioForMove2(BaseMoveWork *obj, float t)
{
    return calcProgRotRatio(t, obj->xA4, gcGlobalVar.dt, obj->xA8, obj->move->param->ratio);
}

float adjustCurveAngleForCollision(void *actor, float angle, float threshold, float distance)
{
    if (threshold < __builtin_fabsf(angle)) {
        int status = chkCurveCollision(actor, distance);
        if (status != 2) {
            if (status == 3 && angle < 0.0f)
                angle += 6.28318500518798828125f;
        } else {
            if (0.0f < angle)
                angle += -6.28318500518798828125f;
        }
    }
    return angle;
}

float calcDownSpeedRatio(float height, float gravity, float time)
{
    float ratio;

    height -= 0.005f;
    if (height > 0.0f) {
        ratio = height / (-gravity * time);
        if (ratio >= 1.0f) {
            ratio = 1.0f;
        } else {
            ratio *= 0.9f;
        }
    } else {
        ratio = 0.0f;
    }
    return ratio;
}

/* Probes a fan of eight directions (angles from RO_001813C8 in degrees, rotated about Y from
   ZDirVector) of length radius around center against the path collision, keeps the hit nearest
   center (true distance via vsqrt) and stores it pulled back by 0.1 along the probe; returns
   whether any hit was found. RO_001813EC (0x7FFFFFFF) is this function's own read-only start
   value; declaring it const lets its load move above the out copy like the Original. */
int getHitPosWayCollision(int path, Vec4 *out, Vec4 *center, float radius)
{
    Vec4 rot[4] __attribute__((aligned(16)));
    struct { char pad[0x40]; Vec4 pos; } hit __attribute__((aligned(16)));
    Vec4 dir __attribute__((aligned(16)));
    Vec4 end __attribute__((aligned(16)));
    float best;
    int i;

    out->q = center->q;
    best = RO_001813EC;
    for (i = 0; i < 8; i++) {
        float d;

        iosRotMatrixY(rot, RO_001813C8[i] * 0.017453292519943295f);
        vu0_apply(&dir, rot, &ZDirVector);
        vu0_scale3(&end, &dir, radius);
        vu0_add3(&end, &end, center);
        if (ClipCollisionDirectCallBackDoubleSide(&hit, center, &end, getPathColiGroup(path), 2, 0, 0, 0, pathJudgeFunc, 0) != 0) {
            d = vu0_dist3(center, &hit.pos);
            if (d < best) {
                best = d;
                vu0_scale3(&dir, &dir, 0.099999995f);
                vu0_add3(out, &hit.pos, &dir);
            }
        }
    }
    return best != RO_001813EC;
}

int moveCtrlClipCollisionDirect(void *a, void *b, void *c, char *w, char *l)
{
    WallJudge p;
    float m[4][4] __attribute__((aligned(16)));
    char clip[0x50] __attribute__((aligned(16)));

    p.lim = *(float *)(w + 0x400) * 57.29578f;
    {
        float *mp = m[0];
        ASM_COPY(mp, mp);
        quatToMatrix(mp, *(float **)(l + 0x13C), *(float **)(l + 0x134));
    }
    vu0_invert(p.m, m[0]);
    return ClipCollisionDirectCallBack(clip, a, b, c, 0, 0, 0, moveCtrlWallJudgeFunc, &p);
}

void _initMovePathWork(PathWork *pw, MovePathWork *mw, float speed)
{
    int area = pw->area;
    LineData *ld;
    float s;

    mw->s.speed = speed;
    mw->s.startLine = 0;
    mw->s.endLine = 0;
    if (pw->start != 0) {
        ld = getLineDataByAreaIdx(area, ((PathPoint *)pw->start)->line, ((PathPoint *)pw->start)->idx);
        if (ld != 0 && ld->type > 0x80) {
            mw->s.startLine = 1;
            mw->s.speed = ld->speed;
            if (mw->s.speed < 1.0f)
                mw->s.speed = 1.0f;
        }
    }
    if (pw->end != 0) {
        ld = getLineDataByAreaIdx(area, ((PathPoint *)pw->end)->line, ((PathPoint *)pw->end)->idx);
        if (ld != 0 && ld->type > 0x80) {
            s = ld->speed;
            mw->s.endLine = 1;
            if (s < 1.0f)
                s = 1.0f;
            if (s < mw->s.speed)
                mw->s.speed = s;
        }
    }
}

int moveCtrlWallJudgeFunc(void *col, char *w)
{
    float plane[4];

    iosApplyRotMatrix(plane, w, GetCollisionDBPlane(col));
    if (__builtin_fabsf(GetPlaneSlopeDegree(plane)) <= *(float *)(w + 0x40))
        return 0;
    return 1;
}

/* Resets the obstacle point to "none"; the callers pass its result on, though nothing is returned. */
static int clearObstaclePoint(char *p)
{
    float *v = (float *)p;

    v[4] = RO_001813F0;
    v[5] = RO_001813F0;
    v[6] = RO_001813F0;
    v[7] = 1.0f;
}
