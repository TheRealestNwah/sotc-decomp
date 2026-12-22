/* GAMECORE worm control (createWormCtrlWork .. func_00113118): steers a worm-bodied boss along its path. */
#include "gamecore/worm_ctrl.h"
#include "vu0.h"

typedef float FVec4[4] __attribute__((aligned(16)));

/* A word of the script's configuration: a value or an encoded reference to a table's element. */
typedef union {
    unsigned int word;
    float scalar;
} ResourceRef;

typedef struct {
    char pad0[0xC];
    int stride;
} ResourceType;

typedef struct {
    char pad0[8];
    ResourceType *type;
    int unknown0C;
    char *data;
} ResourceTable;

typedef union {
    unsigned int word;
    float scalar;
    void *pointer;
} ConfigWord;

typedef struct {
    ResourceRef stop;
    ConfigWord pathParam;
    ConfigWord maxSpeed;
    ConfigWord accel;
    ConfigWord accelTime;
    ConfigWord brake;
    ConfigWord brakeTime;
    ConfigWord bodyWidth;
    ResourceRef fallMotion;
    ResourceRef fallMotion2;
} WormConfig;
typedef struct {
    int x0;
    int id;
} ScriptCtrlDef;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0xA4];
    char world[8];
} GcGlobal;

extern ResourceTable *DldSysUndefSymbol;
extern GcGlobal gcGlobalVar;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop;
extern int MotRootDyn_NOROOTDYNAMICS_POS_FREE;
extern float chkTime2Int;
extern WormVec IdentityQuaternion;
extern WormVec YUnitVector;
extern WormVec ZUnitVector;
extern s128 ZeroVector;
extern s128 fltMaxVector;

extern char *GetCharacterClass(void *);
extern WormLayout *GetLayoutClass(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);

extern float iosGetCosf(float);
extern void iosInverseMatrix(void *, void *);
extern void iosRotMatrixY(void *, float);
extern void iosGetStabXZVector(void *, void *);
extern void getTurnAndPitchFromDir(void *, float *, float *);
extern float adjustAngleForLimit(float, float);
extern float getRatioFromInterp(float, float);
extern float getValueInterp(float, float, float, float);
extern float CalcDistancePointAndLine(void *, void *, void *);
extern void CalcFootVec(void *, void *, void *, void *);
extern void GetAdjustQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void calcMoveQuaternion(void *, void *, void *, float);

extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionDirectCallBackOneObj(void *, void *, void *, int, int, int, int, int);
extern WormVec *GetGeometryPointerSurfacePlane(void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern int coliJudgeNotWater();
extern int widePathCollisionDirect(void *, void *, void *, float, int, int, int);

extern int _resetBaseMoveWork(void *, WormCtrl *);
extern void _setStopCtrlModeBaseMoveWork(WormCtrl *, void *);
extern void _initBaseMoveTmpWork(void *, WormMove *, WormCtrl *, WormPath *);
extern void _initMovePathWork(WormMove *, float *, float);
extern int _compPassagePos(WormMove *);
extern void setAttainRadPathWork(void *, float);
extern int setLockPassageWork(WormPath *, int);
extern void forceSetWayFinish(WormPath *);
extern int chkAttainExecLayout(WormPath *, WormVec *, WormLayout *, WormChar *);
extern int chkAttainExecColumn(WormPath *, WormVec *, WormLayout *, WormChar *);
extern void *getColiGroupByUserPathWork(WormPath *);
extern void *getRealColJudgeFunc(WormPath *);

static void func_001106D0(WormMove *w);
static int func_00110A88(WormVec *out, WormMove *p);
static void func_00110DD8(WormMove *w);
static void func_00111218(WormVec *pos, WormVec *dir, int n, WormMove *w);
static void func_00112B08(WormMove *w, WormVec *target);
static void func_00112FC8(void *obj, WormCtrl *ctrl);
static void func_00113078(WormCtrl *ctrl);
static void func_001130A8(WormMove *w, WormVec *pos);
static void func_00113118(WormMove *w, WormVec *pos);

extern const float RO_00181634;
extern const float RO_00181638;

static inline ResourceTable *resourceTable(ResourceRef *reference)
{
    int offset = reference->word & 0x3FFFF;
    return offset ? *(ResourceTable **)((char *)reference - offset) : 0;
}

static inline void *resourceData(ResourceRef *reference)
{
    ResourceTable *table = resourceTable(reference);
    return table && table != DldSysUndefSymbol ? table->data : 0;
}

static inline void *resourceElement(ResourceRef *reference)
{
    ResourceTable *table = resourceTable(reference);
    return table && table != DldSysUndefSymbol
        ? table->data + ((reference->word >> 18) & 0xFFF) * table->type->stride : 0;
}

static inline void quatToMatrix(void *out, void *quat)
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

static inline void matInverse(void *dst, void *src)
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

static inline float distXZ(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline void matMul(WormVec *dst, WormVec *a, WormVec *b)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "lqc2 vf24, 0x0(%2)\n"
                         "lqc2 vf25, 0x10(%2)\n"
                         "lqc2 vf26, 0x20(%2)\n"
                         "lqc2 vf27, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf24x\n"
                         "vmadday.xyzw ACC, vf15, vf24y\n"
                         "vmaddaz.xyzw ACC, vf16, vf24z\n"
                         "vmaddw.xyzw vf24, vf17, vf24w\n"
                         "vmulax.xyzw ACC, vf14, vf25x\n"
                         "vmadday.xyzw ACC, vf15, vf25y\n"
                         "vmaddaz.xyzw ACC, vf16, vf25z\n"
                         "vmaddw.xyzw vf25, vf17, vf25w\n"
                         "vmulax.xyzw ACC, vf14, vf26x\n"
                         "vmadday.xyzw ACC, vf15, vf26y\n"
                         "vmaddaz.xyzw ACC, vf16, vf26z\n"
                         "vmaddw.xyzw vf26, vf17, vf26w\n"
                         "vmulax.xyzw ACC, vf14, vf27x\n"
                         "vmadday.xyzw ACC, vf15, vf27y\n"
                         "vmaddaz.xyzw ACC, vf16, vf27z\n"
                         "vmaddw.xyzw vf27, vf17, vf27w\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf27, 0x30(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float dot4(WormVec *a, WormVec *b)
{
    register float r __asm__("$f0");
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni %0, vf15\n"
                         : "=r"(r) : "r"(a), "r"(b));
    return r;
}

static inline void lerpNorm(WormVec *out, WormVec *a, WormVec *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void slerp(WormVec *b, WormVec *out, WormVec *a, float t)
{
    float d;
    *(volatile float *)&d = dot4(a, b);
    if (*(volatile int *)&d < 0)
        vu0_scale4(b, b, -1.0f);
    lerpNorm(out, a, b, t);
}

static inline void quatMul(WormVec *out, WormVec *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         : : "r"(out), "r"(b) : "memory");
}

static inline void quatAxisY(void *out, void *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline float vuSqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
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

static inline void storeUnit(void *d)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(d) : "memory");
}

