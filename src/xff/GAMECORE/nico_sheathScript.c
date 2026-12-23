#include "port.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) F4;
typedef struct { int pad[2]; int x8; } SkelDef;

extern char gcGlobalVar[];
extern SkelDef *SkelFocusDef_PLAYER_SHEATH;
extern SkelDef *SkelFocusDef_PLAYER_SHEATH3;
extern SkelDef *SkelFocusDef_PLAYER_SUNE_L;
extern void *isysGetThisSubThread(void);
extern char *GetLayoutClass(void *);
extern void *GetLayoutParentObj(char *);
extern char **GetAnimationClass(void *);
extern char *GetCharacterClass(void *);
extern void UpdateLayoutClassParentGeometry(char *, int, int);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern int nico_GetPlayerCharacterRidingHorseObject(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, void *, int, int);
extern void iosApplyRotMatrix(void *, void *, void *);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, int, int, int, int, int);
extern void GetQuaternionByAxisDirZX(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void GetEulerXYZFromQuaternion(void *, void *);
extern float adjustAngleForLimit(float, float);
extern void GetQuaternionByEulerXYZ(void *, float, float, float);
extern float iosGetACosfExact(float);
extern float adjustAnglePI(float);
extern void SetQuaternionByAxisRotateV(void *, short, void *);
extern int GetLimitationQuaternion(void *, void *, float);
extern void FlushCollisionWork(void *);
extern void scrRun(void);

static const F4 RO_0017F900 = { 0.0f, 0.0f, -1.0f, 1.0f };

static inline void normalize3(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(v) : "memory");
}

