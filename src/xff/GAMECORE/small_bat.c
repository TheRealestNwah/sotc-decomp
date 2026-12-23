#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Small bat AI Source group: AI_GetYRotQuaternionFromVector, the bat's state checks and steps (batIsFlockInStep to
   batSetLayout) and nico_SmallBatStart. */

#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/small_bat.h"
#ifdef TARGET_PC
#define SetQuaternionByCosineAxisRotateVWithNoRegularize(a0, a1, a2) \
    ((void (*)(int, int, float))SetQuaternionByCosineAxisRotateVWithNoRegularize)(a0, a2, a1)
#endif

static void batDelete();
static inline void normalizeXYZ(float *output, const float *input)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(output);
        EeReg o1 = EE_REG(input);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
#endif
}

void AI_GetYRotQuaternionFromVector(float *quaternion, Vec4 *vector)
{
    Vec4 dir;
    float cosine;

    dir.q = vector->q;
    dir.f[1] = 0.0f;
    vu0_normalize3(dir.f, dir.f);
    cosine = vu0_dot3(dir.f, ZUnitVector.f);
    if (dir.f[0] <= 0.0f)
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVector);
    else
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVectorInv);
}
static int batIsFlockInStep(SmallBat *c)
{
    int ok;
    int last;
    int *node;
    char *t;
    int v0;
    int a0;
    register int x REGPIN("$2");
    register int a1 REGPIN("$5");
    char *o;

    if (c->x02C != 0) {
        if (c->x1C4 < c->x1C0)
            return 0;
        ok = 1;
        last = 0;
        for (node = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); node != 0; node = isysGroupForNext(node, 0)) {
            last = *node;
            o = *(char **)(GetScriptCharacterClass(last) + 0x1200);
            if (o != 0 && *(int *)o == 4) {
                int id = *(int *)(o + 8);

                if (id == c->x008 && id != -1) {
                    int a3 = *(int *)(o + 0x500);

                    if (c->x540 != a3 && c->x560 != a3) {
                        int x = c->x1AC ^ *(int *)(o + 0x1AC);
                        int y = c->x500 ^ a3;
                    if (x != 0)
                        ok = 0;
                    if (y != 0)
                        ok = 0;
                    }
                }
            }
        }
        if (last != 0)
            isysGroupForExit(last, 0);
        return ok != 0;

    }
    a1 = 0;
    if (c->x028 != 0 && (t = c->x030) != 0) {
        if (c->x1A0 != 4 && c->x19C != 4) {
            a0 = c->x500;
            a1 = 1;
            if (*(int *)(t + 0x580) != a0) {
                a1 = 0;
                if (*(int *)(t + 0x500) != a0 && *(int *)(t + 0x540) != a0)
                    {
                        x = *(int *)(t + 0x560) ^ a0;
                        a1 = x != 0;
                    }
            }
        }
    }
    return a1 != 0;
}
static inline int near28(SmallBat *c)
{
    float r = *(float *)(c->x020 + 0x28);

    return vu0_distSq(&c->x040, &c->x4F0) <= r * r;
}

static int batIsFlockInStepNear(SmallBat *c)
{
    int ok;
    int last;
    int *node;
    register char *t REGPIN("$5");
    register int v0 REGPIN("$2");
    int a0;
    register int a1 REGPIN("$4");
    register int x REGPIN("$2");
    register int v1 REGPIN("$3");
    char *o;

    if (c->x02C != 0) {
        v1 = near28(c);
        v0 = 0;
        if (v1 != 0) {
            ok = 1;
            last = 0;
            for (node = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); node != 0; node = isysGroupForNext(node, 0)) {
                {
                    last = *node;
                    o = *(char **)(GetScriptCharacterClass(last) + 0x1200);
                    if (o != 0 && *(int *)o == 4) {
                        int id = *(int *)(o + 8);

                        if (id == c->x008 && id != -1) {
                            int a3 = *(int *)(o + 0x500);

                            if (c->x540 != a3 && c->x560 != a3) {
                                int x = c->x1AC ^ *(int *)(o + 0x1AC);
                                int y = c->x500 ^ a3;

                                if (x != 0)
                                    ok = 0;
                                if (y != 0)
                                    ok = 0;
                            }
                        }
                    }
                }
            }
            if (last != 0)
                isysGroupForExit(last, 0);
            return ok != 0;
        }
        return v0;
    }
    a1 = 0;
    if (c->x028 != 0 && (t = c->x030) != 0) {
        if (c->x1A0 != 4 && c->x19C != 4) {
            a0 = c->x500;
            a1 = 1;
            if (*(int *)(t + 0x580) != a0) {
                a1 = 0;
                if (*(int *)(t + 0x500) != a0 && *(int *)(t + 0x540) != a0) {
                    x = *(int *)(t + 0x560) ^ a0;
                    a1 = x != 0;
                }
            }
        }
    }
    return a1 != 0;
}
static inline int near30(SmallBat *c)
{
    float r = *(float *)(c->x020 + 0x30);

    return vu0_distSq(&c->x040, &c->x4F0) <= r * r;
}

/* The shared `ret0` label keeps gcc from folding both result tails into sltu/sltiu: the Original branches to separate li 1 / li 0 blocks. */
static int batIsFlockInStepFar(SmallBat *c)
{
    int ok;
    int last;
    int *node;
    register char *t REGPIN("$5");
    int a0;
    register int a1 REGPIN("$4");
    register int x REGPIN("$2");
    int nr;
    char *o;

    if (c->x02C != 0) {
        ok = 1;
        last = 0;
        for (node = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); node != 0; node = isysGroupForNext(node, 0)) {
            last = *node;
            o = *(char **)(GetScriptCharacterClass(last) + 0x1200);
            if (o != 0 && *(int *)o == 4) {
                int id = *(int *)(o + 8);

                if (id == c->x008 && id != -1) {
                    int a3 = *(int *)(o + 0x500);

                    if (c->x540 != a3 && c->x560 != a3) {
                        int xx = c->x1AC ^ *(int *)(o + 0x1AC);
                        int y = c->x500 ^ a3;

                        if (xx != 0)
                            ok = 0;
                        if (y != 0)
                            ok = 0;
                    }
                }
            }
        }
        if (last != 0)
            isysGroupForExit(last, 0);
        if (ok == 0)
            return 0;
        if (c->x270 == 0)
            goto ret0;
        if (near30(c) != 0)
            goto ret0;
        return 1;
    }
    a1 = 0;
    if (c->x028 != 0 && (t = c->x030) != 0) {
        if (c->x1A0 != 4 && c->x19C != 4) {
            a0 = c->x500;
            a1 = 1;
            if (*(int *)(t + 0x580) != a0) {
                a1 = 0;
                if (*(int *)(t + 0x500) != a0 && *(int *)(t + 0x540) != a0) {
                    x = *(int *)(t + 0x560) ^ a0;
                    a1 = x != 0;
                }
            }
        }
    }
    if (a1 != 0)
        return 1;
