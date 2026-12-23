/* GAMECORE script conditions: the SCRCondition* tests (and two volume checks) a layout script branches on. */
#include "common.h"

typedef union { s128 q; float f[4]; int i[4]; } VecU;

typedef float Vec4[4] __attribute__((aligned(16)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

typedef struct {
    char pad0[0x3CA4];
    int f3CA4;
    int f3CA8;
    int f3CAC;
} PathEx;

typedef struct {
    char pad0[0x380];
    int f380;
    char pad1[0x408 - 0x384];
    int f408;
} Way;

typedef struct {
    char pad[0x380];
    int f380;
    char pad384[0x1C];
    int state;
    char pad3A4[0x64];
    int f408;
} PathWork;

typedef struct {
    long w[4];
} AttainRange;

extern int execCondition();
extern int nico_GetCharacterAttackedFlag(void *actor);
extern int *GetDamageClass(void *);
extern int GetDamagerClassDamageSheetType(int *);
extern int nico_GetCharacterAttackedGPAttr(void *, int);
extern void GetGeometryPointerPosition(VecU *, void *);
extern void SCRGetTargetPosXZDirOnMyCtrlGeo(VecU *, void *, VecU *);
extern char *getSCRDataCtrlWork(void *);
extern int getLastPassagePointIdx(char *);
extern int getLastPassageAreaIdx(char *);
extern char *getPointDataByAreaIdx(char *, int, int);
extern char *getPassageWork(char *, int);
extern int getNowPassagePointIdx(char *);
extern int getNowPassageAreaIdx(char *);
extern void execPointListSort(char *, char *, int);
extern int getNearPoint(char *, int, int *, int *, char *, int, int, int);
extern char *GetLayoutClass(void *);
extern float iosGetATan2fExact(float, float);
extern void *getPlayerColCont2(void *);
extern int ColCont2_IsParentObj(void *, void *);
extern int ColCont2_IsColStatus(void *, long, long);
extern int equipmentInvisibilityCloak(void);
extern int nico_GetPlayerCharacterRidingHorseObject(int);
extern char *GetCharacterClass(void *);
extern void *SCRGetFirstObj(void *);
extern int getTorchInfo(void *);
extern int getPathExFinish(PathEx *, int);
extern int getPPointPasasgeNum(int);
extern int changedGPIndex(void *, char *, void *);
extern int changedAPIndex(void *, char *);
extern int getDPGroupID(void *, int);
extern int changedDPGroupID(void *, void *, int, int);
extern int getWayFinish(Way *);
extern int getPathStatus(PathWork *);
extern int getPassageNum(char *);
extern float fabsf(float);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern int getPointDataFromEvent(char *, int, VecU *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern char *GetAnimationClass(void *);
extern int gStatGobjDispGflagChk(char *);
extern int _gameFlagChk(int);
extern void *SCRGetBossWork(void *);
extern float getBossPartsLifeRatio(void *, int);
extern float getBossWeakLifeRatio(void *, int);
extern float getBossPartsCurDamage(void *, int);
extern float getBossWeakCurDamage(void *, long);
extern float getPlayerHpRatio();
extern float getPlayerGrip();
extern float getHorseInterpSpeed(void *);
extern char *GetScriptAnimationClass(void *);
extern float *getGoalPointDataByAreaIdx(char *, int, int);
extern int GetSwordFlareHitPlaneAttribute(void *);
extern int CheckUnderVariableXZSurface(int, float *, float *, void *);
extern int getConnectPPointIdx(void *, int, int);
extern long stagemanager_checkstageAlreadyLoadedByStrptr(unsigned int *);
extern int get_main_cameraman(void);
extern int is_playing_lws_movie_now_game_camera(int);
extern int CheckSCRCharaAIWorkPtr(void *);
extern int existSoundBow();
extern int _omakeSelectFlagChk(int);
extern int _omakeGetFlagChk(int);
extern int getGameClearCnt();
extern int getGameHardMode();
extern int _gameWorkChk(int);
extern int getArrowObjParent(void *);
extern int getPlayerWeaponHitAttr(int);
extern int getBuryingWormCtrlWork(void *);
extern void setSCRAttainRange(void *, unsigned int *);
extern int chkAttainExecLayout(void *, void *, void *, void *);
extern void setAttainRangeStruct(void *, AttainRange *);
extern int B_001A5A70;
extern int B_001A5A74;
extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern float YUnitVector[];
extern int dispCompleteAlertNormal;
extern int dispCompleteAlertHard;

/* Result of the boss and horse conditions, set from outside and read back by the script. */
void setConditionResultBoss(int arg0)
{
    B_001A5A70 = arg0;
}

void setConditionResultHorse(int arg0)
{
    B_001A5A74 = arg0;
}

int SCRConditionResultBoss(void)
{
    return B_001A5A70;
}

int SCRConditionResultHorse(void)
{
    return B_001A5A74;
}

int SCRConditionTrue(void)
{
    return 1;
}

int SCRConditionSubFunc(int a, int b, int c, int d, int e, int f, int g, int h, int i)
{
    return execCondition(a, i);
}

/* Damage taken by the object. */
int SCRConditionAttacked(void *actor)
{
    return nico_GetCharacterAttackedFlag(actor);
}

int SCRConditionDamagedType(void *actor, int a, int b, int c, int type)
{
    int *d = GetDamageClass(actor);
    if (d[0] != 1)
        goto no;
    if (type != GetDamagerClassDamageSheetType(d))
        goto no;
    return 1;
no:
    return 0;
}

int SCRConditionDamagedWeaponType(char *object, int type)
{
    char *damage = ((char *)GetDamageClass(object));
    if (damage != 0 && *(int *)damage == 3) {
        if (type == 1) {
            int result = 0;
            int weapon = *(int *)(damage + 0x60);
            if (weapon == 1 || weapon == 3)
                result = 1;
            return result;
        }
        if (type == 0) {
            int result = 0;
            int weapon = *(int *)(damage + 0x60);
            if (weapon == 5 || weapon == 0 || weapon == 2 || weapon == 4)
                result = 1;
            return result;
        }
        return type == *(int *)(damage + 0x60);
    }
    return 0;
}

int SCRConditionDamagedColType(void *actor, int a1, int a2, int a3, int index, long type)
{
    int attr;

    if (*GetDamageClass(actor) == 0) {
        return 0;
    }
    attr = nico_GetCharacterAttackedGPAttr(actor, index);
    if (type != -1)
        return type == attr;
    return attr != 0;
}

int SCRConditionDamagedPosRight(void *a)
{
    VecU p;
    int *d = GetDamageClass(a);
    if (d[0] == 0)
        return 0;
    GetGeometryPointerPosition(&p, d + 4);
    SCRGetTargetPosXZDirOnMyCtrlGeo(&p, a, &p);
    if (!(0.0f <= p.f[0]))
        return 0;
    return 1;
}

/* Way points and the passage path. */
int SCRConditionLastPassagePointEventID(void *o, int id)
{
    char *w = getSCRDataCtrlWork(o);
    int pi = getLastPassagePointIdx(w);
    char *p = getPointDataByAreaIdx(w, pi, getLastPassageAreaIdx(w));
    if (p != 0 && id == *(short *)(p + 0x1C))
        return 1;
    return 0;
}

int SCRConditionNextPointEventID(void *a, int id)
{
    char *pt;
    char *w = getSCRDataCtrlWork(a);
    char *p = getPassageWork(w, 0);
    if (p != 0) {
        pt = getPointDataByAreaIdx(w, *(short *)(p + 0x14), *(int *)(p + 0x1C));
        if (pt != 0 && id == *(short *)(pt + 0x1C))
            return 1;
    }
    return 0;
}

int SCRConditionNowPassagePointEventID(void *o, int id)
{
    char *w = getSCRDataCtrlWork(o);
    int pi = getNowPassagePointIdx(w);
    char *p = getPointDataByAreaIdx(w, pi, getNowPassageAreaIdx(w));
    if (p != 0 && id == *(short *)(p + 0x1C))
        return 1;
    return 0;
}

int SCRConditionNowPassagePointEventIDRange(void *actor, int lo, int hi)
{
    char *work = getSCRDataCtrlWork(actor);
    int point = getNowPassagePointIdx(work);
    char *data = getPointDataByAreaIdx(work, point, getNowPassageAreaIdx(work));
    int id;

    if (data != 0) {
        for (id = lo; id <= hi; id++) {
            if (id == *(short *)(data + 0x1C))
                return 1;
        }
    }
    return 0;
}

int SCRConditionCheckWayOrientAttainPlayer(void *a)
{
    int i, j;
    char *w = getSCRDataCtrlWork(a);
    char *l = w + 0x2038;
    execPointListSort(w, l, *(int *)(*(char **)(w + 0x407C) + 0x134));
    return getNearPoint(w, 0, &i, &j, l, *(int *)(*(char **)(w + 0x407C) + 0x134), 1, 1);
}

static inline void vecNormalize(float *dst, float *src)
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
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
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

static inline void matApply(float *out, float *m, float *v)
{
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
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

int SCRConditionCheckAngleToNextPoint(void *obj, float deg)
{
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    float *p = ((float *)getPassageWork(w, 0));
    Vec4 m[4];
    VecQ d;
    float *v;
    float a;

    if (p == 0)
        return 0;
    quatPosToMatrix(m[0], *(float **)(l + 0x13C), *(float **)(l + 0x134));
    v = p;
    matInverse(m[0], m[0]);
    matApply(d.f, m[0], v);
    d.f[1] = 0;
    vecNormalize(d.f, d.f);
    a = iosGetATan2fExact(d.f[0], d.f[2]);
    return __builtin_fabsf(a) <= deg * 0.017453293f;
}

static inline int *dldTable(void *h)
{
    int off = *(int *)h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int *dldObj(void *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

/* Collision attribute of what the player, the object or the horse stands on. */
int SCRConditionPlayerParentColAttr(void *a, int b, int c, int d, int e, int f, int g, int *h)
{
    char *w = getSCRDataCtrlWork(a);
    int *o = dldObj(h);
    int ok;
    int r;

    if (o != 0 && o[2] != 0) {
        ok = 0;
        if (ColCont2_IsParentObj(getPlayerColCont2(*(int *)(w + 0x4078)), o))
            ok = 1;
    } else {
        ok = dldTable(h) == 0;
    }
    r = 0;
    if (ok)
        r = ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), e, f) != 0;
    return r;
}

int SCRConditionPlayerParentRangeColAttr(void *actor, int a1, int a2, int a3, long type, long from, long to)
{
    char *w = getSCRDataCtrlWork(actor);
    long step = 0x200000;
    long x;

    if (type != 0x1E00000) {
        step = 0x800000000000L;
        if (type != 0x3F800000000000L)
            return 0;
    }
    for (x = from; x <= to; x += step) {
        if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), type, x))
            return 1;
    }
    return 0;
}

int SCRConditionPlayerParentColAttrAndEquipmentCheck(void *actor, int a1, int a2, int a3, long type, long val,
                                                     int a6, unsigned int *h)
{
    char *w;
    int *t;
    int *o;
    int ok;

    if (equipmentInvisibilityCloak())
        return 0;
    w = getSCRDataCtrlWork(actor);
    t = dldTable(h);
    o = (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
    if (o != 0 && o[2] != 0) {
        ok = 0;
        if (ColCont2_IsParentObj(getPlayerColCont2(*(int *)(w + 0x4078)), o))
            ok = 1;
    } else {
        ok = dldTable(h) == 0;
    }
    if (!ok)
        return 0;
    return ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), type, val) != 0;
}

