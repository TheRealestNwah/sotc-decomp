typedef int s128 __attribute__((mode(TI)));
typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec;
typedef struct { Vec v[4]; Vec pos; } Hit;

extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void PredictMotionGeometryPotentialWithScaleElem(float *, float *, void *, char *, float, float);
extern void GetStabYRotQuaternion(void *, void *);
extern void GetMotionIntFrame(void *, void *, int, int);
extern void GetCharacterClassBaseQ(void *, void *, void *);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void GetQuaternionByEulerYXZ(void *, float, float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern float getValueInterp(float, float, float, float);
extern float iosGetSinf(float);
extern int MotRootDyn_NOROOTDYNAMICS_POS_FREE;
extern Vec IdentityQuaternion;
extern Vec ZUnitVector;
extern struct { char pad0[0x190]; float dt; char pad194[0xA4]; char x238[1]; } gcGlobalVar;
extern int *ScriptCtrlDef_SCRStop;

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define V(p, o) ((Vec *)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))

inline static void quatMul3(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static float vlen(void *v)
{
  float r;
__asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(v) : "$2");
  return r;
}

inline static void normalize4(void *v)
{
__asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

inline static void quatToMatrix(float *out, float *quat)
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
                         : : "r"(out), "r"(quat));
}

inline static void quatToMatrixPinned(float *out, float *quat)
{
  register float *src __asm__("$2") = quat;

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
}

inline static void unitRow(float *out)
{
__asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out), "r"(out) : "memory");
}

inline static void scale3(void *d, void *a, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(s) : "memory");
}

inline static void vadd3(void *d, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

inline static void matVec(void *d, void *m, void *v)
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
                         : : "r"(d), "r"(m), "r"(v) : "memory");
}

inline static float dot4(Vec *a, Vec *b)
{
  float r;
__asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n" "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
  return r;
}

inline static void negate4(Vec *v)
{
  float m = -1.0f;
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(m) : "memory");
}

inline static void lerp4(Vec *out, Vec *a, Vec *b, float t)
{
__asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

inline static void blend4(Vec *out, Vec *b, Vec *a, float t)
{
  union 
  {
    float f;
    int i;
  } dsign;
  dsign.f = dot4(a, b);
  if (dsign.i < 0)
    negate4(b);
  lerp4(out, a, b, t);
  normalize4(out);
}

typedef union { float f; int i; } Sign;

/* Moves the bird for one frame: hovering follows the motion's own root, gliding falls and rolls. */
static void func_00103030(char *p)
{
    char *c = P(p, 0xCC);

    if (MotRootDyn_NOROOTDYNAMICS_POS_FREE == I(P(p, 0x14), 0x510)) {
    if (I(P(p, 0x1C), 0) == I(c, 0x1C0)) {
        Vec quat;
        float m[4][4] __attribute__((aligned(16)));
        Vec mv;
        Vec to;
        float ratio = 1.0f;

        to.q = Q(P(P(p, 0x18), 0x134));
        to.v.y -= F(c, 0x1D4) * 2.0f;
        {
            Hit hit;

            if (ClipCollisionDirect(&hit, P(P(p, 0x18), 0x134), &to, gcGlobalVar.x238) != 0) {
                Vec pot;
                Vec d;
                float h = F(P(P(p, 0x18), 0x134), 4) - (hit.pos.v.y + F(c, 0x1E4));

                PredictMotionGeometryPotentialWithScaleElem(d.f, pot.f, P(p, 8), P(P(p, 0x1C), 0), F(P(p, 0x1C), 0xC), -1.0f);
                ratio = __builtin_fabsf(h / pot.v.y);
            }
        }
        GetStabYRotQuaternion(&quat, P(P(p, 0x18), 0x13C));
        quatToMatrix(m[0], quat.f);
        unitRow(m[3]);
        mv.q = Q(P(p, 0x14) + 0x9E0);
        mv.v.y *= ratio;
        matVec(&mv, m, &mv);
        vadd3(P(P(p, 0x18), 0x134), P(P(p, 0x18), 0x134), &mv);
        {
            Vec baseQ;
            Vec ea;
            Vec eb;
            s128 buf[S(P(p, 0x18), 0x1B4)];

            GetMotionIntFrame(buf, P(P(p, 0x1C), 0) + 0x50, (int)F(P(p, 0x1C), 8), S(P(p, 0x18), 0x1B4));
            GetCharacterClassBaseQ(&baseQ, buf, P(p, 0x14));
            GetEulerYXZFromQuaternion(&ea, &quat);
            GetEulerYXZFromQuaternion(&eb, &baseQ);
            GetQuaternionByEulerYXZ(P(P(p, 0x18), 0x13C), eb.v.x, ea.v.y, 0.0f);
        }
    } else {
        Vec to;
        Hit hit;
        Vec out;
        Vec qa;
        Vec qb;
        Vec t;
        float m[4][4] __attribute__((aligned(16)));

        to.q = Q(P(P(p, 0x18), 0x134));
        to.v.y -= F(c, 0x1D4);
        if (ClipCollisionDirect(&hit, P(P(p, 0x18), 0x134), &to, gcGlobalVar.x238) != 0) {
            CharaCtrlSetScriptCtrlStatus(I(p, 8), ScriptCtrlDef_SCRStop[1]);
        } else {
            {
                float pitch = 0.0f;

                if (F(p, 0x184) < __builtin_fabsf(F(c, 0x1F0)))
                    pitch = F(c, 0x1F8);
                GetQuaternionByEulerYXZ(&qa, pitch, 0.0f, 0.0f);
            }
            {
                Vec *o = V(c, 0x240);

                qb.q = o->q;
                blend4(o, &qb, &qa, F(p, 0x150));
                normalize4(o);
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
                r = gcGlobalVar.dt;
                sign.f = dot4(from, &t);
                if (sign.i < 0)
                    negate4(&t);
                lerp4(o, from, to2, r);
                normalize4(o);
            }
            quatMul3(P(P(p, 0x18), 0x13C), p + 0xD0, &out);
            F(c, 0x230) = getValueInterp(F(c, 0x230), 0.0f, F(c, 0xA8), gcGlobalVar.dt);
            GetQuaternionByEulerYXZ(&qb, 0.0f, 0.0f, -F(c, 0x230));
            quatMul3(P(P(p, 0x18), 0x13C), P(P(p, 0x18), 0x13C), &qb);
            Q(c + 0x250) = Q(P(P(p, 0x18), 0x13C));
        }
        if (F(p, 0x184) >= 0.0f) {
            F(c, 0x224) += (-iosGetSinf(F(p, 0x184)) * F(c, 0x1F4) - F(p, 0x158)) * gcGlobalVar.dt;
            if (F(c, 0x224) < 0.0f)
                F(c, 0x224) = 0.0f;
            else if (F(c, 0x1FC) < F(c, 0x224))
                F(c, 0x224) = F(c, 0x1FC);
        }
        quatToMatrixPinned(m[0], (float *)(c + 0x250));
        unitRow(m[3]);
        scale3(&t, &ZUnitVector, F(c, 0x224) * gcGlobalVar.dt);
        matVec(&t, m, &t);
        vadd3(P(P(p, 0x18), 0x134), P(P(p, 0x18), 0x134), &t);
    }
    } else {
        F(c, 0x224) = vlen(P(p, 0x18) + 0x30);
    }
}
