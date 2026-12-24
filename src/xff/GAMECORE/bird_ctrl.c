#ifdef TARGET_PC
extern float fabsf(float x);
#include "vu0_gpr.h"
#endif
/* The bird controller: flight steering, attack passage points and the bird's root motion. */
#include "port.h"
#include "object_class.h"
#include "gamecore/bird_ctrl.h"
#include "vu0.h"

typedef float Vec4f[4] __attribute__((aligned(16)));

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

typedef union { unsigned int word; float scalar; void *pointer; } ConfigWord;

typedef struct {
    ResourceRef stop;
    ResourceRef motion;
    ConfigWord x8;
    ConfigWord xC;
    ConfigWord x10;
    ConfigWord x14;
    ConfigWord x18;
    ConfigWord x1C;
    ConfigWord x20;
    ConfigWord x24;
    ConfigWord x28;
    ResourceRef x2C;
    ResourceRef x30;
    ResourceRef x34;
    ConfigWord x38;
    ConfigWord x3C;
    ResourceRef x40;
    ResourceRef x44;
    ConfigWord x48;
    ConfigWord x4C;
    ConfigWord x50;
    ConfigWord x54;
    ConfigWord x58;
    ConfigWord x5C;
    ConfigWord x60;
    ConfigWord x64;
    ResourceRef x68;
} BirdConfig;

typedef struct {
    char pad0[0x64];
    void *x64;
    float x68;
    float x6C;
    float x70;
    float x74;
    float x78;
    float x7C;
    float x80;
    float x84;
    float x88;
    float x8C;
    float x90;
    float x94;
    float x98;
    float x9C;
    float xA0;
    float xA4;
    float xA8;
    float xAC;
    float xB0;
    float xB4;
    float xB8;
    void *xBC;
    char *xC0;
    float xC4;
    float xC8;
    float xCC;
    char *xD0;
    float xD4;
    float xD8;
    float xDC;
    float xE0;
    char padE4[0xC];
    s128 xF0;
    float x100;
    float x104;
    char pad108[8];
    s128 x110;
    s128 x120;
    int x130;
    char pad134[4];
    int x138;
    char pad13C[0x18];
    int x154;
    char pad158[8];
    s128 x160;
    s128 x170;
    s128 x180;
    int x190;
    float x194;
    float x198;
    float x19C;
    float x1A0;
    float x1A4;
    int x1A8;
    int x1AC;
    s128 x1B0;
    char *x1C0;
    char pad1C4[0xC];
    s128 x1D0;
    s128 x1E0;
    float x1F0;
    float x1F4;
    float x1F8;
    float x1FC;
    void *x200;
} BirdWork;

typedef struct 
{
  char pad0[0x30];
  Vec x30;
  char pad40[0xA8 - 0x40];
  int xA8;
  char padAC[4];
  Vec xB0;
  char padC0[0xE0 - 0xC0];
  int xE0;
  char padE4[0x3CC - 0xE4];
  float x3CC;
} Lay;

typedef struct 
{
  int pad;
  int x4;
} ScriptDef;

typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    char pad0[0x98];
    float rotZ;
    float rotY;
    char padA0[0xA8 - 0xA0];
    float height;
    char padAC[0x224 - 0xAC];
    float scale;
} PathSpeed;

typedef struct {
    char pad0[0xC0];
    float range;
    char padC4[0xCC - 0xC4];
    PathSpeed *speed;
    char padD0[0xF0 - 0xD0];
    Vec4 step;
    char pad100[0x110 - 0x100];
    Vec4 base;
    char pad120[0x140 - 0x120];
    float velY;
    float velZ;
} PathMove;

typedef union
{
  float f;
  int i;
} Sign;

typedef struct {
    char pad0[0x80];
    float unk80;
    float unk84;
    float unk88;
    float unk8C;
    float unk90;
    float unk94;
    float unk98;
    float unk9C;
    float unkA0;
    float padA4;
    float unkA8;
} BirdCtrlWork;

typedef struct {
    char pad0[0x40];
    int unk40;
    int unk44;
    char pad48[0x8];
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    int unk60;
} W;

typedef struct {
    int id;
} Key;

typedef struct {
    char pad0[0xBC];
    int id;
} Target;

typedef struct {
    char pad0[0x1C];
    Key *key;
    char pad20[0xCC - 0x20];
    Target *target;
} Obj_Mot;

typedef struct { Vec v[4]; Vec pos; } Hit;

extern ResourceTable *DldSysUndefSymbol;
extern s128 fltMaxVector;
extern s128 ZeroVector;
extern Vec IdentityQuaternion;
extern Vec YUnitVector;
extern Vec ZUnitVector;
extern float chkTime2Int;
extern int MotRootDyn_NOROOTDYNAMICS_POS_FREE;
extern int MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB;
extern GcGlobal gcGlobalVar;
extern ScriptDef *ScriptCtrlDef_SCRAttack0, *ScriptCtrlDef_SCRBirdHoveringAttack, *ScriptCtrlDef_SCRFlapWing;
extern ScriptDef *ScriptCtrlDef_SCRGlide, *ScriptCtrlDef_SCRHovering, *ScriptCtrlDef_SCRStop;

extern float CalcDistancePointAndLine(void *, void *, void *);
extern void CalcFootVec(void *, void *, void *, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern ObjCharacter *GetCharacterClass(void *);
extern void GetCharacterClassBaseQ(void *, void *, void *);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern ObjLayout *GetLayoutClass(void *);
extern void GetLimitationQuaternion(void *, void *, float);
extern void GetMotionIntFrame(void *, void *, int, int);
extern int GetMotionResourceFrames(void *);
extern void GetMotionRootIntFrame(void *, void *, int);
extern float GetMotionStretchRatio(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void GetStabYRotQuaternion(void *, void *);
extern void PredictMotionGeometryPotentialWithScaleElem(float *, float *, void *, char *, float, float);
extern int SCRGetFirstObj(void *);
extern int _compPassagePos();
extern void _initBaseMoveTmpWork();
extern void _initMovePathWork(void *, void *, float);
extern void _resetBaseMoveWork();
extern void _setStopCtrlModeBaseMoveWork(void *, int);
extern int addPassageInsertPos();
extern float adjustAngleForLimit(float, float);
extern void analyzeMotionProperty2(void *, void *, float, float, float, float *, float *, int);
#ifdef TARGET_PC
#define analyzeMotionProperty2(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((void (*)(int, int, int, int, int, float, float, float))analyzeMotionProperty2)(a0, a1, a5, a6, a7, a2, a3, a4)
#endif
extern void analyzeMotionProperty2XZ(int, char *, float *, int, int, float, float, float);
extern void analyzeMotionPropertyXZ(void *, void *, float, float, float *, float *, int);
#ifdef TARGET_PC
#define analyzeMotionPropertyXZ(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, int, float, float))analyzeMotionPropertyXZ)(a0, a1, a4, a5, a6, a2, a3)
#endif
extern float calcAngleTime(float, float, float, float);
extern void calcMoveQuaternion(float *, float *, float *, float);
extern int chkAttainExecLayout();
extern int chkMoveAngle(float, float);
extern void forceSetWayFinish();
extern int getPassageNum(char *);
extern int getPathColiGroup(int);
extern float getRatioFromInterp(float, float);
extern void getTurnAndPitchFromDir(void *, void *, void *);
extern void getTurnAndPitchFromQuaternion(void *, float *, float *);
extern float getValueInterp(float, float, float, float);
extern float iosGetASinfExact(float);
extern float iosGetATan2fExact(float, float);
extern float iosGetSinf(float);
extern void iosRotMatrixY(void *, float);
extern void setAttainRadPathWork(void *, float);
extern void setLockPassageWork();
extern void setRayCutPassageWork(int, int, int);
extern int setRouteLockPathWork(int, int);

int getCalcAttackPassagePoint2(void *out, Tmp *o);
static void birdSetMotionPose();
static int birdStepPath();
static int birdGetPathPoint();
static void birdClipPathPoint();
static void birdKeepPathHeight();
static void birdFlyTowardPoint();
static void birdUpdateFlight();
static void birdMove();
static void birdStartFromCurrentPose();
static void birdClearCtrl();
static void birdGetPathOffsetPoint();
static int birdIsTargetKey();
static void birdClearAttack();

/* The Original's two FLT_MAX-like constants are 0x7FFFFFFF, which no float literal gives. */
static const float RO_00181420[8] = { 0.0f, 45.0f, -45.0f, 90.0f, -90.0f, 135.0f, -135.0f, 180.0f };
static const union { unsigned int i[2]; float f[2]; } RO_00181440 = { { PS2_MAX_BITS, PS2_MAX_BITS } };

#ifdef TARGET_PC
#define NORM_Pt(d) { EeReg o0 = EE_REG(d); \
        vu0_load(5, EE_ADDR(o0, 0x0)); \
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5)); \
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0)); \
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1)); \
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2)); \
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]); \
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg()); \
        vu0_store(EE_ADDR(o0, 0x0), 5); }
#else
#define NORM_Pt(d) __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nvmul.xyz vf7, vf5, vf5\nvmulax.w ACC, vf0, vf7x\nvmadday.w ACC, vf0, vf7y\nvmaddz.w vf7, vf0, vf7z\nvrsqrt Q, vf0w, vf7w\nvwaitq\nvmulq.xyz vf5, vf5, Q\nsqc2 vf5, 0x0(%0)\n" : : "r"(d) : "memory")
#endif
#define V(p, o) ((Vec *)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))
#define SETSTATUS(def) CharaCtrlSetScriptCtrlStatus(*(void **)((char *)obj + 8), (def)->x4)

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

static inline void mulVec3(void *d, void *s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(s);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(s)
                         : "memory");
#endif
}

