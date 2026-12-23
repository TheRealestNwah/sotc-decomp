#include "gamecore/kirin_boss.h"
#include "gamecore/script_main.h"

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(int *), int *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern char *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), int);

/* The prototypes list float parameters before some integer ones. The EABI
 * assigns the same registers either way, but gcc 2.96 copies the arguments
 * in that order, which is the Original's. */
extern char *GetCharacterClass(void *);
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, float, float, float, float, float, float, void *);
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
extern KirinNodeDef *MotRootHeightAdjustNodeDef_KIRIN_FRONT_RIGHT;
extern KirinNodeDef *MotRootHeightAdjustNodeDef_KIRIN_FRONT_LEFT;
extern KirinNodeDef *MotRootHeightAdjustNodeDef_KIRIN_REAR_RIGHT;
extern KirinNodeDef *MotRootHeightAdjustNodeDef_KIRIN_REAR_LEFT;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_HARA;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_MUNE;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_KUBI;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_KUBI_B;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_KATA_L;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_KATA_R;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_KOSI;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_MATA_L;
extern KirinNodeDef *SkelFocusDef_BOSS_GENERALBone_MATA_R;
extern KirinNodeDef *SkelFocusDef_BOSS_TAIL_A;

extern char gcGlobalVar[], ZeroPoint[];
extern void *DldSysUndefSymbol;
extern KirinLayout *GetLayoutClass(void *);
extern void GetStageCenter(void *, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern int loadObj(char *, void *, void *, void *, int, int);
extern int isysAddGroupWithLinkParam(int, void *, int, int);

extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern int **isysGroupForFirst(void *, int);
extern int **isysGroupForNext(void *, int);
extern void isysGroupForExit(int *, int);
extern void unloadObj(int *);

/* The ranking helper needs the default aliasing rules. */

static void func_00062C88(int *w);
static void T_00062CE8(void);

void nico_kirinBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x41F3);
    char *c;
    int *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41C0, 0x10);
    *(int **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    w[0x41B8 / 4] = 0;
    w[0x41BC / 4] = 0;
    w[0x41B4 / 4] = 0;
    w[0x41B0 / 4] = 0;
    *(int *)((char *)GetLayoutClass(th) + 0x1AC) = 0;
    SetScriptObjDeleteCallBackFunc(th, T_00062CE8, 0);
    isysJumpSubThread(func_00062C88, w);
}

static inline float MIN(float a, float b)
{
    float r;
    if (a <= b)
        r = a;
    else
        r = b;
    return r;
}

void nico_kirinBodyExpression(void *obj)
{
    char *c = GetCharacterClass(obj);
    void *p = c + 0x470;
    int exp = *(int *)(c + 0x338);
    int a0 = *(int *)(c + 0x358);
    int a1 = *(int *)(c + 0x2E8);
    double k = 0.049999999999999996;
    float fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KIRIN_FRONT_RIGHT->bits >> 18) & 0xFFF);
    float fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KIRIN_FRONT_LEFT->bits >> 18) & 0xFFF);
    float rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KIRIN_REAR_RIGHT->bits >> 18) & 0xFFF);
    float rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_KIRIN_REAR_LEFT->bits >> 18) & 0xFFF);
    float side = fl - fr;
    float rear = rl + rr;
    float fb = fl + fr - rl - rr;
    float rside = rr - rl;
    float x = ((rear * 2.0f - fl - fr) * k);
    float y = ((fr + rr * 5.0f - fl - rl * 5.0f) * k);
    float z = fb * k;

    _setRootXYZHPB(a0, a1, p, c + 0x40, y, x, z, side + rside * 3.0f, fb, -(fl + rl - fr - rr), c + 0x90);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_HARA->node, 0.0f, MIN(fl, fr) * -2.0f, side, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_MUNE->node, side * 2.0f, MIN(fl, fr) * -2.0f + rear, -((fr - fl) * 4.0f), a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_KUBI->node, (fr - fl) * 5.0f + (rl - rr) * 2.0f, MIN(fl, fr) * 2.0f, 0.0f, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_KUBI_B->node, 0.0f, 0.0f, -(side * 3.0f), a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_KATA_L->node, fl, fl * -8.0f + fr * -3.0f, fl * 20.0f, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_KATA_R->node, -fr, -(fr * 8.0f) - fl * 3.0f, fr * -20.0f, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_KOSI->node, 0.0f, MIN(rl, rr) * -4.0f, -((rl - rr) * 5.0f), a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_MATA_L->node, rl * 5.0f, rl * -10.0f, rl * -10.0f, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_GENERALBone_MATA_R->node, rr * -5.0f, rr * -10.0f, rr * 10.0f, a0, a1, p);
    _setNodeHPBIllegal(SkelFocusDef_BOSS_TAIL_A->node, rside * 3.0f, MIN(rl, rr), 0.0f, a0, a1, p);
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

