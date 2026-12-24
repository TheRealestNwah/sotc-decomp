/* MANAGER character control: one frame of a character's control. The pad, a script or the AI fills
 * the control data (Ctrl); the character's motion rules then check it through control definitions.
 */
#include "port.h"
#include "vu0_ext.h"
#include "manager/character_control.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* A DLD data object: the table a reference's handle points into. */
typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

/* One control definition: what to look at, the range or bits it must have, and the wanted answer.
 * Type 1 ends a list. */
typedef struct {
    int type;
    float min;
    int pad8;
    float max;
    int pad10;
    unsigned int ref;
    EE_LONG mask;
    EE_LONG value;
    int expect;
    int pad2C;
} ControlDef;

/* A rule's state condition. */
typedef struct {
    int pad0;
    int bit;
    int mode;
} MotCond;

/* One motion orientation rule. All references are DLD handles. */
typedef struct {
    unsigned int checks;
    unsigned int cond;
    unsigned int kind;
    unsigned int param;
} MotOri;

typedef struct {
    int flags;
    void (*callback)(int);
} MotKind;

typedef struct {
    int pad00[2];
    unsigned int from;
    unsigned int to;
} ControlChange;

typedef struct {
    int pad00[3];
    int count;
    ControlChange *changes;
} ControlChangeTable;

typedef struct {
    void *x0;
    char pad4[0x18];
    float x1C;
} Motion1C0;

typedef struct {
    int obj;
} SysGroup;

typedef struct {
    char pad0[0x20];
    int x20;
    char pad24[0x74];
    float x98;
} Char5F0;

typedef struct {
    char pad0[0xC0];
    char xC0[0x64];
    int x124;
    char pad128[0x30];
    float (*matrix)[4];
} LayoutClass;

/* One object of a stage set. */
typedef struct {
    char *object;
    char pad4[0x4C];
} LwsEntry;

typedef struct {
    char pad0[0x30];
    int count;
} LwsTable;

typedef struct {
    char pad0[0x11F8];
    LwsTable *table;
    int pad11FC;
    LwsEntry *entries;
} LwsOriClass;

/* One port's pad data. */
typedef struct {
    int on;
    int pad4;
    int trigger;
    int release;
    char pad10[0xE78];
    unsigned int holdFrames[32];
    unsigned int lastFrames[32];
    int xF88[2];
    char padF90[8];
} Pad;

/* The buttons a control scheme uses, as bit numbers. */
typedef struct {
    int x0, x4, x8, xC, x10, x14, x18, x1C;
} KeyMap;

typedef struct {
    int valid;
    float slope;
    unsigned EE_LONG attribute;
} SurfaceStatus;

typedef struct {
    int valid;
    float height;
} GroundStatus;

typedef struct {
    SurfaceStatus surface;
    GroundStatus ground;
} ControlCheckStatus;

typedef struct {
    char pad0[0x40];
    Vec4 point;
} ClipResult;

typedef struct {
    Vec row[4];
} Matrix;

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

extern void *MotRootDyn_PENDULUM;
extern Pad padManagerData[];
extern Vec4 XUnitVector, XUnitVectorInv, YUnitVector, ZUnitVector, ZUnitVectorInv, ZeroVector;

extern CtrlCharacter *GetCharacterClass(int);
extern LayoutClass *GetLayoutClass(int);
extern LwsOriClass *GetScrLwsOriClass(int);
extern int getAnimObjResource(unsigned int *);
extern SysGroup *isysGroupForFirst(void *, int);
extern SysGroup *isysGroupForNext(SysGroup *, int);
extern void isysGroupForExit(int, int);
extern void CopyGeometryPointer(void *, void *);
extern int GetGeometryPointerObject(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerSurfaceAttribute(void *, void *);
extern float GetGeometryPointerSurfaceSlopeDegree(void *, void *);
extern int CheckLegalCollisionGP(void *);
extern int ClipCollisionDirectCallBackOneObj(ClipResult *, Vec4 *, Vec4 *, int, int, int, int, int);
extern int SearchSubAnimation(CtrlCharacter *, void *);
extern int GetMainAnimation(int, float);
extern int GetSubAnimation(int, float);
extern int getGameClearCnt(void);
extern float iosGetACosf(float);
extern float iosGetATan2fExact(float, float);
extern void iosGetRotYVector(void *, void *, float);
extern void iosInverseMatrix(void *, void *);
extern void iosPadGetXZInputL(float *, Pad *);
extern float GetTurnYAngleFromGlobalDir(void *, void *);
extern void GetCharacterClassMotionFrontDirection(void *, CtrlCharacter *);
extern void GetCharacterClassMotionTopDirection(void *, CtrlCharacter *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern int GetDamagerClassDamageSheetType(void *);
extern float ViewIntervalClip(int, int, float);
extern int memcmp(const void *, const void *, unsigned int);
extern void ResetCharacterClassMailRelationalTriggerFlags(CtrlCharacter *, float);
extern int ResetCharacterClassCtrlRelationInfos(CtrlCharacter *);
extern void RecvCharacterObjMail(int);
extern void CheckLetter(int, void *);
extern void CheckDamageLetter(void);
extern void RequestCharacterClassAdditionMotionChange(CtrlCharacter *, void *);
extern void RequestCharacterClassMotionDirection(CtrlCharacter *, void *);
extern void RequestCharacterClassMotionDirectionByGPTop(CtrlCharacter *);
extern void RequestCharacterClassMotionDirectionByGPTail(CtrlCharacter *);
extern void RequestCharacterClassRootOffset(CtrlCharacter *, void *);
extern void RequestCharacterClassMotionTurnLevel(CtrlCharacter *, float);
extern void RequestCharacterClassMotionPlaySpeedUp(CtrlCharacter *);
extern void RequestCharacterClassMotionPlaySpeedDown(CtrlCharacter *);
extern void RequestCharacterClassMotionPlaySpeedDown2(CtrlCharacter *);
extern void RequestCharacterClassWindForceMove(CtrlCharacter *);
extern void RequestCharacterClassSlip(CtrlCharacter *);
extern void RequestCharacterClassNoClimbableSlip(CtrlCharacter *);
extern void RequestCharacterClassMotionChangeWithParam(CtrlCharacter *, void *, void *, float);

static void func_0004BAA0(float *v);
static void func_0004BC58(float *yaw, float *pitch, float *dir);
static void func_0004BF48(CtrlState *state, CtrlCharacter *c, CtrlInput *input, float dt);
static int func_0004C898(int chr, CtrlCharacter *c, Ctrl *ctrl, ControlDef *def);
static int func_0004E5F8(ControlCheckStatus *status, ControlDef *def);
static void func_0004E880(int chr, CtrlCharacter *c, Ctrl *ctrl, int useCond);
static void func_0004EFA0(int chr, CtrlCharacter *c, Ctrl *ctrl, int useCond);
static void func_0004F910(int chr, int layout, KeyMap *map, int second, float dt);

/* The control data of a character nobody controls. */
#define FRONT {0.0f, 0.0f, 1.0f, 0.0f}
#define NO_INPUT {0.0f, -0.0f, 0.0f, 30, FRONT}
#define NO_STATE                                                       \
    {0,     0.0f,  {0},  FRONT, FRONT, FRONT, 0.0f,  0.0f, 0.0f, 0.0f, \
     FRONT, FRONT, 0.0f, 0.0f,  {0},   FRONT, FRONT, 0.0f, -1}
static CtrlInput D_00136780 = NO_INPUT;
static CtrlState D_00136800 = NO_STATE;
static Ctrl D_001368C0 = {NO_INPUT, NO_INPUT, NO_STATE, 0, 0, {{-1}}, 0};
static int D_00136AB0 = 1;
static int D_00136AB4 = 0;
static ScriptControlButtonCallBack D_00136AB8 = {{-1}};
static int D_00136AD4 = 0;
static int D_00136AD8 = 0;
static int D_00136ADC = 0; /* the first pad's input differs from none */
static int D_00136AE0 = 0; /* holds the player's R1 down */

#define ABS(x) ((x) < 0 ? -(x) : (x))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define SGN(x) ((x) < 0.0f ? -1.0f : 1.0f)
#define AXIS(x, m, th) (FABS(x) < (th) ? 0.0f : SGN(x) * ((FABS(x) - (th)) * ((m) / ((m) - (th)))))
#define BIT(f, n) ((int)((f) >> (n)) & 1)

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

static inline void quatToMatrix(void *m, void *q)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         :
                         : "r"(q), "r"(m));
#endif
}

