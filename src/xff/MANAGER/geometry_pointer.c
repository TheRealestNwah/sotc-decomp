/* Geometry pointers: a reference to a point on some piece of geometry (a
 * fixed position, a motion node, a collision surface or edge, cloth), and
 * the queries that resolve it to a position, quaternion or plane. */

#include "port.h"
#include "vu0.h"
#include "manager/geometry_pointer.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* A GeometryPointer as ConvertGeometryPointerZNormalMode copies it, in
 * doublewords. */

extern unsigned char InitialGeometryPointer[];
extern Vec4 YUnitVector;
extern s128 All1Vector;
extern char D_001408A0[];

extern void GetClothPosition(Vec4 *, void *, void *, int, float);
extern void GetClothQuaternion(Vec4 *, void *, void *, float, int);
#ifdef TARGET_PC
#define GetClothQuaternion(a0, a1, a2, a3, a4) \
    ((void (*)(int, int, int, int, float))GetClothQuaternion)(a0, a1, a2, a4, a3)
#endif
extern void GetCollisionDBPositionWithNodeLocalPos(Vec4 *, GeometryPointer *, Vec4 *);
extern void GetCollisionDBPositionWithST(Vec4 *, GeometryPointer *, float, float);
extern void GetCollisionEdgePositionWithS(Vec4 *, GeometryPointer *, float);
extern void GetCollisionVariableXZSurfPosition(Vec4 *, GeometryPointer *);
extern void GetCollisionDBQuaternion(Vec4 *, GeometryPointer *);
extern void GetCollisionDBPlaneNormalZQuaternion(Vec4 *, GeometryPointer *);
extern float *GetCollisionDBPlane(void *);
extern void GetMotionNodeQuaternionPosToolCoord(Vec4 *, Vec4 *, void *, void *, int);
extern void GetMotionNodeGeoToolCoord(void *, void *, void *, void *, int, int);
extern void GetMatrixFromQuatPos(Vec4 *, QuatPos *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, float *);
extern float GetPlaneSlopeDegree(float *);
extern void CompletePlaneD(Vec4 *, Vec4 *);
extern void GetGeometryPointerWithCollisionDBDataGlobalPoint(GeometryPointer *, GeometryPointer *, float *);
extern void GetCollisionDBAttribute(s128 *, void *);
extern void GetPlaneZTopYPlaneCoordQuaternion(void *, float *);
extern void GetPlaneTopDir(float *, float *);
extern void GetQuaternionByAxisDirZY(void *, float *, float *);
extern float ZeroPoint[];
extern void *GetLayoutObjCollisionDBWithTargetAttributeJudgeFunc(void *, void *, void *, void *);
extern void MakeGeometryPointerCollisionInfo(void *, float *, void *, float, float);
extern void iosJumpRecoverPoint(const char *, ...);

static inline void setTransA1(Vec4 *m, Vec4 *t)
{
    /* Pinning t to $a1 for case 7 only gives the Original's registers there. */
    register Vec4 *tt REGPIN("$5") = t;
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(tt));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(tt) : "memory");
#endif
}

static inline void *collisionDB(GeometryPointer *g)
{
    switch (g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        return g;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        return 0;
    }
    return 0;
}

