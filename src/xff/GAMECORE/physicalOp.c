typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    Vec4 row[4];
} Matrix;
typedef struct {
    int pad0;
    float value;
} ScrParam;

extern struct {
    char pad0[0x178];
    float time;
    char pad17C[4];
    float dt;
    char pad184[0x2B0 - 0x184];
    int objects;
} gcGlobalVar;
extern Vec4 ZUnitVector;
extern Vec4 YUnitVector;
extern ScrParam *ScrParam_maxSpeed;
extern ScrParam *ScrParam_rotateAngleMax;
extern int ScriptAnimationObjDef_BALL_STOP;
extern char rootPtn[];
extern int isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetLayoutClass(int);
extern char *GetScriptLayoutClass(int);
extern void SetScriptLayoutObjLetterProcMode(int, int);
extern void *_SCRMallocAlign(int, int, int);
extern void scrRunM(int);
extern int SCRGetFirstObj(void *);
extern int SCRPlayerGetWeapon(int);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern int sendArrowInfo(int);
extern void sendArrowPos(void *, int);
extern void iosInverseMatrix(void *, void *);
extern float SCRGetXZAngle(void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern float iosGetSinf(float);
extern void SCRSetLWSGeometry(int, int, void *, void *);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void transform(void *out, void *m, void *v)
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

static inline void quatToMatrix(void *m, void *q)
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
}

static inline void quatPosMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void sub4(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void add4(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void quatMul(void *d, void *a, void *b)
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void turnQuat(void *out, void *q, float angle)
{
    Vec4 turn;

    SetQuaternionByAxisRotateVWithNoRegularize(&turn, (int)-((unsigned int)(int)(angle * 32768.0f / 180.0f) << 16) >> 16, &YUnitVector);
    quatMul(out, q, &turn);
}

/* A test ball that rolls after the player's arrow, or after the player when no arrow is flying. */
void physicalOp(void)
{
    int me = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x33);
    char *target = 0;
    float speed = 0.0f;
    float accel = 3.0f;
    char *script;
    char *layout;
    int player;
    int ball;
    Vec4 pos;
    Vec4 goal;
    Vec4 diff;
    Vec4 local;
    Vec4 step;
    Matrix m;
    Matrix inv;
    Vec4 quat;

    I(GetScriptLayoutClass(me), 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(me, 1);
    script = GetScriptLayoutClass(me);
    P(script, 0x2D8) = _SCRMallocAlign(part, 0, 0x10);
    scrRunM(1);
    player = SCRGetFirstObj(&gcGlobalVar.objects);
    SCRPlayerGetWeapon(5);
    SCRPlayerGetWeapon(4);
    SCRPlayerGetWeapon(1);
    ball = _SCRSetupLWS(ScriptAnimationObjDef_BALL_STOP, 0, P(GetLayoutClass(me), 0x134), P(GetLayoutClass(me), 0x13C), me);
    layout = GetLayoutClass(ball);
    pos.q = *(s128 *)P(layout, 0x134);
    quat.q = *(s128 *)P(layout, 0x13C);
    _SCRStartLWS(ball, -1, 2, 0);
    if (player != 0)
        target = GetLayoutClass(player);
    for (;;) {
        if (player != 0) {
            float dist;
            float limit;
            float angle;
            float turn;

            if (sendArrowInfo(player) == 1) {
                sendArrowPos(&goal, player);
                dist = 100.0f;
            } else {
                goal.q = *(s128 *)P(target, 0x134);
                dist = vlen(target + 0x30);
            }
            sub4(&diff, &goal, &pos);
            if (speed < dist * ScrParam_maxSpeed->value && dist > 0.5f)
                speed += accel * gcGlobalVar.dt;
            else {
                speed += -accel * gcGlobalVar.dt;
                if (speed < 0.0f)
                    speed = 0.0f;
            }
            quatPosMatrix(&m, P(layout, 0x13C), &pos);
            __asm__("");
            vscale4(&step, &ZUnitVector, speed * gcGlobalVar.dt);
            step.f[3] = 0.0f;
            transform(&step, &m, &step);
            add4(&pos, &step, &pos);
            iosInverseMatrix(&inv, &m);
            transform(&local, &inv, &diff);
            limit = ScrParam_rotateAngleMax->value;
            angle = SCRGetXZAngle(&local) * 180.0f / 3.1415927f;
            if (ABS(angle) > limit * gcGlobalVar.dt) {
                turn = limit * gcGlobalVar.dt;
                if (angle < 0.0f)
                    turn = -turn;
            } else
                turn = angle * gcGlobalVar.dt;
            turnQuat(&quat, P(layout, 0x13C), turn);
        }
        pos.f[1] = 0.5f + ABS(iosGetSinf(gcGlobalVar.time * 8.0f) * 0.25f * speed);
        SCRSetLWSGeometry(ball, 0, &pos, &quat);
        scrRunM(1);
    }
}