static inline void quatMatrix(Matrix *m, void *q)
{
    ASM_BARRIER(""); /* one more statement gives the pointers the Original's registers */
    quatToMatrix(m, q);
#ifdef TARGET_PC
    {
        vu0_store((char *)(&m->row[3]), 0);
    }
#else
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(&m->row[3]) : "memory");
#endif
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(position));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
#endif
}

static inline void rotate(void *d, void *q, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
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
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         :
                         : "r"(q), "r"(v)
                         : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store((char *)(d), 10);
    }
#else
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d)
                         : "memory");
#endif
}

/* Sets up an additional motion channel for the gaze. */
void InitGazeAddChannelDef(int *g, int res)
{
    g[2] = getAnimObjResource((unsigned int *)res);
    g[3] = res;
    g[1] = 0;
    g[0] = 0;
}

/* Turns a vector into its main axis, with the same length. */
static void func_0004BAA0(float *v)
{
    float len = vu0_length3(v);

    if (ABS(v[0]) > ABS(v[1]) && ABS(v[0]) > ABS(v[2])) {
        v[0] = v[0] < 0 ? -len : len;
        v[1] = v[2] = 0;
    } else if (ABS(v[1]) > ABS(v[0]) && ABS(v[1]) > ABS(v[2])) {
        v[1] = v[1] < 0 ? -len : len;
        v[0] = v[2] = 0;
    } else {
        v[2] = v[2] < 0 ? -len : len;
        v[0] = v[1] = 0;
    }
}

/* The yaw and pitch of a direction, in degrees; each is left alone when the direction is along the
 * other axis. */
static void func_0004BC58(float *yaw, float *pitch, float *dir)
{
    float w[4] __attribute__((aligned(16)));
    float v[4] __attribute__((aligned(16)));
    float *pv;

    *(s128 *)v = *(s128 *)dir;
    *(s128 *)w = *(s128 *)dir;
    if (FABS(v[1]) - 1.0f < 0.0f ? FABS(v[1]) - 1.0f < -0.001f : FABS(v[1]) - 1.0f > 0.001f) {
        v[1] = 0.0f;
#ifdef TARGET_PC
        pv = v;
#else
        __asm__ __volatile__("addiu %0, $29, 0x10" : "=r"(pv));
#endif
        vu0_unit3(pv);
        *yaw = iosGetATan2fExact(v[0], v[2]) * 57.29578f;
    }
    if (FABS(w[0]) - 1.0f < 0.0f ? FABS(w[0]) - 1.0f < -0.001f : FABS(w[0]) - 1.0f > 0.001f) {
        w[0] = 0.0f;
#ifdef TARGET_PC
        vu0_unit3(w);
#else
        __asm__ __volatile__("lqc2 vf5, 0x0($29)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             :
                             :
                             : "memory");
        __asm__ __volatile__("sqc2 vf5, 0x0($29)" : : : "memory");
#endif
        *pitch = iosGetATan2fExact(w[1], w[2]) * 57.29578f;
    }
}

/* Fills state with a character's motion, tilt, velocity and damage direction, in the character's
 * own frame. */
static void func_0004BF48(CtrlState *state, CtrlCharacter *c, CtrlInput *input, float dt)
{
    void *rotation = c->rotation;
    Matrix toLocal;
    Vec up;
    Vec unit;

    *state = D_00136800;
    if (input->level > 0.009999998f) {
        float turn = GetTurnYAngleFromGlobalDir(c->rotation, input->dir);

        state->turn = turn;
        state->turning = 1;
    }
    vu0_axisY(&up, rotation);
    state->x4C = iosGetACosf(up.y) * 57.29578f;
    quatMatrix(&toLocal, rotation);
    vu0_invert(&toLocal, &toLocal);
    vu0_apply(state->x10, &toLocal, c->body->x30);
    vu0_apply(state->x20, &toLocal, c->body);
    func_0004BAA0(state->x10);
    func_0004BAA0(state->x20);
    {
        char *velocity = (char *)c->body;
        float square = vu0_lengthSq3((float *)velocity);

        state->x74 = square;
        if (square > 0.0000999999902f) {
            float length = vu0_sqrt(square);

            vu0_scale4(state->x60, velocity, -1.0f / length);
            vu0_apply(state->velocity, &toLocal, velocity);
            vu0_scale4(&unit, state->velocity, 1.0f / length);
            state->x70 = iosGetATan2fExact(unit.x, unit.z) * 57.29578f;
        } else {
            *(s128 *)state->x60 = ZUnitVector.q;
            *(s128 *)state->velocity = ZeroVector.q;
            state->x70 = 0;
        }
    }
    {
        char *velocity = (char *)c->body->x70;
        float square = vu0_lengthSq3((float *)velocity);

        if (square > 0.0000999999902f) {
            float length = vu0_sqrt(square);
            float inverse = 1.0f / length;

            vu0_scale4(state->windDir, velocity, inverse);
            vu0_apply(state->wind, &toLocal, velocity);
            vu0_scale3(state->wind, state->wind, -1.0f);
            vu0_scale4(&unit, state->wind, inverse);
            state->xA0 = iosGetATan2fExact(unit.x, unit.z) * 57.29578f;
        } else {
            *(s128 *)state->windDir = ZeroVector.q;
            *(s128 *)state->wind = ZeroVector.q;
            state->xA0 = 0;
        }
    }
    if (c->x35D != 0) {
        state->x40 = vu0_lengthSq3((float *)(c->x540));
        vu0_apply(state->x30, &toLocal, c->x540);
    }
    if (*(unsigned char *)&c->x35D != 0) {
        Matrix toMotion;
        Vec down;
        Vec motion;
        Vec front;
        Vec top;

        state->x48 = 0;
        state->x44 = -90.0f;
        vu0_scale3(&unit, &YUnitVector, -1.0f);
        GetCharacterClassMotionFrontDirection(&front, c);
        GetCharacterClassMotionTopDirection(&top, c);
        GetQuaternionByAxisDirZY(&motion, &front, &top);
        quatMatrix(&toMotion, &motion);
        vu0_invert(&toMotion, &toMotion);
        vu0_apply(&down, &toMotion, &unit);
        func_0004BC58(&state->x48, &state->x44, &down.x);
    }
    if (c->x529 != 0) {
        Matrix toRoot;
        Vec turned;
        Vec axis;

        vu0_quatMul(&turned, c->x4B0, rotation);
        quatMatrix(&toRoot, &turned);
        vu0_invert(&toRoot, &toRoot);
        vu0_apply(&axis, &toRoot, c->body->x40);
        state->xB8 = iosGetACosf(axis.y) * 57.29578f;
    } else {
        state->xB8 = 0;
    }
    {
        CtrlDamage *damager = &c->damage;

        switch (damager->type) {
        case 3:
            state->xA8 = 1;
            break;
        case 1:
            state->xA4 = GetDamagerClassDamageSheetType(damager);
            break;
        }
        if (damager->type == 1 || damager->type == 3) {
            Vec position;
            Vec direction;

            GetGeometryPointerPosition(&position, damager->ground);
            placementMatrix(&toLocal, rotation, c->position);
            iosInverseMatrix(&toLocal, &toLocal);
            vu0_apply(&position, &toLocal, &position);
            vu0_normalize3((float *)&direction, (float *)&position);
            func_0004BC58(&state->xAC, &state->xB0, &direction.x);
        }
    }
}