void GetGeometryPointerPosition(Vec4 *out, GeometryPointer *g)
{
    switch (g->type) {
    case 0:
        out->q = g->v10.q;
        break;
    case 6: {
        Vec4 m[4];
        Vec4 *q = g->p0;
        Vec4 *t = g->p4;
        vu0_quatToRotation(m, q);
        vu0_setTrans(m, t);
        vu0_apply(out, m, &g->v20);
        break;
    }
    case 7: {
        Vec4 m[4];
        Vec4 *mm = m;
        Vec4 *q = g->p0;
        Vec4 *t = g->p4;
        vu0_quatToRotation(mm, q);
        vu0_setTrans(m, t);
        ASM_BARRIER_VOLATILE("" : : );
        vu0_apply(out, m, &g->v10);
        break;
    }
    case 9:
        GetClothPosition(out, g->p0, g->p4, 0, g->f8);
        break;
    case 2:
        GetCollisionDBPositionWithNodeLocalPos(out, g, &g->v10);
        break;
    case 3:
    case 5:
        GetCollisionDBPositionWithST(out, g, g->f8, g->fC);
        break;
    case 1: {
        QuatPos qp;
        Vec4 m[4];
        GetMotionNodeQuaternionPosToolCoord(&qp.quat, &qp.pos, g->p0, g->p4, 1);
        GetMatrixFromQuatPos(m, &qp);
        vu0_apply(out, m, &g->v20);
        break;
    }
    case 8: {
        QuatPos qp;
        Vec4 m[4];
        GetMotionNodeQuaternionPosToolCoord(&qp.quat, &qp.pos, g->p0, g->p4, 1);
        GetMatrixFromQuatPos(m, &qp);
        vu0_apply(out, m, &g->v20);
        break;
    }
    case 4: {
        float s = g->fC;
        if (*(int *)&g->v10 != 0)
            s = 1.0f - s;
        GetCollisionEdgePositionWithS(out, g, s);
        break;
    }
    case 10:
        GetCollisionVariableXZSurfPosition(out, g);
        break;
    }
    out->f[3] = 1.0f;
}

void GetGeometryPointerQuaternion(Vec4 *out, GeometryPointer *g)
{
    char *geometry = (char *)g;
    struct { Vec4 position, quaternion; } coordinate;
    s128 rotation;
    switch (*(unsigned int *)(geometry + 0x30)) {
    case 9:
        GetClothQuaternion(out, *(void **)geometry, *(void **)(geometry + 4),
                           *(float *)(geometry + 8), 0);
        break;
    case 0:
        out->q = *(s128 *)geometry;
        break;
    case 6:
        out->q = **(s128 **)geometry;
        vu0_quatMul(out, out, (Vec4 *)(geometry + 0x10));
        break;
    case 7:
        out->q = *(s128 *)(geometry + 0x20);
        break;
    case 5:
        GetCollisionDBPlaneNormalZQuaternion(out, g);
        break;
    case 1:
        GetMotionNodeQuaternionPosToolCoord(&coordinate.quaternion, &coordinate.position,
                                            *(void **)geometry,
                                            *(void **)(geometry + 4), 1);
        vu0_quatMul(out, &coordinate.quaternion, (Vec4 *)(geometry + 0x10));
        break;
    case 8:
        out->q = *(s128 *)(geometry + 0x10);
        break;
    case 2:
    case 3:
    case 4:
        GetCollisionDBQuaternion(out, g);
        break;
    case 10:
        vu0_clear(out);
        SetQuaternionByAxisRotateVWithNoRegularize(&rotation, 0x4000, YUnitVector.f);
        vu0_quatMul(out, out, (Vec4 *)&rotation);
        break;
    }
}