static inline float dot4S(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatLerp(void *d, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline float interpTo(float cur, float tgt, float rate, float dt)
{
    float t = getRatioFromInterp(rate, dt);
    return tgt * t + cur * (1.0f - t);
}

static inline float predictStop(float p, float v, float rate)
{
    float dt = chkTime2Int + chkTime2Int;

    if (dt <= rate) {
        while (__builtin_fabsf(v) > 0.5f) {
            p += v * dt;
            v = interpTo(v, 0.0f, rate, dt);
        }
    }
    return p;
}

static inline void storeUnitNC(void *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(v), "r"(v));
}

static inline void quatBlend(WormVec *from, WormVec *out, WormVec *tmp, float t)
{
    union { float f; int i; } d;

    tmp->q = out->q;
    d.f = dot4S(from, tmp);
    if (d.i < 0)
        vu0_scale4(tmp, tmp, -1.0f);
    quatLerp(out, from, tmp, t);
    vu0_normalize4(out);
}

void createWormCtrlWork(void *obj, WormCtrl *ctrl, void *reference, void *path)
{
    WormConfig *config = resourceData(reference);

    *(char *)(GetCharacterClass(obj) + 0xA25) = 2;
    *(char *)(GetCharacterClass(obj) + 0xB20) = 1;
    setAttainRadPathWork(path, 3.1415926f);
    ctrl->maxSpeed = config->maxSpeed.scalar;
    ctrl->accel = config->accel.scalar;
    ctrl->accelTime = config->accelTime.scalar;
    ctrl->brake = config->brake.scalar;
    ctrl->brakeTime = config->brakeTime.scalar;
    _setStopCtrlModeBaseMoveWork(ctrl, resourceElement(&config->stop));
    ctrl->turnTime = 0;
    ctrl->turnLimit = 1.5707963f;
    ctrl->pathParam = config->pathParam.scalar;
    ctrl->bodyWidth = config->bodyWidth.scalar;
    ctrl->type = 0;
    ctrl->offsetJudge = 0;
    ctrl->fallMotion[0] = (int)resourceElement(&config->fallMotion);
    ctrl->fallMotion[1] = (int)resourceElement(&config->fallMotion2);
    ctrl->attackRange = 0;
    ctrl->grounded = 0;
    ctrl->burying = 0;
    if (ctrl->offsetMode != 4) {
        ctrl->startY = GetLayoutClass(obj)->pos->v.y;
    }
    ctrl->offsetReached = 0;
    ctrl->offsetMode = 0;
    ctrl->offset = 0;
    ctrl->offsetRay = 0;
    func_00112FC8(obj, ctrl);
}

/*
 * One update: finds the target in the worm's space, picks a point to head for (a curve through the next target, or the
 * target itself), steers there with func_00111218 and moves with func_00110DD8.
 */
void updateWormCtrlWork(void *obj, WormCtrl *ctrl, WormPath *path)
{
    WormMove w;
    WormMove *p = &w;
    WormMove *b = &w;
    union {
        struct { char hit[0x50]; WormVec v; } a;
        struct { WormVec pos; WormVec l; WormVec fv; } b;
        WormVec t;
    } u;

    ctrl->speed = vu0_length3((char *)GetLayoutClass(obj) + 0x30);
    _initBaseMoveTmpWork(obj, p, ctrl, path);
    p->ctrl = ctrl;
    do {
        {
            register float *m __asm__("$3") = w.inv[0].f;
            quatToMatrix(m, w.layout->quat->f);
            m += 12;
            storeUnit(m);
        }
        matInverse(b->inv[0].f, b->inv[0].f);
        iosInverseMatrix(b->mat, b->inv);
        p->turnRatio = getRatioFromInterp(ctrl->turnTime, gcGlobalVar.dt);
        func_001106D0(p);
        _initMovePathWork(p, &p->range, ctrl->pathParam);
        ctrl->burying = 0;
        if (_compPassagePos(p) != 0) {
            ctrl->target.q = p->target->q;
            func_00113078(ctrl);
        }
        p->falling = 0;
    } while (0);
    ctrl->grounded = 0;
    if (({ int c80 = ctrl->fallMotion[0]; __asm__ __volatile__(""); p->chr->motion == c80; })
        || p->chr->motion == ctrl->fallMotion[1]) {
        vu0_scale4(&u.a.v, &YUnitVector, 100.0f);
        vu0_add4(&u.a.v, &u.a.v, p->layout->pos);
        u.a.v.v.w = 1.0f;
        if (ClipCollisionDirectCallBack(u.a.hit, &u.a.v, p->layout->pos, gcGlobalVar.world, 0, 0, 0,
            coliJudgeNotWater, 0) == 0) {
            ctrl->grounded = 0;
        } else {
            WormVec *n = GetGeometryPointerSurfacePlane(u.a.hit);
            if (iosGetCosf(p->chr->slopeLimit) <= vu0_dot3(n, &YUnitVector))
                ctrl->grounded = 1;
            else
                ctrl->grounded = 0;
        }
        if (ctrl->grounded != 0 || p->chr->onGround != 0)
            p->falling = 1;
    }
    if (ctrl->x4 == 0) {
        ctrl->target.q = fltMaxVector;
    } else if (p->falling == 0 && p->target != 0) {
        if (p->next != 0) {
            if (p->chr->motion == ctrl->stopMotion) {
                CharaCtrlSetScriptCtrlStatus(p->obj, ScriptCtrlDef_SCRAccel->id);
            } else {
                int ok = func_00110A88(&u.b.pos, p);
                float d, len, dt;
                vu0_apply(&u.b.l, p->mat, &u.b.pos);
                if (ctrl->direct == 0) {
                    d = CalcDistancePointAndLine(&u.b.pos, &p->targetPos, &p->dir);
                    if (d <= p->range && ctrl->maxDist < d && ok) {
                        ctrl->maxDist = d;
                        ctrl->aim.q = u.b.l.q;
                    } else if (ctrl->aim.v.x != RO_00181634) {
                        u.b.l.q = ctrl->aim.q;
                        vu0_apply(&u.b.pos, p->inv, &u.b.l);
                    } else {
                        if (ok) {
                            CalcFootVec(&u.b.fv, &u.b.pos, &p->targetPos, &p->dir);
                            vu0_scale3(&u.b.fv, &u.b.fv, (d - p->range) / d);
                            vu0_add4(&u.b.pos, &u.b.pos, &u.b.fv);
                            u.b.pos.v.w = 1.0f;
                        }
                        vu0_apply(&u.b.l, p->mat, &u.b.pos);
                        ctrl->aim.q = u.b.l.q;
                    }
                } else {
                    u.b.l.q = ctrl->aim.q;
                    vu0_apply(&u.b.pos, p->inv, &u.b.l);
                }
                vu0_sub4(&u.b.fv, &u.b.pos, &p->pos);
                len = vu0_length3(&u.b.fv);
                vu0_scale3(&u.b.fv, &u.b.fv, 1.0f / len);
                dt = vu0_dot3(&u.b.fv, &p->dir);
                if (ctrl->direct != 0 || len < path->directDist || dt <= 0.0f) {
                    ctrl->direct = 1;
                    if (p->curve == 0)
                        func_00111218(&p->targetPos, &p->dirMid, 0, p);
                    else
                        func_00111218(&p->targetPos, &p->dirNext, 0, p);
                } else {
                    func_00112B08(p, &u.b.pos);
                }
            }
        } else {
            int r;
            if (path->xE0 == 0)
                setLockPassageWork(p->path, 1);
            else
                setLockPassageWork(p->path, 0);
            r = chkAttainExecLayout(path, p->target, p->layout, p->chr);
            if (r == 1)
                ctrl->stopping = r;
            if (p->chr->motion == ctrl->stopMotion) {
                if (ctrl->stopping == 0)
                    CharaCtrlSetScriptCtrlStatus(p->obj, ScriptCtrlDef_SCRAccel->id);
            } else if (p->inRange == 0) {
                if (path->xA8 != 0) {
                    vu0_apply(&u.t, p->inv, &path->xB0);
                    func_00111218(&p->targetPos, &u.t, 1, p);
                } else {
                    func_00112B08(p, &p->targetPos);
                }
            } else {
                func_00111218(&p->targetPos, &p->dir, 1, p);
            }
            if (path->xE0 == 0 && p->chr->motion == ctrl->stopMotion) {
                setLockPassageWork(p->path, 0);
                if (ctrl->stopping != 0 || chkAttainExecColumn(path, p->target, p->layout, p->chr) != 0)
                    forceSetWayFinish(path);
            }
        }
    }
    func_00110DD8(p);
}

/* Works out the directions to the target and the next one, in the worm's space, and the turn and pitch towards them. */
static void func_001106D0(WormMove *w)
{
    FVec4 d0, d1, d2, a, b;
    WormCtrl *ctrl;
    WormLayout *layout;

    w->inRange = 0;
    ctrl = w->ctrl;
    if (w->target == 0)
        return;
    *(s128 *)a = w->target->q;
    func_001130A8(w, (WormVec *)a);
    if (w->next != 0) {
        *(s128 *)b = w->next->q;
        func_001130A8(w, (WormVec *)b);
        vu0_sub4(d0, a, &w->path->pos);
        vu0_sub4(d1, b, a);
    } else {
        layout = w->layout;
        if (distXZ(a, layout->pos) < ctrl->attackRange) {
            *(s128 *)a = w->target->q;
            __asm__ __volatile__("" ::: "memory");
            {
                register void *pp __asm__("$3") = layout->pos;

            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(d0), "r"(a), "r"(pp) : "memory");
            }
            {
                register int one __asm__("$2") = 1;

                w->inRange = one;
            }
        } else {
            w->inRange = 0;
            vu0_sub4(d0, a, &w->path->pos);
        }
        *(s128 *)d1 = *(s128 *)d0;
    }
    d0[3] = 1.0f;
    d1[3] = 1.0f;
    vu0_normalize3(d0, d0);
    vu0_normalize3(d1, d1);
    vu0_add4(d2, d0, d1);
    d2[3] = 1.0f;
    vu0_normalize3(d2, d2);
    vu0_apply(&w->dirMid, w->inv, d2);
    vu0_apply(&w->dir, w->inv, d0);
    vu0_apply(&w->dirNext, w->inv, d1);
    vu0_apply(&w->targetPos, w->inv, a);
    vu0_apply(&w->pos, w->inv, w->layout->pos);
    vu0_apply(&w->pathPos, w->inv, &w->path->pos);
    vu0_normalize3(&w->dirMid, &w->dirMid);
    vu0_normalize3(&w->dir, &w->dir);
    vu0_normalize3(&w->dirNext, &w->dirNext);
    getTurnAndPitchFromDir(&w->dir, &w->dirTurn, &w->dirPitch);
    vu0_apply(&w->front, w->mat, &ZUnitVector);
    getTurnAndPitchFromDir(&w->front, &w->frontTurn, &w->frontPitch);
    w->turnLimit = ctrl->turnLimit;
}