void createBirdCtrlWork(void *object, BirdWork *work, ResourceRef *reference, void *path)
{
    BirdConfig *config = resourceData(reference);
    char *motion;
    float q[4] __attribute__((aligned(16)));
    float ratio;
    float ratio2;
    float turn;
    float ratio3;
    int frames;

    setAttainRadPathWork(path, 3.1415926f);
    work->x68 = config->x8.scalar;
    work->x6C = config->xC.scalar;
    work->x70 = config->x10.scalar;
    work->x74 = work->x68;
    if (work->x74 < work->x6C) {
        work->x74 = work->x6C;
    }
    if (work->x74 < work->x70) {
        work->x74 = work->x70;
    }
    work->x78 = config->x14.scalar;
    _setStopCtrlModeBaseMoveWork(work, (int)resourceElement(&config->stop));
    work->x64 = resourceElement(&config->x40);
    work->x7C = config->x18.scalar;
    work->x80 = 0.0f;
    work->x84 = 0.0f;
    work->x88 = 0.0f;
    work->x90 = 0.0f;
    work->x94 = 0.0f;
    work->x8C = 0.0f;
    work->x98 = 0.0f;
    work->x9C = 0.0f;
    work->xA0 = 0.0f;
    work->xA8 = 0.0f;
    work->xB0 = config->x20.scalar;
    work->xB4 = config->x24.scalar;
    work->xB8 = config->x28.scalar;
    work->xBC = resourceElement(&config->x2C);
    work->xA4 = config->x1C.scalar * 0.017453293f;
    work->x1F0 = config->x4C.scalar * 0.017453293f;
    work->x1F4 = config->x50.scalar;
    work->x194 = config->x54.scalar;
    work->x198 = config->x58.scalar;
    work->x19C = config->x5C.scalar;
    work->x1A0 = config->x60.scalar;
    work->x1A4 = config->x64.scalar;
    motion = resourceElement(&config->motion);
    frames = GetMotionResourceFrames(motion + 0x50);
    work->xAC = (float)frames / GetMotionStretchRatio(motion + 0x50) / (float)*(int *)(motion + 0x5C);
    work->xC0 = resourceElement(&config->x34);
    analyzeMotionPropertyXZ(object, work->xC0, 1.0f, 0.0f, &work->xC8, &work->xC4, 0);
    analyzeMotionProperty2(object, work->xC0, 1.0f, 0.0f, 1.0f, &work->xCC, &ratio, 0);
    work->xCC /= ratio;
    work->x200 = resourceElement(&config->x68);
    work->xD0 = resourceElement(&config->x30);
    if (work->xD0) {
        analyzeMotionPropertyXZ(object, work->xD0, 1.0f, 0.0f, &work->xD8, &work->xD4, 0);
        analyzeMotionProperty2(object, work->xD0, 1.0f, 0.0f, 1.0f, &work->xDC, &ratio2, 0);
        work->xDC /= ratio2;
        work->xE0 = config->x38.scalar + work->xD8;
    } else {
        *(int *)&work->xD4 = 0;
        *(int *)&work->xD8 = 0;
        *(int *)&work->xDC = 0;
        *(int *)&work->xE0 = 0;
    }
    work->x100 = config->x3C.scalar;
    work->x104 = config->x38.scalar + work->xC8;
    GetMotionRootIntFrame(&work->xF0, work->xC0 + 0x50, GetMotionResourceFrames(work->xC0 + 0x50));
    mulVec3(&work->xF0, GetLayoutClass(object)->scale);
    birdStartFromCurrentPose(object, work);
    vu0_clear(&work->x110);
    vu0_clear(&work->x120);
    work->x130 = 0;
    work->x138 = 0;
    work->x154 = 0;
    vu0_clear(&work->x160);
    vu0_clear(&work->x170);
    vu0_clear(&work->x180);
    work->x190 = 0;
    work->x1A8 = 0;
    work->x1AC = 0;
    work->x1C0 = resourceElement(&config->x44);
    vu0_clear(&work->x1B0);
    if (work->x1C0) {
        ObjLayout *layout = GetLayoutClass(object);
        s128 buf[layout->nodeCount];
        GetMotionRootIntFrame(&work->x1D0, work->x1C0 + 0x50, 0);
        mulVec3(&work->x1D0, GetLayoutClass(object)->scale);
        GetMotionRootIntFrame(&work->x1E0, work->x1C0 + 0x50, GetMotionResourceFrames(work->x1C0 + 0x50));
        mulVec3(&work->x1E0, GetLayoutClass(object)->scale);
        GetMotionIntFrame(buf, work->x1C0 + 0x50, 0, layout->nodeCount);
        GetCharacterClassBaseQ(q, buf, GetCharacterClass(object));
        getTurnAndPitchFromQuaternion(q, &turn, &work->x1F8);
        analyzeMotionProperty2(object, work->x1C0, 1.0f, 0.0f, 1.0f, &work->x1FC, &ratio3, 0);
        work->x1FC /= ratio3;
    } else {
        work->x1F8 = 0.78539813f;
        work->x1FC = 20.0f;
    }
}

inline static void quatToMatrix(float *out, float *quat)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    EeReg o1 = EE_REG(quat);
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
    vu0_load(11, EE_ADDR(o1, 0x0));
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
    vu0_store(EE_ADDR(o0, 0x0), 14);
    vu0_store(EE_ADDR(o0, 0x10), 15);
    vu0_store(EE_ADDR(o0, 0x20), 16);
}
#else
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
#endif
}

inline static void matInverse(float *dst, float *src)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(dst);
    EeReg o1 = EE_REG(src);
    EeReg r8 = {{0}};
    EeReg r9 = {{0}};
    EeReg r10 = {{0}};
    EeReg r11 = {{0}};
    EeReg r12 = {{0}};
    EeReg r13 = {{0}};
    EeReg r14 = {{0}};
    EeReg r15 = {{0}};
    vu0_load(24, EE_ADDR(o1, 0x30));
    vu0_sub(&VF(25), VU0_X, VF(0), vu0_bc(VF(0), 3));
    vu0_mul(&VF(28), VU0_XYZ, VF(24), vu0_bc(VF(25), 0));
    vu0_sub(&VF(28), VU0_W, VF(28), VF(28));
    ee_load(&r8, EE_ADDR(o1, 0x0), 16);
    ee_load(&r9, EE_ADDR(o1, 0x10), 16);
    ee_load(&r10, EE_ADDR(o1, 0x20), 16);
    r11 = vu0_qmfc2(0);
    r12 = ee_pextlw(r9, r8);
    r13 = ee_pextuw(r9, r8);
    r14 = ee_pextlw(r11, r10);
    r15 = ee_pextuw(r11, r10);
    r8 = ee_pcpyld(r14, r12);
    r9 = ee_pcpyud(r12, r14);
    r10 = ee_pcpyld(r15, r13);
    r11 = ee_pcpyud(r13, r15);
    vu0_qmtc2(24, r8);
    vu0_qmtc2(25, r9);
    vu0_qmtc2(26, r10);
    vu0_mul(&vu0_acc, VU0_XYZW, VF(24), vu0_bc(VF(28), 0));
    vu0_madd(&vu0_acc, VU0_XYZW, VF(25), vu0_bc(VF(28), 1));
    vu0_madd(&vu0_acc, VU0_XYZW, VF(26), vu0_bc(VF(28), 2));
    vu0_madd(&VF(29), VU0_XYZW, VF(0), vu0_bc(VF(28), 3));
    vu0_sub(&VF(29), VU0_W, VF(29), VF(29));
    vu0_add(&VF(29), VU0_W, VF(29), VF(0));
    vu0_store(EE_ADDR(o0, 0x0), 24);
    vu0_store(EE_ADDR(o0, 0x10), 25);
    vu0_store(EE_ADDR(o0, 0x20), 26);
    vu0_store(EE_ADDR(o0, 0x30), 29);
}
#else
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
                         : : "r"(dst), "r"(src), "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
#endif
}

inline static void negate4(Vec *v)
{
  float m = -1.0f;
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(v);
    EeReg o1 = EE_REG(m);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_qmtc2(6, o1);
    vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
    vu0_store(EE_ADDR(o0, 0x0), 5);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "$2", "memory");
#endif
}

inline static void blend4(Vec *out, Vec *b, Vec *a, float t)
{
  union 
  {
    float f;
    int i;
  } dsign;
  dsign.f = vu0_dot4(a, b);
  if (dsign.i < 0)
  {
    register Vec *n REGPIN("$3") = b;

    negate4(n);
  }
  vu0_lerp4(out, a, b, t);
  vu0_normalize4(out);
}