#define LPOS(l) ((l)->pos.p)

static inline void copyQ(float *dst, float *src)
{
    *(s128 *)dst = *(s128 *)src;
}

static inline float distXZ(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Fills rank[0..n) with indices into val[0..m), ordered by value (the cave and slope rock loaders rank distances with it). */
static void func_00061D40(int *rank, int n, int m, float *val)
{
    int i, j, k, tmp, t;
    float max;

    for (k = 0; k < n; k++)
        rank[k] = 0;
    max = val[k];
    for (k = 0; k < m; k++) {
        float v = val[k];
        if (max < v) {
            rank[0] = k;
            max = v;
        }
    }
    i = 0;
    for (j = 0; j < m; j++) {
        for (; i < n; i++) {
            if (*(volatile float *)&val[j] <= val[rank[i]] && rank[i] != j) {
                tmp = rank[i];
                rank[i] = j;
                for (i++; i < n; i++) {
                    t = rank[i];
                    rank[i] = tmp;
                    tmp = t;
                }
            }
        }
        i = 0;
    }
}

/* Rank eight cave positions by XZ distance and try the first three.
   Only load rocks within 30 units of the layout position. */
void SCRFuncKirinCaveFallRockLWSLoad(void *obj, int a1, int a2, int a3, int t0, int t1, unsigned int *ref)
{
    float p[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float dist[8];
    int rank[4];
    char *fp = GetSCRCharaAIWorkPtr(obj);
    KirinLayout *lay = GetLayoutClass(obj);
    char *s1 = resourceData(ref);
    char *d;
    int i, k, r, o;

    if (*(int *)(fp + 0x41B0) < 7 && s1) {
        d = resourceData((unsigned int *)(s1 + 4));
        if (d) {
            float spawnXZ[8][2] = {{90, 153}, {90, 167}, {83, 160}, {97, 160},
                                 {103.5f, 147}, {76.5f, 147}, {76.5f, 172.5f}, {103.5f, 172.5f}};
            float spawnY[2] = {47.5f, 51.0f};
            float rotX[8] = {0, 0, 90, 90, -45, 45, -135, -135};
            float rotYZ[2][2] = {{-90, 0}, {-60, -90}};
            int req[16];
            float scale[4] __attribute__((aligned(16)));
            float quat[4] __attribute__((aligned(16)));
            KirinV4 pos2;
            KirinV4 pos;
            i = 0;
            copyQ(p, LPOS(lay));
            GetStageCenter(c, LPOS(lay));
            for (; i < 3; i++) {
                p[i] -= c[i];
                if (i != 1)
                    p[i] = -p[i];
            }
            c[3] = 1.0f;
            for (i = 0; i < 8; i++) {
                c[0] = spawnXZ[i][0];
                c[1] = spawnY[i / 4];
                c[2] = spawnXZ[i][1];
                dist[i] = distXZ(p, c);
            }
            func_00061D40(rank, 3, 8, dist);
            {
                register float x asm("$f1") = *(float *)(s1 + 0x30);
                pos.v[0] = x;
            }
            pos.v[1] = *(float *)(s1 + 0x34);
            pos.v[2] = *(float *)(s1 + 0x38);
            pos.v[3] = 1.0f;
            pos2 = pos;
            scale[0] = -*(float *)(s1 + 0x18);
            scale[1] = *(float *)(s1 + 0x1C);
            scale[2] = -*(float *)(s1 + 0x20);
            scale[3] = 1.0f;
            GetQuaternionByDegEulerYXZ(quat, *(float *)(s1 + 0x24), -*(float *)(s1 + 0x28), *(float *)(s1 + 0x2C));
            req[1] = (int)scale;
            req[2] = (int)quat;
            req[3] = (int)&pos2;
            req[0] = 0;
            req[8] = 0;
            req[4] = *(int *)(s1 + 8);
            req[5] = (int)resourceData((unsigned int *)(s1 + 0x3C));
            *(float *)&req[6] = *(float *)(s1 + 0x40);
            req[7] = *(int *)(s1 + 0x44);
            req[11] = 1;
            req[9] = 0;
            req[10] = 0;
            req[12] = *(int *)(s1 + 0x14);
            req[0] = (int)ZeroPoint;
            p[3] = 1.0f;
            req[13] = 0;
            req[14] = 0;
            for (i = 0; i < 3;) {
                r = rank[i];
                p[0] = spawnXZ[r][0];
                p[1] = spawnY[r / 4];
                p[2] = spawnXZ[r][1];
                k = 0;
                GetStageCenter(c, LPOS(lay));
                for (; k < 3; k++) {
                    float *pk = &p[k];
                    float v = c[k];
                    float w = *pk;
                    if (k != 1)
                        v = -v;
                    *pk = w + v;
                    if (k != 1)
                        *pk = -*pk;
                }
                copyQ(c, LPOS(lay));
                if (distXZ(p, c) < 30.0f) {
                    c[0] = rotX[r];
                    c[1] = rotYZ[r / 4][0];
                    c[2] = rotYZ[r / 4][1];
                    c[3] = 1.0f;
                    req[1] = (int)p;
                    req[2] = (int)c;
                    o = loadObj(d, req, rootPtn, gcGlobalVar + 0x280, 1, 4);
                    if (o) {
                        isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280 + 0x84, 0, 0);
                        (*(int *)(fp + 0x41B0))++;
                    }
                }
                i++;
                if (*(int *)(fp + 0x41B0) >= 6)
                    i = 3;
            }
        }
    }
}

/* Needs -fno-strict-aliasing (config/ee_cflags.json). The req[12] load comes before the req[0] = ZeroPoint store, as in the Original's store schedule. The non-round position literals carry extra digits because ee-gcc 2.96 converts the shortest decimal for these floats one ulp low. */
/* Drops up to six falling rocks on the Kirin slope: ranks the five high spawn points by XZ distance from the layout
   position (relative to the stage center), then spawns the three nearest high points and their two low points each. */
void SCRFuncKirinSlopeFallRockLWSLoad(void *obj, int a1, int a2, int a3, int t0, int t1, unsigned int *ref)
{
    float p[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float dist[5];
    int rank[9];
    char *fp = GetSCRCharaAIWorkPtr(obj);
    KirinLayout *lay = GetLayoutClass(obj);
    char *s1 = resourceData(ref);
    char *d;
    int i, k, r, o;

    if (*(int *)(fp + 0x41BC) == 0)
        return;
    if (*(int *)(fp + 0x41B0) >= 7) {
        *(int *)(fp + 0x41BC) = 0;
        return;
    }
    if (s1) {
        d = resourceData((unsigned int *)(s1 + 4));
        if (d) {
            float lowPos[11][3] = {{76.0f, 61.0f, 278.0f},      {67.0f, 60.5f, 283.5f},
                                   {57.0f, 60.19999809f, 285.8f}, {45.0f, 60.0f, 284.5f},
                                   {36.39999886f, 60.5f, 279.6999908f}, {27.0f, 60.0f, 275.0f},
                                   {22.5f, 60.5f, 265.0f},      {14.79999952f, 60.3f, 258.5f},
                                   {5.0f, 60.0f, 253.0f},       {3.0f, 58.0f, 241.5f},
                                   {2.3f, 56.0f, 231.0f}};
            float lowRot[11] = {-160.0f, -163.0f, -174.0f, 140.0f, 160.0f, 135.0f,
                                95.0f,   160.0f,  130.0f,  85.5f,  105.0f};
            float highPos[5][3] = {{75.0f, 51.0f, 261.0f},
                                   {64.0f, 49.5f, 266.0f},
                                   {48.69999809f, 50.0f, 266.8f},
                                   {33.19999809f, 50.0f, 263.5f},
                                   {26.0f, 50.0f, 251.0f}};
            float highRot[5] = {23.0f, 31.5f, 0.0f, -60.0f, -37.0f};
            int req[16];
            float scale[4] __attribute__((aligned(16)));
            float quat[4] __attribute__((aligned(16)));
            KirinV4 pos2;
            KirinV4 pos;
            i = 0;
            copyQ(p, LPOS(lay));
            GetStageCenter(c, LPOS(lay));
            for (; i < 3; i++) {
                p[i] -= c[i];
                if (i != 1)
                    p[i] = -p[i];
            }
            c[3] = 1.0f;
            for (i = 0; i < 5; i++) {
                c[0] = highPos[i][0];
                c[1] = highPos[i][1];
                c[2] = highPos[i][2];
                dist[i] = distXZ(p, c);
            }
            func_00061D40(rank, 3, 5, dist);
            for (i = 0; i < 3; i++) {
                rank[3 + i * 2] = rank[i] * 2;
                rank[4 + i * 2] = rank[i] * 2 + 1;
            }
            pos.v[0] = *(float *)(s1 + 0x30);
            pos.v[1] = *(float *)(s1 + 0x34);
            pos.v[2] = *(float *)(s1 + 0x38);
            pos.v[3] = 1.0f;
            pos2 = pos;
            scale[0] = -*(float *)(s1 + 0x18);
            scale[1] = *(float *)(s1 + 0x1C);
            scale[2] = -*(float *)(s1 + 0x20);
            scale[3] = 1.0f;
            GetQuaternionByDegEulerYXZ(quat, *(float *)(s1 + 0x24), -*(float *)(s1 + 0x28), *(float *)(s1 + 0x2C));
            req[1] = (int)scale;
            req[2] = (int)quat;
            req[3] = (int)&pos2;
            req[0] = 0;
            req[8] = 0;
            req[4] = *(int *)(s1 + 8);
            req[5] = (int)resourceData((unsigned int *)(s1 + 0x3C));
            *(float *)&req[6] = *(float *)(s1 + 0x40);
            req[7] = *(int *)(s1 + 0x44);
            req[11] = 1;
            req[9] = 0;
            req[10] = 0;
            req[12] = *(int *)(s1 + 0x14);
            req[0] = (int)ZeroPoint;
            p[3] = 1.0f;
            req[13] = 0;
            req[14] = 0;
            for (i = 0; i < 9;) {
                float *rot;
                r = rank[i];
                k = 0;
                if (i < 3) {
                    p[0] = highPos[r][0];
                    p[1] = highPos[r][1];
                    p[2] = highPos[r][2];
                    GetStageCenter(c, LPOS(lay));
                    for (; k < 3; k++) {
                        float *pk = &p[k];
                        float v = c[k];
                        float w = *pk;
                        if (k != 1)
                            v = -v;
                        *pk = w + v;
                        if (k != 1)
                            *pk = -*pk;
                    }
                    c[1] = highRot[r];
                } else {
                    p[0] = lowPos[r][0];
                    p[1] = lowPos[r][1];
                    p[2] = lowPos[r][2];
                    GetStageCenter(c, LPOS(lay));
                    for (; k < 3; k++) {
                        float *pk = &p[k];
                        float v = c[k];
                        float w = *pk;
                        if (k != 1)
                            v = -v;
                        *pk = w + v;
                        if (k != 1)
                            *pk = -*pk;
                    }
                    c[1] = lowRot[r];
                }
                c[3] = 1.0f;
                c[0] = 0.0f;
                c[2] = 0.0f;
                req[1] = (int)p;
                req[2] = (int)c;
                o = loadObj(d, req, rootPtn, gcGlobalVar + 0x280, 1, 4);
                if (o) {
                    isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280 + 0x84, 0, 0);
                    (*(int *)(fp + 0x41B0))++;
                }
                i++;
                if (*(int *)(fp + 0x41B0) >= 6) {
                    *(int *)(fp + 0x41BC) = 0;
                    i = 9;
                }
            }
        }
    }
}

static void func_00062C88(int *w)
{
    isysGetThisSubThread();

    while (1) {
        void *t = isysGetThisSubThread();

        SCRExecBossPreProcess(*w);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*w);
        scrRunM(1);
    }
}

static void T_00062CE8(void)
{
    int *obj = 0;
    int **e;
    for (e = isysGroupForFirst(gcGlobalVar + 0x304, 0); e != 0; e = isysGroupForNext(e, 0)) {
        obj = *e;
        unloadObj(obj);
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
}

void SCRFuncKirinCameraNeckDownIdSet(void *actor)
{
    *(int *)((char *)GetLayoutClass(actor) + 0x1AC) = 0xA;
}

void SCRFuncKirinCameraNeckDownIdReset(void *actor)
{
    *(int *)((char *)GetLayoutClass(actor) + 0x1AC) = 0;
}