int SCRConditionPlayerParentRangeColAttrAndEquipmentCheck(void *actor, int a1, int a2, int a3, long type,
        long from, long to)
{
    char *w;
    long step;
    long x;

    if (equipmentInvisibilityCloak())
        return 0;
    w = getSCRDataCtrlWork(actor);
    step = 0x200000;

    if (type != 0x1E00000) {
        step = 0x800000000000L;
        if (type != 0x3F800000000000L)
            return 0;
    }
    for (x = from; x <= to; x += step) {
        if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(w + 0x4078)), type, x))
            return 1;
    }
    return 0;
}

int SCRConditionPlayerRidingHorse(void *actor)
{
    return nico_GetPlayerCharacterRidingHorseObject((*(int *)((char *)(((void *)getSCRDataCtrlWork(actor))) +
            0x4078))) != 0;
}

signed char SCRConditionPlayerWaterIn(void *actor)
{
    int temp_v0_2;
    int var_a0;
    void *temp_v0;

    temp_v0 = ((void *)getSCRDataCtrlWork(actor));
    temp_v0_2 = nico_GetPlayerCharacterRidingHorseObject((*(int *)((char *)(temp_v0) + 0x4078)));
    var_a0 = (*(int *)((char *)(temp_v0) + 0x4078));
    if (temp_v0_2 != 0) {
        var_a0 = temp_v0_2;
    }
    return (*(signed char *)((char *)(((void *)GetCharacterClass(var_a0))) + 0x362));
}