#define RANGE(x, lo, hi, noLo, noHi)        \
    {                                       \
        int above;                          \
        int below;                          \
        above = noLo ? 1 : lo <= x ? 1 : 0; \
        below = noHi ? 1 : x <= hi ? 1 : 0; \
        result = above && below;            \
    }
#define RANGE_GT(x, lo, hi, noLo, noHi)     \
    {                                       \
        int above;                          \
        int below;                          \
        above = noLo ? 1 : lo < x ? 1 : 0;  \
        below = noHi ? 1 : x <= hi ? 1 : 0; \
        result = above && below;            \
    }
#define RANGE_IN(x, lo, hi, noLo, noHi)    \
    {                                      \
        int above;                         \
        int below;                         \
        above = noLo ? 1 : lo < x ? 1 : 0; \
        below = noHi ? 1 : x < hi ? 1 : 0; \
        result = above && below;           \
    }

/* All bits of the mask given by value, or any of them when value is negative. */
#define TEST_MASK(x)               \
    {                              \
        EE_LONG hit = (x) & mask;     \
        if (value < 0) {           \
            if (hit)               \
                result = 1;        \
        } else if (hit == value) { \
            result = 1;            \
        }                          \
    }

static inline int inRange(float x, float min, float max)
{
    float none = -10000.0f;
    int above = min < none ? 1 : min <= x ? 1 : 0;
    int below = max < none ? 1 : x <= max ? 1 : 0;

    return above && below;
}

static inline int inRangeSq(float x, float min, float max)
{
    int above;
    int below;

    above = min < 0.0f ? 1 : min * min <= x ? 1 : 0;
    below = max < 0.0f ? 1 : x <= max * max ? 1 : 0;
    return above && below;
}

/* The layout of an attached object, or of the first attached part of a stage set. */
static inline LayoutClass *partLayout(int obj)
{
    LwsOriClass *lws = GetScrLwsOriClass(obj);
    LayoutClass *result = 0;
    LayoutClass *layout;
    LwsEntry *e;
    int i;

    if (lws != 0) {
        e = lws->entries;
        for (i = 0; i < lws->table->count; i++, e++) {
            if (e->object != 0 && *(int *)(e->object + 0x144) != 0) {
                result = (LayoutClass *)(e->object + 0x20);
                break;
            }
        }
    } else {
        layout = GetLayoutClass(obj);
        result = layout;
        if (layout->x124 == 0) {
            result = 0;
        }
    }
    return result;
}

/* Whether obj is attached to self (any part of it for a stage set). */
static inline int isAttachedTo(int self, int obj)
{
    int found = 0;
    LayoutClass *layout = GetLayoutClass(obj);

    if (layout->x124 != 0) {
        LwsOriClass *lws = GetScrLwsOriClass(self);
        int parent = GetGeometryPointerObject(layout->xC0);

        if (lws != 0) {
            LwsEntry *e = lws->entries;
            LayoutClass *target = GetLayoutClass(parent);
            int i;

            for (i = 0; i < lws->table->count; i++, e++) {
                if (e->object != 0 && (LayoutClass *)(e->object + 0x20) == target) {
                    found = 1;
                    break;
                }
            }
        } else {
            if (parent == self)
                found = 1;
        }
    }
    return found;
}

/* Decides one control definition: a condition on the character's or control's current state (a
 * range, a set of attribute bits, a motion and so on) and whether it should hold. */
