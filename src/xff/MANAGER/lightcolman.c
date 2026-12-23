#include "manager/lightcolman.h"

/* Light collection manager: the light lists and work area shared by the global and game
   lights (Source group LoopExecPreLightColMan .. SetGeoDispClassLightColMan). */

#define SPR_FLAGS (*(unsigned int *)0x7000052C)

extern void ForceDelGameLighObj(int);
extern void ForceDelGlobalLighObj(int);
extern char *GetGameLightClass(int);
extern char *GetGlobalLightClass(int);
extern void iosMemToSprDmaAdrCopy(char *, int, int);
extern void iosSprToMemDmaAdrCopy(void *, int, void *);
extern void iosSrpWaitDMA(void);
extern void isysGroupForExit(int, int);
extern int *isysGroupForFirst(int, int);
extern int *isysGroupForNext(int *, int);
extern void isysInitGroup(char *);
extern void *_isysCreateObj(void *, int, int, int, void *, int);
extern void deleteGlobalLightObj(void);
extern void deleteGameLightObj(void);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *memset(void *, int, unsigned int);
extern int ExecGlobalLightMan(void *, void *);
extern void SetWorkFromGlobalLight(void *);
extern void ExecGameLight(void *, int, void *);
extern void iosMakeLightColorMatrix(void *, void *, void *, void *, void *);
extern void iosMakeNormalLightMatrix(void *, void *, void *, void *, void *);
extern void GetDirColorFromWorkLight(void *, void *, void *);
extern void globalLightCalcLightNum(void *, int);
extern void CalcColorParamDistantLight(void *);
extern void CalcColorParamAmbientLight(void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void ExchangeLWQuaternion(void *, void *);
extern void soundSetRevMode(int, int);
extern int strncmp(const char *, const char *, unsigned int);
extern char RO_0013F840[];

/* Per-frame light list refresh on the scratchpad (0x70000000): copies the light
   manager state in, deletes lights flagged for removal, then rebuilds the global and game light
   pointer lists. */
/* Creates the free global and game light objects. */
void CreateLightColMan(void *heap)
{
    char *manager = D_00136C00;
    int i;

    for (i = 0; i < 128; i++) {
        void *object = _isysCreateObj(heap, 0x19, 0x170, 0x170, deleteGlobalLightObj, 16);
        if (object != 0) {
            void *light = GetGlobalLightClass((int)object);
            if (light != 0)
                memset(light, 0, 0x150);
            isysAddGroupWithLinkParam(object, manager + 0x514, 0, 0);
        }
    }
    for (i = 0; i < 256; i++) {
        void *object = _isysCreateObj(heap, 0x1A, 0x80, 0x80, deleteGameLightObj, 16);
        if (object != 0) {
            void *light = GetGameLightClass((int)object);
            if (light != 0)
                memset(light, 0, 0x60);
            isysAddGroupWithLinkParam(object, manager + 0x524, 0, 0);
        }
    }
}

void LoopExecPreLightColMan(void)
{
    int n = 0;
    char *spr;

    iosMemToSprDmaAdrCopy(B_00148CF0, 0xBD, 0x70000000);
    spr = (char *)0x70000000;
    D_00136C00 = spr;
    iosSrpWaitDMA();
    {
        unsigned int flags = *(unsigned int *)(spr + 0x52C);
        if (flags & 0xF) {
            if (flags & 0xA) {
                if (flags & 2) {
                    int m = 0;
                    int *it = isysGroupForFirst(0x7000051C, 0);
                    if (it != 0) {
                        do {
                            m = *it;
                            if (*(unsigned int *)(GetGlobalLightClass(m) + 0x110) & 0x80000)
                                ForceDelGlobalLighObj(m);
                            it = isysGroupForNext(it, 0);
                        } while (it != 0);
                    }
                    if (m != 0)
                        isysGroupForExit(m, 0);
                }
                if (SPR_FLAGS & 8) {
                    int m = 0;
                    int *it = isysGroupForFirst(0x70000528, 0);
                    if (it != 0) {
                        do {
                            m = *it;
                            if (*(unsigned int *)(GetGameLightClass(m) + 0x2C) & 0x80000)
                                ForceDelGameLighObj(m);
                            it = isysGroupForNext(it, 0);
                        } while (it != 0);
                    }
                    if (m != 0)
                        isysGroupForExit(m, 0);
                }
            }
            {
                int m = 0;
                int *it = isysGroupForFirst(0x7000051C, 0);
                char **dst = (char **)0x700005C4;
                if (it != 0) {
                    do {
                        m = *it;
                        dst[n++] = GetGlobalLightClass(m);
                        it = isysGroupForNext(it, 0);
                    } while (it != 0);
                }
                if (m != 0)
                    isysGroupForExit(m, 0);
                *(int *)0x70000510 = n;
            }
            {
                int m = 0;
                int *it = isysGroupForFirst(0x70000528, 0);
                int k = 0;
                char **dst = (char **)0x700007C4;
                if (it != 0) {
                    do {
                        m = *it;
                        dst[k++] = GetGameLightClass(m);
                        it = isysGroupForNext(it, 0);
                    } while (it != 0);
                }
                if (m != 0)
                    isysGroupForExit(m, 0);
                *(int *)0x70000520 = k;
            }
        }
    }
    SPR_FLAGS = *(unsigned int *)(spr + 0x52C) & ~0xFU;
}

static inline void scaleVec(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

/* Builds the object's light color and direction matrices from the current work area. */
static int func_0007ACD0(char *w, char *obj, char *w2)
{
    Vec4 amb;
    Vec4 dir;
    char *l;
    int i;
    int idx = -1;
    char *dc = w + 0x80;
    char *col = w + 0x50;

    scaleVec(&amb, w + 0x340, 1.0f / 255.0f);
    amb.f[3] = 1.0f;
    i = 0;
    if (*(int *)(w2 + 0x18) != 0) {
        for (; i < 3; i++) {
            l = ((char **)(w + 0x534))[i];
            if (*(int *)(l + 0x30) & 4) {
                idx = i;
                break;
            }
        }
        if (idx == -1) {
            *(long *)(obj + 0xC0) &= ~2;
        } else {
            ((Vec4 *)(obj + 0x40))->q = ((Vec4 *)l)->q;
            *(float *)(obj + 0x4C) = *(float *)(l + 0x3C);
            scaleVec(col, l + 0x20, 1.0f / 255.0f);
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(col + 0x10) : "memory");
            __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(col + 0x20) : "memory");
            iosMakeLightColorMatrix(obj + 0x80, col, col + 0x10, col + 0x20, &amb);
            *(long *)(obj + 0xC0) |= 2;
        }
    } else {
        for (; i < 3; i++)
            GetDirColorFromWorkLight(dc + i * 16, col + i * 16, ((char **)(w + 0x534))[i]);
        *(int *)(dc + 0xC) = 0;
        *(int *)(dc + 0x1C) = 0;
        *(int *)(dc + 0x2C) = 0;
        dir.q = ((Vec4 *)(dc))->q;
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(dir.f) : "memory");
        if (dir.f[1] > -0.70710677f)
            dir.f[1] = -0.70710677f;
        iosMakeNormalLightMatrix(obj + 0x40, dc, dc + 0x10, dc + 0x20, &dir);
        iosMakeLightColorMatrix(obj + 0x80, col, col + 0x10, col + 0x20, &amb);
    }
    return 1;
}