void GetGeometryPointerQuatPos(QuatPos *out, GeometryPointer *g)
{
    switch (g->type) {
    case 9:
        GetClothQuaternion(&out->quat, g->p0, g->p4, g->f8, 0);
        GetClothPosition(&out->pos, g->p0, g->p4, 0, g->f8);
        break;
    case 0:
        out->quat.q = ((Vec4 *)g)->q;
        out->pos.q = g->v10.q;
        break;
    case 6: {
        Vec4 m[4];
        Vec4 *p = &out->pos;
        Vec4 *q = g->p0;
        Vec4 *t = g->p4;
        vu0_quatToRotation(m, q);
        vu0_setTrans(m, t);
        vu0_apply(p, m, &g->v20);
        out->quat.q = ((Vec4 *)g->p0)->q;
        vu0_quatMul(&out->quat, &out->quat, &g->v10);
        break;
    }
    case 7: {
        Vec4 m[4];
        Vec4 *p = &out->pos;
        Vec4 *t;
        Vec4 *q;
        Vec4 *mm = m;
        q = g->p0;
        t = g->p4;
        vu0_quatToRotation(mm, q);
        setTransA1(m, t);
        ASM_BARRIER_VOLATILE("" : : );
        vu0_apply(p, m, &g->v10);
        out->quat.q = g->v20.q;
        break;
    }
    case 1: {
        QuatPos qp;
        Vec4 m[4];
        GetMotionNodeQuaternionPosToolCoord(&qp.quat, &qp.pos, g->p0, g->p4, 1);
        GetMatrixFromQuatPos(m, &qp);
        vu0_apply(&out->pos, m, &g->v20);
        vu0_quatMul(&out->quat, &qp.quat, &g->v10);
        break;
    }
    case 2:
        GetCollisionDBPositionWithNodeLocalPos(&out->pos, g, &g->v10);
        GetCollisionDBQuaternion(&out->quat, g);
        break;
    case 3:
        GetCollisionDBPositionWithST(&out->pos, g, g->f8, g->fC);
        GetCollisionDBQuaternion(&out->quat, g);
        break;
    case 5:
        GetCollisionDBPositionWithST(&out->pos, g, g->f8, g->fC);
        GetCollisionDBPlaneNormalZQuaternion(&out->quat, g);
        break;
    case 4: {
        Vec4 *p = &out->pos;
        float s = g->fC;
        if (*(int *)&g->v10 != 0)
            s = 1.0f - s;
        GetCollisionEdgePositionWithS(p, g, s);
        GetCollisionDBQuaternion(&out->quat, g);
        break;
    }
    case 8:
    case 10:
        GetGeometryPointerPosition(&out->pos, g);
        GetGeometryPointerQuaternion(&out->quat, g);
        break;
    default:
        iosJumpRecoverPoint("geoptr:\tsomething wrong...: %d\n", g->type);
        break;
    }
}

int GetGeometryPointerVirtualSurfacePlane(Vec4 *plane, GeometryPointer *g)
{
    Vec4 pos;
    Vec4 q;
    int ret = 0;

    switch (g->type) {
    case 2:
    case 3:
    case 4:
    case 5: {
        void *db = collisionDB(g);
        Vec4 *p = &YUnitVector;

        if (db != 0)
            p = (Vec4 *)GetCollisionDBPlane(db);
        plane->q = p->q;
        ret = 1;
        break;
    }
    case 9: {
        GetGeometryPointerPosition(&pos, g);
        GetClothQuaternion(&q, g->p0, g->p4, g->f8, 0);
        ASM_BARRIER_VOLATILE("" : : );
        vu0_axisY(plane, &q);
        CompletePlaneD(plane, &pos);
        break;
    }
    default: {
        GetGeometryPointerPosition(&q, g);
        plane->q = YUnitVector.q;
        CompletePlaneD(plane, &q);
        break;
    }
    }
    return ret;
}

void CopyGeometryPointer(void *arg0, void *arg1)
{
    (*(EE_LONG *)((char *)(arg0) + 0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0));
    (*(EE_LONG *)((char *)(arg0) + 8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 8));
    (*(EE_LONG *)((char *)(arg0) + 0x10)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x10));
    (*(EE_LONG *)((char *)(arg0) + 0x18)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x18));
    (*(EE_LONG *)((char *)(arg0) + 0x20)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x20));
    (*(EE_LONG *)((char *)(arg0) + 0x28)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x28));
    (*(EE_LONG *)((char *)(arg0) + 0x30)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x30));
    (*(EE_LONG *)((char *)(arg0) + 0x38)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x38));
}