int updateBirdCtrlWork(void *th, Ctrl *ctrl, Lay *lay)
{
  float z;
  Tmp w;
  Tmp *p = &w;
  Vec a;
  Vec b;
  Vec c;
  Vec d;
  Vec e;
  Vec f;
  Vec g;
  struct 
  {
    char pad[0x44];
    float y;
    char pad48[8];
  } hit;
  float turn;
  float pitch;
  float *inv;
  float *mat;
  _initBaseMoveTmpWork(th, p, ctrl, lay);
  p->x150 = getRatioFromInterp(ctrl->xA8, gcGlobalVar.x190);
  p->owner = ctrl;
  {
    float zero = 0.0f;

    ASM_BARRIER("" : "+f"(zero));
    GetQuaternionByEulerYXZ(&a, zero, 0.0f, ctrl->x230);
  }
  vu0_quatMul(&p->xD0, w.obj->quat, &a);
  vu0_axisZ(&b, &p->xD0);
  if (__builtin_fabsf(vu0_dot3(&b, &YUnitVector)) > 0.97999996f)
  {
    GetEulerYXZFromQuaternion(&c, &p->xD0);
    c.f[2] = getValueInterp(c.f[2], 0.0f, ctrl->xA8, gcGlobalVar.x190);
    GetQuaternionByEulerYXZ(&p->xD0, c.f[0], c.f[1], c.f[2]);
  }
  else
  {
    float t = getRatioFromInterp(ctrl->xA8, gcGlobalVar.x190);
    GetQuaternionByAxisDirZY(&d, &b, &YUnitVector);
    {
      Vec *q = &p->xD0;

      ASM_BARRIER_VOLATILE("" : "+r"(q));
      e.q = q->q;
      blend4(q, &e, &d, t);
    }
  }
  vu0_normalize4(&p->xD0);
  {

        register float *m REGPIN("$2") = w.mat[0];
    quatToMatrix(m, (float *) (&p->xD0));
    m += 12;
    vu0_clear(m);
  }
  inv = w.inv[0];
  mat = w.mat[0];
  ASM_BARRIER("" : "+r"(inv), "+r"(mat));
  matInverse(inv, mat);
  {
    Vec *z = &ZUnitVector;

    ASM_BARRIER_VOLATILE("");
    vu0_apply(&p->x170, mat, z);
  }
  getTurnAndPitchFromDir(&p->x170, &p->x180, &p->x184);
  if (!birdIsTargetKey(p))
  {
    p->x158 = (ctrl->x224 * ctrl->x224) * ctrl->x88;
  }
  else
  {
    p->x158 = (ctrl->x224 * ctrl->x224) * ctrl->xB8;
  }
  ctrl->x228 = ctrl->x22C;
  ctrl->x22C = -p->x158;
  getTurnAndPitchFromQuaternion(&ctrl->x240, &p->x148, &p->x14C);
  vu0_axisZ(&e, &p->xD0);
  getTurnAndPitchFromDir(&e, &turn, &pitch);
  if (!birdIsTargetKey(p))
  {
    p->x154 = (-iosGetSinf(pitch)) * ctrl->x84;
    p->x15C = (ctrl->x80 + p->x154) - p->x158;
    p->x160 = p->x154 - ((ctrl->x224 * ctrl->x224) * (ctrl->x8C + ctrl->x88));
  }
  else
  {
    p->x154 = 0.0f;
    p->x160 = -p->x158;
    p->x15C = ctrl->xB4 - p->x158;
  }
  z = 0.0f;
  p->x1A0 = z;
  if (ctrl->x74 > z)
  {
    f.q = w.obj->pos->q;
    vu0_scale3(&g, &YUnitVector, -ctrl->x74);
    vu0_add3(&g, &g, &f);
    g.v.w = 1.0f;
    if (ClipCollisionDirect(&hit, &f, &g, gcGlobalVar.x238))
    {
      p->x1A0 = f.v.y - hit.y;
    }
  }
  birdSetMotionPose(p);
  _initMovePathWork(p, &p->xC0, ctrl->x7C);
  if (_compPassagePos(p))
  {
    ctrl->x10 = *w.target;
    birdClearCtrl(ctrl);
  }
  if ((ctrl->x3C == 1) && ((int)w.x1C->x4 == (int)ctrl->xD0))
  {
    ctrl->x3C = 2;
  }
  if (ctrl->x4 == 0)
  {
    ctrl->x10 = fltMaxVector;
  }
  else
    if ((((w.chr->x750 != ctrl->x64) && (w.x1C->x0 != ctrl->x200)) && (ctrl->x3C != 2)) && (w.target != 0))
  {
    if (!(w.x10 == 0))
    {
      if (w.chr->x750 == ctrl->x20)
      {
        goto flap;
      }
      else
        if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == w.chr->x510)
      {
        int ok = birdStepPath(&a, p);
        int flag = 0;
        float dd;
        float len;
        float dt;
        vu0_apply(&b, mat, &a);
        if (ctrl->x40 == 0)
        {
          dd = CalcDistancePointAndLine(&a, &p->x110, &p->xE0);
          if ((dd <= p->xC0) && ok)
          {
            if (ctrl->x44 <= ctrl->x224)
            {
              ctrl->x44 = ctrl->x224;
              ctrl->x50.q = b.q;
            }
            else
              if (ctrl->x50.v.x != RO_00181440.f[0])
            {
              b.q = ctrl->x50.q;
              vu0_apply(&a, inv, &b);
            }
          }
          else
            if (ctrl->x44 == 0.0f)
          {
            if (ok)
            {
              CalcFootVec(&c, &a, &p->x110, &p->xE0);
              vu0_scale3(&c, &c, (dd - p->xC0) / dd);
              vu0_add4(&a, &a, &c);
              a.v.w = 1.0f;
            }
            vu0_apply(&b, mat, &a);
            flag = 1;
            ctrl->x50.q = b.q;
          }
          else
          {
            b.q = ctrl->x50.q;
            vu0_apply(&a, inv, &b);
            if (ctrl->x224 > ctrl->x44)
            {
              float h = p->x160 * 0.5f;
              float t = (ctrl->x224 - ctrl->x44) / p->x160;
              float reach = (ctrl->x224 * t) + ((h * t) * t);
              if (vu0_dist3b(&b, w.obj->pos) < (reach * 1.05f))
              {
                flag = 1;
              }
            }
          }
        }
        else
        {
          b.q = ctrl->x50.q;
          vu0_apply(&a, inv, &b);
        }
        vu0_sub4(&c, &a, &p->x120);
        len = vu0_length3b(&c);
        vu0_scale3(&c, &c, 1.0f / len);
        dt = vu0_dot3(&c, &p->xE0);
        if ((((ctrl->x40 != 0) || (len < lay->x3CC)) || (dt <= 0.0f)) || (len < (ctrl->x224 + ctrl->x224)))
        {
          ctrl->x40 = 1;
          if (p->xC8 == 0)
          {
            birdFlyTowardPoint(&p->x110, &p->xF0, flag, 1, 0, p);
          }
          else
          {
            birdFlyTowardPoint(&p->x110, &p->x100, flag, 1, 0, p);
          }
        }
        else
        {
          vu0_sub4(&e, &p->x110, &a);
          vu0_unit3(&e);
          vu0_sub4(&f, &a, &p->x120);
          vu0_unit3(&f);
          if (vu0_dot3(&e, &p->xE0) < vu0_dot3(&f, &p->xE0))
          {
            d.q = f.q;
          }
          else
          {
            d.q = p->xE0.q;
          }
          birdFlyTowardPoint(&a, &d, flag, 0, 0, p);
        }
      }
    }
    else
    {
      int r;
      if (lay->xE0 != 1)
      {
        setLockPassageWork(lay, 1);
      }
      r = chkAttainExecLayout(lay, &p->x130, w.obj, w.chr);
      if (r == 1)
      {
        ctrl->x60 = r;
      }
      if (((lay->xE0 == 0) && (w.chr->x750 == ctrl->x20)) && (ctrl->x60 != 0))
      {
        setLockPassageWork(lay, 0);
        birdClearAttack(ctrl);
        forceSetWayFinish(lay);
      }
      else
        if ((w.chr->x750 == ctrl->x20) && (ctrl->x60 == 0))
      {
      flap:
        CharaCtrlSetScriptCtrlStatus(w.x8, ScriptCtrlDef_SCRFlapWing->x4);
      }
      else
        if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == w.chr->x510)
      {
        if (lay->xA8 != 0)
        {
          vu0_apply(&a, inv, &lay->xB0);
        }
        else
        {
          vu0_sub4(&a, &p->x130, &lay->x30);
          a.v.w = 1.0f;
          vu0_apply(&a, inv, &a);
        }
        a.v.y = 0.0f;
        vu0_unit3(&a);
        birdFlyTowardPoint(&p->x110, &a, 0, 0, 1, p);
      }
    }
  }
  if (w.chr->x750 != ctrl->x64)
  {
    birdUpdateFlight(p, ctrl->x64);
    ctrl->x1A8 = 0;
    ctrl->x1AC = 0;
  }
  else
  {
    birdMove(p, ctrl->x64);
    ctrl->x1A8 = 1;
  }
  return 1;
}

/* matApply with its destination pinned to a3. */
static inline void matApplyA3(float *out, float *m, float *v)
{
    register float *o_ REGPIN("$7") = out;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(m);
        EeReg o2 = EE_REG(o_);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o1, 0x10));
        vu0_load(16, EE_ADDR(o1, 0x20));
        vu0_load(17, EE_ADDR(o1, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o2, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(o_) : "memory");
#endif
}

/* matApply with its destination pinned to a2. */
static inline void matApplyA2(float *out, float *m, float *v)
{
    register float *o_ REGPIN("$6") = out;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(m);
        EeReg o2 = EE_REG(o_);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_load(14, EE_ADDR(o1, 0x0));
        vu0_load(15, EE_ADDR(o1, 0x10));
        vu0_load(16, EE_ADDR(o1, 0x20));
        vu0_load(17, EE_ADDR(o1, 0x30));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o2, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(o_) : "memory");
#endif
}

static void birdSetMotionPose(Tmp *o)
{
    struct {
        Vec t;
        Vec u;
        Vec v;
    } L __attribute__((aligned(16)));
    char *a;
    char *b;
    char *lay;
    char *m;

    a = ((char *)o->target);
    if (a == 0) {
        o->owner->x154 = 0;
        return;
    }
    b = *(char **)&o->x10;
    if (b != 0) {
        vu0_sub4(&L.t, a, *(char **)&o->x4 + 0x30);
        vu0_sub4(&L.u, *(char **)&o->x10, ((char *)o->target));
        o->x130.q = *o->target;
    } else {
        lay = ((char *)o->obj);
        vu0_sub4(&L.t, a, *(char **)(lay + 0x134));
        L.u.q = L.t.q;
        (&o->x130)->q = (((Vec *)o->target))->q;
        if (*(int *)(*(char **)&o->x4 + 0xE0) == 0)
            o->x130.f[1] = o->x130.f[1] + o->owner->xF4;
    }
    L.t.v.w = 1.0f;
    L.u.v.w = 1.0f;
    vu0_unit3(&L.t);
    vu0_unit3(&L.u);
    vu0_add4(&L.v, &L.t, &L.u);
    L.v.v.w = 1.0f;
    vu0_unit3(&L.v);
    m = (char *)o + 0x20;
    matApplyA3(o->xF0.f, (float *)m, (float *)&L.v);
    vu0_apply(o->xE0.f, (float *)m, (float *)&L.t);
    matApplyA2(o->x100.f, (float *)m, (float *)&L.u);
    vu0_apply(o->x110.f, (float *)m, o->x130.f);
    vu0_apply(o->x120.f, (float *)m, *(float **)(((char *)o->obj) + 0x134));
    vu0_unit3((char *)&o->xF0);
    vu0_unit3((char *)&o->xE0);
    vu0_unit3((char *)&o->x100);
    getTurnAndPitchFromDir(&o->xE0, o->x140, o->x144);
}