/* Sets up the stage's fixed lights from a direction quaternion and a color. */
void InitStageLightColMan(s128 *q, float *col, int type)
{
    struct { Vec4 v0; Vec4 v10; } L;
    char *base = D_00136C00;
    char *s0 = base + 0xF0;
    char *other;
    float t0;
    float t1;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.v0.f), "r"(col), "r"(255.0f) : "memory");
    L.v10.q = *q;
    t0 = L.v10.f[1];
    t1 = L.v10.f[0];
    t0 = -t0;
    L.v10.f[1] = t1;
    L.v10.f[0] = t0;
    switch (type) {
    case 0:
        globalLightCalcLightNum(s0, 0x1A);
        {
            register int f __asm__("$3") = *(int *)(s0 + 0x110);

            f |= 0x40;
            __asm__("" : "+r"(f));
            *(int *)(s0 + 0x110) = f;
        }
        { register s128 qv __asm__("$2") = L.v0.q; *(s128 *)(s0 + 0x10) = qv; }
        *(float *)(s0 + 0x24) = 1.0f;
        CalcColorParamDistantLight(s0);
        GetQuaternionByDegEulerYXZ(s0, L.v10.f[0], L.v10.f[1], L.v10.f[2]);
        ExchangeLWQuaternion(s0, s0);
        *(int *)(s0 + 0x2C) |= 0x40000;
        break;
    case 1:
        globalLightCalcLightNum(s0, 0x1A);
        other = base + 0x130;
        { register int fl __asm__("$3") = *(int *)(s0 + 0x110); fl |= 0x80; *(int *)(s0 + 0x110) = fl; __asm__("" : "+r"(fl)); }
        { register s128 qv __asm__("$2") = L.v0.q; *(s128 *)(other + 0x10) = qv; }
        *(float *)(other + 0x24) = 1.0f;
        CalcColorParamDistantLight(other);
        GetQuaternionByDegEulerYXZ(other, L.v10.f[0], L.v10.f[1], L.v10.f[2]);
        ExchangeLWQuaternion(other, other);
        break;
    case 2:
        globalLightCalcLightNum(s0, 0x1A);
        other = base + 0x170;
        { register int fl __asm__("$3") = *(int *)(s0 + 0x110); fl |= 0x100; *(int *)(s0 + 0x110) = fl; __asm__("" : "+r"(fl)); }
        { register s128 qv __asm__("$2") = L.v0.q; *(s128 *)(other + 0x10) = qv; }
        *(float *)(other + 0x24) = 1.0f;
        CalcColorParamDistantLight(other);
        GetQuaternionByDegEulerYXZ(other, L.v10.f[0], L.v10.f[1], L.v10.f[2]);
        ExchangeLWQuaternion(other, other);
        break;
    case 3:
        memset(s0, 0, 0x150);
        *(float *)(s0 + 0x11C) = 1.0f;
        *(int *)(s0 + 0x110) |= 0x40000;
        globalLightCalcLightNum(s0, 0x19);
        { register s128 qv __asm__("$2") = L.v0.q; *(s128 *)(s0 + 0x100) = qv; }
        *(float *)(s0 + 0x12C) = 1.0f;
        CalcColorParamAmbientLight(s0);
        break;
    }
}