/*
 * Where to start the turn towards the next target: steps back along the mean direction for the time the turn takes.
 * Returns 0 and the target itself when the turn is too long.
 */
static int func_00110A88(WormVec *out, WormMove *p)
{
    WormVec m[4];
    WormVec step;
    WormVec m2[4];
    WormVec up;
    float t = 0.0f;
    WormCtrl *s = p->ctrl;
    float ry = s->turnLimit;
    float rz = s->turnLimit;
    float a = __builtin_fabsf(p->dirTurn) / s->turnLimit;
    float b = __builtin_fabsf(p->dirPitch) / s->turnLimit;
    float dt = chkTime2Int;
    float n;

    if (2.0f < a + s->turnTime || 2.0f < b + s->turnTime) {
        out->q = p->targetPos.q;
        return 0;
    }
    if (a < b) {
        n = b;
        ry *= a / n;
    } else {
        n = a;
        rz = b / n;
    }
    if (0.0f <= p->dirTurn)
        iosRotMatrixY(m[0].f, -ry * dt);
    else
        iosRotMatrixY(m[0].f, ry * dt);
    if (0.0f <= p->dirPitch)
        iosRotMatrixY(m2[0].f, rz * dt);
    else
        iosRotMatrixY(m2[0].f, -rz * dt);
    matMul(m, m, m2);
    out->q = ZeroVector;
    step.q = p->dirMid.q;
    vu0_scale3(step.f, step.f, p->ctrl->speed);
    step.f[0] = -step.f[0];
    step.f[1] = -step.f[1];
    step.f[2] = -step.f[2];
    step.f[3] = 1.0f;
    vu0_scale3(step.f, step.f, dt);
    while (t < n) {
        vu0_add4(out->f, out->f, step.f);
        t += dt;
        vu0_apply(step.f, m, step.f);
    }
    vu0_scale3(up.f, (float *)&ZUnitVector, -p->ctrl->turnTime);
    vu0_add4(out->f, out->f, up.f);
    if (p->range < vu0_length3(out->f)) {
        out->q = p->targetPos.q;
        return 0;
    }
    vu0_add4(out->f, out->f, p->targetPos.f);
    out->f[3] = 1.0f;
    return 1;
}

