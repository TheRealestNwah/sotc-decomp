/* Runs a character's motion orientation rules: each rule whose control definitions and state
 * condition hold turns the character, changes its speed or motion, or switches to another rule
 * list. */
typedef int s128 __attribute__((mode(TI)));
typedef long long s64;

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

/* One orientation rule: conditions, state bit, kind and parameter, all DLD references. */
typedef struct {
    unsigned int checks;
    unsigned int cond;
    unsigned int kind;
    unsigned int param;
} MotOri;

typedef struct {
    int pad0;
    int bit;
    int mode;
} MotCond;

typedef struct {
    int type; /* 1 ends the list */
    char pad4[0x2C];
} ControlDef;

typedef struct {
    int flags;
    void (*callback)(void *);
} MotKind;

typedef struct {
    int w[7];
} MotState;

typedef struct {
    char pad0[0x13C];
    Vec4 *quat;
    char pad140[0x610];
    unsigned int *motOri;
    unsigned int *prevMotOri;
    char pad758[0x1D8];
    MotState x930;
    char pad94C[0x74];
    float deadZone;
    char pad9C4;
    char x9C5;
    char pad9C6[0x2D2];
    MotState xC98;
    char padCB4[0x29C];
    float wallAngle;
} CharClass;

typedef struct {
    float level;
    float y;
    float x;
    float pad;
    Vec4 dir;
} Stick;

typedef struct {
    char pad0[0x80];
    Stick stick;
    char padA0[0x60];
    int turning;
    char pad104[0x5C];
    Vec4 windSpeed;
    char pad170[0x20];
    Vec4 windDir;
    char pad1A0[0x20];
    s64 bits0;
    s64 bits1;
} CtrlStatus;

extern DldSym *DldSysUndefSymbol;
extern void *MotOriKind_TURN;
extern void *MotOriKind_GLOBAL_XP;
extern void *MotOriKind_GLOBAL_XM;
extern void *MotOriKind_GLOBAL_ZP;
extern void *MotOriKind_GLOBAL_ZM;
extern void *MotOriKind_SLOPEHEAD_TURN;
extern void *MotOriKind_WINDDIR;
extern void *MotOriKind_WINDINVDIR;
extern void *MotOriKind_WINDINVDIR_NATIVESPEED;
extern void *MotOriKind_ADD_ROOTPOS_OFFSET;
extern void *MotOriKind_SLOPETAIL_TURN;
extern void *MotOriKind_RADICON_TURN;
extern void *MotOriKind_FORCE_RADICON_MAXLEFTTURN;
extern void *MotOriKind_FORCE_RADICON_MAXRIGHTTURN;
extern void *MotOriKind_RADICON_TURN_INVERSE;
extern void *MotOriKind_MOTPLAYSPEEDUP;
extern void *MotOriKind_MOTPLAYSPEEDDOWN;
extern void *MotOriKind_MOTPLAYSPEEDDOWN2;
extern void *MotOriKind_AIRRESIST_MOVE;
extern void *MotOriKind_SLIP;
extern void *MotOriKind_NOCLIMBABLESLIP;
extern void *MotOriKind_CTRLCHANGE;
extern void *MotOriKind_WALLAVOIDTURN;
extern void *MotOriKind_WALLATTACKTURN;
extern void *MotOriKind_CURRENTOBJECTSELECTOR;

extern Vec4 XUnitVector, XUnitVectorInv, ZUnitVector, ZUnitVectorInv;
extern void iosGetRotYVector(void *, void *, float);
extern int func_0004C898(void *, CharClass *, CtrlStatus *, ControlDef *);
extern void RequestCharacterClassMotionDirection(CharClass *, void *);
extern void RequestCharacterClassMotionDirectionByGPTop(CharClass *);
extern void RequestCharacterClassMotionDirectionByGPTail(CharClass *);
extern void RequestCharacterClassRootOffset(CharClass *, void *);
extern void RequestCharacterClassMotionTurnLevel(CharClass *, float);
extern void RequestCharacterClassMotionPlaySpeedUp(CharClass *);
extern void RequestCharacterClassMotionPlaySpeedDown(CharClass *);
extern void RequestCharacterClassMotionPlaySpeedDown2(CharClass *);
extern void RequestCharacterClassWindForceMove(CharClass *);
extern void RequestCharacterClassSlip(CharClass *);
extern void RequestCharacterClassNoClimbableSlip(CharClass *);
extern void RequestCharacterClassMotionChangeWithParam(CharClass *, void *, void *, float);

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->data + ((*h >> 18) & 0xFFF) * t->type[3] : 0;
}

static inline int dldCount(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->count : 0;
}

static inline void scale4(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void normalize3(void *d, void *a)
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
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

/* The direction a rotation faces. */
static inline void quatFront(void *d, void *q)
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
                         :
                         : "r"(d), "r"(q)
                         : "memory");
}

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* Whether every control definition up to the end mark holds. */
static inline int checkDefs(void *chr, CharClass *c, CtrlStatus *s, ControlDef *p)
{
    while (p->type != 1) {
        if (func_0004C898(chr, c, s, p) == 0)
            return 0;
        p++;
    }
    return 1;
}

static inline float turnLevel(CharClass *c, float x, float neg, float pos)
{
    return (x < 0.0f ? neg : pos) * ((x < 0.0f ? -x : x) - c->deadZone) / (1.0f - c->deadZone);
}

/* A rule's state condition: whether it holds for the current state bits, or `ok` when its bit is
 * clear. */
