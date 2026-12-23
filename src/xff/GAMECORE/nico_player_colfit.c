#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Player collision fitting for the shoulder, hands, legs and feet: probes collision around the
 * motion nodes, stores the target in B_0018B7B0..B_0018B7F0 and turns the arm or leg chain toward
 * it through calcColfitTurn, which leaves its angle in B_0018B800 and B_0018B804. */

#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/nico_player_colfit.h"

#ifdef TARGET_PC
#define PORT_charrootdyn_detectCharClimbableWall_1(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((int (*)(int, int, int, int, int, int, float, float, float, float))charrootdyn_detectCharClimbableWall)(a0, a1, a2, a3, a4, a9, a5, a6, a7, a8)
#else
#define PORT_charrootdyn_detectCharClimbableWall_1 \
    ((int (*)(void *, int, int, void *, void *, float, float, float, float, void *))charrootdyn_detectCharClimbableWall)
#endif

extern char B_0018B7B0[], B_0018B7C0[], B_0018B7D0[], B_0018B7E0[], B_0018B7F0[];
extern float B_0018B800;
extern int B_0018B804;
extern char XUnitVector[], YUnitVector[], ZUnitVector[], ZUnitVectorInv[], IdentityQuaternion[];
extern unsigned char ZeroPoint[];
extern int *DldSysUndefSymbol;
extern int MotRootDyn_EDGEXZ;
extern int MotRootDyn_EDGEPOINT;

extern ObjCharacter *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern void charrootdyn_setHColFindStatus(void *, int, float);
extern void charrootdyn_setVColFindFlag(void *, void *, float);
extern void charrootdyn_setFallDownLandingOffset(void *, void *);
extern float iosGetACosfExact(float);
extern float iosGetASinfExact(float);
extern void RotQuaternionXExact(float *, float *, float);
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, void *, int, int);
extern void GetGeometryPointerPosition(void *, void *);
extern int GetGeometryPointerCollisionDB(void *);
extern int charrootdyn_detectCharClimbableWall(void *, int, int, void *, void *, void *, float, float, float, float);
extern int charrootdyn_getCyclicCollisionDetectZYOneWayCB(void *, void *, void *, int, int, void *, float, void *, int);
#ifdef TARGET_PC
#define charrootdyn_getCyclicCollisionDetectZYOneWayCB(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, int, float))charrootdyn_getCyclicCollisionDetectZYOneWayCB)(a0, a1, a2, a3, a4, a5, a7, a8, a6)
#endif
extern void GetCollisionEdgePointerVertexPoint(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern void CompletePlaneD(void *, void *);
extern float GetPointDistanceFromPlane(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);
extern int character_ikcolattrfilter();
extern void nico_IK_getAddSubPosition(void *, int, void *);
extern void *memset(void *, int, unsigned int);

static inline void setGripGeometry(void *character, char *geometry)
{
    float zero = 0.0f;
    charrootdyn_setHColFindStatus(character, (int)geometry, zero);
    charrootdyn_setVColFindFlag(character, geometry, zero);
    charrootdyn_setFallDownLandingOffset(character, geometry);
}

static inline int quatRotateVector(Vec4 *out0, float *quat0, Vec4 *vec0)
{
    register Vec4 *vec REGPIN("$4") = vec0;
    register Vec4 *out REGPIN("$2") = out0;
    register float *quat REGPIN("$3") = quat0;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(vec);
        EeReg o1 = EE_REG(quat);
        vu0_load(8, EE_ADDR(o0, 0x0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
#endif
}

static inline void rotMul(float *dst, void *src, short ang, void *axis)
{
    float t[4] __attribute__((aligned(16)));
    SetQuaternionByAxisRotateVWithNoRegularize(t, ang, axis);
    vu0_quatMul(dst, src, t);
}

static inline int dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline void intersect(void *out, void *plane, float *p0, float *p1, Vec4f *d)
{
    float t;

    vu0_sub3(d, p1, p0);
    t = vu0_dot3(plane, d);
    if (t < 0.0f ? t < -0.00099999994f : 0.00099999994f < t) {
        vu0_scale3(d, d, -GetPointDistanceFromPlane(plane, p0) / t);
        vu0_add3(out, p0, d);
    } else {
        GetPlaneFittingPoint(out, plane, p1);
    }
}

static inline void quatPosTransform(void *dst, void *v, void *pos, void *q)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG(pos);
        EeReg o3 = EE_REG(q);
        vu0_load(8, EE_ADDR(o1, 0x0));
        vu0_load(18, EE_ADDR(o2, 0x0));
        vu0_move(&VF(18), VU0_W, VF(0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o3, 0x0));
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
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%3)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "r"(pos), "r"(q) : "memory");
#endif
}