int SCRConditionDamagedPlayer(void *actor)
{
    return *GetDamageClass((*(int *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4078))) != 0;
}

int SCRConditionPlayerDamagedType(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    int *dmg = GetDamageClass(*(void **)(getSCRDataCtrlWork(a) + 0x4078));

    if (*dmg == 1) {
        unsigned int v = *h;
        int off = v & 0x3FFFF;
        char *t = off != 0 ? *(char **)((char *)h - off) : 0;
        char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
                *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
        if (p == (char *)dmg[0x14])
            return 1;
    }
    return 0;
}

int SCRConditionMyselfParentColAttr(void *actor, int a1, int a2, int a3, long mask, int attr)
{
    char *cls;

    if (*(int *)(GetLayoutClass(actor) + 0x124) == 0) {
        return 0;
    }
    cls = GetCharacterClass(actor);
    if (attr != -1)
        return attr == (*(long *)(cls + 0x690) & mask);
    return (*(long *)(cls + 0x690) & mask) != 0;
}

int SCRConditionGameObjParentColAttr(void *a, int b, int c, int d, long mask, int attr, int g, int *h)
{
    int ooff = *h & 0x3FFFF;
    int *ot = ooff != 0 ? *(int **)((char *)h - ooff) : 0;
    int *o = (ot != 0 && ot != (int *)DldSysUndefSymbol) ? (int *)ot[4] : 0;
    char *cls;

    if (o != 0) {
        if (o[2] != 0) {
            if (*(int *)(GetLayoutClass((void *)o[2]) + 0x124) != 0) {
                cls = GetCharacterClass((void *)o[2]);
                if (attr != -1)
                    return attr == (*(long *)(cls + 0x690) & mask);
                return (*(long *)(cls + 0x690) & mask) != 0;
            }
        }
    }
    return 0;
}

int SCRConditionHorseParentColAttr(void *actor, int a1, int a2, int a3, long mask, int attr)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    char *cls;

    if (obj != 0) {
        if (*(int *)(GetLayoutClass(obj) + 0x124) != 0) {
            cls = GetCharacterClass(obj);
            if (attr != -1)
                return attr == (*(long *)(cls + 0x690) & mask);
            return (*(long *)(cls + 0x690) & mask) != 0;
        }
    }
    return 0;
}

/* Motion and control mode of the object and the player. */
int SCRConditionMyselfMotionCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = GetCharacterClass(a) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)w;
}

int SCRConditionMyselfMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    int ret = 0;
    char *m = GetCharacterClass(a) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p == *(char **)(m))
        ret = *(signed char *)(GetCharacterClass(a) + 0x360) != 0;
    return ret;
}

int SCRConditionMyselfLastMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    int ret = 0;
    char *m = GetCharacterClass(a) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p == *(char **)(m + 4))
        ret = *(signed char *)(GetCharacterClass(a) + 0x360) != 0;
    return ret;
}

static inline char *dldResolve(void *h)
{
    unsigned int v = *(unsigned int *)h;
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

int SCRConditionMyselfAddMotionCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *m = *(char **)(GetCharacterClass(a) + 0x30C);
    int n;

    for (n = 0; n < *(int *)(GetCharacterClass(a) + 0x3FC); n++, m += 0x80) {
        if (*(int *)(m + 0x44) == -2)
            continue;
        if (dldResolve(h) == *(char **)(m + 4))
            return 1;
    }
    return 0;
}

int SCRConditionMyselfControlModeCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)(GetCharacterClass(a) + 0x750);
}

int SCRConditionPlayerMotionCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = GetCharacterClass(*(void **)(getSCRDataCtrlWork(a) + 0x4078)) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)w;
}

int SCRConditionPlayerMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    char *m = GetCharacterClass(*(void **)(w + 0x4078)) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int ret = 0;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p == *(char **)(m))
        ret = *(signed char *)(GetCharacterClass(*(void **)(w + 0x4078)) + 0x360) != 0;
    return ret;
}

int SCRConditionPlayerLastMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    char *m = GetCharacterClass(*(void **)(w + 0x4078)) + 0x1C0;
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int ret = 0;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    if (p == *(char **)(m + 4))
        ret = *(signed char *)(GetCharacterClass(*(void **)(w + 0x4078)) + 0x360) != 0;
    return ret;
}

int SCRConditionPlayerControlModeCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)(GetCharacterClass(*(void **)(w + 0x4078)) + 0x750);
}

/* Height, hit and path progress. */
int SCRConditionMyselfOverGlobalY(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)((*(void **)((char *)(((void *)GetLayoutClass(actor))) + 0x134))) + 4)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionMyselfLessGlobalY(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)((*(void **)((char *)(((void *)GetLayoutClass(actor))) + 0x134))) + 4)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionPlayerLessGlobalY(void *actor, float fparg0)
{
    int var_a0;

    var_a0 = 1;
    if (!((*(float *)((char *)((*(void **)((char *)((*(void **)((char *)(((void *)getSCRDataCtrlWork(actor))) +
            0x407C))) + 0x134))) + 4)) <= fparg0)) {
        var_a0 = 0;
    }
    return var_a0;
}

int SCRConditionMyselfKeepHit(void *actor)
{
    return (*(int *)((char *)(((void *)GetCharacterClass(actor))) + 0xFF0));
}

int SCRConditionPlayerTorch(void *actor)
{
    return getTorchInfo(*(void **)(((char *)((void *)getSCRDataCtrlWork(actor))) + 0x4078));
}

int SCRConditionAPFinish(void *actor)
{
    return getPathExFinish(((void *)getSCRDataCtrlWork(actor)), 2);
}

int SCRConditionGPFinish(void *actor)
{
    return getPathExFinish(((void *)getSCRDataCtrlWork(actor)), 5);
}

int SCRConditionPPFinish(void *actor)
{
    return getPathExFinish(((void *)getSCRDataCtrlWork(actor)), 9);
}

int SCRConditionPPPassageNum(int a, int n)
{
    return n == getPPointPasasgeNum(((int)getSCRDataCtrlWork(a)));
}

int SCRConditionGPChanged(void *actor)
{
    char *work = ((void *)getSCRDataCtrlWork(actor));
    return changedGPIndex(actor, work, *(void **)(work + 0x4078));
}

int SCRConditionAPChanged(void *actor)
{
    return changedAPIndex(actor, ((void *)getSCRDataCtrlWork(actor)));
}

int SCRConditionDPGroupIDChanged(void *a, int b, int c, int d, int e, int f, int g, int name)
{
    char *w = getSCRDataCtrlWork(a);
    return changedDPGroupID(a, w, getDPGroupID(a, name), -1);
}

int SCRConditionGPOrDPGroupIDChanged(void *a, int b, int c, int d, int e, int f, int g, int group)
{
    int ret = 0;
    char *w = ((void *)getSCRDataCtrlWork(a));
    int id = getDPGroupID(a, group);

    if (changedGPIndex(a, w, *(void **)(w + 0x4078)) || changedDPGroupID(a, w, id, -1))
        ret = 1;
    return ret;
}

int SCRConditionWayFinish(void *actor)
{
    return getWayFinish(((void *)getSCRDataCtrlWork(actor)));
}

int SCRConditionPathStatus(void *actor)
{
    return getPathStatus(((void *)getSCRDataCtrlWork(actor)));
}

int SCRConditionPathPassageNum(int a, int n)
{
    return n == getPassageNum(((int)getSCRDataCtrlWork(a)));
}

int SCRConditionPathPassageNumOver(int a, int n)
{
    return getPassageNum(((int)getSCRDataCtrlWork(a))) >= n;
}

/* Sight, distance and angle to the player or the boss. */
int SCRConditionPlayerInSight(void *actor)
{
    return (*(int *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x405C));
}

int SCRConditionPlayerInLost(void *actor)
{
    return (*(int *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x405C)) == 0;
}

int SCRConditionInstantaneousPlayerInSight(void *actor)
{
    return (*(long *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4060)) != 0;
}

int SCRConditionOverDistanceToPlayerWorldXZ(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4080)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessDistanceToPlayerWorldXZ(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4080)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionOverDistanceToPlayerWorld(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4084)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessDistanceToPlayerWorld(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4084)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionAnglePlayerWorldXZ(void *actor, float limit)
{
    int result;

    result = 1;
    if (!(fabsf(*(float *)((char *)((void *)getSCRDataCtrlWork(actor)) + 0x4068))
          <= limit * 0.0174532925f)) {
        result = 0;
    }
    return result;
}