static int birdStepPath(Vec4 *out, PathMove *p)
{
    Vec4 m[4];
    Vec4 step;
    Vec4 m2[4];
    Vec4 up;
    float t = 0.0f;
    PathSpeed *s = p->speed;
    float ry = s->rotY;
    float rz = s->rotZ;
    float a = __builtin_fabsf(p->velY) / ry;
    float b = __builtin_fabsf(p->velZ) / rz;
    float dt = chkTime2Int;
    float n;

    if (2.0f < a + s->height || 2.0f < b + s->height) {
        out->q = p->base.q;
        return 0;
    }
    if (a < b) {
        n = b;
        ry *= a / n;
    } else {
        n = a;
        rz = b / n;
    }
    if (0.0f <= p->velY)
        iosRotMatrixY(m[0].f, -ry * dt);
    else
        iosRotMatrixY(m[0].f, ry * dt);
    if (0.0f <= p->velZ)
        iosRotMatrixY(m2[0].f, rz * dt);
    else
        iosRotMatrixY(m2[0].f, -rz * dt);
    vu0_mulMatrix(m, m, m2);
    out->q = ZeroVector;
    step.q = p->step.q;
    vu0_scale3(step.f, step.f, p->speed->scale);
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
    vu0_scale3(up.f, (float *)&ZUnitVector, -p->speed->height);
    vu0_add4(out->f, out->f, up.f);
    if (p->range < vu0_length3(out->f)) {
        out->q = p->base.q;
        return 0;
    }
    vu0_add4(out->f, out->f, p->base.f);
    out->f[3] = 1.0f;
    return 1;
}

static inline void vscale(void *out, void *a, float s){
#ifdef TARGET_PC
 {
     EeReg o0 = EE_REG(out);
     EeReg o1 = EE_REG(a);
     EeReg o2 = EE_REG((float)(s));
     EeReg r3 = {{0}};
     r3 = o2;
     vu0_load(5, EE_ADDR(o1, 0x0));
     vu0_qmtc2(6, r3);
     vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
     vu0_store(EE_ADDR(o0, 0x0), 5);
 }
#else
 __asm__ __volatile__("mfc1 $3, %2
""lqc2 vf5, 0x0(%1)
""qmtc2.ni $3, vf6
""vmulx.xyz vf5, vf5, vf6x
""sqc2 vf5, 0x0(%0)
" : : "r"(out), "r"(a), "f"(s) : "$3", "memory");
#endif
}
static int birdGetPathPoint(void *out, Tmp *o)
{
    Vec dir;
    Vec perp;
    Vec np;
    Vec a;
    Vec b;
    Vec s;
    char hit[0x50];
    Ctrl *w = o->owner;
    char *pos = (char *)&o->x130;

    vu0_sub4(&dir, pos, *(void **)(((char *)o->obj) + 0x134));
    dir.v.y = 0.0f;
    NORM_Pt(&dir);
    if (vu0_lengthSq3(&dir) == 0.0f) {
        vu0_sub4(&dir, pos, *(void **)(((char *)o->obj) + 0x138));
        dir.v.y = 0.0f;
        NORM_Pt(&dir);
    }
    vu0_axisZ(&perp, (char *)&o->xD0);
    perp.v.y = 0.0f;
    NORM_Pt(&perp);
    switch (w->x154) {
    case 3:
        {
        register Vec *ap REGPIN("$4") = &a;
        vu0_sub4(ap, (char *)&w->x160, *(void **)(((char *)o->obj) + 0x134));
        vu0_sub4(&b, (char *)&w->x160, (char *)&w->x170);
        a.v.y = 0.0f;
        b.v.y = 0.0f;
        NORM_Pt(ap);
        NORM_Pt(&b);
        if (vu0_dot3(ap, &b) < 0.049999998f) {
            birdClipPathPoint(o, &dir, &perp, &np);
        }
        }
        break;
    case 0:
        birdClipPathPoint(o, &dir, &perp, &np);
        break;
    case 1:
        if (chkAttainExecLayout(o->x4, (char *)&w->x160, ((void *)o->obj), ((void *)o->chr)) == 1) {
            vscale(&s, &dir, -w->x194);
            s.v.y += w->x198;
            vu0_add3(&np, pos, &s);
            np.v.w = 1.0f;
            w->x154 = 2;
            (&w->x160)->q = np.q;
        }
        break;
    case 2:
        if (chkAttainExecLayout(o->x4, (char *)&w->x160, ((void *)o->obj), ((void *)o->chr)) == 1) {
            w->x154 = 3;
            (&w->x160)->q = ((Vec *)pos)->q;
            (&w->x170)->q = (*(Vec **)(((char *)o->obj) + 0x134))->q;
            (&w->x180)->q = (*(Vec **)(((char *)o->obj) + 0x13C))->q;
            w->x190 = 0.0f;
        } else if (vu0_distXZ(pos, *(void **)(((char *)o->obj) + 0x134)) < w->x194
                   || ClipCollisionDirect(hit, *(void **)(((char *)o->obj) + 0x134), pos,
                                          getPathColiGroup(o->x4)) != 0) {
            birdClipPathPoint(o, &dir, &perp, &np);
        } else {
            vscale(&s, &dir, -w->x194);
            s.v.y += w->x198;
            vu0_add3(&np, pos, &s);
            np.v.w = 1.0f;
            (&w->x160)->q = np.q;
        }
        break;
    }
    vu0_apply(out, (char *)o + 0x20, (char *)&w->x160);
    return 1;
}

static inline void quatAxis(void *d, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(q);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : "r"(d), "r"(q), "r"(d)
                         : "memory");
#endif
}

/* Works out the next passage point of a bird's attack and writes it to out in the controller's space.
   The stop block in case 2 is written twice: the compiler merges the copies, and one copy doesn't match. */
int getCalcAttackPassagePoint2(void *out, Tmp *o)
{
    Vec dir;
    Vec perp;
    Vec np;
    Vec a;
    Vec b;
    Vec s;
    Hit hit;
    Vec s2;
    Ctrl *w = o->owner;
    int path = o->x4;
    char *pos = (char *)&o->x130;
    float zero;
    float len;

    vu0_sub4(&dir, pos, *(char **)((char *)(((char *)o->obj)) + 0x134));
    dir.v.y = 0.0f;
    vu0_unit3(&dir);
    len = vu0_lengthSq3(&dir);
    zero = 0.0f;
    ASM_BARRIER("" : "+f"(zero));
    if (len == zero) {
        vu0_sub4(&dir, pos, *(char **)((char *)(((char *)o->obj)) + 0x138));
        dir.v.y = zero;
        vu0_unit3(&dir);
    }
    quatAxis(&perp, &o->xD0);
    perp.v.y = zero;
    vu0_unit3(&perp);
    switch (w->x154) {
    case 3: {
        vu0_sub4(&a, (char *)&w->x160, *(char **)((char *)(((char *)o->obj)) + 0x134));
        vu0_sub4(&b, (char *)&w->x160, (char *)&w->x170);
        a.v.y = zero;
        b.v.y = zero;
        vu0_unit3(&a);
        vu0_unit3(&b);
        if (vu0_dot3(&a, &b) < 0.049999998f) {
            w->x30 = 0;
            w->x154 = 0;
            setRouteLockPathWork(path, 0);
        }
        break;
    }
    case 1: {
        vu0_scale3(&s, &dir, -w->x194);
        s.v.y += w->x198;
        vu0_add3(&np, pos, &s);
        np.v.w = 1.0f;
        w->x154 = 2;
        Q((char *)&w->x160) = np.q;
        setRouteLockPathWork(path, 1);
        break;
    }
    case 2: {
        if (chkAttainExecLayout(o->x4, (char *)&w->x160, ((char *)o->obj), ((char *)o->chr)) == 1 || vu0_distXZ(pos, *(char **)((char *)(((char *)o->obj)) + 0x134)) < w->x194) {
            w->x154 = 3;
            Q((char *)&w->x160) = Q(pos);
            Q((char *)&w->x170) = Q(*(char **)((char *)(((char *)o->obj)) + 0x134));
            {
                s128 rot = Q(*(char **)((char *)(((char *)o->obj)) + 0x13C));

                w->x190 = zero;
                Q((char *)&w->x180) = rot;
            }
        } else if (ClipCollisionDirect(&hit, *(char **)((char *)(((char *)o->obj)) + 0x134), pos, getPathColiGroup(o->x4)) != 0) {
            w->x154 = 3;
            Q((char *)&w->x160) = Q(pos);
            Q((char *)&w->x170) = Q(*(char **)((char *)(((char *)o->obj)) + 0x134));
            {
                s128 rot = Q(*(char **)((char *)(((char *)o->obj)) + 0x13C));

                w->x190 = zero;
                Q((char *)&w->x180) = rot;
            }
        } else {
            vu0_scale3(&s2, &dir, -w->x194);
            s2.v.y += w->x198;
            vu0_add3(&np, pos, &s2);
            np.v.w = 1.0f;
            Q((char *)&w->x160) = np.q;
        }
        break;
    }
    case 0:
        break;
    }
    vu0_apply(out, (char *)o + 0x20, (char *)&w->x160);
    return 1;
}