ret0:
    return 0;
}
static inline char *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static int batIsSheetMotion(BatStep *s)
{
    void *thread = isysGetThisSubThread();
    unsigned int *base = (unsigned int *)dldBase(*(unsigned int **)(GetScriptClass(thread) + 0x48));

    if (base != 0) {
        unsigned int *e = (unsigned int *)dldResolve(base);

        if (e != 0) {
            char *k = dldResolve(e);

            if (k == AI_GetCurMotionKind(thread))
                return 1;
        }
    }
    return 0;
}
static inline int stepCanStart(BatStep *s)
{
    int kind = s->kind;

    if (!(kind == 1 || kind == 2 || kind == 3 || kind == 7))
        return 1;
    return s->busy != 0;
}

static inline int getGroundPlane(Vec4 *out)
{
    char *ch = GetCharacterClass(isysGetThisSubThread());
    int ground = *(int *)(ch + 0xFF0);

    if (ground != 0)
        out->q = GetCollisionDBPlane(ch + 0xFF8)->q;
    return ground;
}

static inline int canBatStep(BatStep *s)
{
    float angle;
    int kind = s->kind;

    if (!(kind == 1 || kind == 2 || kind == 3 || kind == 7) || s->busy != 0)
        return 0;
    if (s->param->maxDist < s->dist)
        return 0;
    if (!getGroundPlane(&s->plane))
        return 0;
    angle = -(iosGetASinfExact(s->plane.f[1]) * 57.29578f - 90.0f);
    if (s->param->minAngle <= angle && angle <= s->param->maxAngle)
        return 1;
    return 0;
}

static void batSelectState(BatStep *s)
{
    isysGetThisSubThread();
    switch (s->state) {
    case 0:
        if (stepCanStart(s))
            s->next = 1;
        break;
    case 1:
        if (s->limit > s->time)
            s->next = 2;
        break;
    case 2:
        if (s->limit > s->time)
            s->next = 3;
        break;
    case 3:
        if (canBatStep(s))
            s->next = 4;
        break;
    case 4:
        if (s->limit >= s->time)
            s->next = 0;
        break;
    case 5:
        if (batIsSheetMotion(s))
            s->next = 6;
        break;
    }
}
static void batSelectAction(SmallBat *s)
{
    int th = (int)isysGetThisSubThread();
    int st;
    int m;

    s->x1B0 = 0;
    st = s->x1A0;
    switch (st) {
    case 0:
        if (s->x190 == 0xC) {
            s->x1B0 = 1;
            s->x19C = 0;
        }
        break;
    case 1:
        if (s->x190 == 0xD) {
            s->x19C = 1;
            s->x1B0 = 1;
        }
        break;
    case 2:
        if (s->x190 == 0xD) {
            s->x19C = st;
            s->x1B0 = 1;
        }
        break;
    case 3:
        if (s->x190 == 0xD) {
            s->x19C = st;
            s->x1B0 = 1;
        }
        break;
    }
    m = s->x1A4;
    if (m == 4 || m == 6) {
        s->x19C = m;
        s->x1B0 = 1;
    }
    if (s->x19C < 5) {
        if (AI_CheckDamage_Bow(0, th) || AI_CheckDamage_Sword(0, th) || AI_CheckDamage_SoundBow(0, th)
            || (s->x274 != 0 && AI_CheckDamage_Impact(0, th))) {
            s->x19C = 5;
            s->x1B0 = 1;
        }
    }
}
static void batTurnToDirection(SmallBat *o, float *v, float t)
{
    float ab[4] __attribute__((aligned(16)));
    float d;
    float b;
    int idx;

    d = vu0_dot3(v, o->x160);
    if (d >= 0.99f) {
        o->x260 = 0.0f;
    } else if (d <= -0.99f) {
        iosAbsVector(ab, o->x160);
        o->x260 = 3.1415927f;
        if (!(ab[0] > ab[1]) || !(ab[0] > ab[2])) {
            if (!(ab[1] > ab[2]))
                idx = 2;
            else
                idx = 1;
        } else
            idx = 0;
        switch (idx) {
        case 0: o->x250.q = YUnitVector.q; break;
        case 1: o->x250.q = ZUnitVector.q; break;
        case 2: o->x250.q = XUnitVector.q; break;
        }
    } else {
        o->x260 = iosGetACosfExact(d);
        vu0_cross((char *)&o->x250, v, o->x160);
    }
    vu0_unit3((char *)&o->x250);
    b = AI_GetAccelB(0.0f, 0.0f, o->x260, t);
    o->x268 = b;
    o->x264 = AI_GetAccelA(0.0f, 0.0f, t, b);
}
/* t2 is pinned to $s2 so case 2 gets the Original register assignment. The
   0x1F0 offset through new_var2 (from the permuter) fixes the copy's load base. */
