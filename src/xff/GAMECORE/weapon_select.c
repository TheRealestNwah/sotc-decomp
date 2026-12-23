/* The player's weapon: the sight sprite, set up, selection and cycling, the sight marker and the weapon range. */
#include "common.h"

typedef union { s128 q; float f[4]; } Vec4;

typedef struct { int i[4]; } IVec4;

typedef struct { int pad0; int *run; int pad8[2]; } SpriteParam;

/* Written through a union member: gcc 2.96 gives union member accesses alias set 0, so every store reloads
 * spr->parts, as in the Original. */
typedef union { struct { char pad[8]; float v; } s; } SightPart;

typedef struct {
    SightPart **parts;
    char pad4[8];
    float x;
    float y;
    char pad14[8];
    int z;
    char pad20[0x10];
    float alpha;
    char pad34[0x20];
    void (*draw)(void *);
} SightSprite;

typedef struct Ptn Ptn;

typedef struct { int name; int flag; char pad8[8]; int h; char pad14[8]; } Weapon;

typedef struct { char pad[0x10]; Weapon *list; } WeaponList;

typedef struct { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o; } MParam;

typedef struct {
    char pad0[0x1AC];
    int pause;
} GlobalVar;

extern void *isysGetThisSubThread(void);
extern SightSprite *GetSpriteClass(void *);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern char *iosgluGetCameraContext(void);
extern void iosFTOI0Vector(IVec4 *, Vec4 *);
extern void scrRun(void);
extern void *initScriptLayoutObj(Ptn *, int, MParam *, int, int, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void GetMotionNodeQuaternionPosToolCoord(float *, float *, void *, int, int);
extern void FlushCollisionWork(void *);
extern void player_setWeaponScriptSwitch(void *, Weapon *);
extern void CancelSwordEffect();
extern void setWeaponSpriteStatus(int, int);
extern int _omakeSelectFlagChk(int);
extern char *GetLayoutClass(void *);
extern void *GetGeometryPointerObject(void *);
extern void SetLayoutObjAccessSwitch(void *, int);
extern void nico_weaponUpdateGeometry(char *);
extern void initWeaponSpriteStatus(void);
extern float getPlayerMaxGripRatio(void);
extern int D_0017B330;
extern int D_0017B334;
extern Vec4 D_0017B340;
extern Vec4 D_0017B350;
extern int D_0017B360;
extern char gcGlobalVar[];
extern Ptn rootPtn;
extern int *DldSysUndefSymbol;
extern char ZeroPoint[], IdentityQuaternion[];
extern WeaponList SH_WeaponListDEFAULT;
extern float *ScrParam_bow_range;
extern float *ScrParam_harpoon_range;

static inline void applyMatrix(Vec4 *out, void *m, Vec4 *v)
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

static inline void scaleVector(Vec4 *out, Vec4 *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

void spriteweaponsight(SpriteParam *param)
{
    SpriteParam p;
    Vec4 v;
    Vec4 w;
    IVec4 iv;
    void *thread;
    SightSprite *spr;

    thread = isysGetThisSubThread();
    spr = GetSpriteClass(thread);
    ScrSpriteParamSetup(&p, param);
    while (*p.run != 0) {
        if (D_0017B360 != 0) {
            applyMatrix(&v, iosgluGetCameraContext() + 0x660, &D_0017B340);
            if (0.0f < v.f[3]) {
                scaleVector(&v, &v, 1.0f / v.f[3]);
                v.f[0] -= 2048.0f;
                v.f[1] -= 2048.0f;
                switch (D_0017B330) {
                case 1:
                case 2:
                case 3:
                    spr->parts[0]->s.v = 1.0f;
                    spr->parts[1]->s.v = 0.0f;
                    spr->parts[2]->s.v = 0.0f;
                    break;
                case 4:
                case 6:
                case 7:
                    spr->parts[0]->s.v = 0.0f;
                    spr->parts[1]->s.v = 1.0f;
                    spr->parts[2]->s.v = 0.0f;
                    break;
                case 5:
                    spr->parts[0]->s.v = 0.0f;
                    spr->parts[1]->s.v = 0.0f;
                    spr->parts[2]->s.v = 1.0f;
                    break;
                default:
                    spr->parts[0]->s.v = 0.0f;
                    spr->parts[1]->s.v = 0.0f;
                    spr->parts[2]->s.v = 0.0f;
                    break;
                }
                spr->alpha = 1.0f;
                spr->x = v.f[0];
                spr->y = v.f[1];
                iosFTOI0Vector(&iv, &v);
                applyMatrix(&w, iosgluGetCameraContext() + 0x1A0, &D_0017B350);
                w.f[2] += 0.3f;
                applyMatrix(&w, iosgluGetCameraContext() + 0x4A0, &w);
                scaleVector(&w, &w, 1.0f / w.f[3]);
                iosFTOI0Vector(&iv, &w);
                spr->z = iv.i[2];
                if (*(int *)(gcGlobalVar + 0x1AC) == 0)
                    spr->draw(thread);
            }
        } else {
            spr->alpha = 0;
        }
        scrRun();
    }
}

static inline int *dldTable(int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int dldElem(int *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[4] + ((*(unsigned *)h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void *SCRSetupWeaponPlayer(void *obj, int idx)
{
    char geo[0x40] __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    void *o = 0;
    Weapon *list;

    SetGeometryPointerNodePosState(geo, obj, 0x10000, IdentityQuaternion, ZeroPoint);
    GetMotionNodeQuaternionPosToolCoord(q, pos, obj, 0x10000, 0);
    list = ((int)DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0)->list;
    if (dldElem(&list[idx].h) != 0) {
        MParam s;

        s.a = 0;
        s.b = (int)ZeroPoint;
        s.c = (int)IdentityQuaternion;
        s.d = 0;
        s.i = (int)geo;
        s.e = 0;
        s.f = 0;
        s.g = 0;
        s.h = 1;
        s.j = 0;
        s.k = 0;
        s.l = 1;
        s.m = 0;
        s.n = 0;
        s.o = 0;
        o = initScriptLayoutObj(&rootPtn, dldElem(&list[idx].h), &s, idx, 4, obj, 0);
        if (o != 0) {
            isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280, 0, 0);
            FlushCollisionWork(o);
        }
    }
    player_setWeaponScriptSwitch(obj, &list[idx]);
    return o;
}

static inline void changeWeapon(int x)
{
    int prev;

    CancelSwordEffect();
    D_0017B334 = prev = D_0017B330;
    D_0017B330 = x;
    setWeaponSpriteStatus(x, prev);
}

/* With force set, makes w the current weapon; without it and with w already current, steps to the next owned weapon,
 * or -1 (none) when there is no other. Returns the current weapon. The pin to $v0 is needed for the bytes. */
int setIsWeapon(int w, int force)
{
    int i;
    register char *l __asm__("$2") = (char *)&SH_WeaponListDEFAULT;
    char *tbl;
    if (l == (char *)DldSysUndefSymbol)
        l = 0;
    tbl = *(char **)(l + 0x10);

    if (force != 0) {
        changeWeapon(w);
    } else if (w == D_0017B330) {
        i = w;
        while (1) {
            i++;
            if (i >= 10)
                i = 1;
            if (i == w)
                break;
            if (_omakeSelectFlagChk(*(int *)(tbl + i * 0x1C + 4)) != 0)
                break;
        }
        if (i == w) {
            D_0017B330 = -1;
            setWeaponSpriteStatus(-1, D_0017B334);
        } else {
            changeWeapon(i);
        }
    }
    return D_0017B330;
}

void nico_weaponstart(void)
{
    void *th = isysGetThisSubThread();
    char *c = GetLayoutClass(th);
    GlobalVar *g = (GlobalVar *)gcGlobalVar;

    for (;;) {
        char *pc = *(int *)(c + 0x124) != 0 ? GetLayoutClass(GetGeometryPointerObject(c + 0xC0)) : 0;

        if ((pc != 0 && (*(long *)(*(char **)(pc + 0x144) + 0x260) & 0x30)) || _omakeSelectFlagChk(7))
            SetLayoutObjAccessSwitch(th, 0);
        else
            SetLayoutObjAccessSwitch(th, 1);
        if (g->pause == 0) {
            nico_weaponUpdateGeometry(c);
            FlushCollisionWork(th);
        }
        scrRun();
    }
}

void initWeapon(void)
{
    initWeaponSpriteStatus();
}

int getSelectWeapon(void)
{
    return D_0017B330;
}

int getWeaponName(int i)
{
    WeaponList *l = (int)DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0;
    return l->list[i].name;
}

void setSelectWeapon(int w)
{
    int old;
    CancelSwordEffect(w);
    old = *(volatile int *)&D_0017B330;
    *(volatile int *)&D_0017B330 = w;
    D_0017B334 = old;
    setWeaponSpriteStatus(w, old);
}

int selectWeaponBefore(int cur)
{
    WeaponList *sh = (int)DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0;
    Weapon *tab = sh->list;
    int i;

    i = cur;
    for (;;) {
        if (--i <= 0)
            i = 9;
        if (i == cur)
            break;
        if (_omakeSelectFlagChk(tab[i].flag))
            break;
    }
    CancelSwordEffect();
    D_0017B334 = D_0017B330;
    D_0017B330 = i;
    setWeaponSpriteStatus(i, D_0017B334);
    return i;
}

int selectWeaponNext(int cur)
{
    WeaponList *sh = (int)DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0;
    Weapon *tab = sh->list;
    int i;

    i = cur;
    for (;;) {
        if (++i >= 10)
            i = 1;
        if (i == cur)
            break;
        if (_omakeSelectFlagChk(tab[i].flag))
            break;
    }
    CancelSwordEffect();
    D_0017B334 = D_0017B330;
    D_0017B330 = i;
    setWeaponSpriteStatus(i, D_0017B334);
    return i;
}

int chkPossessWeapon(int i)
{
    WeaponList *l = (int)DldSysUndefSymbol != (int)&SH_WeaponListDEFAULT ? &SH_WeaponListDEFAULT : 0;
    return _omakeSelectFlagChk(l->list[i].flag);
}

void sprWeaponSetMarker(s128 *a, s128 *b, int c)
{
    if (c != 0 && a != 0) {
        D_0017B340.q = *a;
        D_0017B350.q = *b;
    }
    D_0017B360 = c;
}

void sprWeaponGetMarkerPos(s128 *out)
{
    *out = D_0017B340.q;
}

float GetWeaponRange(void)
{
    switch (D_0017B330) {
    case 1:
    case 2:
    case 3:
        return 500.0f;
    case 4:
    case 6:
    case 7:
        return getPlayerMaxGripRatio() * ScrParam_bow_range[1];
    case 5:
        return ScrParam_harpoon_range[1];
    }
    return 0.0f;
}