static inline void matInverseSync(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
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

static inline void matApplyRev(float *out, float *m, float *v)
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

int SCRConditionRootAnglePlayerWorldXZ(void *obj, float min, float max)
{
    char *w = getSCRDataCtrlWork(obj);
    char *l = GetLayoutClass(obj);
    char *ch = GetCharacterClass(obj);
    Vec4 m[4];
    VecQ d;
    float a;

    quatPosToMatrix(m[0], (float *)(ch + 0x470), *(float **)(l + 0x134));
    matInverseSync(m[0], m[0]);
    matApplyRev(d.f, m[0], *(float **)(*(char **)(w + 0x407C) + 0x134));
    d.f[1] = 0;
    vecNormalize(d.f, d.f);
    a = iosGetATan2fExact(d.f[0], d.f[2]);
    return min * 0.017453293f <= a && a <= max * 0.017453293f;
}

int SCRConditionLessDistanceToBossWorldXZ(void *actor, float dist)
{
    void *boss = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    char *bossLayout;
    char *layout;
    float d;

    if (boss == 0)
        return 0;
    bossLayout = GetLayoutClass(boss);
    layout = GetLayoutClass(actor);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(*(float **)(bossLayout + 0x134)), "r"(*(float **)(layout + 0x134))
                         : "$2");
    return d <= dist;
}

int SCRConditionOverDistanceToBossWorldXZ(void *actor, float dist)
{
    void *boss = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    char *bossLayout;
    char *layout;
    float d;

    if (boss == 0)
        return 0;
    bossLayout = GetLayoutClass(boss);
    layout = GetLayoutClass(actor);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(*(float **)(bossLayout + 0x134)), "r"(*(float **)(layout + 0x134))
                         : "$2");
    return dist <= d;
}

/* Timers, judge volumes and game flags. */
int SCRConditionModeLapsedTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40A4)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionOrientLapsedTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40A8)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionVolumeTime0(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40AC)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionVolumeCheckForPlayerPos(void *a, int b, int c, int d, int e, int f, int g, int h, int vol)
{
    char buf[0x60] __attribute__((aligned(16)));
    char *p = *(char **)(getSCRDataCtrlWork(a) + 0x407C);
    if (equipmentInvisibilityCloak())
        return 0;
    return CheckPositionInsideOfJudgeVolumeObject(buf, a, vol, *(int *)(p + 0x134));
}

int SCRConditionVolumeCheckForPointPos(void *a, int ev, int c, int d, int e, int f, int g, int h, int vol)
{
    char buf[0x60] __attribute__((aligned(16)));
    VecU pt;
    int r = getPointDataFromEvent(getSCRDataCtrlWork(a), ev, &pt);
    if (r == 0)
        return 0;
    return CheckPositionInsideOfJudgeVolumeObject(buf, a, vol, r);
}

int SCRFuncVolumeCheckByGameObj(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                unsigned int *h, unsigned int *vh)
{
    char work[0x60];
    s128 pos;
    char *w = getSCRDataCtrlWork(actor);
    int *o = dldObj(h);

    if (equipmentInvisibilityCloak())
        return 0;
    pos = **(s128 **)(*(char **)(w + 0x407C) + 0x134);
    if (o != 0) {
        void *vol = (void *)o[2];

        if (vol != 0 && dldResolve(vh) != 0 && CheckPositionInsideOfJudgeVolumeObject(work, vol, vh, &pos) != 0)
            return 1;
    }
    return 0;
}

int SCRFuncVolumeCheckByGameObjForSelfPos(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                          unsigned int *h, unsigned int *vh)
{
    char work[0x60];
    s128 pos;
    int *o = dldObj(h);

    pos = **(s128 **)(GetLayoutClass(actor) + 0x134);
    if (o != 0) {
        void *vol = (void *)o[2];

        if (vol != 0 && dldResolve(vh) != 0 && CheckPositionInsideOfJudgeVolumeObject(work, vol, vh, &pos) != 0)
            return 1;
    }
    return 0;
}

int SCRConditionHorseMotionCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    char *anim;
    unsigned int v;
    int off;
    char *t;
    char *p;

    if (obj == 0)
        return 0;
    anim = GetAnimationClass(obj);
    v = *h;
    off = v & 0x3FFFF;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)anim;
}

int SCRConditionMotionCheck(void *a, int b, int c, int d, int e, int f, int g, int *h1, unsigned int *h2)
{
    int none;
    int *o = dldObj(h1);
    char *m;

    if (o == 0 || o[2] == 0)
        return 0;
    none = GetCharacterClass((void *)o[2]) == 0;
    if (none)
        return 0;
    m = GetCharacterClass((void *)o[2]) + 0x1C0;
    return dldResolve(h2) == *(char **)m;
}

int SCRConditionGameObjMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int *h1, unsigned int *h2)
{
    int none;
    int *o = dldObj(h1);
    char *m;
    int ret;

    if (o == 0 || o[2] == 0)
        return 0;
    none = GetCharacterClass((void *)o[2]) == 0;
    if (none)
        return 0;
    m = GetCharacterClass((void *)o[2]) + 0x1C0;
    ret = 0;
    if (dldResolve(h2) == *(char **)(m + 0))
        ret = *(signed char *)(GetCharacterClass((void *)o[2]) + 0x360) != 0;
    return ret;
}

int SCRConditionGameObjLastMotionShiftCheck(void *a, int b, int c, int d, int e, int f, int g, int *h1,
        unsigned int *h2)
{
    int none;
    int *o = dldObj(h1);
    char *m;
    int ret;

    if (o == 0 || o[2] == 0)
        return 0;
    none = GetCharacterClass((void *)o[2]) == 0;
    if (none)
        return 0;
    m = GetCharacterClass((void *)o[2]) + 0x1C0;
    ret = 0;
    if (dldResolve(h2) == *(char **)(m + 4))
        ret = *(signed char *)(GetCharacterClass((void *)o[2]) + 0x360) != 0;
    return ret;
}