inline static void randomTargetOld(SmallBat *o, Vec4 *t, char *base, char *layout, Vec4 *inv0)
{

    register Vec4 *inv REGPIN("$2");
  float r;
  float a;
  r = iosGetRandom() * (*(float **)&o->x020)[1];
  a = iosGetRandom() * 3.1415926f;
  a = a + a;
  t->f[0] = r * iosGetSinf(a);
  t->f[1] = r * iosGetCosf(a);
  t->f[2] = (*(float **)&o->x020)[2];
  if (*(float *)(base + 0x40) < t->f[2])
    t->f[2] = *(float *)(base + 0x40);
  t->f[3] = 1.0f;
  inv = inv0;
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(t);
    EeReg o1 = EE_REG(inv);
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
    vu0_store(EE_ADDR(o0, 0x0), 10);
}
#else
__asm__ __volatile__("lqc2 vf8, 0x0(%0)
vaddw.xyz vf12, vf0, vf0w
lqc2 vf11, 0x0(%1)
vmr32.w vf14, vf0
vmr32.w vf15, vf0
vmr32.w vf16, vf0
vopmula.xyz ACC, vf11, vf12
vmadd.xyz vf11, vf0, vf0
vmadd.xyz vf10, vf11, vf12
vmul.xyz vf13, vf11, vf10
vopmula.xyz ACC, vf11, vf10
vmaddw.xyz vf15, vf10, vf11w
vmsubw.xyz vf16, vf10, vf11w
vopmula.xyz ACC, vf13, vf12
vmadd.xyz vf17, vf13, vf12
vopmula.xyz ACC, vf15, vf12
vmadd.xyz vf15, vf0, vf0
vsub.xyz vf14, vf12, vf17
vmove.yz vf17, vf14
vmove.y vf14, vf16
vmove.y vf16, vf15
vmove.y vf15, vf17
vmove.z vf14, vf15
vmove.z vf15, vf16
vmove.z vf16, vf17
vmulax.xyzw ACC, vf14, vf8x
vmadday.xyzw ACC, vf15, vf8y
vmaddaz.xyzw ACC, vf16, vf8z
vmaddw.xyzw vf10, vf0, vf8w
sqc2 vf10, 0x0(%0)" : : "r"(t), "r"(inv) : "memory");
#endif
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(*(Vec4 **)(layout + 0x134));
    EeReg o1 = EE_REG(t);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_load(6, EE_ADDR(o1, 0x0));
    vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
    vu0_store(EE_ADDR(o1, 0x0), 5);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
lqc2 vf6, 0x0(%1)
vadd.xyz vf5, vf5, vf6
sqc2 vf5, 0x0(%1)" : : "r"(*(Vec4 **)(layout + 0x134)), "r"(t) : "memory");
#endif
}

static void batEnterAction(SmallBat *o, int unused)
{
  unsigned EE_LONG new_var2;
  Vec4 q;
  char *new_var;
  Vec4 inv;
  void *th;
  th = isysGetThisSubThread();
  if ((o->x198) == (o->x19C))
  {
    return;
  }
  *(int *)&o->x1BC = 0;
  *(int *)&o->x234 = 0;
  switch (o->x19C)
  {
    case 0:
      o->x1B8 = 3.0f;
      *((s128 *) (o->x220)) = ZeroVector.q;
      break;

    case 1:
    {
      char *b1 = o->x0A0;
      Vec4 *t1;
      char *l1;
      Vec4 *i1;
      o->x1B8 = AI_GetTimeOfCurrMotion(GetCharacterClass(th), 1.0f) * 0.9f;
      *((s128 *) (o->x220)) = ZeroVector.q;
      *((s128 *) (o->x200)) = *((s128 *) (o->x1F0));
      t1 = (Vec4 *) (o->x1F0);
      l1 = GetLayoutClass(isysGetThisSubThread());
      GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, o->xC0, &YUnitVector);
      i1 = &inv;
      vu0_quatConj(i1, &q);
      randomTargetOld(o, t1, b1, l1, i1);
      *(int *)&o->x1D0 = 0;
      break;
    }

    case 2:
    {
      register Vec4 *t2 REGPIN("$18");
      char *b2;
      char *l2;
      Vec4 *i2;
      o->x494 = 1;
      new_var2 = 0x1F0;
      o->x1B8 = 1.0f;
      new_var = (char *)o + new_var2;
      batTurnToDirection(o, &YUnitVector, 1.0f);
      *((s128 *) (o->x200)) = *((s128 *) (o->x1F0));
      t2 = (Vec4 *) new_var;
      b2 = o->x0A0;
      new_var = o;
      l2 = GetLayoutClass(isysGetThisSubThread());
      GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, new_var + 0xC0, &YUnitVector);
      i2 = &inv;
      vu0_quatConj(i2, &q);
      randomTargetOld(o, t2, b2, l2, i2);
      *(int *)&o->x1D0 = 0;
      break;
    }

    case 3:
      o->x1B8 = 5.0f;
      break;

    case 4:
      o->x1B8 = 1.0f;
      batTurnToDirection(o, o->x240, 1.0f);
      break;

    case 5:
      SCRSetCharaMotionPlaySpeedRatioDirect(th, 1.0f);
      SetCharacterObjCollisionProcFlag(th, 1);
      break;

    case 6:
      SetCharacterObjCollisionProcFlag(th, 0);
      break;

  }

}