static inline void setHangGeometry(char *character, char *geometry)
{
    float zero = 0.0f;
    charrootdyn_setHColFindStatus(character, (int)geometry, zero);
    charrootdyn_setVColFindFlag(character, geometry, zero);
    CopyGeometryPointer(character + 0xE90, geometry);
    *(int *)(character + 0xE70) = 1;
    charrootdyn_setFallDownLandingOffset(character, geometry);
}

void player_setEdgeHangPointGeometry(void *actor, char *work)
{
    setHangGeometry(GetCharacterClass(actor), work + 0x70);
}

void player_setGripHangPointGeometry(void *actor, char *work)
{
    setGripGeometry(GetCharacterClass(actor), work + 0xB0);
}

static float calcColfitTurn(char *o, s128 *tgt, char *unused, char *a, char *b, int flip)
{
    Vec4 d __attribute__((aligned(16)));
    float *new_var;
    Vec4 n __attribute__((aligned(16)));
    Vec4 r __attribute__((aligned(16)));
    Vec4 c __attribute__((aligned(16)));
    float q[4] __attribute__((aligned(16)));
    register float la REGPIN("$f23");
    register float lb REGPIN("$f24");
#ifdef TARGET_PC
    float ld;
#else
    register float ld REGPIN("$f22");
#endif
    register float sa REGPIN("$f26");
    float sb;
    register float sd REGPIN("$f20");
    register float ang1 REGPIN("$f21");
    register float ang2 REGPIN("$f25");
    register char *pos REGPIN("$3");

    { register int ix REGPIN("$3") = *(int *)(o + 0x14); register char *bs REGPIN("$2") = *(char **)(o + 8); ix <<= 6; ix += (int)bs; pos = (char *)ix + 0x30; }

    vu0_sub3(&d, tgt, pos);
    la = vu0_lengthSq3(a);
    sa = vu0_sqrt(la);
    lb = vu0_lengthSq3(b);
    sb = vu0_sqrt(lb);
    ld = vu0_lengthSq3(&d);
    sd = vu0_sqrt(ld);
    ang1 = 0.0f;
    ang2 = ang1;
    if (sd < sa + sb) {
        float x1, x2;
        sd = sd + sd;
        x1 = (ld + lb - la) / (sd * sb);
        new_var = &ld;
        sd = sd * sa;
        ang1 = iosGetACosfExact(x1);
        x2 = (*new_var + la - lb) / sd;
        ang2 = iosGetACosfExact(x2);
        ang1 = ang2 + ang1;
        if (flip) {
            ang2 = -ang2;
            ang1 = -ang1;
        }
    }
    vu0_normalize3(&n, &d);
    {
    register char *ap REGPIN("$2") = (char *)(*(int *)(o + 0x14) << 4);
    ap += (int)*(char **)(o + 0xC);
    vu0_quatConj(&c, ap);
    }
    quatRotateVector(&r, (float *)&c, &n);
    GetDifferencialQuaternionWithNoRegularize(q, (float *)&r, ZUnitVectorInv, o + 0x20);
    vu0_quatMul(&(*(E16 **)(o + 4))[*(int *)(o + 0x14)], &(*(E16 **)(o + 4))[*(int *)(o + 0x14)], q);
    RotQuaternionXExact((float *)((*(int *)(o + 0x14) << 4) + *(char **)(o + 4)),
                        (float *)((*(int *)(o + 0x14) << 4) + *(char **)(o + 4)), ang2);
    return ang1;
}

