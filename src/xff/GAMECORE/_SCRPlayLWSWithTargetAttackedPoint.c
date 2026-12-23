#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef struct {
    int id;
    void *ptn;
    int a;
    int b;
    int c;
    int d;
    int e;
    int func;
    int f;
    int g;
    int h;
} LWSSetup;

typedef struct {
    char pad[0x180];
    float a;
    float b;
} GVar;

extern GVar gcGlobalVar;
extern char rootPtn[];
extern void *CreateScriptAnimationSequence(LWSSetup *);
extern void PlayScriptAnimationSequence(void *, int, int, int);
extern void *get_main_cameraman_camera_obj(void);
extern void ExecObjectAnimation(void *, void *, float, float);
extern char ZeroPoint[];
extern char *GetDamageClass(int);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void iosGetArbitraryUpVectorElement(float *, float *);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void GetGeometryPointerQuaternion(float *, void *);
void *_SCRPlayLWSWithTargetAttackedPoint(int id, int target)
{
    Vec4 up;
    Vec4 dq;
    Vec4 gq;
    Vec4 q;
    LWSSetup s;
    char *geo;
    float *plane;
    char *zp;
    void *o;

    geo = GetDamageClass(target) + 0x10;
    plane = GetGeometryPointerSurfacePlane(geo);
    iosGetArbitraryUpVectorElement(up, plane);
    GetQuaternionByAxisDirZY(dq, up, plane);
    GetGeometryPointerQuaternion(gq, geo);
    vu0_quatConj(gq, gq);
    vu0_quatMul(q, gq, dq);
    zp = ZeroPoint;
    s.id = id;
    s.ptn = rootPtn;
    s.a = (int)geo;
    s.b = (int)zp;
    s.c = (int)q;
    s.e = target;
    s.g = 1;
    s.h = -1;
    s.d = 0;
    s.func = 0;
    s.f = 0;
    o = CreateScriptAnimationSequence(&s);
    if (o != 0) {
        PlayScriptAnimationSequence(o, 0, -1, 3);
        ExecObjectAnimation(o, get_main_cameraman_camera_obj(), gcGlobalVar.a, gcGlobalVar.b);
    }
    return o;
}