static void batFlyStraight(SmallBat *ai)
{
    float q[4] __attribute__((aligned(16)));
    ObjLayout *layout;
    float v;

    if (ai->x1BC <= ai->x1B8) {
        layout = GetLayoutClass(isysGetThisSubThread());
        v = AI_GetVelocity2(ai->x264, ai->x268, 0, ai->x1BC);
        SetQuaternionByAxisRotateVWithNoRegularize(
            q, (int)(v * *(float *)((char *)&gcGlobalVar + 0x190) * 32768.0f / 3.1415926f), &ai->x250);
        vu0_quatMul(layout->worldQuat, q, layout->worldQuat);
    }
    AI_UpdateVelocity((float *)(ai->x220), ai->x210.f[0], *(float *)(ai->x020 + 0x10));
    AI_UpdateVelocity((float *)(ai->x224), ai->x210.f[1], *(float *)(ai->x020 + 0x10));
    AI_UpdateVelocity((float *)(ai->x228), ai->x210.f[2], *(float *)(ai->x020 + 0x10));
    *(int *)&ai->x234 = 0;
}
static void batFlyWithSpeed(SmallBat *ai, char *dir)
{
    float q[4] __attribute__((aligned(16)));
    ObjLayout *layout;
    float a;
    float v;
    float scale;

    AI_UpdateVelocity((float *)(ai->x220), ai->x210.f[0], *(float *)(ai->x020 + 0x10));
    AI_UpdateVelocity((float *)(ai->x224), ai->x210.f[1], *(float *)(ai->x020 + 0x10));
    AI_UpdateVelocity((float *)(ai->x228), ai->x210.f[2], *(float *)(ai->x020 + 0x10));
    scale = 32768.0f;
    a = iosGetACosfExact(*(float *)(dir + 0x50));
    v = AI_GetRotVelocity(ai->x234 * 90.0f * 3.1415926f / 180.0f,
                          a * (float)AI_GetSideSignalFromDirLev(ai->x180, dir + 0x30), 3.0f, 0.099999997f);
    v *= 180.0f;
    v /= 282.74333f;
    ai->x234 = v;
    v *= 90.0f;
    layout = GetLayoutClass(isysGetThisSubThread());
    v *= *(float *)((char *)&gcGlobalVar + 0x190);
    if (v < 0.0f ? v < -170.0f : 170.0f < v)
        v = v < 0.0f ? -170.0f : 170.0f;
    SetQuaternionByAxisRotateVWithNoRegularize(q, (int)(v * scale / 180.0f), &YUnitVector);
    vu0_quatMul(layout->worldQuat, q, layout->worldQuat);
}
static inline int canStartFirst(SmallBat *ai)
{
    if (ai->x500 < 0)
        return 0;
    if (ai->xE0 < *(float *)(ai->x020 + 0x48))
        return 1;
    return 0;
}

static inline int canStartKite(SmallBat *ai)
{
    if (ai->x02C) {
        if (ai->x500 != ai->x520)
            return 1;
    } else if (ai->x36C)
        return 1;
    return 0;
}

static void batCheckPathEvent(SmallBat *ai)
{
    int event;
    int ok;

    isysGetThisSubThread();
    if (ai->x1AC != 8)
        return;
    event = ai->x504;
    switch (event) {
    case 0:
        ok = canStartFirst(ai);
        if (ok) {
            ai->x1AC = event;
            Kite_StartEventCheck(ai->x590, ai->x500);
        }
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        ok = canStartKite(ai);
        if (ok) {
            ai->x1AC = event;
            Kite_StartEventCheck(ai->x590, ai->x500);
        }
        break;
    case 7:
        break;
    case 8:
        ai->x1AC = ai->x524;
        break;
    }
}
static inline void startEvent(SmallBat *ai)
{
    Kite_StartEventCheck(ai->x590, ai->x500);
}