/* Applies the fall and the friction to the speed, then turns and moves the layout. */
static void func_00110DD8(WormMove *w)
{
    struct {
        WormVec r;
        WormVec q;
    } L __attribute__((aligned(16)));
    WormCtrl *p;
    int id;
    float y;

    p = w->ctrl;
    id = w->chr->motion;
    if (id == p->fallMotion[0] || id == p->fallMotion[1]) {
        if (p->grounded == 0) {
            if (w->falling != 0) {
                if (0.0f < p->speed && p->groundFriction < 0.0f)
                    p->speedRate = p->speedRate + p->groundFriction * gcGlobalVar.dt;
            } else {
                if (p->maxFallSpeed > p->fallSpeed)
                    p->fallSpeed = p->fallSpeed + __builtin_fabsf(p->fallGravity) * gcGlobalVar.dt;
            }
            if (0.0f <= p->groundFriction) {
                p->speedRate = 0.0f;
                p->speed = 0.0f;
            }
            if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == w->chr->rootDyn) {
                vu0_scale4(&L.r, &YUnitVector, -p->fallSpeed * gcGlobalVar.dt);
                vu0_add3(w->layout->pos, w->layout->pos, &L.r);
            }
        } else {
            if (0.0f <= p->underFriction) {
                p->speedRate = 0.0f;
                p->speed = 0.0f;
            } else if (0.0f < p->speed) {
                p->speedRate = p->speedRate + p->underFriction * gcGlobalVar.dt;
            }
        }
    }
    p->speed = p->speed + p->speedRate * gcGlobalVar.dt;
    if (p->speed <= 0.0f) {
        p->speed = 0.0f;
        if (p->speedRate < 0.0f)
            p->speedRate = 0.0f;
    }
    if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == w->chr->rootDyn) {
        L.q.q = IdentityQuaternion.q;
        slerp(&L.q, &L.r, &p->rot, gcGlobalVar.dt);
        quatMul(w->layout->quat, &L.r);
        vu0_normalize4(w->layout->quat);
        y = w->layout->pos->f[1];
        quatAxisY(&L.q, w->layout->quat);
        vu0_scale3(&L.q, &L.q, p->speed * gcGlobalVar.dt);
        vu0_add3(w->layout->pos, w->layout->pos, &L.q);
        w->layout->pos->f[3] = 1.0f;
        if (p->offsetMode == 4) {
            if (__builtin_fabsf(w->frontPitch) < 0.17453293f &&
                __builtin_fabsf(w->layout->pos->f[1] - p->offset) < 2.0f)
                p->offsetReached = 1;
            if (p->offsetReached)
                w->layout->pos->f[1] = getValueInterp(y, p->offset, 5.0f, gcGlobalVar.dt);
        }
    }
}

static inline void clipRays(int *res, WormVec *from, WormVec *to, void *buf, WormMove *w)
{
    char *pf;
    char *pt;
    int i;

    for (i = 0; i < 4; i++) {
        void *out = buf;
        void *judge;
        int hit;
        int off = i * 16;
        int woff = off + 0xC;
        void *grp;

        pf = (char *)from;
        pt = (char *)to;
        *(float *)(pf + woff) = 1.0f;
        *(float *)(pt + woff) = 1.0f;
        grp = getColiGroupByUserPathWork(w->path);
        judge = getRealColJudgeFunc(w->path);
        __asm__("" : "+r"(grp) : "r"(out));
        hit = ClipCollisionDirectCallBack(out, pf + off, pt + off, grp, 0, 0, 0, judge, 0);
        __asm__("" : "+r"(hit));
        res[i] = hit;
    }
}

/* Locals of func_00111218, in their stack order */
typedef struct {
    WormVec p;          /* 0x10 */
    WormVec d;          /* 0x20 */
    WormVec t30;
    WormVec t40;
    WormVec t50;
    WormVec v60;
    WormVec v70;
    WormVec v80;
    WormVec v90;
    WormVec vA0;
    WormVec vB0;
    WormVec c[8];       /* 0xC0 .. 0x130 */
    union { WormVec v; int hit[4]; } u140;
    WormVec v150;
    char buf[0x50]; /* 0x160 */
    WormVec m1B0[4];
    WormVec m1F0[4];
} Locals;