void nico_player_colfit_SetLower(char *c)
{
    float q0[4] __attribute__((aligned(16)));
    char *bone;

    if (B_0018B804 == 0)
        return;
    bone = *(char **)(*(char **)(c + 0x10) + 8) + (*(int *)(c + 0x14) << 6) + 0x20;
    rotMul(q0, IdentityQuaternion, (short)(int)(B_0018B800 * 32768.0f / 3.1415927f), XUnitVector);
    {
        float q2[4] __attribute__((aligned(16)));
        float q3[4] __attribute__((aligned(16)));
        float q4[4] __attribute__((aligned(16)));
        float q5[4] __attribute__((aligned(16)));
        float q6[4] __attribute__((aligned(16)));
    vu0_normalize3(q3, B_0018B7E0);
    GetDifferencialQuaternionWithNoRegularize(q2, (float *)ZUnitVectorInv, q3, YUnitVector);
    vu0_quatMul(q0, q0, q2);
    vu0_quatConj(q5, bone);
    vu0_quatMul(q5, q5, q0);
    vu0_axisZ(q6, q5);
    GetDifferencialQuaternionWithNoRegularize(q4, q6, ZUnitVector, YUnitVector);
    vu0_quatMul(*(Vec4 **)(c + 4) + *(int *)(c + 0x14), bone, q4);
    }
}

/* Includes the split tail func_00092920. Shoulder edge fit: while the geometry pointer is an edge (type 4) and the
   root dynamics allow it, offsets the pointer position along the class quaternion axes and tries
   charrootdyn_detectCharClimbableWall; on a hit it clamps the hit parameter to [0, 1], otherwise it clips the edge
   parameter against the planes through both edge vertices, intersects the edge with the target plane and the class
   plane, and pushes the result off any collision found by ClipCollisionFinderCallBack. The object-space offset of
   B_0018B7C0 (x and w zeroed) is added and calcColfitTurn stores B_0018B800, setting B_0018B804. The detect call
   goes through a function type with the cc + 0xE20 argument last: EABI still passes it in $t1, and this order puts
   it in the jal delay slot like the Original. The hit clamp passes p through an opaque asm so w is reloaded through
   a1, and the zeroed x/w go through one float local, stored w first. */