static void birdClipPathPoint(Tmp *o, float *dir, float *v, Vec4 *out)
{
    Vec4 tmp;
    Vec4 rot;
    char clip[0x50];
    char mtx[0x40] __attribute__((aligned(16)));
    Ctrl *c;
    float d;
    float r;
    int i;
    const float *ang;

    c = o->owner;
    d = vu0_dot3(dir, v);
    if (0.0f <= d) {
        if (c->x194 + c->x19C <= vu0_distXZ(&c->x160, *(void **)(((char *)o->obj) + 0x134)) && 0.8660254f <= d) {
            c->x154 = 2;
            birdGetPathOffsetPoint(o, dir, out);
            goto search;
        }
        vu0_scale3(tmp.f, dir, c->x194 + c->x19C);
    } else {
        r = c->x194 + c->x19C;
        if (r <= vu0_distXZ(&c->x160, *(void **)(((char *)o->obj) + 0x134)))
            vu0_scale3(tmp.f, dir, -r);
        else
            vu0_scale3(tmp.f, dir, r);
    }
search:
    ang = RO_00181420;
    for (i = 0; i < 8; i++) {
        iosRotMatrixY(mtx, *ang * 0.017453293f);
        vu0_apply(rot.f, mtx, tmp.f);
        rot.f[1] += c->x198 / c->x194 * (c->x194 + c->x19C);
        vu0_add3(out->f, o->x130.f, rot.f);
        out->f[3] = 1.0f;
        ang++;
        if (ClipCollisionDirect(clip, *(void **)(((char *)o->obj) + 0x134), out, getPathColiGroup(o->x4)) != 0)
            continue;
        if (ClipCollisionDirect(clip, out, &o->x130, getPathColiGroup(o->x4)) == 0)
            break;
    }
    if (i == 8) {
        tmp.f[1] += c->x198 / c->x194 * (c->x194 + c->x19C);
        vu0_add3(out->f, o->x130.f, tmp.f);
        out->f[3] = 1.0f;
    }
    c->x154 = 1;
    ((Vec4 *)&c->x160)->q = out->q;
    if (addPassageInsertPos(o->x4, out))
        setRayCutPassageWork(o->x4, 0, 0);
}

static void birdKeepPathHeight(u_long128 *out, u_long128 *pos, float *dir, Tmp *obj)
{
    Vec4f d;
    Vec4f ofs;
    Vec4f h;
    Vec4f p;
    Vec4f q;
    Vec4f w;
    char col[0x50] __attribute__((aligned(16)));
    float turn0, pitch0, turn1, pitch1;
    Ctrl *wk;
    char *base;
    float len, total, dist, t, a, b, f, ta, tb;

    wk = obj->owner;
    vu0_sub4(d, pos, (char *)&obj->x120);
    len = vu0_length3(d);
    total = len / wk->x224;
    vu0_normalize3(d, d);
    a = vu0_dot3(d, dir);
    vu0_add4(h, d, dir);
    vu0_normalize3(h, h);
    b = vu0_dot3(h, dir);
    dist = len * a / b;
    vu0_scale3(ofs, h, -dist);
    *out = *pos;
    dist = __builtin_fabsf(dist);
    base = (char *)&obj->x120;
    f = 0.19999999f;
    getTurnAndPitchFromDir(dir, &turn0, &pitch0);
    do {
        t = dist * f / wk->x224;
        if (t < 2.0f || total - t < 2.0f)
            continue;
        vu0_scale3(p, ofs, f);
        vu0_add4(p, p, pos);
        vu0_sub4(q, p, base);
        vu0_normalize3(q, q);
        getTurnAndPitchFromDir(q, &turn1, &pitch1);
        ta = calcAngleTime(turn1 - turn0, obj->x148, obj->owner->x9C,
                          obj->owner->xA8);
        tb = calcAngleTime(pitch1 - pitch0, obj->x14C, obj->owner->x98,
                          obj->owner->xA8);
        if (ta < t && tb < t) {
            p[3] = 1.0f;
            vu0_apply(w, (char *)obj + 0x60, p);
            if (ClipCollisionDirect(col, *(void **)(((char *)obj->obj) + 0x134), w, gcGlobalVar.x238) == 0) {
                *out = *(u_long128 *)p;
                return;
            }
        }
    } while ((f += 0.0999999940395355224609375f) <= 0.79999995231628418f);
}

static inline void negate4_Steer(float *v)
{
    float m = -1.0f;
    vu0_mulBy4(v, m);
}

static inline void lerpNorm(float *out, float *a, float *b, float t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG((float)(t));
        EeReg r8 = {{0}};
        r8 = o3;
        vu0_qmtc2(7, r8);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 9);
        vu0_load(14, EE_ADDR(o0, 0x0));
        vu0_mul(&VF(15), VU0_XYZW, VF(14), VF(14));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 1));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 2));
        vu0_add(&VF(15), VU0_X, VF(15), vu0_bc(VF(15), 3));
        vu0_rsqrtq(VF(0).f[3], VF(15).f[0]);
        vu0_mul(&VF(15), VU0_XYZW, VF(14), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 15);
    }
#else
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
#endif
}

static inline void slerpTo(float *dst, float *q, float t)
{
    Vec4f c;
    float dv;
    *(u_long128 *)c = *(u_long128 *)dst;
    *(volatile float *)&dv = vu0_dot4(q, c);
    if (*(volatile int *)&dv < 0)
        negate4_Steer(c);
    lerpNorm(dst, q, c, t);
}

static void birdFlyTowardPoint(u_long128 *pos, float *dir, int arg2, int arg3, int arg4, Tmp *obj)
{
    Vec4f p;
    Vec4f d;
    Vec4f q;
    Vec4f mq;
    Vec4f z;
    float turn, pitch, turn2, pitch2;
    Ctrl *wk;
    char *pw;
    int go;
    int near;
    int ok;
    float len;

    go = 1;
    {
        u_long128 start = *pos;

        ASM_COPY(wk, ((char *)obj->owner));
        *(u_long128 *)p = start;
    }
    pw = *(char **)&obj->x4;
    if (wk->x30 != 0) {
        getCalcAttackPassagePoint2(p, obj);
        arg4 = 1;
    } else if (wk->x3C == 1) {
        arg4 = 1;
    }
    if (arg4 == 0) {
        if (getPassageNum(pw) == 2 && wk->x154 == 1) {
            arg2 = 0;
            arg3 = 0;
            *(u_long128 *)p = *(u_long128 *)((char *)obj + 0x110);
            ASM_BARRIER_VOLATILE("" ::: "memory");
            wk->x40 = 1;
        } else {
            birdKeepPathHeight(p, pos, dir, obj);
        }
    } else if (*(int *)(pw + 0xE0) == 2) {
        birdGetPathPoint(p, obj);
    }
    vu0_sub4(d, p, (char *)&obj->x120);
    len = vu0_length3(d);
    vu0_normalize3(d, d);
    getTurnAndPitchFromDir(d, &turn, &pitch);
    {
        float a = obj->x184;
        float s = pitch + a;
        if (__builtin_fabsf(s) >= 1.0471975f) {
            if (s >= 0.0f)
                pitch = 1.0471975f - a;
            else
                pitch = -1.0471975f - a;
        }
    }
    if (arg4 != 0) {
        if (wk->x3C == 1) {
            if (*((int *)obj->x1C) == *(int *)&wk->xD0) {
                go = 0;
                SETSTATUS(ScriptCtrlDef_SCRBirdHoveringAttack);
            } else if (len < wk->xD8) {
                go = 0;
                if (wk->xDC > wk->x224)
                    wk->x22C = obj->x15C;
                if (len < wk->xD8)
                    SETSTATUS(ScriptCtrlDef_SCRBirdHoveringAttack);
                else
                    SETSTATUS(ScriptCtrlDef_SCRGlide);
            }
        } else if (*(int *)(pw + 0xE0) == 0) {
            if (*((int *)obj->x1C) == *(int *)&wk->xC0) {
                go = 0;
                SETSTATUS(ScriptCtrlDef_SCRStop);
            } else if (len < wk->x104) {
                go = 0;
                if (wk->xCC > wk->x224)
                    wk->x22C = obj->x15C;
                if (len < wk->xC8)
                    SETSTATUS(ScriptCtrlDef_SCRStop);
                else
                    SETSTATUS(ScriptCtrlDef_SCRGlide);
            }
        } else if (wk->x154 >= 2) {
            go = 0;
            if (wk->x154 == 3 && wk->x1A0 <= wk->x190)
                SETSTATUS(ScriptCtrlDef_SCRAttack0);
            if (wk->x1A4 > wk->x224) {
                wk->x22C = obj->x15C;
                if ((unsigned int)(wk->x154 - 2) < 2)
                    SETSTATUS(ScriptCtrlDef_SCRGlide);
                else if (wk->x34 != 0)
                    SETSTATUS(ScriptCtrlDef_SCRFlapWing);
            } else {
                SETSTATUS(ScriptCtrlDef_SCRGlide);
            }
        }
    }
    if (go != 0) {
        float tt, ta, tb;
        near = 0;
        ok = 0;
        tt = len / wk->x224;
        ta = calcAngleTime(turn, obj->x148, *(float *)(((char *)obj->owner) + 0x9C),
                           *(float *)(((char *)obj->owner) + 0xA8));
        tb = calcAngleTime(pitch, obj->x14C, *(float *)(((char *)obj->owner) + 0x98),
                           *(float *)(((char *)obj->owner) + 0xA8));
        if (ta * 1.05f <= tt && tb * 1.05f <= tt) {
            float lim = wk->x9C;
            if (lim * 0.5f > __builtin_fabsf(turn) && wk->x98 * 0.5f > __builtin_fabsf(pitch)) {
                float f = obj->x1A0;
                near = 1;
                if (f == 0.0f || wk->x78 <= f)
                    ok = 1;
            } else if (!(__builtin_fabsf(turn) < lim && __builtin_fabsf(pitch) < wk->x98)) {
                arg2 = 1;
            }
        } else {
            arg2 = 1;
        }
        if (wk->x94 > wk->x224) {
            wk->x22C = obj->x15C;
            if (obj->x15C > -0.099999996f) {
                if (ok != 0) {
                    if (wk->x34 != 0)
                        SETSTATUS(ScriptCtrlDef_SCRFlapWing);
                } else if (birdIsTargetKey(obj) != 0) {
                    SETSTATUS(ScriptCtrlDef_SCRGlide);
                }
            } else if (wk->x38 != 0) {
                SETSTATUS(ScriptCtrlDef_SCRHovering);
            }
        } else if (near != 0 && arg3 == 0) {
            if (wk->x224 < wk->x90) {
                wk->x22C = obj->x15C;
                if (obj->x15C > -0.099999996f && ok != 0 && wk->x34 != 0)
                    SETSTATUS(ScriptCtrlDef_SCRFlapWing);
            }
        } else if (arg2 != 0) {
            float v = obj->x160;
            if (v >= 0.0f && wk->x38 != 0)
                SETSTATUS(ScriptCtrlDef_SCRHovering);
            else
                wk->x22C = v;
        } else {
            float v = obj->x15C;
            if (0.0f < v)
                wk->x22C = 0.0f;
            else
                wk->x22C = v;
        }
    }
    if (wk->x154 != 3 && *((int *)obj->x1C) != *(int *)&wk->xC0 && *((int *)obj->x1C) != *(int *)&wk->xD0) {
        int lock = 0;
        float pp = pitch;
        float tu = turn;
        float h = obj->x1A0;
        if (0.0f < h && 0.0f <= obj->x184) {
            float r = wk->x6C;
            if (0.0f < r && h < r) {
                if (__builtin_fabsf(iosGetASinfExact(h / r)) < pp + obj->x184)
                    lock = 1;
            }
        }
        calcMoveQuaternion(mq, IdentityQuaternion.f, wk->x240.f, wk->xA8);
        vu0_axisZ(z, mq);
        getTurnAndPitchFromDir(z, &turn2, &pitch2);
        if (chkMoveAngle(turn2 * 1.05f, tu) != 0) {
            tu = 0.0f;
        } else {
            float l = wk->x9C;
            float r = __builtin_fabsf(tu) / l;
            if (1.0f < r)
                r = 1.0f;
            if (tu < 0.0f)
                r = -r;
            tu = r * l;
        }
        if (lock != 0) {
            pp = -wk->x98;
        } else {
            float a = obj->x184;
            if (a >= 0.52359874f && pp < 0.0f) {
                pp = -wk->x98;
            } else if (a >= 0.0f && pp < 0.0f && pp - a > -0.52359874f) {
                pp = -wk->x98;
            } else if (a * (obj->x184 + pp) < 0.0f && 0.6981317f < pp) {
                pp = wk->x98;
            } else if (obj->x184 * (obj->x184 + pp) < 0.0f && pp < -0.6981317f) {
                pp = -wk->x98;
            } else if (chkMoveAngle(pitch2 * 1.05f, pp) != 0) {
                pp = 0.0f;
            } else if (__builtin_fabsf(turn) >= 1.0471975f) {
                float a2 = obj->x184;
                float s = a2 + pp;
                if (s >= 0.0f) {
                    if (0.26179937f < s)
                        pp = 0.26179937f - a2;
                    pp = adjustAngleForLimit(adjustAngleForLimit(pp, 0.26179937f), wk->x98);
                } else {
                    pp = adjustAngleForLimit(pp / (turn / wk->x9C), wk->x98 * 0.5f);
                }
            } else {
                float l = wk->x98;
                float r = __builtin_fabsf(pp) / l;
                if (1.0f < r)
                    r = 1.0f;
                if (pp < 0.0f)
                    r = -r;
                pp = r * l;
            }
        }
        GetQuaternionByEulerYXZ(q, pp, tu, 0.0f);
        slerpTo(wk->x240.f, q, obj->x150);
        GetQuaternionByEulerYXZ(wk->x260.f, pitch, turn, 0.0f);
    }
}