float GetGeometryPointerSurfaceSlopeDegree(GeometryPointer *g)
{
    void *db;
    float *r;
    switch (*(unsigned int *)&g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        db = g;
        break;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        db = 0;
        break;
    default:
        db = 0;
        break;
    }
    r = YUnitVector.f;
    if (db != 0)
        r = GetCollisionDBPlane(db);
    return GetPlaneSlopeDegree(r);
}

float *GetGeometryPointerSurfacePlane(GeometryPointer *g)
{
    void *db;
    float *r;
    switch (*(unsigned int *)&g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        db = g;
        break;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        db = 0;
        break;
    default:
        db = 0;
        break;
    }
    r = YUnitVector.f;
    if (db != 0)
        r = GetCollisionDBPlane(db);
    return r;
}

void InitGeometryPointer(void *arg0)
{
    (*(EE_LONG *)((char *)(arg0) + 0)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0));
    (*(EE_LONG *)((char *)(arg0) + 8)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 8));
    (*(EE_LONG *)((char *)(arg0) + 0x10)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x10));
    (*(EE_LONG *)((char *)(arg0) + 0x18)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x18));
    (*(EE_LONG *)((char *)(arg0) + 0x20)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x20));
    (*(EE_LONG *)((char *)(arg0) + 0x28)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x28));
    (*(EE_LONG *)((char *)(arg0) + 0x30)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x30));
    (*(EE_LONG *)((char *)(arg0) + 0x38)) = (EE_LONG) (*(EE_LONG *)((char *)(InitialGeometryPointer) + 0x38));
}

void SetGeometryPointerGlobalState(GeometryPointer *pa0, char *pa1, char *pa2)
{
    ((Vec4 *)&pa0->type)->i[0] = 0;
    ((Vec4 *)&pa0->p0)->q = ((Vec4 *)(pa1 + 0x0))->q;
    (&pa0->v10)->q = ((Vec4 *)(pa2 + 0x0))->q;
}

void GetGeometryPointerScale(s128 *out, int *g)
{
    s128 a, b;
    if (g[12] == 1)
        GetMotionNodeGeoToolCoord(&a, &b, out, (void *)g[0], g[1], 1);
    else
        *out = All1Vector;
}

void SetGeometryPointerGlobalStatePointer(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v)
{
    p[0].i[0] = a;
    p[3].i[0] = 6;
    p[0].i[1] = b;
    p[1].q = u->q;
    p[2].q = v->q;
}

void SetGeometryPointerGlobalStatePosPointer(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v)
{
    p[0].i[0] = a;
    p[3].i[0] = 7;
    p[0].i[1] = b;
    p[1].q = u->q;
    p[2].q = v->q;
}

void *GetGeometryPointerObject(GeometryPointer *g)
{
    switch (*(unsigned int *)&g->type) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
        return *(void **)g;
    case 6:
    case 7:
        break;
    }
    return 0;
}

int GetGeometryPointerObjectParentNodeId(GeometryPointer *p)
{
    if (p->type != 1) {
        return -1;
    }
    return *(int *)&p->p4;
}

void ConvertGeometryPointerZNormalMode(GeometryPointerWords *dst, GeometryPointerWords *src)
{
    float pos[4];

    *dst = *src;
    switch (src->type) {
    case 4:
        GetGeometryPointerPosition((Vec4 *)pos, (GeometryPointer *)src);
        GetGeometryPointerWithCollisionDBDataGlobalPoint((GeometryPointer *)dst, (GeometryPointer *)src, pos);
    case 2:
    case 3:
        dst->type = 5;
        break;
    case 5:
    case 10:
        break;
    default:
        iosJumpRecoverPoint(D_001408A0, src->type);
        break;
    }
}

void GetGeometryPointerSurfaceAttribute(s128 *out, GeometryPointer *g)
{
    void *db;
    switch (*(unsigned int *)&g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        db = g;
        break;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        db = 0;
        break;
    default:
        db = 0;
        break;
    }
    if (db != 0) {
        GetCollisionDBAttribute(out, db);
        return;
    }
    *out = 0;
}