static inline int condResult(MotCond *cond, s64 bits, int ok)
{
    s64 hit = bits & ((s64)1 << cond->bit);

    switch (cond->mode) {
    default:
    case 1:
        return hit ? 1 : ok;
    case 2:
        return hit ? 0 : ok;
    }
}

static void func_0004EFA0(void *chr, CharClass *c, CtrlStatus *s, int useCond)
{
    unsigned int *h;
    int last;
    MotState *current;
    Vec4 v;

    h = c->motOri;
restart:
    last = -1;
    if (h != 0) {
        Stick *stick = &s->stick;
        int i;
        int n = dldCount(h);
        MotOri *e = dldElem(h);
        s64 bits = s->bits0 | s->bits1;

        for (i = 0; i < n; i++, e++) {
            int ok = checkDefs(chr, c, s, dldElem(&e->checks));
            MotKind *kind;

            if (useCond) {
                MotCond *cond = dldElem(&e->cond);

                if (cond != 0) {
                    ok = condResult(cond, bits, ok);
                }
                if (ok == 0)
                    continue;
                if (cond != 0)
                    last = cond->bit;
            }
            if (ok <= 0)
                continue;
            kind = dldElem(&e->kind);
            if (kind == MotOriKind_TURN) {
                if (s->turning)
                    RequestCharacterClassMotionDirection(c, &stick->dir);
            } else if (kind == MotOriKind_GLOBAL_XP) {
                RequestCharacterClassMotionDirection(c, &XUnitVectorInv);
            } else if (kind == MotOriKind_GLOBAL_XM) {
                RequestCharacterClassMotionDirection(c, &XUnitVector);
            } else if (kind == MotOriKind_GLOBAL_ZP) {
                RequestCharacterClassMotionDirection(c, &ZUnitVectorInv);
            } else if (kind == MotOriKind_GLOBAL_ZM) {
                RequestCharacterClassMotionDirection(c, &ZUnitVector);
            } else if (kind == MotOriKind_SLOPEHEAD_TURN) {
                RequestCharacterClassMotionDirectionByGPTop(c);
            } else if (kind == MotOriKind_WINDDIR) {
                RequestCharacterClassMotionDirection(c, &s->windDir);
            } else if (kind == MotOriKind_WINDINVDIR) {
                scale3(&v, &s->windDir, -1.0f);
                normalize3(&v, &v);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_WINDINVDIR_NATIVESPEED) {
                scale3(&v, &s->windSpeed, -1.0f);
                normalize3(&v, &v);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_ADD_ROOTPOS_OFFSET) {
                float level = squareRoot(stick->level);

                scale4(&v, &stick->dir, level);
                RequestCharacterClassRootOffset(c, &v);
            } else if (kind == MotOriKind_SLOPETAIL_TURN) {
                RequestCharacterClassMotionDirectionByGPTail(c);
            } else if (kind == MotOriKind_RADICON_TURN) {
                RequestCharacterClassMotionTurnLevel(c, turnLevel(c, stick->x, 1.0f, -1.0f));
            } else if (kind == MotOriKind_FORCE_RADICON_MAXLEFTTURN) {
                RequestCharacterClassMotionTurnLevel(c, -1.0f);
            } else if (kind == MotOriKind_FORCE_RADICON_MAXRIGHTTURN) {
                RequestCharacterClassMotionTurnLevel(c, 1.0f);
            } else if (kind == MotOriKind_RADICON_TURN_INVERSE) {
                RequestCharacterClassMotionTurnLevel(c, turnLevel(c, stick->x, -1.0f, 1.0f));
            } else if (kind == MotOriKind_MOTPLAYSPEEDUP) {
                RequestCharacterClassMotionPlaySpeedUp(c);
            } else if (kind == MotOriKind_MOTPLAYSPEEDDOWN) {
                RequestCharacterClassMotionPlaySpeedDown(c);
            } else if (kind == MotOriKind_MOTPLAYSPEEDDOWN2) {
                RequestCharacterClassMotionPlaySpeedDown2(c);
            } else if (kind == MotOriKind_AIRRESIST_MOVE) {
                RequestCharacterClassWindForceMove(c);
            } else if (kind == MotOriKind_SLIP) {
                RequestCharacterClassSlip(c);
            } else if (kind == MotOriKind_NOCLIMBABLESLIP) {
                RequestCharacterClassNoClimbableSlip(c);
            } else if (kind == MotOriKind_CTRLCHANGE) {
                unsigned int *next = dldElem(&e->param);

                h = c->motOri;
                if (h != next) {
                    c->prevMotOri = h;
                    c->motOri = next;
                    h = next;
                }
                goto restart;
            } else if (kind == MotOriKind_WALLAVOIDTURN) {
                float angle = c->wallAngle < 0.0f ? -(c->wallAngle + 90.0f) : 90.0f - c->wallAngle;

                quatFront(&v, c->quat);
                iosGetRotYVector(&v, &v, angle * 0.0174532925f);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_WALLATTACKTURN) {
                float angle = c->wallAngle;

                quatFront(&v, c->quat);
                iosGetRotYVector(&v, &v, angle * 0.0174532925f);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_CURRENTOBJECTSELECTOR) {
                /* handled elsewhere */
            } else if (!(kind->flags & 1)) {
                RequestCharacterClassMotionChangeWithParam(c, kind, dldElem(&e->param), 0.0f);
            }
            if (kind->callback)
                kind->callback(chr);
        }
    }
    current = &c->xC98;
    if (last >= 0 && last == c->x930.w[0])
        *current = c->x930;
    else
        current->w[0] = -1;
    c->x9C5 = 0;
}