#define ANALYZE_XZ ((void (*)(int, char *, float *, int, int, float, float))analyzeMotionPropertyXZ)

inline static void negate4_Root(Vec *v)
{
  float m = -1.0f;
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(v);
    EeReg o1 = EE_REG(m);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_qmtc2(6, o1);
    vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
    vu0_store(EE_ADDR(o0, 0x0), 5);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
#endif
}

inline static void blend4_Root(Vec *out, Vec *b, Vec *a, float t)
{
  union 
  {
    float f;
    int i;
  } dsign;
  dsign.f = vu0_dot4(a, b);
  if (dsign.i < 0)
    negate4_Root(b);
  vu0_lerp4(out, a, b, t);
  vu0_normalize4(out);
}

inline static void lerp4b(Vec *out, Vec *a, Vec *b, float t)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    EeReg o1 = EE_REG(a);
    EeReg o2 = EE_REG(b);
    EeReg o3 = EE_REG((float)(t));
    EeReg r8 = {{0}};
    r8 = o3;
    vu0_qmtc2(7, r8);
    vu0_load(5, EE_ADDR(o1, 0x0));
    vu0_load(6, EE_ADDR(o2, 0x0));
    vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
    vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
    vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
    vu0_store(EE_ADDR(o0, 0x0), 9);
}
#else
__asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t), "r"(b), "r"(b) : "$8", "memory");
#endif
}

inline static void blend4b(Vec *out, Vec *b, Vec *a, float t)
{
  union 
  {
    float f;
    int i;
  } dsign;
  dsign.f = vu0_dot4(a, b);
  if (dsign.i < 0)
    negate4_Root(b);
  lerp4b(out, a, b, t);
  vu0_normalize4(out);
}