char *GetLightColMan(void)
{
    return D_00136C00;
}

void InitLightColMan(void)
{
    D_00136C00 = B_00148CF0;
    memset(B_00148CF0, 0, 0xBD0);
    isysInitGroup(B_00148CF0 + 0x514);
    isysInitGroup(B_00148CF0 + 0x518);
    isysInitGroup(B_00148CF0 + 0x51C);
    isysInitGroup(B_00148CF0 + 0x524);
    isysInitGroup(B_00148CF0 + 0x528);
}

void LoopExecAfterLightColMan(void)
{
    iosSprToMemDmaAdrCopy(B_00148CF0, 0xBD, (void *)0x70000000);
    D_00136C00 = B_00148CF0;
}

void TaskExecLightColMan(void)
{
    D_00136C00 = B_00148CF0;
}

void SetCameraReverbFlag(Vec4 *position)
{
    LightCollection *work = (LightCollection *)D_00136C00;
    int selected;
    work->position.q = position->q;
    work->inner = 0.0f;
    work->outer = work->inner;
    work->position.f[3] = 1.0f;
    work->flags = 0;
    work->count = 0;
    selected = ExecGlobalLightMan(work, work) > 0;
    soundSetRevMode(1, 1);
    if (selected && strncmp(work->selected->name, RO_0013F840, 6) != 0)
        soundSetRevMode(0, 1);
    selected = 0;
}

int SetGeoDispClassLightColMan(char *object)
{
    char *work = D_00136C00;
    unsigned char side = object[0xC0] & 1;
    if (*(int *)(object + 0xEC) != 0) {
        s128 position = ((Vec4 *)(object + 0x10))->q;
        *(float *)(work + 0x10) = 0.0f;
        ((Vec4 *)work)->q = position;
        *(float *)(work + 0x14) = *(float *)(work + 0x10);
        ((Vec4 *)work)->f[3] = 1.0f;
        *(int *)(work + 0x18) = side;
        *(int *)(work + 0x530) = 0;
        ExecGlobalLightMan(work, work);
        SetWorkFromGlobalLight(work);
        ExecGameLight(work, side, work);
        func_0007ACD0(work, object, work);
    }
    return 1;
}
