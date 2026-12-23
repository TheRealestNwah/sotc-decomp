/* The Minotaur's weapon object: creation and per-frame update. */
#include "vu0.h"

typedef struct Ptn Ptn;
extern Ptn rootPtn;
extern int ScriptLayoutObjDef_MINOTAUR_WEAPON;
extern char gcGlobalVar[];
extern void *isysGetThisSubThread(void);
extern void *GetLayoutClass(void *);
extern void UpdateLayoutClassPastSimpleGeometry(void *);
extern void UpdateLayoutClassParentGeometry(void *, int, int);
extern void UpdateLayoutClassSimpleGeometry(void *, float);
extern void scrRun(void);
extern char ZeroPoint[], IdentityQuaternion[], XUnitVector[];
typedef struct { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o; } MParam;
extern void *initScriptLayoutObj(Ptn *, int, MParam *, int, int, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void GetMotionNodeQuaternionPosToolCoord(float *, float *, void *, int, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);

static inline void rotQuatX(float *d, float *a)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, -0x8000, XUnitVector);
    vu0_quatMul(d, a, r);
}

void *SCRSetupWeaponMinotaur(void *obj)
{
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    char geo[0x40] __attribute__((aligned(16)));
    void *o;

    SetGeometryPointerNodePosState(geo, obj, 0x10000, IdentityQuaternion, ZeroPoint);
    GetMotionNodeQuaternionPosToolCoord(q, pos, obj, 0x10000, 0);
    rotQuatX(q, q);
    {
        MParam s;

        s.a = 0;
        s.b = (int)ZeroPoint;
        s.c = (int)IdentityQuaternion;
        s.d = 0;
        s.e = 0;
        s.f = 0;
        s.g = 0;
        s.h = 1;
        s.i = (int)geo;
        s.j = 0;
        s.k = 0;
        s.l = 1;
        s.m = 0;
        s.n = 0;
        s.o = 0;
        o = initScriptLayoutObj(&rootPtn, ScriptLayoutObjDef_MINOTAUR_WEAPON, &s, 0, 4, obj, 0);
    }
    if (o != 0)
        isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280, 0, 0);
    return o;
}

void nico_minotaur_weaponstart(void)
{
    void *l = GetLayoutClass(isysGetThisSubThread());
    char *g = gcGlobalVar;

    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(l);
        UpdateLayoutClassParentGeometry(l, 0, 0);
        UpdateLayoutClassSimpleGeometry(l, *(float *)(g + 0x184));
        scrRun();
    }
}