inline static float distXZ(void *a, void *b)
{
  float r;
#ifdef TARGET_PC
{
    EeReg o0 = {{0}};
    EeReg o1 = EE_REG(a);
    EeReg o2 = EE_REG(b);
    EeReg r2 = {{0}};
    vu0_load(5, EE_ADDR(o1, 0x0));
    vu0_load(6, EE_ADDR(o2, 0x0));
    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
    vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
    vu0_sqrtq(VF(7).f[0]);
    r2 = vu0_cfc2q();
    o0 = r2;
    EE_OUT(r, o0);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
#endif
  return r;
}

static void birdUpdateFlight(Tmp *p)
{
#ifdef TARGET_PC
  /* One block, as the PS2's frame lays these out: a matrix written at s0, s10
   * or s80 runs on over the next three. */
  struct {
    Vec s0;
    Vec s10;
    Vec s20;
    Vec s30;
    Vec s40;
    Vec s50;
    Vec s60;
    Vec s70;
    Vec s80;
    Vec s90;
    Vec sA0;
    Vec sB0;
    Vec sC0;
  } frame __attribute__((aligned(16)));
#define s0 frame.s0
#define s10 frame.s10
#define s20 frame.s20
#define s30 frame.s30
#define s40 frame.s40
#define s50 frame.s50
#define s60 frame.s60
#define s70 frame.s70
#define s80 frame.s80
#define s90 frame.s90
#define sA0 frame.sA0
#define sB0 frame.sB0
#define sC0 frame.sC0
#else
  Vec s0;
  Vec s10;
  Vec s20;
  Vec s30;
  Vec s40;
  Vec s50;
  Vec s60;
  Vec s70;
  Vec s80;
  Vec s90;
  Vec sA0;
  Vec sB0;
  Vec sC0;
#endif
  Chr *chr = p->chr;
  Ctrl *c = p->owner;
  float sD0;
  float sD4;
  float sD8;
  float sDC;
  float sE0;
  char *m;
  float t;
  float d;
  float d2;
  float r;
  float a;
  float b;

  if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == chr->x510)
  {
    m = p->x1C->x0;
    if (m == c->xC0 || m == c->xD0)
    {
      if (chr->x360)
      {
        float h = chr->x4E4;
        c->x150 = h;
        c->x110.q = p->obj->pos->q;
        c->x110.v.y -= h;
        ANALYZE_XZ(p->x8, p->x1C->x0, &c->x134, 0, 0, 1.0f, p->x1C->xC);
        c->x138 = p->x1C->xC;
        c->x130 = 0;
        c->x140.q = p->obj->quat->q;
      }
      if (p->target == 0)
        goto end;
      {
        float one;
        vu0_sub4(&s20, p->target, &c->x110);
        s20.v.y = 0;
        vu0_unit3(&s20);
        one = 1.0f;
        s20.v.w = one;
        {
        register Vec *step REGPIN("$4") = &s10;

        ASM_BARRIER("" : "+r"(step));
        vu0_scale4(step, &s20, c->xF8);
        ASM_BARRIER_VOLATILE("");
        ASM_BARRIER("" : : : "$2");
        vu0_add3(&s0, p->target, step);
        }
        s0.v.w = one;
        c->x120.q = s0.q;
        c->x120.v.y += c->xF4;
        c->x130 += gcGlobalVar.x190;
        s40.q = p->obj->pos->q;
        s40.v.y -= c->x150;
        vu0_sub4(&s30, &s0, &s40);
        s30.v.y = 0;
        s30.v.w = one;
        vu0_unit3(&s30);
        GetQuaternionByAxisDirZY(&s50, &s30, &YUnitVector);
        if (c->x100 > c->x130)
        {
          {
            float t = getRatioFromInterp(c->x100, c->x130);
            Vec *out = p->obj->quat;

            s60.q = c->x140.q;
            blend4b(out, &s60, &s50, t);
          }
          ANALYZE_XZ(p->x8, p->x1C->x0, &c->x134, 0, 0, one, p->x1C->xC);
          c->x110.q = s40.q;
          c->x138 = p->x1C->xC;
        }
        else if (c->x3C == 1)
        {
          Obj *o = GetLayoutClass(SCRGetFirstObj(gcGlobalVar.x2B0));
          vu0_sub4(&s30, o->pos, p->obj->pos);
          s30.v.w = one;
          s30.v.y = 0;
          vu0_unit3(&s30);
          GetQuaternionByAxisDirZY(&s50, &s30, &YUnitVector);
          DivQuaternion(&s60, &s50, p->obj->quat);
          GetLimitationQuaternion(&s60, &s60, gcGlobalVar.x190 * 0.087266465f);
          vu0_quatMul(p->obj->quat, p->obj->quat, &s60);
          vu0_normalize4(p->obj->quat);
        }
        else
        {
          p->obj->quat->q = s50.q;
        }
        vu0_clear(c->x260.f);
        c->x240.q = IdentityQuaternion.q;
        c->x230 = 0;
        d = vu0_dist3b(&s0, &c->x110) / c->x134;
        if (c->x100 > c->x130)
        {
          s70.q = p->obj->pos->q;
          s70.v.y -= c->x150;
          vu0_clear(s60.f);
          s60.v.z = p->chr->x9E0.v.z * d;
          quatToMatrix(s80.f, p->obj->quat->f);
          ASM_BARRIER("" : : : "$3");
          vu0_clear(sB0.f);
          ASM_BARRIER_VOLATILE("");
          vu0_apply(&s60, &s80, &s60);
          vu0_add3(p->obj->pos, &s70, &s60);
        d2 = p->chr->x4E4;
        }
        else
        {
          vu0_sub4(&sC0, &s0, &c->x110);
          vu0_unit3(&sC0);
          sC0.v.w = 1.0f;
          analyzeMotionProperty2XZ(p->x8, p->x1C->x0, &sD0, 0, 0, 1.0f, c->x138, p->x1C->x8);
          sD0 *= d;
          vu0_scale3(&sC0, &sC0, sD0);
          vu0_add3(p->obj->pos, &c->x110, &sC0);
        d2 = p->chr->x4E4;
        }
        c->x150 = d2;
        {
          register Vec *pos REGPIN("$3") = p->obj->pos;

          pos->v.y += c->x150;
        }
        c->x224 = d * vu0_length3b(&p->chr->x9E0) * gcGlobalVar.x194;
        goto end;
      }
    }
    else if (c->x154 == 3)
    {
      float zero = 0.0f;
      float span;
      float k;
      float k2;
      float one;
      float dy;
      c->x190 += gcGlobalVar.x190;
      c->x224 += c->x22C * gcGlobalVar.x190;
      if (c->x224 < zero)
        c->x224 = zero;
      span = distXZ(&c->x160, &c->x170);
      k = distXZ(&c->x160, p->obj->pos) / span;
      one = 1.0f;
      k *= k;
      if (one < k)
        k = one;
      if (c->x1A0 > c->x190)
      {
        dy = (p->obj->pos->v.y - c->x160.v.y) / k;
        vu0_sub4(&s10, p->obj->pos, &c->x160);
        s10.v.y = zero;
        vu0_unit3(&s10);
        vu0_scale4(&s10, &s10, span);
        c->x170.v.x = c->x160.v.x + s10.v.x;
        c->x170.v.y = c->x160.v.y + dy;
        c->x170.v.z = c->x160.v.z + s10.v.z;
      }
      vu0_sub4(&s20, &c->x160, p->obj->pos);
      vu0_unit3(&s20);
      getTurnAndPitchFromDir(&s20, &sD4, &sD8);
      vu0_axisZ(&s40, &p->xD0);
      vu0_scale3(&s40, &s40, c->x224 * gcGlobalVar.x190);
      vu0_add3(&s40, &s40, p->obj->pos);
      k2 = distXZ(&c->x160, &s40) / span;
      k2 *= k2;
      if (one < k2)
        k2 = one;
      s40.v.y = p->obj->pos->v.y - (c->x170.v.y - c->x160.v.y) * (k - k2);
      vu0_sub4(&s30, &s40, p->obj->pos);
      vu0_unit3(&s30);
      getTurnAndPitchFromDir(&s30, &sDC, &sE0);
      GetQuaternionByEulerYXZ(&s0, sE0, sD4, zero);
      if (c->x1A0 > c->x190)
      {
        {
          float t = getRatioFromInterp(c->x1A0, c->x190);
          Vec *out = p->obj->quat;

          s50.q = c->x180.q;
          {
            Vec *to = &s50;
            Vec *from = &s0;
            Sign sign;

            sign.f = vu0_dot4(from, to);
            if (sign.i < 0)
              negate4_Root(&s50);
            vu0_lerp4(out, from, to, t);
            vu0_normalize4(out);
          }
        }
      }
      else
      {
        p->obj->quat->q = s0.q;
      }
      vu0_axisZ(&s50, p->obj->quat);
      vu0_scale3(&s50, &s50, c->x224 * gcGlobalVar.x190);
      vu0_add3(p->obj->pos, p->obj->pos, &s50);
      vu0_clear(c->x260.f);
      c->x240.q = IdentityQuaternion.q;
      c->x230 = 0;
      goto end;
    }
    else if (c->x3C == 2)
    {
      CharaCtrlSetScriptCtrlStatus(p->x8, ScriptCtrlDef_SCRHovering->x4);
      c->x224 = 0;
      s0.q = p->chr->x9E0.q;
      s0.v.w = 1.0f;
      s0.v.z = 0;
      quatToMatrix(s10.f, p->obj->quat->f);
      ASM_BARRIER_VOLATILE("");
      vu0_clear(s40.f);
      vu0_apply(&s0, &s10, &s0);
      vu0_add3(p->obj->pos, p->obj->pos, &s0);
      goto end;
    }
    else if (m == c->x200)
    {
      t = getRatioFromInterp((float)GetMotionResourceFrames(m + 0x50), p->x1C->x8);
      if (p->chr->x360)
      {
        c->x210.q = c->x250.q;
        c->x220 = c->x224;
      }
      vu0_axisZ(&s50, p->obj->quat);
      s50.v.y = 0;
      GetQuaternionByAxisDirZY(&s40, &s50, &YUnitVector);
      c->x224 = getValueInterp(c->x220, 0.0f, (float)GetMotionResourceFrames(p->x1C->x0 + 0x50), p->x1C->x8);
      {
        Vec *out = p->obj->quat;

        s60.q = c->x210.q;
        blend4_Root(out, &s60, &s40, t);
      }
      {
        register float *row REGPIN("$3") = s0.f;

        ASM_BARRIER("" : "+r"(row));
        quatToMatrix(row, p->obj->quat->f);
        row += 12;
        vu0_clear(row);
      }
      vu0_clear(c->x260.f);
      c->x240.q = IdentityQuaternion.q;
      c->x230 = 0;
    }
    else
    {
      float lim = c->x9C * c->xA0;
      float ang;
      float zero;
      vu0_normalize4(&c->x240);
      s80.q = IdentityQuaternion.q;
      {
        float t0 = gcGlobalVar.x190;
        Vec *dst = &s60;
        Vec *to = &s80;
        Vec *from = &c->x240;
        Sign sign;

        sign.f = vu0_dot4(from, to);
        if (sign.i < 0)
          negate4_Root(&s80);
        vu0_lerp4(dst, from, to, t0);
        vu0_normalize4(dst);
      }
      vu0_quatMul(p->obj->quat, &p->xD0, &s60);
      vu0_normalize4(p->obj->quat);
      {
        register float *row REGPIN("$3") = s0.f;

        ASM_BARRIER("" : "+r"(row));
        quatToMatrix(row, p->obj->quat->f);
        row += 12;
        vu0_clear(row);
      }
      ang = 0;
      if (!birdIsTargetKey(p))
      {
        vu0_axisZ(&s90, &c->x240);
        *(int *)&s90.v.y = 0;
        vu0_unit3(&s90);
        ang = adjustAngleForLimit(iosGetATan2fExact(s90.v.x, s90.v.z) * c->xA0, c->xA4);
      }
      if (0 < p->x1A0 && 0 < c->x68 && p->x1A0 < c->x68)
      {
        float s = iosGetASinfExact(p->x1A0 / c->x68);
        ang = adjustAngleForLimit(ang, __builtin_fabsf(s));
      }
      zero = 0;
      c->x234 = a = adjustAngleForLimit(ang - c->x230, lim);
      a = adjustAngleForLimit(a, lim);
      c->x234 = a;
      c->x230 += a * gcGlobalVar.x190;
      b = adjustAngleForLimit(c->x230, c->xA4);
      c->x230 = b;
      GetQuaternionByEulerYXZ(&s70, zero, zero, -b);
      vu0_quatMul(p->obj->quat, p->obj->quat, &s70);
      vu0_normalize4(p->obj->quat);
      c->x224 += c->x22C * gcGlobalVar.x190;
      if (c->x224 < zero)
        c->x224 = zero;
    }
    {
      float z;
      s80.q = p->chr->x9E0.q;
      z = s80.v.z;
      if (z < 0.0f)
      {
        z = 0.0f;
        s80.v.z = z;
      }
      z *= c->xB0 * c->x224;
      s80.v.z = z;
      vu0_scale3(&sA0, &ZUnitVector, c->x224 * gcGlobalVar.x190);
      vu0_add4(&sA0, &sA0, &s80);
      sA0.v.w = 1.0f;
      vu0_apply(&sA0, &s0, &sA0);
      vu0_add3(p->obj->pos, p->obj->pos, &sA0);
    }
  }
  else if (MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB == chr->x510)
  {
    GetStabYRotQuaternion(&s0, p->obj->quat);
    {
      register float *rows REGPIN("$3") = s10.f;

      ASM_BARRIER("" : "+r"(rows));
      quatToMatrix(rows, s0.f);
    }
    ASM_BARRIER_VOLATILE("");
    vu0_clear(s40.f);
    vu0_apply(&s50, &s10, &p->chr->x9E0);
    vu0_add3(p->obj->pos, p->obj->pos, &s50);
    vu0_clear(p->obj->x30.f);
  }
  else
  {
    Pass *info = p->x1C;
    char *walk = c->xC0;

    ASM_BARRIER("" : : : "memory");
    if (info->x4 == walk && chr->x360)
      p->obj->pos->q = c->x120.q;
    c->x224 = vu0_length3b(&p->chr->x9E0) * gcGlobalVar.x194;
    vu0_clear(c->x260.f);
  }
end:
  c->x250.q = p->obj->quat->q;
}
#ifdef TARGET_PC
#undef s0
#undef s10
#undef s20
#undef s30
#undef s40
#undef s50
#undef s60
#undef s70
#undef s80
#undef s90
#undef sA0
#undef sB0
#undef sC0
#endif