void nico_player_edgecolfit_Shoulder(int *obj)
{
    Vec4f pos;
    ColResult res;
    Vec4f g, a, b, c;
    EdgePts ev;
    GeoPtr gc;
    Vec4f pl, hp, e;
    ColResult2 res2;
    Vec4f k, m, n;
    int actor;
    ObjCharacter *cc;
    ObjCharacter *cc2;
    register char *gp REGPIN("s5");
    char *h;
    int r;
    int changed;
    int fl;
    Vec4f *p;
    GeoPtr *gq;
    float zero;

    actor = obj[0];
    cc = GetCharacterClass((void *)actor);
    B_0018B804 = 0;
    gp = (char *)cc + 0xC0;
    if (cc->hasParent != 0) {
        h = *(char **)((char *)cc + 0x1C4);
        if (h == 0 || (r = dldResolve((unsigned int *)(h + 8)), !(cc->interpRatio < 1.0f)) || r == MotRootDyn_EDGEXZ || r == MotRootDyn_EDGEPOINT) {
            if (*(int *)(gp + 0x30) == 4) {
                vu0_axisZ(&a, (void *)cc->worldQuat);
                vu0_axisY(&b, (void *)cc->worldQuat);
                vu0_scale3(&a, &a, 0.19999999f);
                vu0_scale3(&b, &b, 0.19999999f);
                GetGeometryPointerPosition(&g, gp);
                vu0_sub3(&g, &g, &a);
                vu0_add3(&g, &g, &b);
                vu0_axisX(&c, (void *)cc->worldQuat);
                zero = 0.0f;
                if (PORT_charrootdyn_detectCharClimbableWall_1(&res, GetGeometryPointerCollisionDB(gp), 1, B_0018B7B0, &g, 0.29999999f, 0.5f, 0.5f, zero, cc->finder)) {
                    p = &res.pos;
                    if (!(zero <= p->w))
                        p->w = zero;
                    ASM_BARRIER_VOLATILE("" : "+r"(p));
                    { float w = p->w; ASM_BARRIER_VOLATILE(""); if (!(w <= 1.0f)) p->w = 1.0f; }
                    GetGeometryPointerPosition(&pos, p);
                } else {
                    GetCollisionEdgePointerVertexPoint(&ev, gp);
                    changed = 0;
                    gq = &gc;
                    CopyGeometryPointer(gq, gp);
                    fl = gq->flag;
                    CompletePlaneD(&c, ev.p0);
                    if (GetPointDistanceFromPlane(&c, B_0018B7B0) < zero) {
                        if (fl != 0)
                            gq->t = zero;
                        else
                            gq->t = 1.0f;
                        changed = 1;
                    }
                    CompletePlaneD(&c, ev.p1);
                    if (0.0f < GetPointDistanceFromPlane(&c, B_0018B7B0)) {
                        if (fl != 0)
                            gq->t = 1.0f;
                        else
                            gq->t = 0.0f;
                        changed = 1;
                    }
                    if (changed) {
                        GetGeometryPointerPosition(&pos, gq);
                    } else {
                        CompletePlaneD(&c, B_0018B7B0);
                        intersect(&pos, &c, ev.p0, ev.p1, &pl);
                    }
                    vu0_sub3(&pl, ev.p0, ev.p1);
                    CompletePlaneD(&pl, (void *)cc->worldPos);
                    intersect(&hp, &pl, ev.p0, ev.p1, &e);
                    cc2 = GetCharacterClass((void *)actor);
                    vu0_axisY(&k, (void *)cc->worldQuat);
                    vu0_scale3(&k, &k, 0.01f);
                    vu0_add3(&m, &hp, &k);
                    vu0_add3(&n, &pos, &k);
                    if (ClipCollisionFinderCallBack(&res2, &m, &n, cc2->finder, character_ikcolattrfilter, 0)) {
                        vu0_sub3(&pos, &res2.pos, &k);
                        vu0_sub3(&k, &m, &n);
                        vu0_normalize3(&k, &k);
                        vu0_scale3(&k, &k, 0.034999997f);
                        vu0_add3(&pos, &pos, &k);
                    }
                }
                vu0_apply(&res.v, (char *)obj + 0x70, B_0018B7C0);
                { float z = 0.0f; res.v.w = z; res.v.x = z; }
                vu0_apply(&res.v, (char *)obj + 0x30, &res.v);
                vu0_add3(&pos, &pos, &res.v);
                B_0018B800 = calcColfitTurn((char *)obj, (s128 *)&pos, B_0018B7B0, B_0018B7F0, B_0018B7E0, 0);
                B_0018B804 = 1;
            }
        }
    }
}