static void batSelectPathState(SmallBat *ai)
{
    switch (ai->x1A8) {
    case 0:
        ai->x1AC = 8;
        Kite_EndEventCheck(ai->x590);
        break;
    case 1:
        if (batIsFlockInStep(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 2:
        if (batIsFlockInStepNear(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 3:
        if (batIsFlockInStepFar(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 4:
        if (batIsFlockInStep(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 5:
        if (batIsFlockInStepNear(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 6:
        if (batIsFlockInStepFar(ai)) {
            ai->x1AC = 8;
            Kite_EndEventCheck(ai->x590);
        }
        break;
    case 7: {
        int ok = ai->x190 == 0xC;
        if (ok) {
            ai->x1AC = ai->x504;
            startEvent(ai);
        }
        break;
    }
    }
}
/* The 0x270/0x1C0 stores go through a union so gcc keeps them in the
   Original's order around the ZeroVector copy (strict aliasing would
   reorder them otherwise); All1Vector is pinned to $v0. */
static void batEnterPathState(char *c)
{
    char *p;
    float f20;
    float r;
    int mode;
    int prev = *(int *)(c + 0x1A8);

    mode = *(int *)(c + 0x1AC);
    if (prev == mode)
        return;
    *(int *)(c + 0x490) = 1;
    *(int *)(c + 0x1C4) = 0;
    *(int *)(c + 0x1CC) = 0;
    switch (mode) {
    case 0:
        break;
    case 1:
        r = iosGetRandom();
        p = *(char **)(c + 0x20);
        ((union { int i; s128 q; float f; } *)(c + 0x1C0))->f = *(float *)(p + 0x38) + *(float *)(p + 0x3C) * r;
        {
        s128 z = *(s128 *)&ZeroVector;
        ((union { int i; s128 q; float f; } *)(c + 0x270))->i = 0;
        *(s128 *)(c + 0x4D0) = z;
        }
        ASM_BARRIER_VOLATILE("" : : : "memory");
        *(int *)(c + 0x26C) = 0;
        break;
    case 2:
    case 3:
    case 7:
        {
        s128 z = *(s128 *)&ZeroVector;
        ((union { int i; s128 q; float f; } *)(c + 0x270))->i = 0;
        *(s128 *)(c + 0x4D0) = z;
        }
        ASM_BARRIER_VOLATILE("" : : : "memory");
        *(int *)(c + 0x26C) = 0;
        break;
    case 4:
    case 5:
        *(int *)(c + 0x1C8) = 0;
        r = iosGetRandom();
        p = *(char **)(c + 0x20);
        *(float *)(c + 0x1C0) = *(float *)(p + 0x18) + *(float *)(p + 0x1C) * r;
        break;
    case 6:
        *(int *)(c + 0x270) = 0;
        *(int *)(c + 0x1C0) = 0;
        ASM_BARRIER_VOLATILE("" : : : "memory");
        *(int *)(c + 0x26C) = 0;
        break;
    case 8:
        *(int *)(c + 0x1C0) = 0;
        if (*(int *)(c + 0x2C) != 0 || *(int *)(c + 0x34) == 2) {
            *(s128 *)(c + 0x4D0) = *(s128 *)&ZeroVector;
            break;
        }
        f20 = *(float *)(*(char **)(c + 0x20) + 0x14);
        c += 0x4D0;
        *(float *)(c + 0) = iosGetRandom();
        *(float *)(c + 4) = iosGetRandom();
        *(float *)(c + 8) = iosGetRandom();
        *(float *)(c + 12) = iosGetRandom();
        {
            float two = 2.0f;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(c);
                EeReg o1 = EE_REG((float)(two));
                EeReg r2 = {{0}};
                r2 = o1;
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_qmtc2(6, r2);
                vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o0, 0x0), 5);
            }
#else
            __asm__ __volatile__("mfc1 $2, %1\n"
                                 "lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni $2, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(c), "f"(two) : "$2", "memory");
#endif
        }
        {
        register char *one REGPIN("$2") = (char *)All1Vector;
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(c);
            EeReg o1 = EE_REG(one);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_load(6, EE_ADDR(o1, 0x0));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store(EE_ADDR(o0, 0x0), 5);
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf6, 0x0(%1)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c), "r"(one) : "memory");
#endif
        }
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(c);
            EeReg o1 = EE_REG((float)(f20));
            EeReg r2 = {{0}};
            r2 = o1;
            vu0_load(5, EE_ADDR(o0, 0x0));
            vu0_qmtc2(6, r2);
            vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
            vu0_store(EE_ADDR(o0, 0x0), 5);
        }
#else
        __asm__ __volatile__("mfc1 $2, %1\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c), "f"(f20) : "$2", "memory");
#endif
        break;
    default:
        break;
    }
}
/* Copies the passage work for this frame, refreshes the target passages and, in states 4 to 6, picks a new random wander direction when its timer runs out. */

static inline void vecScaleW(float *dst, float *v, float s)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(dst);
        EeReg o1 = EE_REG(v);
        EeReg o2 = EE_REG((float)(s));
        EeReg r2 = {{0}};
        r2 = o2;
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, r2);
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "f"(s) : "$2", "memory");
#endif
}

static inline void vecSubXYZ(float *out, float *a, float *b)
{
    register float *bb REGPIN("$2") = b;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(bb);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(bb) : "memory");
#endif
}

static void batUpdatePath(SmallBat *w)
{
    void *th = isysGetThisSubThread();
    Pass *a, *b;

    w->x350.q = w->x4D0.q;
    if (w->x02C != 0 || w->x034 == 2) {
        Kite_GetPassageWork(th, *(int *)&w->x278, w->x280, w->x280, 1);
    } else {
        char *t = w->x030;
        int id = *(int *)(t + 0x278);
        *(Pass *)(w->x310) = *(Pass *)(t + 0x4F0);
        *(Pass *)(w->x330) = *(Pass *)(t + 0x530);
        Kite_GetPassageWork(th, id, t + 0x280, w->x280, w->x494 == 0);
    }
    a = (Pass *)(w->x2B0);
    b = (Pass *)(w->x290);
    if (a->i[4] != -1)
        *(Pass *)(w->x550) = *a;
    if (b->i[4] != -1) {
        w->x490 = 1;
        *(Pass *)(w->x510) = *b;
        batCheckPathEvent(w);
        batSelectPathState(w);
        batEnterPathState(w);
    switch (w->x1AC) {
    case 4:
    case 5:
    case 6:
        if (w->x1CC >= w->x1C8) {
            float *v = w->x4D0.f;
            float len;
            w->x1C8 = *(float *)(w->x020 + 0x24) * iosGetRandom();
            len = *(float *)(w->x020 + 0x20);
            v[0] = iosGetRandom();
            v[1] = iosGetRandom();
            v[2] = iosGetRandom();
            v[3] = iosGetRandom();
            vecScaleW(v, v, 2.0f);
            vecSubXYZ(v, v, All1Vector);
            normalizeXYZ(v, v);
            vecScaleW(v, v, len);
            w->x1CC = 0.0f;
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
        break;
    }
    if (w->x1AC == 8) {
        if (w->x500 != w->x520)
            *(Pass *)(w->x570) = *(Pass *)&w->x4F0;
        *(Pass *)&w->x4F0 = *(Pass *)(w->x510);
        *(Pass *)(w->x530) = *(Pass *)(w->x550);
    }
    if (w->x500 == w->x520 && w->x540 != w->x560)
        *(Pass *)(w->x530) = *(Pass *)(w->x550);
    } else {
        w->x490 = 0;
        w->x504 = 0;
    }
}
static void batInitPath(BatObj *o)
{
    void *kite = o->kite;
    void *th = isysGetThisSubThread();

    if (o->route >= 0) {
        if (o->path == 0) {
            o->path = iosMallocAlign(rootPtn, 0x3C60, 0x10);
        }
        createUserPathWork(th, o->path, 2, o->pos->x, o->pos->z);
        setStabilizeYPathWork(o->path, 1);
        setUserPathMode(o->path, 1);
    }
    Kite_InitKitePathWork(kite, th, o->pos->x, o->pos->z);
    Kite_SetAnimalID_KitePathWork(kite, 4);
}

static void batBindCharacter(SmallBat *w)
{
    int self = (int)isysGetThisSubThread();
    register int had REGPIN("$20");
    int found;
    char *k;
    char *s;
    char *c;

    had = w->x02C;
    found = (int)isysGetThisSubThread();

    if (w->x008 != -1) {
        int cur = 0;
        int *it;
        for (it = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); it != 0; it = isysGroupForNext(it, 0)) {
            cur = *it;
            k = *(char **)((char *)(GetScriptCharacterClass(cur)) + 0x1200);
            if (k != 0 && *(int *)((char *)k + 0) == 4 && *(int *)((char *)k + 8) == w->x008 && *(int *)((char *)k + 4) == w->x004 && *(int *)((char *)k + 0x34) != 2
                && *(int *)((char *)k + 0x19C) < 5) {
                found = cur;
                break;
            }
        }
        if (cur != 0)
            isysGroupForExit(cur, 0);
    }
    w->x028 = found;
    c = *(char **)((char *)(GetScriptCharacterClass(found)) + 0x1200);
    w->x030 = c;
    if (w->x19C < 5) {
        if (w->x028 == self || w->x028 == 0 || c == 0) {
            w->x034 = 0;
            w->x02C = 1;
            w->x494 = 1;
            if (!had)
                batInitPath(w);
            goto tail;
        }
    }
    w->x02C = 0;
    w->x034 = 1;
    if (had && w->x284 >= 0 && w->x278 != 0) {
        iosFree(w->x278);
        w->x278 = 0;
    }
tail:
    if (w->x494 == 0 && (s = w->x030) != 0) {
        *(Pass *)(w->x570) = *(Pass *)((char *)s + 0x570);
        *(Pass *)&w->x4F0 = *(Pass *)((char *)s + 0x4F0);
        *(Pass *)(w->x530) = *(Pass *)((char *)s + 0x530);
        *(Pass *)(w->x510) = *(Pass *)((char *)s + 0x510);
        *(Pass *)(w->x550) = *(Pass *)((char *)s + 0x550);
        w->x1AC = *(int *)((char *)s + 0x1AC);
        Kite_SucceedKitePathWork(w->x280, s + 0x280);
    }
}
static inline int near2C(SmallBat *c)
{
    float r = *(float *)(c->x020 + 0x2C);

    if (vu0_distSq(&c->x040, &c->x4F0) <= r * r)
        return 1;
    return 0;
}

/* In case 3 the copy is pinned to v1 and the empty asm keeps both flag stores
 * ahead of the sq, which fills the branch delay slot as in the Original. */
static void batGetPathTarget(SmallBat *c, char *out0)
{
    register char *out REGPIN("$7") = out0;
    float r;
    float off;

    switch (c->x1AC) {
    case 1:
    case 2:
        *(s128 *)out = c->x4F0.q;
        return;
    case 3:
        if (near2C(c)) {
            { register s128 t REGPIN("$3") = c->x040.q;
            c->x270 = 1;
            c->x26C = 1;
            ASM_BARRIER_VOLATILE("");
            *(s128 *)out = t; }
            off = 0.5f;
            goto add;
        }
        c->x26C = 0;
        *(s128 *)out = c->x4F0.q;
        return;
    case 4:
    case 5:
        break;
    case 6:
        if (near2C(c)) {
            c->x270 = 1;
            *(s128 *)out = c->x040.q;
            ASM_BARRIER_VOLATILE("" : : : "memory");
            off = 1.0f;
        add:
            *(float *)(out + 4) = *(float *)(out + 4) + off;
            return;
        }
        break;
    }
    *(s128 *)out = c->x4A0.q;
}
/* Small bat AI step: picks the control mode, updates the bat's axes, and every time the old target is reached (or the character asks for it) picks a new random target around the player layout. */
inline static void randomTarget(SmallBat *o, Vec4 *t, char *base, char *layout, Vec4 *inv0, Vec4 *ta)
{

    register Vec4 *inv REGPIN("$2");
  float r;
  float a;
  r = iosGetRandom() * (*(float **)&o->x020)[1];
  a = iosGetRandom() * 3.1415926f;
  a = a + a;
  t->f[0] = r * iosGetSinf(a);
  t->f[1] = r * iosGetCosf(a);
  t->f[2] = (*(float **)&o->x020)[2];
  if (*(float *)(base + 0x40) < t->f[2])
    t->f[2] = *(float *)(base + 0x40);
  t->f[3] = 1.0f;
  inv = inv0;
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(ta);
    EeReg o1 = EE_REG(inv);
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
    vu0_store(EE_ADDR(o0, 0x0), 10);
}
#else
__asm__ __volatile__("lqc2 vf8, 0x0(%0)
vaddw.xyz vf12, vf0, vf0w
lqc2 vf11, 0x0(%1)
vmr32.w vf14, vf0
vmr32.w vf15, vf0
vmr32.w vf16, vf0
vopmula.xyz ACC, vf11, vf12
vmadd.xyz vf11, vf0, vf0
vmadd.xyz vf10, vf11, vf12
vmul.xyz vf13, vf11, vf10
vopmula.xyz ACC, vf11, vf10
vmaddw.xyz vf15, vf10, vf11w
vmsubw.xyz vf16, vf10, vf11w
vopmula.xyz ACC, vf13, vf12
vmadd.xyz vf17, vf13, vf12
vopmula.xyz ACC, vf15, vf12
vmadd.xyz vf15, vf0, vf0
vsub.xyz vf14, vf12, vf17
vmove.yz vf17, vf14
vmove.y vf14, vf16
vmove.y vf16, vf15
vmove.y vf15, vf17
vmove.z vf14, vf15
vmove.z vf15, vf16
vmove.z vf16, vf17
vmulax.xyzw ACC, vf14, vf8x
vmadday.xyzw ACC, vf15, vf8y
vmaddaz.xyzw ACC, vf16, vf8z
vmaddw.xyzw vf10, vf0, vf8w
sqc2 vf10, 0x0(%0)" : : "r"(ta), "r"(inv) : "memory");
#endif
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(*(Vec4 **)(layout + 0x134));
    EeReg o1 = EE_REG(ta);
    vu0_load(5, EE_ADDR(o0, 0x0));
    vu0_load(6, EE_ADDR(o1, 0x0));
    vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
    vu0_store(EE_ADDR(o1, 0x0), 5);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
lqc2 vf6, 0x0(%1)
vadd.xyz vf5, vf5, vf6
sqc2 vf5, 0x0(%1)" : : "r"(*(Vec4 **)(layout + 0x134)), "r"(ta) : "memory");
#endif
}

inline static void quatRotateVector(Vec4 *out, Vec4 *quat0, Vec4 *vec0)
{

    register Vec4 *quat REGPIN("$3") = quat0;
    register Vec4 *vec REGPIN("$2") = vec0;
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

inline static void newTarget(SmallBat *o, char *b)
{
  Vec4 q;
  Vec4 inv;
  char *l;
  Vec4 *t;
  Vec4 *ta;
  *((s128 *) (o->x200)) = *((s128 *) (o->x1F0));
  t = (Vec4 *) (o->x1F0);
  ta = t;
  ASM_BARRIER("" : "+r"(ta));
  l = GetLayoutClass(isysGetThisSubThread());
  GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, o->xC0, &YUnitVector);
  vu0_quatConj(&inv, &q);
  randomTarget(o, t, b, l, &inv, ta);
  *(int *)&o->x1D0 = 0;
  o->x230 = 1;
}
static void batSense(SmallBat *o)
{
  Vec4 sp;
  void *th;
  char *myl;
  char *selfl;
  char *cc;
  int ctl;
  int mode;
  char *b;
  th = isysGetThisSubThread();
  myl = GetLayoutClass(*(void **)&o->x24);
  selfl = GetLayoutClass(th);
  cc = GetCharacterClass(th);
  ctl = *((int *) (((char *) GetCharacterClass(isysGetThisSubThread())) + 0x750));
  if (ctl == ControlMode_BAT_DEFAULT)
  {
    mode = 0xC;
  }
  else
    if (ctl == ControlMode_BAT_FLY)
  {
    mode = 0xD;
  }
  else
    if (ctl == ControlMode_BAT_DEATH)
  {
    mode = 0xE;
  }
  else
  {
    mode = 0xC;
  }
  o->x190 = mode;
  quatRotateVector((Vec4 *) (o->x170), *(Vec4 **)(selfl + 0x13C), &ZUnitVector);
  quatRotateVector((Vec4 *) (o->x160), *(Vec4 **)(selfl + 0x13C), &YUnitVector);
  ((Vec4 *) (o->x180))->q = ((Vec4 *) (o->x170))->q;
  ((Vec4 *) (o->x180))->f[1] = 0.0f;
  vu0_normalize3((float *) (o->x180), (float *) (o->x180));
  vu0_quatConj((Vec4 *) (o->x1E0), *(Vec4 **)(selfl + 0x13C));
  batUpdatePath(o);
  vu0_add3((Vec4 *) ((char *)&o->x4A0), (Vec4 *) ((char *)&o->x4F0), (Vec4 *) ((char *)&o->x4D0));
  vu0_add3((Vec4 *) (o->x4B0), (Vec4 *) (o->x570), (Vec4 *) ((char *)&o->x4D0));
  vu0_add3((Vec4 *) (o->x4C0), (Vec4 *) (o->x530), (Vec4 *) ((char *)&o->x4D0));
  batGetPathTarget(o, &sp);
  b = o->x0A0;
  AI_GetSmallAnimalAIParam(b, &sp, *(void **)(selfl + 0x134), o->x1E0, o->x170, o->x180);
  if (((o->x230) == 0) || (*(int *)(cc + 0xFF0) != 0))
    newTarget(o, b);
  if ((*((float *) (o->x140))) <= 0.09999999404f)
  {
    o->x230 = 0;
  }
  else
    if ((*(float **)&o->x020)[3] < (o->x1D0))
  {
    o->x230 = 0;
  }
  else
  {
    o->x230 = 1;
  }
  AI_GetSmallAnimalAIParam(&o->x040, *(void **)(myl + 0x134), *(void **)(selfl + 0x134), o->x1E0, o->x170, o->x180);
  AI_GetSmallAnimalAIParam(o->x100, o->x1F0, *(void **)(selfl + 0x134), o->x1E0, o->x170, o->x180);
  vu0_scale3((Vec4 *) ((char *)&o->x210), (Vec4 *) (o->x120), (*(float **)&o->x020)[0]);
}
#define DT (gcGlobalVar.dt)

static void batMain(SmallBat *o0)
{
    register SmallBat *o REGPIN("$17") = o0;
    Vec4 q;
    Vec4 a;
    Vec4 b;
    void *th;
    void *t;
    ObjLayout *l;
    char *c;
    int f;
    int v;
    int m;
    float s;
    char *pa0;
    char *p590;
    char *p224;
    char *p228;

    th = isysGetThisSubThread();
    p590 = o->x590;
    p224 = o->x224;
    p228 = o->x228;
    pa0 = o->x0A0;
    for (;;) {
        while (1.0f <= gcGlobalVar.dt)
            scrRunM(1);
        if ((((ObjLayout *)GetLayoutClass(th))->worldPos)[1] < -1000.0f) {
            SetLayoutObjAccessSwitch(th, 0);
            for (;;)
                scrRunM(1);
        }
        t = isysGetThisSubThread();
        CharaCtrlResetAllScriptCtrlStatus(t);
        SCRCharaTurnDirectInput(t, 0.0f);
        Kite_ResetEventFrameCheck(p590);
        {
        int f1 = 0;
        if (o->x02C != 0 && (o->x1AC == 8 || o->x500 == o->x520))
            f1 = 1;
        if (f1)
            AI_UpdateLeaderPathWork(*(int *)&o->x278, o->x280);
        else if (o->x278 != 0)
            setDataHeaderFromAreaIdx(*(int *)&o->x278);
        }
        {
        int f2 = 0;
        if (o->x02C == 0 && (o->x1AC == 8 || o->x500 == o->x520))
            f2 = 1;
        if (f2)
            AI_UpdateChildPathWork(o->x280);
        }
        batBindCharacter(o);
        batSense(o);
        batSelectState((BatStep *)o);
        batSelectAction(o);
        batEnterAction(o, 0);
        {
            void *t2 = isysGetThisSubThread();
            int k;
            v = o->x19C;
            if (v == 4)
                f = 1;
            else if (v == 5)
                f = 1;
            else {
                k = o->x1AC;
                if ((unsigned)(k - 1) < 3)
                    f = v != 0;
                else if (k == 6)
                    f = o->x26C != 0;
                else
                    f = 0;
            }
            SetCharacterObjCollisionProcFlag(t2, f);
        }
        switch (o->x19C) {
        case 0:
            if (o->x1A4 == 1)
                o->x1B4 = 9;
            break;
        case 1:
            AI_UpdateVelocity((float *)(o->x220), o->x210.f[0], *(float *)(o->x020 + 0x10));
            AI_UpdateVelocity((float *)(p224), o->x210.f[1], *(float *)(o->x020 + 0x10));
            AI_UpdateVelocity((float *)(p228), o->x210.f[2], *(float *)(o->x020 + 0x10));
            if (o->x1A4 == 2)
                o->x1B4 = 9;
            break;
        case 2:
            batFlyStraight(o);
            if (o->x1A4 == 3)
                o->x1B4 = 9;
            break;
        case 3:
            batFlyWithSpeed(o, pa0);
            if (o->x1A4 == 4)
                o->x1B4 = 9;
            break;
        case 4:
            if (o->x1BC <= o->x1B8) {
                l = GetLayoutClass(isysGetThisSubThread());
                s = AI_GetVelocity2(o->x264, o->x268, 0.0f, o->x1BC);
                SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(s * DT * 32768.0f / 3.1415926f), &o->x250);
                vu0_quatMul((Vec4 *)l->worldQuat, &q, (Vec4 *)l->worldQuat);
            }
            *(int *)&o->x234 = 0;
            ((Vec4 *)(o->x220))->q = ZeroVector.q;
            if (o->x1A4 == 0)
                o->x1B4 = 10;
            break;
        case 5:
            o->x1B4 = 11;
            break;
        case 6:
            o->x1B4 = 7;
            break;
        }
        switch (o->x1B4) {
        case 8:
            break;
        case 9:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRFly + 4));
            break;
        case 10:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRStop + 4));
            break;
        case 11:
            CharaCtrlSetScriptCtrlStatus(th, *(int *)(ScriptCtrlDef_SCRDeath + 4));
            break;
        }
        if (o->x19C < 5) {
            l = GetLayoutClass(th);
            {
            Vec4 *cv = (Vec4 *)(GetCharacterClass(th) + 0x9E0);
            vu0_scale4(&a, (Vec4 *)(o->x220), DT);
            quatRotateVector(&b, (Vec4 *)l->worldQuat, cv);
            }
            vu0_add3(&a, &a, &b);
            vu0_add3((Vec4 *)l->worldPos, (Vec4 *)l->worldPos, &a);
        }
        t = isysGetThisSubThread();
        c = GetCharacterClass(t);
        AI_OptFloatFrameSample(t, o->x14);
        if (o->x19C == 5) {
            SetCharacterObjCollisionProcFlag(t, 1);
            c[0x53B] = 0;
        } else {
            SetCharacterObjCollisionProcFlag(t, 0);
            c[0x53B] = 1;
        }
        o->x198 = o->x19C;
        o->x1A0 = o->x1A4;
        o->x194 = o->x190;
        o->x1A8 = o->x1AC;
        o->x1BC += DT;
        o->x1C4 += DT;
        o->x1CC += DT;
        o->x1D0 += DT;
        isysGetThisSubThread();
        scrRunM(1);
    }
}
#undef DT
static void batSetLayout(SmallBat *o)
{
    void *t = isysGetThisSubThread();
    SObjNode *n = getSObjNode(t);

    if (n != 0) {
        if (SH_SmallAnimalTypeDEFAULT.types != 0) {
            o->x274 = SH_SmallAnimalTypeDEFAULT.types[n->type].layout;
        }
        Kite_SetAnimalLayout(o->x380, n->pos, n->f30, n->f40, *(float *)(o->x020 + 0x14));
        ((IS *)&o->x008)->i = n->s52;
        o->x004 = n->s50;
    } else {
        ObjLayout *l = GetLayoutClass(t);

        Kite_SetAnimalLayout(o->x380, (void *)l->worldPos, 10.0f, 3.0f, *(float *)(o->x020 + 0x14));
        o->x008 = 0;
        o->x004 = -1;
    }
}
void nico_SmallBatStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x5D3);
    char *c;
    SmallBat *w;
    s128 v;

    *(int *)(GetScriptCharacterClass((int)th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass((int)th);
    w = _SCRMallocAlign(part, 0x5A0, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    w->x020 = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((w->x24 = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 4);
    AI_InitAnimalOptimize(w->x14);
    w->x034 = 1;
    w->x198 = -1;
    w->x1A8 = -1;
    w->x1B4 = 7;
    w->x1AC = 8;
    w->x19C = 0;
    w->x1A0 = 0;
    w->x1A4 = 0;
    w->x028 = 0;
    *(int *)&w->x030 = 0;
    w->x02C = 0;
    *(int *)&w->x234 = 0;
    *(int *)&w->x1B8 = 0;
    *(int *)&w->x1BC = 0;
    *(int *)&w->x1C0 = 0;
    *(int *)&w->x1C4 = 0;
    *(int *)&w->x1C8 = 0;
    *(int *)&w->x1CC = 0;
    *(int *)&w->x1D0 = 0;
    ((Vec4 *)(w->x170))->q = ZUnitVector.q;
    (&w->x210)->q = ZeroVector.q;
    ((Vec4 *)(w->x220))->q = ZeroVector.q;
    ((Vec4 *)(w->x1F0))->q = ZeroVector.q;
    ((Vec4 *)(w->x200))->q = ZeroVector.q;
    w->x230 = 0;
    Kite_InitKitePathPoint(&w->x4F0);
    Kite_InitKitePathPoint(w->x530);
    Kite_InitKitePathPoint(w->x570);
    Kite_InitKitePathPoint(w->x510);
    Kite_InitKitePathPoint(w->x550);
    Kite_InitEventCheck(w->x590);
    w->x490 = 0;
    w->x494 = 0;
    vu0_clear((char *)&w->x4D0);
    v = *(s128 *)((ObjLayout *)GetLayoutClass(th))->worldPos;
    ((Vec4 *)(w->x4E0))->q = v;
    (&w->x4A0)->q = v;
    ((Vec4 *)(w->x4C0))->q = v;
    ((Vec4 *)(w->x4B0))->q = v;
    (&w->x4F0)->q = v;
    ((Vec4 *)(w->x570))->q = ((Vec4 *)(w->x4E0))->q;
    w->x274 = 1;
    w->x490 = 0;
    w->x494 = 0;
    w->x26C = 0;
    w->x270 = 0;
    (&w->x250)->q = XUnitVector.q;
    ((Vec4 *)(w->x160))->q = YUnitVector.q;
    *(int *)&w->x260 = 0;
    *(int *)&w->x278 = 0;
    Kite_InitKitePathWork(w->x280, th, *(float *)(w->x020 + 0x48), *(float *)(w->x020 + 0x4C));
    Kite_SetAnimalID_KitePathWork(w->x280, 4);
    batSetLayout(w);
    SetScriptObjDeleteCallBackFunc(isysGetThisSubThread(), batDelete, w);
    isysJumpSubThread((void (*)(void))batMain, w);
}

static void batDelete(void *unused, SmallBat *work)
{
    if (work && work->x278)
        iosFree(work->x278);
}