inline static void quatToMatrixPinned(float *out, float *quat)
{
  register float *src REGPIN("$2") = quat;

#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    EeReg o1 = EE_REG(src);
    vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
    vu0_load(11, EE_ADDR(o1, 0x0));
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
    vu0_store(EE_ADDR(o0, 0x0), 14);
    vu0_store(EE_ADDR(o0, 0x10), 15);
    vu0_store(EE_ADDR(o0, 0x20), 16);
}
#else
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
                         : : "r"(out), "r"(src));
#endif
}

inline static void unitRow_Move(float *out)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(out);
    vu0_store(EE_ADDR(o0, 0x0), 0);
}
#else
__asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out), "r"(out) : "memory");
#endif
}

inline static void negate4_Move(Vec *v)
{
  float m = -1.0f;
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(v);
    EeReg o1 = EE_REG(m);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_qmtc2(6, o1);
    vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
    vu0_store(EE_ADDR(o0, 0x0), 5);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
#endif
}

inline static void blend4_Move(Vec *out, Vec *b, Vec *a, float t)
{
  union 
  {
    float f;
    int i;
  } dsign;
  dsign.f = vu0_dot4(a, b);
  if (dsign.i < 0)
    negate4_Move(b);
  vu0_lerp4(out, a, b, t);
  vu0_normalize4(out);
}

/* Moves the bird for one frame: hovering follows the motion's own root, gliding falls and rolls. */
static void birdMove(Tmp *p)
{
    Ctrl *c = p->owner;

    if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == *(int *)((char *)(((char *)p->chr)) + 0x510)) {
    if (*(int *)((char *)(((char *)p->x1C)) + 0) == c->x1C0) {
        Vec quat;
        float m[4][4] __attribute__((aligned(16)));
        Vec mv;
        Vec to;
        float ratio = 1.0f;

        to.q = Q(*(char **)((char *)(((char *)p->obj)) + 0x134));
        to.v.y -= c->x1D4 * 2.0f;
        {
            Hit hit;

            if (ClipCollisionDirect(&hit, *(char **)((char *)(((char *)p->obj)) + 0x134), &to, gcGlobalVar.x238) != 0) {
                Vec pot;
                Vec d;
                float h = *(float *)((char *)(*(char **)((char *)(((char *)p->obj)) + 0x134)) + 4) - (hit.pos.v.y + c->x1E4);

                PredictMotionGeometryPotentialWithScaleElem(d.f, pot.f, *(char **)&p->x8, *(char **)((char *)(((char *)p->x1C)) + 0), *(float *)((char *)(((char *)p->x1C)) + 0xC), -1.0f);
                ratio = __builtin_fabsf(h / pot.v.y);
            }
        }
        GetStabYRotQuaternion(&quat, *(char **)((char *)(((char *)p->obj)) + 0x13C));
        quatToMatrix(m[0], quat.f);
        unitRow_Move(m[3]);
        mv.q = Q(((char *)p->chr) + 0x9E0);
        mv.v.y *= ratio;
        vu0_apply(&mv, m, &mv);
        vu0_add3(*(char **)((char *)(((char *)p->obj)) + 0x134), *(char **)((char *)(((char *)p->obj)) + 0x134), &mv);
        {
            Vec baseQ;
            Vec ea;
            Vec eb;
            s128 buf[*(short *)((char *)(((char *)p->obj)) + 0x1B4)];

            GetMotionIntFrame(buf, *(char **)((char *)(((char *)p->x1C)) + 0) + 0x50, (int)*(float *)((char *)(((char *)p->x1C)) + 8), *(short *)((char *)(((char *)p->obj)) + 0x1B4));
            GetCharacterClassBaseQ(&baseQ, buf, ((char *)p->chr));
            GetEulerYXZFromQuaternion(&ea, &quat);
            GetEulerYXZFromQuaternion(&eb, &baseQ);
            GetQuaternionByEulerYXZ(*(char **)((char *)(((char *)p->obj)) + 0x13C), eb.v.x, ea.v.y, 0.0f);
        }
    } else {
        Vec to;
        Hit hit;
        Vec out;
        Vec qa;
        Vec qb;
        Vec t;
        float m[4][4] __attribute__((aligned(16)));

        to.q = Q(*(char **)((char *)(((char *)p->obj)) + 0x134));
        to.v.y -= c->x1D4;
        if (ClipCollisionDirect(&hit, *(char **)((char *)(((char *)p->obj)) + 0x134), &to, gcGlobalVar.x238) != 0) {
            CharaCtrlSetScriptCtrlStatus(p->x8, ScriptCtrlDef_SCRStop->x4);
        } else {
            {
                float pitch = 0.0f;

                if (p->x184 < __builtin_fabsf(c->x1F0))
                    pitch = c->x1F8;
                GetQuaternionByEulerYXZ(&qa, pitch, 0.0f, 0.0f);
            }
            {
                Vec *o = V(c, 0x240);

                qb.q = o->q;
                blend4_Move(o, &qb, &qa, p->x150);
                vu0_normalize4(o);
            }
            {
                Vec *from = V(c, 0x240);
                Vec *to2;
                Vec *o;
                float r;
                Sign sign;

                t.q = IdentityQuaternion.q;
                to2 = &t;
                o = &out;
                r = gcGlobalVar.x190;
                sign.f = vu0_dot4(from, &t);
                if (sign.i < 0)
                    negate4_Move(&t);
                vu0_lerp4(o, from, to2, r);
                vu0_normalize4(o);
            }
            vu0_quatMul(*(char **)((char *)(((char *)p->obj)) + 0x13C), (char *)&p->xD0, &out);
            c->x230 = getValueInterp(c->x230, 0.0f, c->xA8, gcGlobalVar.x190);
            GetQuaternionByEulerYXZ(&qb, 0.0f, 0.0f, -c->x230);
            vu0_quatMul(*(char **)((char *)(((char *)p->obj)) + 0x13C), *(char **)((char *)(((char *)p->obj)) + 0x13C), &qb);
            Q((char *)&c->x250) = Q(*(char **)((char *)(((char *)p->obj)) + 0x13C));
        }
        if (p->x184 >= 0.0f) {
            c->x224 += (-iosGetSinf(p->x184) * c->x1F4 - p->x158) * gcGlobalVar.x190;
            if (c->x224 < 0.0f)
                c->x224 = 0.0f;
            else if (c->x1FC < c->x224)
                c->x224 = c->x1FC;
        }
        quatToMatrixPinned(m[0], c->x250.f);
        unitRow_Move(m[3]);
        vu0_scale3(&t, &ZUnitVector, c->x224 * gcGlobalVar.x190);
        vu0_apply(&t, m, &t);
        vu0_add3(*(char **)((char *)(((char *)p->obj)) + 0x134), *(char **)((char *)(((char *)p->obj)) + 0x134), &t);
    }
    } else {
        c->x224 = vu0_length3b(((char *)p->obj) + 0x30);
    }
}

void deleteBirdCtrlWork(void)
{

}

void getLandMotionOffset(Tmp *p, s128 *out)
{
    *out = p->xF0.q;
}

void setParamBirdCtrlWork(BirdCtrlWork *w, float a, float b, float c, float d, float e, float f, float g, float h, float i, float j)
{
    w->unk80 = a;
    w->unk84 = b;
    w->unk88 = c;
    w->unk90 = d;
    w->unk94 = e;
    w->unk8C = f;
    w->unk98 = fabsf(g * 0.0174532925f);
    w->unk9C = fabsf(h * 0.0174532925f);
    w->unkA0 = i;
    w->unkA8 = j;
}

void setRouteAttackBirdCtrlWork(Ctrl *p)
{
    p->x30 = 1;
    p->x154 = 1;
}

void resetRouteAttackBirdCtrlWork(Ctrl *p)
{
    p->x30 = 0;
    p->x154 = 0;
}

void setFlapWingBirdCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x34)) = arg1;
}

void setHoveringBirdCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x38)) = arg1;
}

void setHoverAttackBirdCtrlWork(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3C)) = arg1;
}

static void birdStartFromCurrentPose(int obj, Ctrl *w)
{
    ObjCharacter *c = GetCharacterClass(obj);
    s128 v = ((Vec4 *)c->worldQuat)->q;

    w->x34 = 1;
    ((Vec4 *)&w->x250)->q = v;
    w->x38 = 1;
    w->x3C = 0;
    w->x30 = 0;
    w->x154 = 0;
    _resetBaseMoveWork(obj, w);
    birdClearAttack(w);
    birdClearCtrl(w);
}

static void birdClearCtrl(W *p)
{
    float f = RO_00181440.f[1];

    p->unk5C = 1.0f;
    p->unk58 = f;
    p->unk40 = 0;
    do {
        p->unk60 = 0;
    } while (0);
    p->unk44 = 0;
    p->unk54 = f;
    p->unk50 = f;
}

static void birdGetPathOffsetPoint(Tmp *o, float *dir, Vec4 *out)
{
    Ctrl *c = o->owner;
    Vec4 tmp;

    vu0_scale3(tmp.f, dir, -c->x194);
    tmp.f[1] += c->x198;
    vu0_add3(out->f, o->x130.f, tmp.f);
    out->f[3] = 1.0f;
    ((Vec4 *)&c->x160)->q = out->q;
}

static int birdIsTargetKey(Obj_Mot *o)
{
    Target *t = o->target;
    Key *k = o->key;

    return k->id == t->id;
}

static void birdClearAttack(Ctrl *p)
{
    *(int *)&p->x224 = 0;
    *(int *)&p->x22C = 0;
    *(int *)&p->x228 = 0;
    *(int *)&p->x230 = 0;
    *(int *)&p->x234 = 0;
    vu0_clear((char *)&p->x240);
    vu0_clear((char *)&p->x260);
}