static inline char *dldEntry(int *h)
{
    unsigned int v = *h;
    char *t = ((char *)dldTable(h));

    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

int SCRConditionGameObjAddMotionCheck(int a, int b, int c, int d, int e, int f, int g, int *h, int *mot)
{
    char *o = ((char *)dldObj(h));
    char *p;
    int i;

    if (o == 0 || *(int *)(o + 8) == 0 || GetCharacterClass(*(int *)(o + 8)) == 0)
        return 0;
    p = *(char **)(GetCharacterClass(*(int *)(o + 8)) + 0x30C);
    for (i = 0; i < *(int *)(GetCharacterClass(a) + 0x3FC); i++, p += 0x80) {
        if (*(int *)(p + 0x44) != -2 && dldResolve(mot) == *(char **)(p + 4))
            return 1;
    }
    return 0;
}

int SCRConditionHorseControlModeCheck(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    unsigned int v;
    int off;
    char *t;
    char *p;

    if (obj == 0)
        return 0;
    v = *h;
    off = v & 0x3FFFF;
    t = off != 0 ? *(char **)((char *)h - off) : 0;
    p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)(GetCharacterClass(obj) + 0x750);
}

int SCRConditionControlModeCheck(void *a, int b, int c, int d, int e, int f, int g, int *h1, unsigned int *h2)
{
    int none;
    int *o = dldObj(h1);

    if (o == 0 || o[2] == 0)
        return 0;
    none = GetCharacterClass((void *)o[2]) == 0;
    if (none)
        return 0;
    return dldResolve(h2) == *(char **)(GetCharacterClass((void *)o[2]) + 0x750);
}

int SCRConditionGameFlagCheckByGameObj(void *a, int b, int c, int d, int e, int f, int g, int *h1)
{
    int *o = dldObj(h1);

    if (o == 0 || o[2] == 0 || dldResolve((unsigned int *)(o + 4)) == 0)
        return 0;
    return gStatGobjDispGflagChk(dldResolve((unsigned int *)(o + 4)));
}

int SCRConditionGameFlagCheck(int a, int b, int c, int d)
{
    return _gameFlagChk(b);
}

int SCRConditionAttackPassageTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40D0)))) {
        var_v0 = 0;
    }
    return var_v0;
}

/* Life, grip, random values and speed. */
int SCRConditionOverMyselfLife(void *actor, float fparg0)
{
    int var_v1;
    void *temp_v0;

    temp_v0 = SCRGetBossWork(actor);
    var_v1 = 1;
    if (!(fparg0 <= (((*(float *)((char *)(temp_v0) + 0x44)) / (*(float *)((char *)(temp_v0) + 0x40))) * 100.0f))) {
        var_v1 = 0;
    }
    return var_v1;
}

int SCRConditionLessMyselfLife(void *actor, float fparg0)
{
    int var_v1;
    void *temp_v0;

    temp_v0 = SCRGetBossWork(actor);
    var_v1 = 1;
    if (!((((*(float *)((char *)(temp_v0) + 0x44)) / (*(float *)((char *)(temp_v0) + 0x40))) * 100.0f) <= fparg0)) {
        var_v1 = 0;
    }
    return var_v1;
}

int SCRConditionOverMyselfPartsLife(void *actor, int b, int c, int d, int e, int index, float threshold)
{
    return getBossPartsLifeRatio(actor, index) * 100.0f >= threshold;
}

int SCRConditionLessMyselfPartsLife(void *actor, int b, int c, int d, int e, int index, float threshold)
{
    return getBossPartsLifeRatio(actor, index) * 100.0f <= threshold;
}

int SCRConditionOverMyselfWeakLife(void *actor, int b, int c, int d, int e, int index, float threshold)
{
    return getBossWeakLifeRatio(actor, index) * 100.0f >= threshold;
}

int SCRConditionLessMyselfWeakLife(void *actor, int b, int c, int d, int e, int index, float threshold)
{
    return getBossWeakLifeRatio(actor, index) * 100.0f <= threshold;
}

int SCRConditionMyselfPartsDamaged(void *actor, int a1, int a2, int a3, int t0, int index)
{
    return getBossPartsCurDamage(actor, index) != 0.0f;
}

int SCRConditionMyselfWeakDamaged(void *actor, int a1, int a2, int a3, int t0, long key)
{
    return getBossWeakCurDamage(actor, key) != 0.0f;
}

int SCRConditionExecGazeToPlayer(void *obj)
{
    char *w = getSCRDataCtrlWork(obj);
    char *p = w + 0x3CC0;
    char *x = *(char **)(GetCharacterClass(obj) + 0x110C);

    if (*(int *)(p + 0x14) != 0) {
        if (*(int *)(p + 0x30) == *(int *)(w + 0x4078))
            return *(int *)(x + 0x68);
    } else if (getPassageNum(w) < 2 && *(int *)(w + 0x3A0) == 0) {
        if (*(int *)(w + 0x94) == *(int *)(w + 0x4078))
            return *(int *)(x + 0x68);
    }
    return 0;
}