static inline void normalize4(void *v)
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
                         : : "r"(v), "r"(v) : "memory");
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
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void quatDirZ(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline float vdist(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
    return r;
}

static inline void quatToMatrix(void *out, void *pos, void *quat)
{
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
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline float globalFloat(int o)
{
    char *g = gcGlobalVar;

    return *(float *)(g + o);
}

static inline float maxF(float a, float b)
{
    if (!(b <= a))
        a = b;
    return a;
}

/* The point 0.6 along the sheath from its top */
static inline void sheathTip(float *out, float *quat, float *pos)
{
    Vec4 dir;

    quatDirZ(dir, quat);
    vu0_scale3(dir, dir, 0.6f);
    vu0_sub4(out, pos, dir);
}

static inline void blendQuat(float *out, float *a, float *b, float t)
{
    Vec4 q;
    union {
        float f;
        int i;
    } d;

    *(s128 *)q = *(s128 *)b;
    d.f = vu0_dot4(a, q);
    if (d.i < 0)
        vu0_scale4(q, q, -1.0f);
    vu0_lerp4(out, a, q, t);
}

#define POS (*(float **)(lay + 0x134))
#define QUAT (*(float **)(lay + 0x13C))
#define CP(d, s) (*(s128 *)(d) = *(s128 *)(s))

/*
 * The sheath swings like a pendulum while bit 3 of the animation's flags at 0x68
 * is set (kept clear of the player or the horse), otherwise it blends back to its
 * motion node.
 */
void nico_sheathScript(void)
{
    Vec4 prev;
    Vec4 vel;
    Vec4 prevQuat;
    void *obj = isysGetThisSubThread();
    char *lay = GetLayoutClass(obj);
    float blend = 0.0f;
    int held = 0;

    sheathTip(prev, QUAT, POS);
    prev[3] = 1.0f;
    CP(prevQuat, QUAT);
    vu0_clear(vel);
    for (;;) {
        Vec4 tgt;
        char *chr;
        int hit = 0;
        void *parent = GetLayoutParentObj(GetLayoutClass(obj));
        char **anim = GetAnimationClass(parent);
        char *a;

        chr = GetCharacterClass(parent);
        UpdateLayoutClassParentGeometry(lay, 0, 0);
        UpdateLayoutClassPastSimpleGeometry(lay);
        a = *anim;
        if (a != 0 && ((*(unsigned int *)(a + 0x68) >> 3) & 1)) {
            Vec4 inv[4];
            Vec4 mtx[4];
            Vec4 loc;
            Vec4 hitGeo[5];
            Vec4 pull;
            Vec4 fall;
            Vec4 step;
            F4 dir;
            Vec4 motPos;
            Vec4 motQuat;
            Vec4 unused;
            Vec4 drag;
            Vec4 way;
            Vec4 tip;
            Vec4 end;
            Vec4 side;
            float ang;

            held = nico_GetPlayerCharacterRidingHorseObject(parent);
            quatToMatrix(mtx, POS, QUAT);
            ASM_BARRIER("" : : "r"(held), "r"(held)); /* ranks held first for a saved register */
            matInverse(inv[0], mtx[0]);
            vu0_apply(loc, inv, prev);
            dir = RO_0017F900;
            if (held != 0) {
                GetMotionNodeQuaternionPos(motQuat, motPos, parent, SkelFocusDef_PLAYER_SHEATH3->x8, 1);
                quatDirZ(&dir, motQuat);
                vu0_add4(unused, &dir, POS);
                iosApplyRotMatrix(&dir, inv, &dir);
            }
            vu0_scale3(pull, loc, -1.0f);
            vu0_scale3(pull, pull, 1.96f);
            vu0_scale3(fall, &dir, 1.96f);
            vu0_add3(step, pull, fall);
            iosApplyRotMatrix(step, mtx, step);
            vu0_scale3(drag, vel, 0.85f);
            vu0_add3(step, step, drag);
            vu0_scale3(step, step, globalFloat(0x190));
            vu0_add3(tgt, step, prev);
            vu0_sub4(way, tgt, POS);
            normalize3(way);
            vu0_scale3(tip, way, 0.6f);
            vu0_add3(tip, tip, POS);
            tip[3] = 1.0f;
            /* The doubled braces let gcc reuse the block's stack slots */
            if (held == 0) {{
                Vec4 up;
                Vec4 rope;
                Vec4 legPos;
                Vec4 legQuat;
                Vec4 body[4];
                Vec4 bodyInv[4];
                Vec4 locTgt;
                char *db;
                char *pl;

                vu0_axisY(side, *(float **)(GetLayoutClass(parent) + 0x13C));
                vu0_scale3(end, side, 0.6f);
                vu0_add4(end, end, tip);
                end[3] = 1.0f;
                db = chr + 0xE20;
                if (ClipCollisionFinder(hitGeo, end, tip, db)) {
                    vu0_axisY(up, *(float **)(GetLayoutClass(obj) + 0x13C));
                    vu0_scale3(up, up, -vdist(tip, hitGeo[4]));
                    vu0_add3(tgt, tgt, up);
                    hit = 1;
                    vu0_sub4(way, tgt, POS);
                    normalize3(way);
                    vu0_scale3(end, way, 0.6f);
                    vu0_add3(end, end, POS);
                    end[3] = 1.0f;
                    if (ClipCollisionFinder(hitGeo, end, tip, db))
                        CP(tgt, hitGeo[4]);
                } else if (ClipCollisionFinder(hitGeo, POS, prev, db)) {
                    hit = 1;
                    CP(tgt, prev);
                }
                vu0_sub4(rope, tgt, POS);
                normalize3(rope);
                vu0_scale3(rope, rope, 0.4f);
                vu0_add3(tgt, rope, POS);
                ASM_BARRIER("" : : "r"(tgt)); /* keeps one saved copy of the address */
                tgt[3] = 1.0f;
                pl = GetLayoutClass(parent);
                GetMotionNodeQuaternionPos(legQuat, legPos, parent, SkelFocusDef_PLAYER_SUNE_L->x8, 1);
                quatToMatrix(body, *(float **)(pl + 0x134), *(float **)(pl + 0x13C));
                matInverse(bodyInv[0], body[0]);
                vu0_apply(legPos, bodyInv, legPos);
                vu0_apply(locTgt, bodyInv, tgt);
                legPos[0] -= 0.05f;
                if (legPos[0] < locTgt[0]) {
                    locTgt[0] = legPos[0];
                    vu0_apply(tgt, body, locTgt);
                }
            }} else {{
                Vec4 hitObj[5];
                Vec4 from;
                Vec4 right;

                vu0_axisX(right, *(float **)(GetLayoutClass(parent) + 0x13C));
                vu0_scale3(from, right, -0.6f);
                vu0_add4(from, from, tip);
                from[3] = 1.0f;
                if (ClipCollisionDirectCallBackOneObj(hitObj, from, tip, held, 0, 0, 0, 0))
                    CP(tgt, hitObj[4]);
            }}
            {
                Vec4 rot;
                Vec4 euler;
                Vec4 turn;

                vu0_sub4(end, POS, tgt);
                end[3] = 1.0f;
                normalize3(end);
                vu0_axisX(side, QUAT);
                GetQuaternionByAxisDirZX(rot, end, side);
                DivQuaternion(rot, rot, QUAT);
                normalize4(rot);
                GetEulerXYZFromQuaternion(euler, rot);
                euler[0] = adjustAngleForLimit(euler[0], 1.7453292f);
                if (euler[1] < -0.34906587f)
                    euler[1] = -0.34906587f;
                else if (0.17453293f < euler[1])
                    euler[1] = 0.17453293f;
                GetQuaternionByEulerXYZ(rot, euler[0], euler[1], 0.0f);
                vu0_quatMul(QUAT, QUAT, rot);
                normalize4(QUAT);
                DivQuaternion(turn, QUAT, prevQuat);
                normalize4(turn);
                ang = adjustAnglePI(iosGetACosfExact(turn[3]) * 2.0f);
                SetQuaternionByAxisRotateV(turn, (int)(ang * 32768.0f / 3.1415927f), turn);
                if (GetLimitationQuaternion(turn, turn, globalFloat(0x190) * 12.5663705f)) {
                    vu0_quatMul(QUAT, prevQuat, turn);
                    normalize4(QUAT);
                }
            }
            held = 1;
        } else {
            Vec4 pos;
            Vec4 quat;

            GetMotionNodeQuaternionPosToolCoord(quat, pos, parent, SkelFocusDef_PLAYER_SHEATH->x8, 1);
            if (held)
                blend = 1.0f;
            if (0.0f < blend) {
                blend -= globalFloat(0x190) + globalFloat(0x190);
                blend = maxF(blend, 0.0f);
            }
            if (0.0f < blend) {
                blendQuat(QUAT, prevQuat, quat, blend);
                normalize4(QUAT);
            } else {
                CP(QUAT, quat);
            }
            held = 0;
            CP(POS, pos);
        }
        {
            Vec4 now;

            sheathTip(now, QUAT, POS);
            now[3] = 1.0f;
            if (!hit) {
                vu0_sub3(vel, now, prev);
                vu0_scale3(vel, vel, globalFloat(0x194));
            } else {
                vu0_clear(vel);
            }
            CP(prev, now);
            CP(prevQuat, QUAT);
        }
        UpdateLayoutClassSimpleGeometry(lay, globalFloat(0x184));
        FlushCollisionWork(obj);
        scrRun();
        while (globalFloat(0x180) == 0.0f)
            scrRun();
    }
}