/*
 * Steers towards pos: sets the acceleration for the wanted speed, turns the heading away from obstacles, walls and the
 * worm's own body, limits it, and blends the result into ctrl->rot.
 */
static void func_00111218(WormVec *pos, WormVec *dir, int n, WormMove *w)
{
    Locals L;
    float turn0;
    float pitch0;
    float turn1;
    float pitch1;
    float turn2;
    float pitch2;
    WormCtrl *ctrl;
    WormPath *pw;
    int flagA;
    int flagB;
    union { float f; int i; } d;
    WormVec *toWorm;
    WormVec *toWorld;
    int *res;
    WormVec *base;
    WormVec *p70;

    ctrl = w->ctrl;
    flagA = 0;
    pw = w->path;
    flagB = 0;
    if (n == 0 || pw->xA8 == 0 || ctrl->middleTarget == 0) {
        L.p.q = pos->q;
        base = &w->pos;
        toWorld = w->mat;
    } else {
        float len;
        float span;
        float d;
        float cs;
        float r;

        {
            WormVec *diff = &L.t30;

            base = &w->pos;
            vu0_sub4(diff, pos, base);
        }
        len = vu0_length3(&L.t30);
        span = len / ctrl->speed;
        vu0_normalize3(&L.t30, &L.t30);
        cs = vu0_dot3(&L.t30, dir);
        L.t50.q = dir->q;
        vu0_normalize3(&L.t50, &L.t50);
        d = len * __builtin_fabsf(cs);
        vu0_scale3(&L.t40, &L.t50, -d);
        L.p.q = pos->q;
        d = __builtin_fabsf(d);
        toWorld = w->mat;
        for (r = 0.5f; r >= 0.2f; r -= 0.1f) {
            float k = d * r;
            float t = k / ctrl->speed;

            if (t < 1.0f || span - t < 1.0f || len - k < 1.0f)
                continue;
            vu0_scale3(&L.v60, &L.t40, r);
            vu0_add4(&L.v60, &L.v60, pos);
            vu0_apply(&L.v70, toWorld, &L.v60);
            if (widePathCollisionDirect(w->path, w->layout->pos, &L.v70, w->path->width, w->path->x3C40,
                w->path->xF0, 0) == 0) {
                L.p.q = L.v60.q;
                L.p.v.w = 1.0f;
                break;
            }
        }
    }

    vu0_sub4(&L.d, &L.p, base);
    vu0_length3(&L.d);
    vu0_normalize3(&L.d, &L.d);
    if (n != 0 && pw->xE0 == 0)
        flagA = ctrl->stopping != 0;
    if (flagA == 0) {
        if (ctrl->maxSpeed >= ctrl->speed) {
            int keep = 1;

            if (__builtin_fabsf(ctrl->attainSpeed - ctrl->speed) > 0.2f) {
                if (ctrl->speed < ctrl->attainSpeed) {
                    if (predictStop(ctrl->speed, ctrl->speedRate, ctrl->brakeTime) < ctrl->attainSpeed) {
                        keep = 0;
                        ctrl->speedRate = interpTo(ctrl->speedRate, ctrl->accel, ctrl->accelTime, gcGlobalVar.dt);
                    }
                } else if (ctrl->attainSpeed < ctrl->speed) {
                    if (ctrl->attainSpeed < predictStop(ctrl->speed, ctrl->speedRate, ctrl->brakeTime)) {
                        keep = 0;
                        ctrl->speedRate = interpTo(ctrl->speedRate, ctrl->brake, ctrl->brakeTime, gcGlobalVar.dt);
                    }
                }
            }
            if (keep)
                ctrl->speedRate = interpTo(ctrl->speedRate, 0.0f, ctrl->brakeTime, gcGlobalVar.dt);
        } else {
            ctrl->speedRate = interpTo(ctrl->speedRate, ctrl->brake, ctrl->brakeTime, gcGlobalVar.dt);
        }
    } else {
        ctrl->speedRate = interpTo(ctrl->speedRate, ctrl->brake, ctrl->brakeTime, gcGlobalVar.dt);
        if (ctrl->speed <= 0.2f)
            CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRStop->id);
    }

    if (ctrl->type == 2) {
        if (w->chr->avoidObj == 0)
            goto noChr;
        {
            vu0_apply(&L.v60, toWorld, &L.p);
            p70 = &L.v70;
            __asm__("" : "+r"(p70) : "r"(p70), "r"(p70), "r"(p70), "r"(p70));
            vu0_apply(p70, toWorld, &L.d);
            vu0_sub4(&L.c[2], &L.v60, w->layout->pos);
            vu0_normalize3(&L.c[2], &L.c[2]);
            vu0_cross(&L.c[1], &L.c[2], &YUnitVector);
            vu0_scale3(&L.c[2], &L.c[2], w->chr->radius);
            vu0_normalize3(&L.c[1], &L.c[1]);
            vu0_scale3(&L.c[1], &L.c[1], w->chr->radius * 0.7f);
            L.c[3].q = w->layout->pos->q;
            L.c[4].q = w->layout->pos->q;
            L.c[5].q = L.v60.q;
            L.c[6].q = L.v60.q;
            vu0_add3(&L.c[3], &L.c[3], &L.c[1]);
            vu0_add3(&L.c[5], &L.c[5], &L.c[1]);
            vu0_sub3(&L.c[4], &L.c[4], &L.c[1]);
            vu0_sub3(&L.c[6], &L.c[6], &L.c[1]);
            L.c[3].v.w = 1.0f;
            L.c[4].v.w = 1.0f;
            L.c[5].v.w = 1.0f;
            L.c[6].v.w = 1.0f;
            if (ClipCollisionDirectCallBackOneObj(&L.v80, w->layout->pos, &L.v60, w->chr->avoidObj, 0, 0, 0, 0) != 0
                || ClipCollisionDirectCallBackOneObj(&L.v80, &L.c[3], &L.c[5], w->chr->avoidObj, 0, 0, 0, 0) != 0
                || ClipCollisionDirectCallBackOneObj(&L.v80, &L.c[4], &L.c[6], w->chr->avoidObj, 0, 0, 0, 0) != 0) {
                L.c[7].q = L.v60.q;
                L.c[7].v.y = w->layout->pos->v.y;
                ctrl->burying = 1;
                if (ClipCollisionDirectCallBackOneObj(&L.v80, w->layout->pos, &L.c[7], w->chr->avoidObj, 0, 0, 0,
                    0) != 0) {
                  if (ctrl->selfEvasionUp != 0) {
                    L.u140.v.q = L.v60.q;
                    L.u140.v.v.y += 15.0f;
                    L.v150.q = w->layout->pos->q;
                    L.v150.v.y += 10.0f;
                    if (w->layout->pos->v.y > 17.0f
                        || ClipCollisionDirectCallBackOneObj(&L.v80, w->layout->pos, &L.u140.v, w->chr->avoidObj, 0,
                            0, 0, 0) != 0
                        || ClipCollisionDirectCallBackOneObj(&L.v80, w->layout->pos, &L.v150, w->chr->avoidObj, 0, 0,
                            0, 0) != 0)
                        L.v70.v.y = -1.0f;
                    else
                        L.v70.v.y = 1.0f;
                  } else {
                    L.v70.v.y = -2.0f;
                  }
                } else {
                    L.v70.v.y = 0.0f;
                }
                vu0_normalize3(p70, p70);
            }
            toWorm = w->inv;
            vu0_apply(&L.d, toWorm, p70);
        }
    } else {
        toWorm = w->inv;
    }
    if (0) {
    noChr:
        toWorm = w->inv;
    }

    if (ctrl->obstacle != 0) {
        if (ctrl->type == 2 && w->chr->wallHit != 0) {
            vu0_sub4(&L.v60, &w->chr->wallNormal, w->layout->pos);
            if (L.v60.v.y < 0.0f)
                L.v60.v.y = 0.0f;
            vu0_normalize3(&L.v60, &L.v60);
            vu0_apply(&L.v60, toWorm, &L.v60);
            L.v60.v.x = -L.v60.v.x;
            L.v60.v.y = -L.v60.v.y;
            GetDifferencialQuaternionWithNoRegularize(&L.v80, &L.v60, &ZUnitVector, &YUnitVector);
            vu0_normalize4(&L.v80);
            GetAdjustQuaternion(&L.v80, &L.v80, 1.0471975f);
            quatDirZ(&L.v70, &L.v80);
            if ((*GetCollisionDBAttributeAdr(w->chr->wallAttr) & 0x7C000000) != 0x30000000) {
                L.d.q = L.v70.q;
            } else {
                vu0_add3(&L.d, &L.d, &L.v70);
                vu0_normalize3(&L.d, &L.d);
            }
            flagB = 1;
        } else {
            vu0_apply(&L.v90, toWorld, &L.p);
            vu0_sub4(&L.vA0, &L.v90, w->layout->pos);
            vu0_normalize3(&L.vA0, &L.vA0);
            L.vA0.v.w = 1.0f;
            L.vB0.q = L.vA0.q;
            L.c[0].q = w->path->dir.q;
            L.vB0.v.y = 0.0f;
            L.c[0].v.y = 0.0f;
            vu0_normalize3(&L.vB0, &L.vB0);
            vu0_normalize3(&L.c[0], &L.c[0]);
            if (vu0_dot3(&L.vB0, &L.c[0]) > 0.5f) {
                int hit;

                vu0_cross(&L.c[2], &L.vA0, &YUnitVector);
                vu0_normalize3(&L.c[2], &L.c[2]);
                L.c[2].v.w = 0.0f;
                vu0_apply(&L.c[1], toWorm, &L.c[2]);
                hit = widePathCollisionDirect(w->path, w->layout->pos, &L.v90, w->path->width, w->path->x3C40, 1, 1);
                if (hit == 2 || (ctrl->type == 2 && hit == 4)) {
                    vu0_sub4(&L.d, &L.d, &L.c[1]);
                    vu0_normalize3(&L.d, &L.d);
                } else if (hit == 3 || (ctrl->type == 2 && hit == 5)) {
                    vu0_add4(&L.d, &L.d, &L.c[1]);
                    vu0_normalize3(&L.d, &L.d);
                }
            }
        }
    }

    if (flagB == 0 && ctrl->bodyWidth > 0.0f && ctrl->rotColCheck != 0) {
        vu0_apply(&L.v60, toWorld, &L.d);
        L.v70.q = w->path->dir.q;
        L.v80.q = L.v70.q;
        if (ctrl->type == 1) {
            iosGetStabXZVector(&L.v70, &L.v70);
            iosGetStabXZVector(&L.v60, &L.v60);
        }
        if (vu0_dot3(&L.v60, &L.v70) <= 0.0f) {
            GetDifferencialQuaternionWithNoRegularize(&L.v90, &L.v60, &L.v70, &YUnitVector);
            vu0_normalize4(&L.v90);
            GetLimitationQuaternion(&L.v90, &L.v90, 1.5707963f);
            quatToMatrix(L.m1B0, &L.v90);
            storeUnitNC(&L.m1B0[3]);
            vu0_apply(&L.vA0, L.m1B0, &L.v70);
            vu0_scale3(&L.vA0, &L.vA0, ctrl->bodyWidth);
            vu0_scale3(&L.vB0, &w->path->dir, w->chr->radius);
            L.c[0].q = w->layout->pos->q;
            vu0_add4(&L.c[1], w->layout->pos, &L.vB0);
            L.c[2].q = w->layout->pos->q;
            vu0_add4(&L.c[3], w->layout->pos, &L.vB0);
            vu0_add3(&L.c[4], &L.c[0], &L.vA0);
            vu0_add3(&L.c[5], &L.c[1], &L.vA0);
            vu0_sub3(&L.c[6], &L.c[2], &L.vA0);
            vu0_sub3(&L.c[7], &L.c[3], &L.vA0);
            clipRays(L.u140.hit, &L.c[0], &L.c[4], L.buf, w);
            res = L.u140.hit;
            if ((res[0] != 0 || res[1] != 0) && res[2] == 0 && res[3] == 0) {
                if (ctrl->type == 1) {
                    float s = vuSqrt(L.v80.v.x * L.v80.v.x) + L.v80.v.z * L.v80.v.z;

                    if (L.d.v.x >= 0.0f)
                        iosRotMatrixY(L.m1F0, 1.7453292f);
                    else
                        iosRotMatrixY(L.m1F0, -1.7453292f);
                    vu0_apply(&L.v60, L.m1F0, &L.v70);
                    vu0_scale4(&L.v60, &L.v60, s);
                    L.v60.v.y = L.v80.v.y;
                    vu0_normalize3(&L.v60, &L.v60);
                    vu0_apply(&L.d, toWorm, &L.v60);
                } else {
                    L.d.v.x = -L.d.v.x;
                    L.d.v.y = -L.d.v.y;
                }
            }
        }
    }

    if (ctrl->type == 1) {
        vu0_apply(&L.v90, toWorld, &L.d);
        iosGetStabXZVector(&L.vA0, &w->front);
        iosGetStabXZVector(&L.vB0, &L.v90);
        L.vA0.v.w = 1.0f;
        L.vB0.v.w = 1.0f;
        if (vu0_dot3(&L.vA0, &L.vB0) < 0.0f) {
            float lim;
            float a;

            GetQuaternionByAxisDirZY(&L.c[0], &L.vA0, &YUnitVector);
            quatToMatrix(&L.c[5], &L.c[0]);
            storeUnit(&L.u140.v);
            matInverse(&L.c[1], &L.c[1]);
            vu0_apply(&L.v150, &L.c[1], &L.vB0);
            getTurnAndPitchFromDir(&L.v150, &turn0, &pitch0);
            lim = w->turnLimit;
            a = turn0;
            if (lim < a)
                turn0 = a = lim;
            else if (a < -lim)
                turn0 = a = -lim;
            GetQuaternionByEulerYXZ(&L.c[0], 0.0f, a, 0.0f);
            quatDirZ(&L.v150, &L.c[0]);
            vu0_apply(&L.vB0, &L.c[5], &L.v150);
            vu0_apply(&L.d, toWorm, &L.vB0);
        }
    }

    {
        float c;
        WormVec *q;

        vu0_apply(&L.c[0], toWorld, &L.d);
        getTurnAndPitchFromDir(&L.c[0], &turn1, &pitch1);
        if (ctrl->pitchMax < pitch1)
            pitch1 = ctrl->pitchMax;
        else if (pitch1 < ctrl->pitchMin)
            pitch1 = ctrl->pitchMin;
        if (ctrl->chkKeepHit != 0 && w->chr->wallHit != 0) {
            pitch1 = w->turnLimit;
            if (pitch1 > 1.3962634f)
                pitch1 = 1.3962634f;
        }
        GetQuaternionByEulerYXZ(&L.c[1], pitch1, turn1, 0.0f);
        quatDirZ(&L.c[0], &L.c[1]);
        vu0_apply(&L.d, toWorm, &L.c[0]);
        c = iosGetCosf(0.052359877f);
        getTurnAndPitchFromDir(&L.d, &turn2, &pitch2);
        turn2 = adjustAngleForLimit(turn2, w->turnLimit);
        pitch2 = adjustAngleForLimit(pitch2, w->turnLimit);
        GetQuaternionByEulerYXZ(&L.c[2], pitch2, turn2, 0.0f);
        if (dot4S(&IdentityQuaternion, &L.c[2]) < c) {
            calcMoveQuaternion(&L.c[3], &IdentityQuaternion, &ctrl->rot, ctrl->turnTime);
            if (!(dot4S(&L.c[3], &L.c[2]) >= c))
                GetAdjustQuaternion(&L.c[2], &L.c[2], w->turnLimit);
            else
                storeUnit(&L.c[2]);
        } else {
            storeUnit(&L.c[2]);
        }
        GetLimitationQuaternion(&ctrl->rot, &ctrl->rot, w->turnLimit + w->turnLimit);
        {
            WormVec *tmp = &L.c[4];
            WormVec *from = &L.c[2];
            WormVec *out = &ctrl->rot;
            float t = w->turnRatio;

            L.c[4].q = out->q;
            d.f = dot4S(from, tmp);
            if (d.i < 0)
                vu0_scale4(tmp, tmp, -1.0f);
            quatLerp(out, from, tmp, t);
            vu0_normalize4(out);
            __asm__("" : : "r"(out));
        }
    }
}