int SCRConditionOverPlayerLife(float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (getPlayerHpRatio() * 100.0f))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessPlayerLife(float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((getPlayerHpRatio() * 100.0f) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionOverPlayerGrip(float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= getPlayerGrip())) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessPlayerGrip(float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(getPlayerGrip() <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionBossCheck(int a0, int a1, int a2, int a3, int t0, int t1, int t2, unsigned int *ref)
{
    void *obj;
    int off;
    int *t;
    char *p;

    obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    off = *ref & 0x3FFFF;
    t = off != 0 ? *(int **)((char *)ref - off) : 0;
    p = (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
    if (obj == 0 || p == 0)
        return 0;
    return *(void **)(p + 8) == obj;
}

int SCRConditionOverRandomVal(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40B4)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessRandomVal(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x40B4)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessHorseSpeed(float speed)
{
    void *horse = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    int result;

    if (horse == 0) {
        return 0;
    }
    result = 1;
    if (!(getHorseInterpSpeed(horse) <= speed)) {
        result = 0;
    }
    return result;
}

/* Everything else: LWS, water, mode status, game work, weapons and boss death. */
int SCRConditionCheckGameObjLwsPlayMode(void *a, int mode, int c, int d, int e, int f, int g, int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
    if (o != 0 && o[2] != 0)
        return mode == *(signed char *)(GetScriptAnimationClass((void *)o[2]) + 0x364);
    return 0;
}

int SCRConditionOverLengthXZPlayerFromGp(void *actor, float dist)
{
    char *w = getSCRDataCtrlWork(actor);
    float *g = getGoalPointDataByAreaIdx(w, *(int *)(w + 0x3C90), *(int *)(w + 0x3C8C));
    float d;

    if (g == 0)
        return 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(*(float **)(GetLayoutClass(actor) + 0x134)), "r"(g)
                         : "$2");
    return dist <= d;
}

int SCRConditionLessLengthXZPlayerFromGp(void *actor, float dist)
{
    char *w = getSCRDataCtrlWork(actor);
    float *g = getGoalPointDataByAreaIdx(w, *(int *)(w + 0x3C90), *(int *)(w + 0x3C8C));
    float d;

    if (g == 0)
        return 0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(*(float **)(GetLayoutClass(actor) + 0x134)), "r"(g)
                         : "$2");
    return d <= dist;
}

int SCRConditionSwordFlareHitColAttr(void *a, int b, int c, int d, int mask, int val)
{
    if (val != -1)
        return val == (GetSwordFlareHitPlaneAttribute(a) & mask);
    return (GetSwordFlareHitPlaneAttribute(a) & mask) != 0;
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecAddXYZ(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

int SCRConditionUnderWaterByBone(void *actor, int a1, int a2, int a3, int a4, int a5, int a6, int a7, float up,
        float down,
       unsigned int *bone)
{
    float pos[4] __attribute__((aligned(16)));
    float hi[4] __attribute__((aligned(16)));
    float lo[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));

    GetMotionNodeQuaternionPos(q, pos, actor, *(int *)(dldResolve(bone) + 8), 1);
    vecScale(hi, YUnitVector, up);
    vecAddXYZ(hi, hi, pos);
    hi[3] = 1.0f;
    vecScale(lo, YUnitVector, down);
    vecAddXYZ(lo, lo, pos);
    lo[3] = 1.0f;
    return CheckUnderVariableXZSurface(0, hi, lo, gcGlobalVar + 0x238) != 0;
}

int SCRConditionUnderWaterByBoneForHorse(void *actor, int a1, int a2, int a3, int a4, int a5, int a6, int a7,
        float up, float down,
       unsigned int *bone)
{
    float pos[4] __attribute__((aligned(16)));
    float hi[4] __attribute__((aligned(16)));
    float lo[4] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));

    GetMotionNodeQuaternionPos(q, pos, actor, *(int *)(dldResolve(bone) + 8), 1);
    vecScale(hi, YUnitVector, up);
    vecAddXYZ(hi, hi, pos);
    hi[3] = 1.0f;
    vecScale(lo, YUnitVector, down);
    vecAddXYZ(lo, lo, pos);
    lo[3] = 1.0f;
    return CheckUnderVariableXZSurface(0, hi, lo, gcGlobalVar + 0x234) != 0;
}

int SCRConditionPPCheck(void *actor)
{
    void *temp_v0;

    temp_v0 = ((void *)getSCRDataCtrlWork(actor));
    return getConnectPPointIdx(temp_v0, (*(int *)((char *)(temp_v0) + 0x3C90)),
            (*(int *)((char *)(temp_v0) + 0x3C8C))) >= 2;
}

long SCRConditionSegmentLoad(int a, int b, int c, int d, int e, int f, int g, int h, unsigned int *reference)
{
    return stagemanager_checkstageAlreadyLoadedByStrptr(reference);
}

int SCRConditionLWSCameraPlay(void)
{
    return is_playing_lws_movie_now_game_camera(get_main_cameraman());
}

int SCRConditionEyeModeLapsedTime(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4108)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionModeStatusByGameObj(void *a, int b, int c, int d, int e, int f, int g, int *h1, unsigned int *h2)
{
    int none;
    int *o = dldObj(h1);
    char *w;

    if (o == 0 || o[2] == 0)
        return 0;
    none = CheckSCRCharaAIWorkPtr((void *)o[2]) == 0;
    if (none)
        return 0;
    w = getSCRDataCtrlWork((void *)o[2]);
    return dldResolve(h2) == *(char **)(w + 0x409C);
}

int SCRConditionExistSoundBow(int a, int b, int c, int d)
{
    return existSoundBow(a, b, c, d);
}

int SCRConditionModeStatusByMySelf(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)(w + 0x409C);
}