/* Shoulder collision probe: transforms the motion node tool position, B_0018B7B0 and the class origin into object space, casts a cyclic Z/Y one-way collision probe along the class quaternion turned by -0x8000 about Z and -0x2000 about X, and on a hit writes either the hit position or a point rotated by the arcsine of the target direction. nico_player_colfit_Shoulder passes the target B_0018B7B0 as a third argument, which this function doesn't read. The SetQuaternionByAxisRotateVWithNoRegularize destinations pass through an opaque asm so gcc recomputes them, while &qD0 and &q120 are held in pointer variables (s0) like the Original. The probe's float argument is declared before the filter callback (EABI passes it in $f12 either way) so its mov.s is scheduled before the callback's addiu. The &q130 asm comes after its call, which puts the XUnitVector address before the mul.s as in the Original. */
static int func_00092958(s128 *out, int *obj0, char *target)
{
    register int *obj REGPIN("s2") = obj0;
    Vec4d q __attribute__((aligned(16)));
    Vec4d v10 __attribute__((aligned(16)));
    Vec4d v20 __attribute__((aligned(16)));
    Vec4d v30 __attribute__((aligned(16)));
    Vec4d v40 __attribute__((aligned(16)));
    Vec4d v50 __attribute__((aligned(16)));
    Vec4d v60 __attribute__((aligned(16)));
    ColHit res __attribute__((aligned(16)));
    Vec4d vC0 __attribute__((aligned(16)));
    Vec4d qD0 __attribute__((aligned(16)));
    Vec4d qE0 __attribute__((aligned(16)));
    Vec4d qF0 __attribute__((aligned(16)));
    Vec4d v100 __attribute__((aligned(16)));
    Vec4d v110 __attribute__((aligned(16)));
    Vec4d q120 __attribute__((aligned(16)));
    Vec4d q130 __attribute__((aligned(16)));
    int actor;
    ObjCharacter *cc;
    float zero;
    float len;
    char *m;
    void *rq;
    void *pd;

    actor = obj[0];
    cc = GetCharacterClass((void *)actor);
    GetMotionNodeQuaternionPosToolCoord(&q, &v40, (void *)actor, obj[5], 1);
    m = (char *)obj + 0x70;
    vu0_apply(&v20, m, &v40);
    vu0_apply(&v30, m, B_0018B7B0);
    vu0_apply(&v10, m, cc->position);
    zero = 0.0f;
    v60.x = v30.x;
    v60.z = v10.z;
    v60.y = v10.y * zero;
    v60.w = 1.0f;
    v50 = v60;
    vu0_apply(&v60, (char *)obj + 0x30, &v50);
    vu0_sub3(&vC0, &v30, &v10);
    vC0.x = zero;
    vC0.y = zero;
    ASM_BARRIER_VOLATILE(""); /* bare asm flushes cse before lengthXYZ */
    len = vu0_length3(&vC0);
    pd = &qD0;
    rq = (void *)cc->worldQuat;
    { void *pa = &qE0; ASM_BARRIER("" : "+r"(pa)); SetQuaternionByAxisRotateVWithNoRegularize(pa, -0x8000, ZUnitVector); }
    vu0_quatMul(pd, rq, &qE0);
    { void *pb = &qF0; ASM_BARRIER_VOLATILE("" : "+r"(pb)); SetQuaternionByAxisRotateVWithNoRegularize(pb, -0x2000, XUnitVector); }
    vu0_quatMul(pd, pd, &qF0);
    if (charrootdyn_getCyclicCollisionDetectZYOneWayCB(&res, &v60, pd, 4, 1, cc->finder, len, character_ikcolattrfilter, 0) ) {
    vu0_apply(&qE0, m, &res.pos);
    vu0_sub4(&v100, &qE0, &v50);
    vu0_normalize3(&qF0, &v100);
    vu0_sub4(&v110, &v30, &v50);
    vu0_normalize3(&v110, &v110);
    if (qF0.y > v110.y) {
        *out = res.pos;
        return 1;
    }
    if (qF0.y <= zero) {
        short ang = (short)(int)(iosGetASinfExact(v110.y) * 32768.0f / 3.1415926f);
        void *p120 = &q120;
        rq = (void *)cc->worldQuat;
        { void *pc = &q130; SetQuaternionByAxisRotateVWithNoRegularize(pc, ang, XUnitVector); ASM_BARRIER("" : "+r"(pc)); }
        vu0_quatMul(p120, rq, &q130);
        v100.w = 1.0f;
        quatPosTransform(out, &v100, &v60, p120);
        return 1;
    }
    }
    return 0;
}

void nico_player_colfit_GetLower(int arg0)
{
    nico_IK_getAddSubPosition(B_0018B7D0, arg0, B_0018B7D0);
    *(s128 *)B_0018B7E0 = *(s128 *)B_0018B7D0;
}

void nico_player_colfit_GetUpper(int arg0)
{
    nico_IK_getAddSubPosition(B_0018B7F0, arg0, ZeroPoint);
}