/* Heads for target at the height of offsetMode, or straight for the target when that lies more in the way. */
static void func_00112B08(WormMove *w, WormVec *target)
{
    WormVec tmp;
    WormVec pos;
    WormVec dir;
    WormVec loc;
    WormVec n1;
    WormVec n2;
    WormVec *pp = &pos;
    WormCtrl *ctrl = w->ctrl;
    int type = ctrl->offsetMode;

    if (type == 3) {
        vu0_sub4(&dir, target, &w->pos);
        vu0_normalize3(&dir, &dir);
        vu0_scale4(&dir, &dir, 5.0f);
        vu0_add4(pp, &dir, &w->pos);
        pp->f[3] = 1.0f;
        vu0_apply(&loc, w->mat, pp);
        func_00113118(w, &loc);
        vu0_apply(pp, w->inv, &loc);
    } else if (type == 5) {
        vu0_sub4(&dir, target, &w->pos);
        dir.f[1] = 0.0f;
        vu0_normalize3(&dir, &dir);
        vu0_scale4(&dir, &dir, 5.0f);
        vu0_add4(pp, &dir, &w->pos);
        pp->f[3] = 1.0f;
        vu0_apply(&loc, w->mat, pp);
        loc.f[1] = ctrl->offset;
        vu0_apply(pp, w->inv, &loc);
    } else {
        pos.q = target->q;
    }
    vu0_sub4(&n1, &w->targetPos, target);
    vu0_normalize3(&n1, &n1);
    vu0_sub4(&n2, target, &w->pos);
    vu0_normalize3(&n2, &n2);
    if (vu0_dot3(&n1, &w->dir) < vu0_dot3(&n2, &w->dir))
        tmp.q = n2.q;
    else
        tmp.q = w->dir.q;
    func_00111218(pp, &tmp, 0, w);
}