int SCRConditionOldModeStatusByMySelf(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
            *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
    return p == *(char **)(w + 0x4098);
}

int SCRConditionSpecifiedModeByMySelf(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    unsigned int v;
    int off;
    char *t;
    char *p;

    if (*(int *)(w + 0x4094) != 0) {
        v = *h;
        off = v & 0x3FFFF;
        t = off != 0 ? *(char **)((char *)h - off) : 0;
        p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
                *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
        if (p == *(char **)(w + 0x4098))
            return 1;
    }
    return 0;
}

int SCRConditionModeShiftByMySelf(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    char *w = getSCRDataCtrlWork(a);
    unsigned int v;
    int off;
    char *t;
    char *p;

    if (*(int *)(w + 0x4094) != 0) {
        v = *h;
        off = v & 0x3FFFF;
        t = off != 0 ? *(char **)((char *)h - off) : 0;
        p = (t != 0 && t != (char *)DldSysUndefSymbol) ?
                *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
        if (p == *(char **)(w + 0x409C))
            return 1;
    }
    return 0;
}

int SCRConditionInvisibilityCloak(int a, int b, int c, int d)
{
    return _omakeSelectFlagChk(7);
}

int SCRConditionGetOmakeFlag(int a, int b, int c, int d)
{
    return _omakeGetFlagChk(b);
}

int SCRConditionChkDisplayOmakeCompleteAlert(void *actor, int hard)
{
    return hard ? dispCompleteAlertHard : dispCompleteAlertNormal;
}

int SCRConditionTargetAttrOfInside(void *actor, int a, int b, int c, long mask, long value)
{
    return value == (*(long *)(getSCRDataCtrlWork(actor) + 0x4190) & mask);
}

int SCRConditionCheckGameClearCnt(int a, int n)
{
    return getGameClearCnt() >= n;
}

int SCRConditionHardMode(int a, int b, int c, int d)
{
    return getGameHardMode(a, b, c, d);
}

int SCRConditionOverGameWork(void *actor, int index, int value)
{
    return _gameWorkChk(index) >= value;
}

int SCRConditionArrowParentOverNum(int a, int n)
{
    return getArrowObjParent((void *)a) >= n;
}

int SCRConditionWeaponHitAttr(void *a, int b, int c, int d, int mask, int val)
{
    if (val != -1)
        return val == (getPlayerWeaponHitAttr(*(int *)(getSCRDataCtrlWork(a) + 0x4078)) & mask);
    return (getPlayerWeaponHitAttr(*(int *)(getSCRDataCtrlWork(a) + 0x4078)) & mask) != 0;
}

int SCRConditionReturnStartMyself(void *actor)
{
    return (*(int *)((char *)(((void *)getSCRDataCtrlWork(actor))) + 0x4198));
}

int SCRConditionPlayerBossParentOverTime(void *actor, float time)
{
    return time <= *(float *)((char *)getPlayerColCont2(*(void **)(((char *)((void *)getSCRDataCtrlWork(actor))) +
            0x4078)) + 0x24);
}

int SCRConditionCheckBuryingWormCtrl(void *actor)
{
    char *work;

    work = ((void *)getSCRDataCtrlWork(actor));
    if (*(int *)(work + 0x4090) == 3) {
        return getBuryingWormCtrlWork(work + 0x3D10);
    }
    return 0;
}

int SCRConditionAttainRange(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *range)
{
    char *w = getSCRDataCtrlWork(a);
    AttainRange save;
    int r;

    save = *(AttainRange *)(w + 0x3E0);
    setSCRAttainRange(w, range);
    r = chkAttainExecLayout(w, w + 0x60, GetLayoutClass(a), GetCharacterClass(a));
    setAttainRangeStruct(w, &save);
    return r == 1;
}

int SCRConditionVolumeCheckForBoneByGameObj(void *actor, int a1, int a2, int a3, int a4, int a5, int a6,
                                            unsigned int *h, unsigned int *vh, unsigned int *bone)
{
    char work[0x60];
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    int *o = dldObj(h);
    void *vol;

    GetMotionNodeQuaternionPos(q, pos, actor, *(int *)(dldResolve(bone) + 8), 1);
    if (o != 0) {
        vol = (void *)o[2];
        if (vol != 0)
            return CheckPositionInsideOfJudgeVolumeObject(work, vol, vh, pos);
    }
    return 0;
}

int SCRConditionBossDeathStartMotion(void)
{
    int none;
    void *obj;
    char *work;

    obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    if (obj != 0) {
        none = CheckSCRCharaAIWorkPtr(obj) == 0;
        if (none) {
            return 0;
        }
        work = getSCRDataCtrlWork(obj);
        if (*(int *)(GetCharacterClass(obj) + 0x750) == *(int *)(work + 0x4170)) {
            if (*((int *)GetAnimationClass(obj)) != *(int *)(work + 0x4160)) {
                return 1;
            }
        }
    }
    return 0;
}

int SCRConditionBossDeathLoopMotion(void)
{
    int none;
    void *obj;
    char *work;

    obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    if (obj != 0) {
        none = CheckSCRCharaAIWorkPtr(obj) == 0;
        if (none) {
            return 0;
        }
        work = getSCRDataCtrlWork(obj);
        if (*((int *)GetAnimationClass(obj)) == *(int *)(work + 0x4160)) {
            return 1;
        }
    }
    return 0;
}