void GetGeometryPointerSurfaceZTopYPlaneCoordQuaternion(void *out, GeometryPointer *g)
{
    char *p;
    float *v;
    switch (g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        p = g;
        break;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    default:
        p = 0;
        break;
    }
    v = YUnitVector.f;
    if (p != 0)
        v = GetCollisionDBPlane(p);
    GetPlaneZTopYPlaneCoordQuaternion(out, v);
}

static inline float *getSurfacePlane(GeometryPointer *g)
{
    char *p;
    float *v;

    switch (g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        p = g;
        break;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
    default:
        p = 0;
        break;
    }
    v = YUnitVector.f;
    if (p != 0)
        v = GetCollisionDBPlane(p);
    return v;
}

void GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(void *out, char *g)
{
    float top[4] __attribute__((aligned(16)));
    float minus[4] __attribute__((aligned(16)));
    float *plane = getSurfacePlane(g);
    float scale;

    GetPlaneTopDir(top, plane);
    scale = -1.0f;
    vu0_scale3(minus, plane, scale);
    GetQuaternionByAxisDirZY(out, minus, top);
}

void SetGeometryPointerNodePosState(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v)
{
    p[0].i[0] = a;
    p[3].i[0] = 1;
    p[0].i[1] = b;
    p[1].q = u->q;
    p[2].q = v->q;
}

void SetGeometryPointerNodePosStateGlobalRot(Vec4 *p, int a, int b, Vec4 *u, Vec4 *v)
{
    p[0].i[0] = a;
    p[3].i[0] = 8;
    p[0].i[1] = b;
    p[1].q = u->q;
    p[2].q = v->q;
}

void SetGeometryPointerChainPos(GeometryPointer *g, int cloth, int chain, float position)
{
    g->type = 9;
    *(int *)&g->p0 = cloth;
    *(int *)&g->p4 = chain;
    g->f8 = position;
}

/* The collision surface that a geometry pointer is on, or 0. */
void *GetGeometryPointerCollisionDB(GeometryPointer *g)
{
    switch (*(unsigned int *)&g->type) {
    case 2:
    case 3:
    case 4:
    case 5:
        return g;
    case 0:
    case 1:
    case 6:
    case 7:
    case 8:
        break;
    }
    return 0;
}

void *GetGeometryPointerWithCollisionAttributeJudgeFunc(void *g, void *a, void *b, void *c)
{
    char buf[0x10] __attribute__((aligned(16)));
    void *db = GetLayoutObjCollisionDBWithTargetAttributeJudgeFunc(buf, a, b, c);
    if (db != 0)
        MakeGeometryPointerCollisionInfo(g, ZeroPoint, buf, 0.0f, 0.0f);
    return db;
}

int CheckLegalCollisionGP(GeometryPointer *g)
{
    int type = g->type;

    switch (type) {
    case 2:
    case 3:
    case 4:
    case 5:
        return 1;
    }
    return 0;
}

typedef struct {
    int vertex[3];
    float length;
    int geometry;
    char pad14[0x2C];
} __attribute__((aligned(8))) CollisionEdgeInfo;

extern void MakeGeometryPointerCollisionEdgeInfo(CollisionEdgeInfo *, int *, int, float);
extern int GetCollisionEdgePointerOtherSideCollisionEdge(int *, CollisionEdgeInfo *);

int ExchangeGeometryPointerCollisionEdgeOtherSideInfo(CollisionEdgeInfo *dst, CollisionEdgeInfo *src)
{
    int vertex[4];

    if (GetCollisionEdgePointerOtherSideCollisionEdge(vertex, src)) {
        MakeGeometryPointerCollisionEdgeInfo(dst, vertex, src->geometry == 0, src->length);
        return 1;
    }
    *dst = *src;
    return 0;
}