void deleteWormCtrlWork(void)
{
}

int setAttainSpeedWormCtrlWork(WormCtrl *ctrl, float speed)
{
    if (speed >= 0.0f && speed <= ctrl->maxSpeed) {
        ctrl->attainSpeed = speed;
        return 1;
    }
    return 0;
}

void setAttackParamWormCtrlWork(WormCtrl *ctrl, float range)
{
    ctrl->attackRange = range;
}

void setOffsetParamWormCtrlWork(void *obj, WormCtrl *ctrl, int mode, float offset, float ray)
{
    if (ctrl->offsetMode != 4)
        ctrl->startY = GetLayoutClass(obj)->pos->v.y;
    ctrl->offsetRay = ray;
    ctrl->offsetMode = mode;
    ctrl->offset = offset;
    ctrl->offsetReached = 0;
}

void setRotParamWormCtrlWork(WormCtrl *ctrl, float time, float limit)
{
    ctrl->turnTime = time;
    ctrl->turnLimit = limit * 0.0174532925f;
}

void setChkKeepHitWormCtrlWork(WormCtrl *ctrl, int flag)
{
    ctrl->chkKeepHit = flag;
}

void setRotColCheckWormCtrlWork(WormCtrl *ctrl, int flag)
{
    ctrl->rotColCheck = flag;
}