void nico_player_edgecolfit_HandEffector(PendObj *obj)
{
    float q[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    int node;
    char *skel;
    ObjLayout *lc;

    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7B0, actor, obj->node, 1);
    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7C0, actor, obj->node, 0);
    node = obj->node & ~0x10000;
    skel = obj->skel;
    lc = GetLayoutClass(actor);
    vu0_mul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc->scale);
}

void nico_player_colfit_HandEffector(PendObj *obj)
{
    float q[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    int node;
    char *skel;
    ObjLayout *lc;

    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7C0, actor, obj->node, 0);
    GetMotionNodeQuaternionPosToolCoord(q, B_0018B7B0, actor, obj->node, 1);
    node = obj->node & ~0x10000;
    skel = obj->skel;
    lc = GetLayoutClass(actor);
    vu0_mul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc->scale);
}

void nico_player_colfit_Shoulder(void *o)
{
    s128 v;
    int r = func_00092958(&v, o, B_0018B7B0);
    B_0018B804 = r;
    if (r != 0)
        B_0018B800 = calcColfitTurn(o, &v, B_0018B7B0, B_0018B7F0, B_0018B7E0, 0);
}

void nico_player_pendulum_HandEffector(int *p)
{
    s128 q[2];
    void *obj = (void *)p[0];
    char *v = B_0018B7B0;
    GetMotionNodeQuaternionPosToolCoord(q, v, obj, p[5], 1);
    vu0_apply(&q[1], p + 0x1C, v);
    if (GetLayoutClass(obj)->hasParent != 0) {
        int idx = p[5] & 0xFFFEFFFF;
        char *m = (char *)p[4];
        ObjLayout *lc = GetLayoutClass(obj);
        char *s = (char *)((idx << 6) + *(int *)(m + 0x24)) + 0x10;
        vu0_mul3(B_0018B7D0, s, lc->scale);
        B_0018B804 = 1;
    } else {
        B_0018B804 = 0;
    }
}

void nico_player_pendulum_Shoulder(void *object)
{
    s128 sampled;
    s128 position;
    void *actor = *(void **)object;
    if (B_0018B804 != 0) {
        GetGeometryPointerPosition(&sampled, GetLayoutClass(actor)->parentPoint);
        position = sampled;
        B_0018B800 = calcColfitTurn(object, &position, B_0018B7B0,
                                 B_0018B7F0, B_0018B7E0, 0);
    }
}

void nico_player_pendulum_FootEffector(PendObj *obj)
{
    float tmp[4] __attribute__((aligned(16)));
    void *actor = obj->actor;
    char *skel = obj->skel;
    int node = obj->node & ~0x10000;
    ObjLayout *lc;

    lc = GetLayoutClass(actor);
    vu0_mul3(B_0018B7D0, *(char **)(skel + 0x24) + node * 64 + 0x10, lc->scale);
    memset(tmp, 0, 0x10);
    tmp[2] = -0.15f;
    lc = GetLayoutClass(actor);
    vu0_apply(tmp, lc->matrices + *(int *)(*(char **)(obj->skel + 0x24) + node * 64 + 0x30) * 64, tmp);
    vu0_add3(B_0018B7D0, B_0018B7D0, tmp);
    lc = GetLayoutClass(actor);
    vu0_apply(B_0018B7B0, lc->matrices + *(int *)(*(char **)(obj->skel + 0x24) + node * 64 + 0x30) * 64, B_0018B7D0);
}

void nico_player_pendulum_Leg(void *object)
{
    CollisionPoint hit;
    Vec4 start;
    int found;
    ObjCharacter *character = GetCharacterClass(*(void **)object);
    vu0_add3(&start, B_0018B7B0, (char *)object + 0x20);
    found = ClipCollisionFinderCallBack((char *)&hit, start.f, B_0018B7B0,
        (int *)(character->finder), character_ikcolattrfilter, 0);
    B_0018B804 = found;
    if (found != 0)
        B_0018B800 = calcColfitTurn(object, &hit.position.q, B_0018B7B0, B_0018B7F0, B_0018B7E0, 1);
}