static int func_0004C898(int chr, CtrlCharacter *c, Ctrl *ctrl, ControlDef *def)
{
    Motion1C0 *motion = (Motion1C0 *)&c->x1C0;
    CtrlDamage *damage = &c->damage;
    CtrlState *state = &ctrl->state;
    float max = def->max;
    float min = def->min;
    float minSq = min * min;
    float maxSq = max * max;
    int noMax = max < -10000.0f;
    int noMin = min < -10000.0f;
    int noMaxAngle = max < -180.0f;
    int noMinAngle = min < -180.0f;
    int noMaxSize = max < 0.0f;
    int noMinSize = min < 0.0f;
    EE_LONG mask = def->mask;
    EE_LONG value = def->value;
    void *ref = dldElem(&def->ref);
    int result = 0;
    int expect = def->expect;
    CtrlInput *input = &ctrl->prev;
    EE_LONG attr0[2] __attribute__((aligned(16)));
    EE_LONG attr1[2] __attribute__((aligned(16)));
    EE_LONG attr2[2] __attribute__((aligned(16)));
    EE_LONG attr3[2] __attribute__((aligned(16)));
    int invalid = 0;

    switch (def->type) {
    case 0x4F:
        if (c->xDEC)
            result = 1;
        break;
    case 0x37:
        if (c->x111C[(int)mask] == ref)
            result = 1;
        break;
    case 0x38: {
        EE_LONG bit = 1LL << ((MotCond *)ref)->bit;

        if (ctrl->scriptBits & bit)
            result = 1;
    } break;
    case 0x39: {
        EE_LONG bit = 1LL << ((MotCond *)ref)->bit;

        if (ctrl->outsideBits & bit)
            result = 1;
    } break;
    case 0x4C: {
        SysGroup *node;
        int obj = 0;

        for (node = isysGroupForFirst(&c->x10E4, 0); node != 0; node = isysGroupForNext(node, 0)) {
            LayoutClass *layout;

            obj = node->obj;
            layout = partLayout(obj);
            if (layout != 0) {
                if (isAttachedTo(chr, obj)) {
                    GetGeometryPointerSurfaceAttribute(attr0, layout->xC0);
                    TEST_MASK(attr0[0]);
                } else {
                    invalid = 1;
                }
                break;
            }
        }
        if (obj != 0)
            isysGroupForExit(obj, 0);
    } break;
    case 0x34:
        if (c->xA24)
            result = 1;
        break;
    case 0x35:
        if (c->x438 == MotRootDyn_PENDULUM && c->xC2B)
            result = 1;
        break;
    case 0x4A:
        if (c->x5E2) {
            if (c->x5C4 <= motion->x1C || (c->x5E0 && c->x5D8 <= motion->x1C))
                result = 1;
        }
        break;
    case 0x4B:
        if (c->x5E2) {
            if (motion->x1C <= c->x5C8 || (c->x5E1 && motion->x1C <= c->x5DC))
                result = 1;
        }
        break;
    case 0x46:
        if (c->x9C5)
            result = 1;
        break;
    case 0x45:
        if (chr != c->controller || ctrl->x1EC)
            result = 1;
        break;
    case 0x48:
        if (c->x9C5) {
            GetGeometryPointerSurfaceAttribute(attr1, c->ground);
            TEST_MASK(attr1[0]);
        }
        break;
    case 0x2F:
        result = c->x530;
        break;
    case 0x1E:
        if (c->x35F)
            result = 1;
        break;
    case 0x49:
        if (c->controller) {
            if (GetCharacterClass(c->controller)->orients == ref)
                result = 1;
        }
        break;
    case 0x47: {
        int target = GetCharacterClass(chr)->target;

        if (target == chr) {
            invalid = 1;
        } else {
            CtrlCharacter *other = GetCharacterClass(target);

            if (other != 0) {
                if (other->orients == ref)
                    result = 1;
            } else {
                invalid = 1;
            }
        }
    } break;
    case 0x56: {
        int target = GetCharacterClass(chr)->target;

        if (target == chr) {
            invalid = 1;
        } else {
            CtrlCharacter *other = GetCharacterClass(target);

            if (other != 0) {
                if (other->x1C0 == ref)
                    result = 1;
            } else {
                invalid = 1;
            }
        }
    } break;
    case 0x58:
        if (state->xA8) {
            GetGeometryPointerSurfaceAttribute(attr2, damage->ground);
            TEST_MASK(attr2[0]);
        }
        break;
    case 0x5B:
        if (state->xA8) {
            if (mask == 1)
                result = damage->kind == 1 || damage->kind == 3;
            else if (mask == 0)
                result = damage->kind == 5 || damage->kind == 0 || damage->kind == 2 ||
                         damage->kind == 4;
            else
                result = mask == damage->kind;
        }
        break;
    case 0x5C: {
        EE_LONG kind = damage->kind;

        if (state->xA8) {
            if (mask == 0)
                result = kind == 5 || kind == 0;
            else if (mask == 1)
                result = kind == 1 || kind == 3 || kind == 2 || kind == 4;
        }
    } break;
    case 0x57:
        if (state->xA4 == mask)
            result = 1;
        break;
    case 0x61:
        if (c->x531)
            result = 1;
        break;
    case 0x60:
        if (c->x10A6)
            result = 1;
        break;
    case 0x62:
        result = getGameClearCnt() >= (int)mask;
        break;
    case 0x59:
        if (state->xA8 || state->xA4 != -1) {
            RANGE(state->xAC, min, max, noMin, noMax);
        }
        break;
    case 0x5A:
        if (state->xA8 || state->xA4 != -1) {
            RANGE(state->xB0, min, max, noMin, noMax);
        }
        break;
    case 0x4:
        TEST_MASK(c->x690);
        break;
    case 0x23:
        if (c->xF3C) {
            TEST_MASK(c->xF40);
        }
        break;
    case 0x27:
        if (c->xFBC) {
            GetGeometryPointerSurfaceAttribute(attr3, c->xF70);
            TEST_MASK(attr3[0]);
        }
        break;
    case 0xC:
        RANGE(state->x74, minSq, maxSq, noMin, noMax);
        break;
    case 0xE:
        result = inRange(state->velocity[0], min, max);
        break;
    case 0xF:
        result = inRange(state->velocity[1], min, max);
        break;
    case 0x10:
        result = inRange(state->velocity[2], min, max);
        break;
    case 0xD:
        result = inRange(state->x70, min, max);
        break;
    case 0x11:
        RANGE(c->x518, minSq, maxSq, noMin, noMax);
        break;
    case 0x13:
        result = inRange(state->wind[0], min, max);
        break;
    case 0x14:
        result = inRange(state->wind[1], min, max);
        break;
    case 0x15:
        result = inRange(state->wind[2], min, max);
        break;
    case 0x12:
        result = inRange(state->xA0, min, max);
        break;
    case 0x2D: {
        CharFD0 *p = &c->xFD0;

        if (p->x0)
            result = inRangeSq(p->x4, min, max);
    } break;
    case 0x2E: {
        CharFD0 *p = &c->xFD0;

        if (p->x0)
            result = inRange(p->x8, min, max);
    } break;
    case 0x26:
        if (c->xFBC)
            result = 1;
        break;
    case 0x28:
        if (c->xFBC) {
            float degree = GetGeometryPointerSurfaceSlopeDegree(c->xF70, &ZeroVector);

            RANGE(degree, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x36:
        if (c->orients == ref)
            result = 1;
        break;
    case 0x54:
        if (motion->x0 == ref)
            result = 1;
        break;
    case 0x55:
        if (SearchSubAnimation(c, ref) >= 0)
            result = 1;
        break;
    case 0x32:
        if (c->xF3C) {
            if (GetCharacterClass(GetGeometryPointerObject(c->xEF0))->orients == ref)
                result = 1;
        }
        break;
    case 0x33:
        if (c->xFBC) {
            if (GetCharacterClass(GetGeometryPointerObject(c->xF70))->orients == ref)
                result = 1;
        }
        break;
    case 0x40:
        RANGE_GT(input->level, minSq, maxSq, noMinSize, noMaxSize);
        break;
    case 0x42:
        RANGE_GT(input->x, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x43:
        RANGE_GT(input->y, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x44:
        RANGE_GT((float)input->mode, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x41:
        if (state->turning == 0) {
            result = 1;
        } else {
            RANGE(state->turn, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x53:
        RANGE(state->x4C, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x2:
        if (c->x124) {
            RANGE(c->x6B4, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x3:
        if (c->x124) {
            RANGE(c->x6B8, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x4D:
        if (c->x124) {
            RANGE(c->x6BC, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x4E:
        if (c->x124) {
            RANGE(c->x6C0, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x22:
        if (c->xF3C) {
            RANGE(c->xF48, min, max, noMin, noMax);
        }
        break;
    case 0x25:
        if (c->xF3C)
            result = inRange(c->xF4C, min, max);
        break;
    case 0x24:
        if (c->xF3C) {
            RANGE(c->xF50, min, max, noMin, noMax);
        }
        break;
    case 0x16:
        if (c->x610) {
            RANGE(c->x624, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x17:
        if (c->x670) {
            RANGE(c->x67C, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x18:
        if (c->x670) {
            TEST_MASK(c->x680);
        }
        break;
    case 0x1A:
        if (c->x610) {
            result = c->x68C > 0;
            invalid = c->x68C == 0;
        } else {
            invalid = 1;
        }
        break;
    case 0x20:
        result = c->xA94 == 0;
        break;
    case 0x21:
        result = c->xA95 == 0;
        break;
    case 0x1C:
        if (c->xED0) {
            RANGE(c->xEDC, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x1B:
        if (c->xE70) {
            RANGE(c->xE88, min, max, noMin, noMax);
        }
        break;
    case 0x1D:
        if (c->xE70) {
            float x = c->xEE8;

            RANGE(x, minSq, maxSq, noMinAngle, noMaxAngle);
        }
        break;
    case 0x19:
        if (c->x124) {
            Char5F0 *p = (Char5F0 *)((char *)c + 0x5F0);

            if (p->x20) {
                float x = p->x98;

                RANGE(x, minSq, maxSq, noMinAngle, noMaxAngle);
            }
        }
        break;
    case 0x64:
        result = c->x535;
        break;
    case 0x3B:
        if (c->x35D) {
            RANGE(c->x51C, min, max, noMin, noMax);
        }
        break;
    case 0x3E:
        RANGE(c->x520, min, max, noMin, noMax);
        break;
    case 0x50:
        if (c->x361) {
            RANGE(c->x51C, min, max, noMin, noMax);
        }
        break;
    case 0x51:
        if (c->x362) {
            RANGE(c->x10C4, min, max, noMin, noMax);
        }
        break;
    case 0x52:
        if (c->x362) {
            RANGE(c->x10CC, min, max, noMin, noMax);
        }
        break;
    case 0x29:
        if (c->x35D)
            result = inRange(state->x30[0], min, max);
        break;
    case 0x2A:
        if (c->x35D)
            result = inRange(state->x30[1], min, max);
        break;
    case 0x2B:
        if (c->x35D)
            result = inRange(state->x30[2], min, max);
        break;
    case 0x2C:
        if (c->x35D)
            result = inRangeSq(state->x40, min, max);
        break;
    case 0x3F:
        if (c->x35E)
            result = 1;
        break;
    case 0x3C:
        if (c->x35D) {
            RANGE(state->x48, min, max, noMin, noMax);
        }
        break;
    case 0x3D:
        if (c->x35D) {
            RANGE(state->x44, min, max, noMin, noMax);
        }
        break;
    case 0x3A:
        if (c->x35C) {
            if (mask < 0) {
                result = 1;
            } else {
                TEST_MASK(c->x698);
            }
        }
        break;
    case 0x63:
        if (c->x539)
            result = 1;
        break;
    case 0xB:
        RANGE_IN(c->body->x88, min, max, noMin, noMax);
        break;
    case 0x5:
        RANGE_IN(state->x10[0], min, max, noMin, noMax);
        break;
    case 0x6:
        RANGE_IN(state->x10[1], min, max, noMin, noMax);
        break;
    case 0x7:
        RANGE_IN(state->x10[2], min, max, noMin, noMax);
        break;
    case 0x8:
        RANGE_IN(state->x20[0], min, max, noMin, noMax);
        break;
    case 0x9:
        RANGE_IN(state->x20[1], min, max, noMin, noMax);
        break;
    case 0xA:
        RANGE_IN(state->x20[2], min, max, noMin, noMax);
        break;
    case 0x67:
        if (input->trigger20)
            result = 1;
        break;
    case 0x68:
        if (input->on24) {
            RANGE_GT(input->hold28, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x69:
        if (input->release2C) {
            RANGE_GT(input->last30, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6C:
        if (input->trigger34)
            result = 1;
        break;
    case 0x6D:
        if (input->on38) {
            RANGE_GT(input->hold3C, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6E:
        if (input->release40) {
            RANGE_GT(input->last44, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6F:
        if (input->trigger48)
            result = 1;
        break;
    case 0x70:
        if (input->on4C) {
            RANGE_GT(input->hold50, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x71:
        if (input->release54) {
            RANGE_GT(input->last58, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x72:
        if (input->trigger5C)
            result = 1;
        break;
    case 0x73:
        if (input->on60) {
            RANGE_GT(input->hold64, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x74:
        if (input->release68) {
            RANGE_GT(input->last6C, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x81:
        if (BIT(input->flags, 0))
            result = 1;
        break;
    case 0x82:
        if (input->on70) {
            RANGE_GT(input->hold74, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x65:
        if (BIT(input->flags, 3))
            result = 1;
        break;
    case 0x6A:
        if (BIT(input->flags, 1))
            result = 1;
        break;
    case 0x66:
        if (BIT(input->flags, 4))
            result = 1;
        break;
    case 0x6B:
        if (BIT(input->flags, 2))
            result = 1;
        break;
    case 0x7E:
        if (BIT(input->flags, 5))
            result = 1;
        break;
    case 0x7F:
        if (BIT(input->flags, 6))
            result = 1;
        break;
    case 0x80:
        if (BIT(input->flags, 7))
            result = 1;
        break;
    case 0x83:
        if (BIT(input->flags, 8))
            result = 1;
        break;
    case 0x75:
        if (BIT(input->flags, 9))
            result = 1;
        break;
    case 0x76:
        if (BIT(input->flags, 10))
            result = 1;
        break;
    case 0x78:
        if (BIT(input->flags, 12))
            result = 1;
        break;
    case 0x7A:
        if (BIT(input->flags, 14))
            result = 1;
        break;
    case 0x7C:
        if (BIT(input->flags, 16))
            result = 1;
        break;
    case 0x77:
        if (BIT(input->flags, 11))
            result = 1;
        break;
    case 0x79:
        if (BIT(input->flags, 13))
            result = 1;
        break;
    case 0x7B:
        if (BIT(input->flags, 15))
            result = 1;
        break;
    case 0x7D:
        if (BIT(input->flags, 17))
            result = 1;
        break;
    }
    if (invalid)
        return 0;
    return expect ? result != 0 : result == 0;
}

/* The control definitions that only need a ground status. */
static int func_0004E5F8(ControlCheckStatus *status, ControlDef *def)
{
    int type = def->type;
    int r = 0;
    GroundStatus *ground = &status->ground;
    EE_LONG match = def->value;
    float max = def->max;
    float min = def->min;
    int inv = def->expect;
    unsigned EE_LONG mask = def->mask;
    int lo, hi;

    switch (type) {
    case 4:
        if (status->surface.valid != 0) {
            unsigned EE_LONG m = status->surface.attribute & mask;
            if (match < 0) {
                if (m != 0) {
                    r = 1;
                }
            } else if (m == match) {
                r = 1;
            }
        }
        break;
    case 2:
        if (status->surface.valid != 0) {
            lo = 1;
            if (!(min < -180.0f) && !(min <= status->surface.slope)) {
                lo = 0;
            }
            hi = 1;
            if (!(max < -180.0f) && !(status->surface.slope <= max)) {
                hi = 0;
            }
            r = lo && hi;
        }
        break;
    case 0x51:
        if (ground->valid != 0) {
            lo = 1;
            if (!(min < -10000.0f) && !(min <= ground->height)) {
                lo = 0;
            }
            hi = 1;
            if (!(max < -10000.0f) && !(ground->height <= max)) {
                hi = 0;
            }
            r = lo ? hi : 0;
        }
        break;
    }
    return inv ? r : !r;
}

/* Reads what the control definitions need about the surface and height of a geometry pointer. */
void GetControlCheckStatusFromGP(ControlCheckStatus *status, char *gp)
{
    Vec4 position;
    ClipResult result;
    Vec4 end;
    unsigned EE_LONG attribute;
    GroundStatus *ground = &status->ground;

    status->surface.valid = 0;
    ground->valid = 0;
    if (gp == 0)
        return;
    if (CheckLegalCollisionGP(gp)) {
        STORE_LOW64(GetGeometryPointerSurfaceAttribute, attribute, gp);
        status->surface.valid = 1;
        status->surface.attribute = attribute;
        status->surface.slope = GetGeometryPointerSurfaceSlopeDegree(gp, &ZeroVector);
    }
    if (*(int *)(gp + 0x30) == 10) {
        GetGeometryPointerPosition(&position, gp);
        ground->valid = 1;
        end.q = position.q;
        end.v.y += -1000.0f;
        if (ClipCollisionDirectCallBackOneObj(&result, &position, &end,
                                              GetGeometryPointerObject(gp), 0, 0, 0, 0))
            ground->height = position.v.y - result.point.v.y;
        else
            ground->height = position.v.y - end.v.y;
    }
}

/* Whether every control definition up to the end mark holds. */
static inline int checkDefs(int chr, CtrlCharacter *c, Ctrl *ctrl, ControlDef *p)
{
    while (p->type != 1) {
        if (func_0004C898(chr, c, ctrl, p) == 0)
            return 0;
        p++;
    }
    return 1;
}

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

/* dldElem with the offset mask in a variable. */
static inline void *dldElemMask(unsigned int *h, unsigned int mask)
{
    unsigned int off = *h & mask;
    DldSym *t = off != 0 ? *(DldSym **)((char *)h - off) : 0;

    return t != 0 && t != DldSysUndefSymbol ? t->data + ((*h >> 18) & 0xFFF) * t->type[3] : 0;
}

/* Requests the additional motions whose rules hold. The Original keeps the reference mask in $s3,
 * ahead of the loop count. */
static void func_0004E880(int chr, CtrlCharacter *c, Ctrl *ctrl, int useCond)
{
    unsigned int *h = c->orients;
    int n;
    MotOri *e;
    EE_LONG bits;
    register unsigned int mask REGPIN("$19");
    int i;

    if (h == 0)
        return;
    n = dldCount(h + 1);
    e = dldElem(h + 1);
    bits = ctrl->scriptBits | ctrl->outsideBits;
    if (n > 0) {
        mask = 0x3FFFF;
        for (i = n; i != 0; i--, e++) {
            int ok = checkDefs(chr, c, ctrl, dldElemMask(&e->checks, mask));

            if (useCond) {
                MotCond *cond = dldElemMask(&e->cond, mask);

                if (cond != 0)
                    ok = condResult(cond, bits, ok);
            }
            if (ok > 0)
                RequestCharacterClassAdditionMotionChange(c, dldElemMask(&e->kind, mask));
        }
    }
}

static inline int condMatch(MotCond *c, EE_LONG bit)
{
    EE_LONG hit;

    if (c == 0)
        return 0;
    hit = bit & ((EE_LONG)1 << c->bit);
    switch (c->mode) {
    default:
    case 1:
        return hit != 0;
    case 2:
        return 0;
    }
}

static inline int findKind(MotOri *e, int n, int state)
{
    int result = 0;
    EE_LONG bit = (EE_LONG)1 << state;

    while (n-- != 0) {
        MotCond *c = dldElem(&e->cond);
        unsigned int *kp = &e->kind;

        if (condMatch(c, bit) > 0) {
            void *kind = dldElem(kp);

            if (!(kind == MotOriKind_TURN || kind == MotOriKind_GLOBAL_XP ||
                  kind == MotOriKind_GLOBAL_XM || kind == MotOriKind_GLOBAL_ZP ||
                  kind == MotOriKind_GLOBAL_ZM || kind == MotOriKind_SLOPEHEAD_TURN ||
                  kind == MotOriKind_WINDDIR || kind == MotOriKind_WINDINVDIR ||
                  kind == MotOriKind_WINDINVDIR_NATIVESPEED ||
                  kind == MotOriKind_ADD_ROOTPOS_OFFSET || kind == MotOriKind_SLOPETAIL_TURN ||
                  kind == MotOriKind_RADICON_TURN || kind == MotOriKind_FORCE_RADICON_MAXLEFTTURN ||
                  kind == MotOriKind_FORCE_RADICON_MAXRIGHTTURN ||
                  kind == MotOriKind_RADICON_TURN_INVERSE || kind == MotOriKind_MOTPLAYSPEEDUP ||
                  kind == MotOriKind_MOTPLAYSPEEDDOWN || kind == MotOriKind_MOTPLAYSPEEDDOWN2 ||
                  kind == MotOriKind_AIRRESIST_MOVE || kind == MotOriKind_SLIP ||
                  kind == MotOriKind_NOCLIMBABLESLIP || kind == MotOriKind_CTRLCHANGE ||
                  kind == MotOriKind_WALLAVOIDTURN || kind == MotOriKind_WALLATTACKTURN)) {
                if (kind != MotOriKind_CURRENTOBJECTSELECTOR) {
                    result = (int)kind;
                }
            }
        }
        e++;
    }
    return result;
}

int PredictMotionOrientByScriptCtrl(int chr, int state)
{
    CtrlCharacter *c = GetCharacterClass(chr);

    if (c != 0) {
        unsigned int *h = c->orients;

        if (h != 0) {
            int n = dldCount(h);
            MotOri *e = dldElem(h);

            return findKind(e, n, state);
        }
    }
    return 0;
}

static inline float turnLevel(CtrlCharacter *c, float x, float neg, float pos)
{
    return (x < 0.0f ? neg : pos) * ((x < 0.0f ? -x : x) - c->deadZone) / (1.0f - c->deadZone);
}

/* Runs the character's motion orientation rules: each rule whose control definitions and state
 * condition hold turns it, changes its speed or motion, or switches to another rule list. */
static void func_0004EFA0(int chr, CtrlCharacter *c, Ctrl *ctrl, int useCond)
{
    unsigned int *h;
    int last;
    ScriptControlButtonCallBack *current;
    Vec4 v;

    h = c->orients;
restart:
    last = -1;
    if (h != 0) {
        CtrlInput *input = &ctrl->prev;
        int i;
        int n = dldCount(h);
        MotOri *e = dldElem(h);
        s64 bits = ctrl->scriptBits | ctrl->outsideBits;

        for (i = 0; i < n; i++, e++) {
            int ok = checkDefs(chr, c, ctrl, dldElem(&e->checks));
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
                if (ctrl->state.turning)
                    RequestCharacterClassMotionDirection(c, &input->dir);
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
                RequestCharacterClassMotionDirection(c, &ctrl->state.windDir);
            } else if (kind == MotOriKind_WINDINVDIR) {
                vu0_scale3(&v, &ctrl->state.windDir, -1.0f);
                vu0_normalize3(&v, &v);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_WINDINVDIR_NATIVESPEED) {
                vu0_scale3(&v, &ctrl->state.x60, -1.0f);
                vu0_normalize3(&v, &v);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_ADD_ROOTPOS_OFFSET) {
                float level = vu0_sqrt(input->level);

                vu0_scale4(&v, &input->dir, level);
                RequestCharacterClassRootOffset(c, &v);
            } else if (kind == MotOriKind_SLOPETAIL_TURN) {
                RequestCharacterClassMotionDirectionByGPTail(c);
            } else if (kind == MotOriKind_RADICON_TURN) {
                RequestCharacterClassMotionTurnLevel(c, turnLevel(c, input->x, 1.0f, -1.0f));
            } else if (kind == MotOriKind_FORCE_RADICON_MAXLEFTTURN) {
                RequestCharacterClassMotionTurnLevel(c, -1.0f);
            } else if (kind == MotOriKind_FORCE_RADICON_MAXRIGHTTURN) {
                RequestCharacterClassMotionTurnLevel(c, 1.0f);
            } else if (kind == MotOriKind_RADICON_TURN_INVERSE) {
                RequestCharacterClassMotionTurnLevel(c, turnLevel(c, input->x, -1.0f, 1.0f));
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

                h = c->orients;
                if (h != next) {
                    c->prevOrients = h;
                    c->orients = next;
                    h = next;
                }
                goto restart;
            } else if (kind == MotOriKind_WALLAVOIDTURN) {
                float angle = c->xF50 < 0.0f ? -(c->xF50 + 90.0f) : 90.0f - c->xF50;

                vu0_axisZ(&v, c->rotation);
                iosGetRotYVector(&v, &v, angle * 0.0174532925f);
                RequestCharacterClassMotionDirection(c, &v);
            } else if (kind == MotOriKind_WALLATTACKTURN) {
                float angle = c->xF50;

                vu0_axisZ(&v, c->rotation);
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
    current = &c->pendingButton;
    if (last >= 0 && last == c->ctrl.button.w[0])
        *current = c->ctrl.button;
    else
        current->w[0] = -1;
    c->x9C5 = 0;
}

static inline int padOn(int port, int mask)
{
    return padManagerData[port].on & mask;
}

static inline int padTrigger(int port, int mask)
{
    return padManagerData[port].trigger & mask;
}

static inline int padRelease(int port, int mask)
{
    return padManagerData[port].release & mask;
}

#define ON(port, n) padOn(port, 1 << (n))
#define TRIGGER(port, n) padTrigger(port, 1 << (n))
#define RELEASE(port, n) padRelease(port, 1 << (n))
#define HOLD_TIME(port, n) (padManagerData[port].holdFrames[n] * (1.0f / 60.0f))
#define LAST_TIME(port, n) (padManagerData[port].lastFrames[n] * (1.0f / 60.0f))

static inline void receiveMail(int obj, float dt)
{
    CtrlCharacter *c = GetCharacterClass(obj);

    ResetCharacterClassMailRelationalTriggerFlags(c, dt);
    RecvCharacterObjMail(obj);
    CheckLetter(obj, CheckDamageLetter);
    if (c->x52A & 0x80)
        c->x52A = 0;
}

static inline void runRules(int obj, Ctrl *ctrl, int active, float dt)
{
    CtrlCharacter *c = GetCharacterClass(obj);

    if (c->x1070 == 1) {
        GetMainAnimation(obj, dt);
        func_0004E880(obj, c, ctrl, c->x537);
        GetSubAnimation(obj, dt);
    } else {
        Ctrl copy;
        int use = active ? c->x414 : 1;
        void (*handler)(int, Ctrl *) = c->x9CC;
        Ctrl *in = handler ? &copy : ctrl;

        if (handler) {
            copy = *ctrl;
            handler(obj, &copy);
        }
        func_0004EFA0(obj, c, in, use);
        GetMainAnimation(obj, dt);
        func_0004E880(obj, c, in, use);
        GetSubAnimation(obj, dt);
    }
}

static inline void resetRelations(int obj)
{
    CtrlCharacter *c = GetCharacterClass(obj);

    ResetCharacterClassCtrlRelationInfos(c);
    c->ctrl.outsideBits = 0;
}

/* The second pad has no analogue X axis: its left and right buttons stand in for it. */
static inline float digitalX(int on)
{
    return on & 0x4000 ? -1.0f : on & 0x1000 ? 1.0f : 0.0f;
}

static inline void readPad(CtrlInput *ctrl, CtrlCharacter *targetClass, LayoutClass *l, KeyMap *map,
                           int port)
{
    float v[4] __attribute__((aligned(16)));
    float oldX = ctrl->x;
    int keepX = BIT(ctrl->flags, 18);

    *ctrl = D_00136780;
    if (keepX) {
        ctrl->x = oldX;
        ctrl->flags |= 0x40000;
    }
    iosPadGetXZInputL(v, &padManagerData[port]);
    if (port) {
        int on = padManagerData[port].on;
        float t = digitalX(on);
        float x, z;
        float sq;

        x = t;
        v[0] = x;
        sq = v[0] * v[0] + v[2] * v[2];
        z = v[2];
        if (sq < 0.4f * 0.4f) {
            v[2] = z = 0.0f;
            v[0] = z;
        } else {
            float len = vu0_sqrt(sq);
            float inv = 1.0f / len;

            x = v[0] * inv;
            z = v[2] * inv;
            if (len > 1.0f) {
                v[0] = x;
                v[2] = z;
            } else {
                float ax = ABS(x);
                float az = ABS(z);
                float tx = ax * 0.4f;
                float tz = az * 0.4f;

                v[0] = AXIS(v[0], ax, tx);
                v[2] = AXIS(v[2], az, tz);
            }
        }
    }
    ctrl->y = -v[2];
    if (!BIT(ctrl->flags, 18))
        ctrl->x = v[0];
    else
        ctrl->flags &= ~0x40000;
    ctrl->level = vu0_lengthSqXZ(v);
    ctrl->mode = padManagerData[port].xF88[1];
    if (ctrl->level > 0.1f * 0.1f) {
        Vec4 dir;
        Vec in = {ctrl->x, ctrl->y, 0.0f, 0.0f};
        Vec4 up;
        Vec4 front;
        Vec4 q;

        vu0_apply(&dir, l->matrix, &in);
        vu0_apply(&front, l->matrix, &ZUnitVectorInv);
        vu0_axisY(&up, targetClass->rotation);
        GetDifferencialQuaternionWithNoRegularize(&q, &up, &front, &YUnitVector);
        rotate(&dir, &q, &dir);
        *(s128 *)ctrl->dir = dir.q;
    }
    {
        int b8 = map->x8;
        int b14 = map->x14;
        int b18 = map->x18;
        int b10 = map->x10;
        int bC = map->xC;
        int b0 = map->x0;
        int b4 = map->x4;
        int b1C = map->x1C;

        if (TRIGGER(port, b8))
            ctrl->trigger20 = 1;
        if (RELEASE(port, b8)) {
            ctrl->release2C = 1;
            ctrl->last30 = LAST_TIME(port, b8);
        }
        if (ON(port, b8)) {
            ctrl->on24 = 1;
            ctrl->hold28 = HOLD_TIME(port, b8);
        }
        if (TRIGGER(port, b14))
            ctrl->trigger34 = 1;
        if (RELEASE(port, b14)) {
            ctrl->release40 = 1;
            ctrl->last44 = LAST_TIME(port, b14);
        }
        if (ON(port, b14)) {
            ctrl->on38 = 1;
            ctrl->hold3C = HOLD_TIME(port, b14);
        }
        if (TRIGGER(port, b18))
            ctrl->flags |= 1;
        if (ON(port, b18)) {
            ctrl->on70 = 1;
            ctrl->hold74 = HOLD_TIME(port, b18);
        }
        if (TRIGGER(port, b10))
            ctrl->flags |= 8;
        if (ON(port, b10))
            ctrl->flags |= 0x10;
        if (TRIGGER(port, bC))
            ctrl->flags |= 2;
        if (ON(port, bC))
            ctrl->flags |= 4;
        if (TRIGGER(port, b0))
            ctrl->flags |= 0x1000;
        if (TRIGGER(port, b4))
            ctrl->flags |= 0x4000;
        if (TRIGGER(port, b1C))
            ctrl->flags |= 0x20;
        if (ON(port, b1C))
            ctrl->flags |= 0x40;
        if (RELEASE(port, b1C))
            ctrl->flags |= 0x80;
        if (TRIGGER(port, 3))
            ctrl->flags |= 0x100;
        if (TRIGGER(port, 9))
            ctrl->trigger48 = 1;
        if (RELEASE(port, 9)) {
            ctrl->release54 = 1;
            ctrl->last58 = LAST_TIME(0, 9);
        }
        if (ON(port, 9)) {
            ctrl->on4C = 1;
            ctrl->hold50 = HOLD_TIME(0, 9);
        }
        if (TRIGGER(port, 10))
            ctrl->trigger5C = 1;
        if (RELEASE(port, 10)) {
            ctrl->release68 = 1;
            ctrl->last6C = LAST_TIME(0, 10);
        }
        if (ON(port, 10)) {
            ctrl->on60 = 1;
            ctrl->hold64 = HOLD_TIME(0, 10);
        }
        if (TRIGGER(port, 8))
            ctrl->flags |= 0x200;
        if (TRIGGER(port, 12))
            ctrl->flags |= 0x400;
        if (TRIGGER(port, 14))
            ctrl->flags |= 0x10000;
        if (ON(port, 12))
            ctrl->flags |= 0x800;
        if (ON(port, 15))
            ctrl->flags |= 0x2000;
        if (ON(port, 13))
            ctrl->flags |= 0x8000;
        if (ON(port, 14))
            ctrl->flags |= 0x20000;
    }
}

/* Runs a character's control for one frame: its mail, the pad input and the motion rules, for the
 * character and the object it controls. */
static void func_0004F910(int chr, int layout, KeyMap *map, int second, float dt)
{
    CtrlCharacter *c = GetCharacterClass(chr);
    int controller;
    CtrlCharacter *targetClass;
    int active;
    int target;
    Ctrl *ctrl;

    active = second ? 1 : layout;
    target = c->target;
    controller = c->controller;
    ctrl = &c->ctrl;
    targetClass = GetCharacterClass(target);
    if (controller == chr)
        receiveMail(target, dt);
    if (target != chr)
        receiveMail(chr, dt);
    if (c->x9C8)
        c->x9C8(chr);
    if (active) {
        readPad(&ctrl->now, targetClass, GetLayoutClass(layout), map, second != 0);
        D_00136ADC = memcmp(ctrl, &D_00136780, 0x80);
        if (c->x9C4)
            ctrl->prev = ctrl->now;
    }
    if (D_00136AE0 != 0 && c->x370 == 2)
        c->ctrl.prev.on70 = 1;
    func_0004BF48(&ctrl->state, targetClass, &ctrl->prev, dt);
    if (controller == chr)
        runRules(target, ctrl, active, dt);
    if (target != chr) {
        runRules(chr, ctrl, active, dt);
        if (target != chr)
            resetRelations(target);
    }
    if (controller == chr)
        resetRelations(chr);
}

void ChangeCharacterObjControlTarget(int obj, int target)
{
    GetCharacterClass(obj)->target = target;
}

void ChangeCharacterObjControlledTarget(int obj, int controller, void *ground, int arg3)
{
    CtrlCharacter *c = GetCharacterClass(obj);

    c->controller = controller;
    if (obj != controller) {
        c->x9C5 = 1;
        CopyGeometryPointer(c->ground, ground);
        c->x9B0 = arg3;
    }
}

void *CharaCtrlSearchControlChange(void *control, ControlChangeTable *table)
{
    if (table) {
        int n = table->count;
        ControlChange *c = table->changes;
        int i;
        for (i = 0; i < n; i++, c++) {
            if (dldElem(&c->from) == control)
                return dldElem(&c->to);
        }
    }
    return 0;
}

static inline int checkDefsResult(int obj, CtrlCharacter *c, Ctrl *ctrl, ControlDef *p)
{
    int result;

    while (p->type != 1) {
        result = func_0004C898(obj, c, ctrl, p++);
        if (result == 0)
            goto done;
    }
    result = 1;
done:
    return result;
}

/* Whether all control definitions of a list hold. */
int CheckControlDef(int obj, CtrlCharacter *c, Ctrl *ctrl, unsigned int *reference)
{
    return checkDefsResult(obj, c, ctrl, dldElem(reference));
}

static inline int checkDefsByStatus(ControlCheckStatus *status, ControlDef *p)
{
    int result;

    while (p->type != 1) {
        result = func_0004E5F8(status, p++);
        if (result == 0)
            goto done;
    }
    result = 1;
done:
    return result;
}

int CheckControlDefByStatus(void *status, unsigned int *reference)
{
    return checkDefsByStatus(status, dldElem(reference));
}

/* Control by the first pad, by the second, or by nobody (the AI's own control data). */
void CharaCtrlPlayableControl(int obj, int layout, KeyMap *map, float dt)
{
    if (dt == 0.0f)
        return;
    func_0004F910(obj, layout, map, 0, dt);
}

void CharaCtrlPlayableControlExt(int obj, int layout, KeyMap *map, float dt)
{
    if (dt == 0.0f)
        return;
    func_0004F910(obj, layout, map, 1, dt);
}

void CharaCtrlAIControl(int obj, int target, float interval, float dt)
{
    if (dt != 0.0f) {
        CtrlCharacter *c = GetCharacterClass(obj);
        float clipped = ViewIntervalClip(obj, target, interval);

        if (c->x1070 != 1)
            dt = clipped;
        func_0004F910(obj, 0, 0, 0, dt);
    }
}

/* The class of a character, or of the stage set (type 0x16) an object is attached to. */
static inline CtrlCharacter *controlledClass(int obj)
{
    CtrlCharacter *c = GetCharacterClass(obj);

    if (c == 0) {
        CtrlCharacter *parentClass = 0;
        LayoutClass *layout = GetLayoutClass(obj);

        if (layout->x124 != 0) {
            int parent = GetGeometryPointerObject(layout->xC0);

            if (((unsigned char *)parent)[8] == 0x16)
                parentClass = GetCharacterClass(parent);
        }
        c = parentClass;
    }
    return c;
}

void CharaCtrlResetCtrlStatus(int obj)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0)
        c->ctrl = D_001368C0;
}

void CharaCtrlResetAllScriptCtrlStatus(int obj)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0)
        c->ctrl.scriptBits = 0;
}

void CharaCtrlSetScriptCtrlStatus(int obj, int bit)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0) {
        EE_LONG *bits = &c->ctrl.scriptBits;

        *bits |= 1LL << bit;
    }
}

void CharaCtrlResetScriptCtrlStatus(int obj, int bit)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0) {
        EE_LONG *bits = &c->ctrl.scriptBits;

        *bits &= ~(1LL << bit);
    }
}

void CharaCtrlResetPlayableCtrlStatus(int obj)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0)
        c->ctrl.prev = D_00136780;
}

void CharaCtrlSetOutsideScriptCtrlStatus(int obj, int bit)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0) {
        EE_LONG *bits = &c->ctrl.outsideBits;

        *bits |= 1LL << bit;
    }
}

void CharaCtrlSetScriptCtrlStatusCallBack(int obj, int a, int b, int c2, int d, int e, int f, int g)
{
    CtrlCharacter *c = controlledClass(obj);

    if (c != 0) {
        int *w = c->ctrl.button.w;

        w[0] = a;
        w[1] = b;
        w[2] = c2;
        w[3] = d;
        w[4] = e;
        w[5] = f;
        w[6] = g;
    }
}

void InitScriptControlButtonCallBack(ScriptControlButtonCallBack *button)
{
    *button = D_00136AB8;
}

int CheckParentCharOrLwsOrient(int self, int obj)
{
    return isAttachedTo(self, obj);
}

void *IsParentCharOrLwsOrient(int obj)
{
    return partLayout(obj);
}

void ForceAcceptMotionControlChange(CtrlCharacter *c, unsigned int *orients)
{
    unsigned int *old = c->orients;

    if (old != orients) {
        c->prevOrients = old;
        c->orients = orients;
    }
}

void *getMotionPrintTarget(void)
{
    return &D_00136AB0;
}

void *getLocalAccelDispFlag(void)
{
    return &D_00136AD4;
}

void *getScriptSwitchDispSw(void)
{
    return &D_00136AD8;
}

void resetOutsideScriptCtrlStatus(CtrlCharacter *c)
{
    c->ctrl.outsideBits = 0;
}

int GetPadControlFlag(void)
{
    return D_00136ADC != 0;
}

int checkScriptControlDef(EE_LONG flags, void *def, int val)
{
    MotCond *cond = def;
    EE_LONG hit;

    if (cond == 0) {
        return val;
    }
    hit = flags & (1LL << cond->bit);
    switch (cond->mode) {
    case 1:
    default:
        return hit ? 1 : val;
    case 2:
        return hit ? 0 : val;
    }
}

void YattsukeSetPlayerR1ON(int on)
{
    D_00136AE0 = on;
}
