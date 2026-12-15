/* Human control work: the per-frame driver that moves a human character (guards,
   the shaman) along a passage or toward an attain target, turning and accelerating it
   through script control statuses. The work holds the character matrix built from its
   quaternion and its inverse, the target direction in character space and the turn
   target positions. */
typedef int u128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } Vec4 __attribute__((aligned(16)));
typedef struct { long long d[4]; } Save;
typedef struct { int pad0; void *ctrl; } ScriptCtrlDef;
typedef struct {
    int *state;
    char *path;
    int obj;
    int w0;
    int w1;
    char *chr;
    int layout;
    void *in;
    Vec4 mtx[4];
    Vec4 inv[4];
    char padA0[0xC0 - 0xA0];
    char mp[8];
    int fC8;
    char *st;
    Vec4 fD0;
    Vec4 fE0;
    Vec4 fF0;
    Vec4 f100;
    Vec4 f110;
    char pad120[0x144 - 0x120];
    int f144;
    char pad148[8];
    Vec4 f150;
} HumanWork;

extern Vec4 fltMaxVector;
extern int *DldSysUndefSymbol;
extern ScriptCtrlDef *ScriptCtrlDef_SCRStop;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRAccel;
extern ScriptCtrlDef *ScriptCtrlDef_SCRDash;
extern void _initBaseMoveTmpWork(int, HumanWork *, char *, char *);
extern void iosInverseMatrix(Vec4 *, Vec4 *);
extern void SCRCharaTurnDirectInput(int, float);
extern void _initMovePathWork(HumanWork *, float, void *);
extern int _compPassagePos(HumanWork *);
extern void setLockPassageWork(char *, int);
extern int chkAttainExecLayout(void *, int, int, void *);
extern int calcAttainPosForAttainRange(char *, Vec4 *, Vec4 *, Vec4 *, void *, int, int);
extern float iosGetATan2fExact(float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, void *);
extern float calcProgRotRatioForMove2(HumanWork *, float);
extern void setAttainRadPathWork(void *, float);
extern void _setStopCtrlModeBaseMoveWork(void *, void *);
extern void _resetBaseMoveWork(void *, char *);

static void func_0010AE08(char *w);
static void func_0010B200(Vec4 *pos, Vec4 *dir, int noTurn, int check, HumanWork *w);
static void func_0010B680(void *a, char *p);
static void func_0010B6B0(char *p);
static void func_0010B6B8(HumanWork *w, int check);

static inline void vecSub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vecAdd(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(Vec4 *v)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
    return r;
}

/* vecLength with a memory clobber, as func_0010AE08 needs it. */
static inline float vecLengthMem(void *v)
{
    float len;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2", "memory");
    return len;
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

static inline void vecNormalize(Vec4 *v)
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
                         : : "r"(v) : "memory");
}

/* vecNormalize with separate source and destination operands. */
static inline void vecNormalizeTo(void *d, void *s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s) : "memory");
}

static inline float vecDot(Vec4 *a, Vec4 *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void vecScale(Vec4 *d, Vec4 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

static inline void applyMatrix(void *d, void *m, void *v)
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
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

/* The quatToMatrix/unitRow/matInverse inlines are shared with updateSlowLegCtrlWork in
   slow_leg_ctrl.c. */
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

static inline void unitRow(float *out)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out));
}