void setMiddleTargetWormCtrlWork(WormCtrl *ctrl, int flag)
{
    ctrl->middleTarget = flag;
}

void setObstacleWormCtrlWork(WormCtrl *ctrl, int flag)
{
    ctrl->obstacle = flag;
}

void setSelfEvasionUpWormCtrlWork(WormCtrl *ctrl, int flag)
{
    ctrl->selfEvasionUp = flag;
}

void setTypeWormCtrlWork(WormCtrl *ctrl, int type)
{
    ctrl->type = type;
}

void setFallGravCoffWormCtrlWork(WormCtrl *ctrl, float gravity)
{
    ctrl->fallGravity = gravity;
}

void setMaxFallSpeedWormCtrlWork(WormCtrl *ctrl, float speed)
{
    ctrl->maxFallSpeed = speed;
}

void setGroundFrictionCoffWormCtrlWork(WormCtrl *ctrl, float friction)
{
    ctrl->groundFriction = friction;
}

void setUnderFrictionCoffWormCtrlWork(WormCtrl *ctrl, float friction)
{
    ctrl->underFriction = friction;
}

void setWorldPitchLimitWormCtrlWork(WormCtrl *ctrl, float min, float max)
{
    min *= 0.0174532925f;
    max *= 0.0174532925f;
    ctrl->pitchMin = -__builtin_fabsf(min);
    ctrl->pitchMax = __builtin_fabsf(max);
}

void resetVelocityWormCtrlWork(void *obj, WormCtrl *ctrl)
{
    ctrl->speed = 0;
    ctrl->speedRate = 0;
    ctrl->fallSpeed = 0;
    storeUnit(&ctrl->rot);
}

void setAcceleParamWormCtrlWork(WormCtrl *ctrl, float accel, float time)
{
    ctrl->accel = accel;
    ctrl->accelTime = time;
}

void setColOffsetJudgeFunc(WormCtrl *ctrl, void *judge)
{
    ctrl->offsetJudge = judge;
}

int getBuryingWormCtrlWork(WormCtrl *ctrl)
{
    return ctrl->burying;
}

/* The defaults of a new work, before its script sets the parameters. */
static void func_00112FC8(void *obj, WormCtrl *ctrl)
{
    _resetBaseMoveWork(obj, ctrl);
    resetVelocityWormCtrlWork(obj, ctrl);
    ctrl->attainSpeed = ctrl->maxSpeed;
    ctrl->pitchMin = -3.1415925026f;
    ctrl->pitchMax = 3.1415925026f;
    ctrl->middleTarget = 1;
    ctrl->fallGravity = -5.0f;
    ctrl->maxFallSpeed = 10.0f;
    ctrl->groundFriction = -0.5f;
    ctrl->underFriction = -2.0f;
    ctrl->chkKeepHit = 0;
    ctrl->rotColCheck = 0;
    ctrl->obstacle = 0;
    ctrl->selfEvasionUp = 0;
    func_00113078(ctrl);
}

/* Forgets the way to the last target. */
static void func_00113078(WormCtrl *ctrl)
{
    ctrl->direct = 0;
    ctrl->stopping = 0;
    ctrl->maxDist = 0;
    ctrl->aim.v.x = RO_00181638;
    ctrl->aim.v.y = RO_00181638;
    ctrl->aim.v.z = RO_00181638;
    ctrl->aim.v.w = 1.0f;
}

/* Moves a target to the height offsetMode asks for. */
static void func_001130A8(WormMove *w, WormVec *pos)
{
    WormCtrl *ctrl = w->ctrl;
    u32 mode = ctrl->offsetMode;

    if (mode - 2 < 2) {
        func_00113118(w, pos);
        return;
    }
    if (mode == 1)
        pos->f[1] += ctrl->offset;
    else if (mode - 4 < 2)
        pos->f[1] = ctrl->offset;
}

/* Puts pos at the offset above the ground a vertical ray finds. */
static void func_00113118(WormMove *w, WormVec *pos)
{
    float res[20] __attribute__((aligned(16)));
    union { float f[4]; long long l[2]; } end __attribute__((aligned(16)));
    union { float f[4]; long long l[2]; } start __attribute__((aligned(16)));
    WormCtrl *ctrl = w->ctrl;

    vu0_scale3(start.f, YUnitVector.f, -ctrl->offsetRay);
    vu0_scale3(end.f, YUnitVector.f, ctrl->offsetRay);
    vu0_add3(start.f, start.f, pos->f);
    vu0_add3(end.f, end.f, pos->f);
    start.f[3] = 1.0f;
    end.f[3] = 1.0f;
    if (ClipCollisionDirectCallBack(res, end.f, start.f, gcGlobalVar.world, 0, 0, 0,
                                    ctrl->offsetJudge, 0)) {
        pos->f[1] = res[17] + ctrl->offset;
    }
}