/* unitRow with a memory clobber, as func_0010AE08 needs it. */
static inline void unitRowMem(void *d)
{
    __asm__ __volatile__("sqc2 $vf0, 0x0(%0)\n" : : "r"(d) : "memory");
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

static inline int *dldData(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

static inline char *dldResolveRe(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void updateHumanCtrlWork(int obj, char *st, char *path)
{
    HumanWork w;
    HumanWork *p = &w;
    HumanWork *q = &w;
    Vec4 tmp;
    Save save;

    _initBaseMoveTmpWork(obj, p, st, path);
    {
        register float *m __asm__("$3") = (float *)w.mtx;
        quatToMatrix(m, (float *)(w.chr + 0x470));
        m += 12;
        unitRow(m);
    }
    matInverse((float *)q->mtx, (float *)q->mtx);
    iosInverseMatrix(q->inv, q->mtx);
    p->st = st;
    func_0010AE08((char *)p);
    SCRCharaTurnDirectInput(obj, 0.0f);
    _initMovePathWork(p, *(float *)(st + 0x34), p->mp);
    if (_compPassagePos(p)) {
        *(u128 *)(st + 0x10) = *(u128 *)q->w0;
        func_0010B6B0(st);
    }
    if (*(int *)(st + 4) == 0) {
        *(u128 *)(st + 0x10) = *(u128 *)&fltMaxVector;
        func_0010B6B0(st);
        return;
    }
    if (q->w0 == 0)
        return;
    if (q->w1 != 0) {
        float len;
        vecSub(&tmp, &p->f100, &p->f110);
        tmp.y = 0.0f;
        len = vecLength(&tmp);
        vecScale(&tmp, &tmp, 1.0f / len);
        vecDot(&tmp, &p->fD0);
        if (p->fC8 == 0)
            func_0010B200(&p->f100, &p->fE0, 0, 0, p);
        else
            func_0010B200(&p->f100, &p->fF0, 0, 0, p);
        return;
    }
    save = *(Save *)(path + 0x3E0);
    if (*(int *)(path + 0xE0) == 0)
        setLockPassageWork(path, 1);
    else
        setLockPassageWork(path, 0);
    if (*(int *)(q->chr + 0x750) == *(int *)(st + 0x20) && chkAttainExecLayout(path, q->w0, q->layout, q->chr) == 1) {
        setLockPassageWork(path, 0);
    } else if (p->f144 != 0) {
        applyMatrix(&tmp, q->mtx, &p->f150);
        tmp.y = 0.0f;
        vecNormalize(&tmp);
        func_0010B200(&p->f100, &tmp, 0, 1, p);
    } else {
        func_0010B200(&p->f100, &p->fD0, 0, 1, p);
    }
    if (*(int *)(path + 0xE0) == 0)
        *(Save *)(path + 0x3E0) = save;
}

static void func_0010AE08(char *w)
{
    Vec4 d0, d1, d2, t, p, q, r;
    float a;

    *(int *)(w + 0x144) = 0;
    unitRowMem(w + 0x150);
    applyMatrix(&t, w + 0x20, *(char **)(w + 0x18) + 0x30);
    t.y = 0.0f;
    *(float *)(w + 0x140) = vecLengthMem(&t);
    if (*(void **)(w + 0xC) == 0)
        return;
    if (*(void **)(w + 0x10) != 0) {
        *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
        vecSub(&d0, w + 0x120, *(char **)(w + 4) + 0x30);
        vecSub(&d1, *(void **)(w + 0x10), *(void **)(w + 0xC));
    } else {
        if (calcAttainPosForAttainRange(w, &r, &p, &q, *(void **)(w + 0xC), 0, 0)) {
            *(int *)(w + 0x144) = 1;
            *(u128 *)(w + 0x150) = *(u128 *)&q;
            *(u128 *)(w + 0x120) = *(u128 *)&p;
        } else {
            *(u128 *)(w + 0x120) = **(u128 **)(w + 0xC);
            *(u128 *)(w + 0x150) = *(u128 *)(*(char **)(w + 4) + 0xB0);
            __asm__ __volatile__("" ::: "memory");
            *(int *)(w + 0x144) = *(int *)(*(char **)(w + 4) + 0xA8);
        }
        vecSub(&d0, w + 0x120, *(void **)(*(char **)(w + 0x18) + 0x134));
        *(u128 *)&d1 = *(u128 *)&d0;
    }
    d0.w = 1.0f;
    d1.w = 1.0f;
    vecNormalizeTo(&d0, &d0);
    vecNormalizeTo(&d1, &d1);
    vecAdd(&d2, &d0, &d1);
    d2.w = 1.0f;
    vecNormalizeTo(&d2, &d2);
    applyMatrix(w + 0xE0, w + 0x20, &d2);
    applyMatrix(w + 0xD0, w + 0x20, &d0);
    applyMatrix(w + 0xF0, w + 0x20, &d1);
    applyMatrix(w + 0x100, w + 0x20, w + 0x120);
    applyMatrix(w + 0x110, w + 0x20, *(void **)(*(char **)(w + 0x18) + 0x134));
    *(float *)(w + 0xE4) = 0.0f;
    *(float *)(w + 0xD4) = 0.0f;
    *(float *)(w + 0xF4) = 0.0f;
    vecNormalizeTo(w + 0xE0, w + 0xE0);
    vecNormalizeTo(w + 0xD0, w + 0xD0);
    vecNormalizeTo(w + 0xF0, w + 0xF0);
    a = iosGetATan2fExact(*(float *)(w + 0xE0), *(float *)(w + 0xE8));
    *(float *)(w + 0x130) = iosGetATan2fExact(*(float *)(w + 0xD0), *(float *)(w + 0xD8));
    *(float *)(w + 0x134) = iosGetATan2fExact(*(float *)(w + 0xF0), *(float *)(w + 0xF8));
    *(float *)(w + 0x138) = a - *(float *)(w + 0x130);
    *(float *)(w + 0x13C) = distXZ(w + 0x110, w + 0x100);
}

static void func_0010B200(Vec4 *pos, Vec4 *dir, int noTurn, int check, HumanWork *w)
{
    Vec4 p;
    Vec4 d3;
    Vec4 d1;
    Vec4 v;
    Vec4 d2;
    char *path;
    int stop;
    float len, dot1, dot2, ang, a, r;

    stop = 0;
    path = w->path;
    vecSub(&d1, pos, &w->f110);
    d1.y = 0.0f;
    len = vecLength(&d1);
    vecNormalize(&d1);
    dot1 = vecDot(&d1, dir);
    vecAdd(&d2, &d1, dir);
    vecNormalize(&d2);
    dot2 = vecDot(&d2, dir);
    vecScale(&v, &d2, -(len * dot1 / dot2));
    *(u128 *)&p = *(u128 *)pos;
    vecSub(&d3, &p, &w->f110);
    d3.y = 0.0f;
    vecLength(&d3);
    vecNormalize(&d3);
    ang = iosGetATan2fExact(d3.x, d3.z);
    if (check && *(int *)(path + 0xE0) == 0 && chkAttainExecLayout(path, w->w0, w->layout, w->chr) == 1) {
        CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRStop->ctrl);
        stop = 1;
    }
    if (!stop && !noTurn)
        func_0010B6B8(w, check);
    a = ang;
    if (a > 2.7925268173217774f && *(float *)(w->chr + 0x72C) > 0.0f)
        a = -3.141592597961426f;
    else if (ang < -2.7925268173217774f && *(float *)(w->chr + 0x72C) < 0.0f)
        a = 3.141592597961426f;
    r = calcProgRotRatioForMove2(w, a);
    if (r != 0.0f) {
        if (a > 0.1396263301372528f) {
            CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRGoR->ctrl);
            SCRCharaTurnDirectInput(w->obj, r);
        } else if (a < -0.1396263301372528f) {
            CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRGoL->ctrl);
            SCRCharaTurnDirectInput(w->obj, -r);
        }
    }
}

void createHumanCtrlWork(void *w, char *ctrl, unsigned int *h, void *path)
{
    float *o = (float *)dldData(h);

    setAttainRadPathWork(path, 3.1415926f);
    func_0010B680(w, ctrl);
    _setStopCtrlModeBaseMoveWork(ctrl, dldResolveRe((unsigned int *)o));
    *(float *)(ctrl + 0x34) = o[1];
}

void deleteHumanCtrlWork(void)
{
}

void setDashHumanCtrlWork(void *st, int dash)
{
    *(int *)((char *)st + 0x30) = dash;
}

static void func_0010B680(void *a, char *p)
{
    _resetBaseMoveWork(a, p);
    *(int *)(p + 0x30) = 0;
    func_0010B6B0(p);
}

static void func_0010B6B0(char *p)
{
}

static void func_0010B6B8(HumanWork *w, int check)
{
    CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRAccel->ctrl);
    if (*(int *)(w->st + 0x30))
        CharaCtrlSetScriptCtrlStatus(w->obj, ScriptCtrlDef_SCRDash->ctrl);
}
