/* Small bat AI Source group: AI_GetYRotQuaternionFromVector, the bat's state checks and steps (func_0009BC48 to func_0009E6C0) and nico_SmallBatStart. */

#include "gamecore/small_bat.h"

static void func_0009EA40();
static inline void normalizeXYZ(float *output, const float *input)
{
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
}

static inline float dotXYZ(const float *a, const float *b)
{
    float dot;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

void AI_GetYRotQuaternionFromVector(float *quaternion, Vec4 *vector)
{
    Vec4 dir;
    float cosine;

    dir.q = vector->q;
    dir.f[1] = 0.0f;
    normalizeXYZ(dir.f, dir.f);
    cosine = dotXYZ(dir.f, ZUnitVector.f);
    if (dir.f[0] <= 0.0f)
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVector);
    else
        SetQuaternionByCosineAxisRotateVWithNoRegularize(quaternion, cosine, &YUnitVectorInv);
}
static int func_0009BC48(char *c)
{
    int ok;
    int last;
    int *node;
    char *t;
    int v0;
    int a0;
    register int x __asm__("$2");
    register int a1 __asm__("$5");
    char *o;

    if (*(int *)(c + 0x2C) != 0) {
        if (*(float *)(c + 0x1C4) < *(float *)(c + 0x1C0))
            return 0;
        ok = 1;
        last = 0;
        for (node = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); node != 0; node = isysGroupForNext(node, 0)) {
            last = *node;
            o = *(char **)(GetScriptCharacterClass(last) + 0x1200);
            if (o != 0 && *(int *)o == 4) {
                int id = *(int *)(o + 8);

                if (id == *(int *)(c + 8) && id != -1) {
                    int a3 = *(int *)(o + 0x500);

                    if (*(int *)(c + 0x540) != a3 && *(int *)(c + 0x560) != a3) {
                        int x = *(int *)(c + 0x1AC) ^ *(int *)(o + 0x1AC);
                        int y = *(int *)(c + 0x500) ^ a3;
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
    if (*(int *)(c + 0x28) != 0 && (t = *(char **)(c + 0x30)) != 0) {
        if (*(int *)(c + 0x1A0) != 4 && *(int *)(c + 0x19C) != 4) {
            a0 = *(int *)(c + 0x500);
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
static inline float distSq(char *a, char *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline int near28(char *c)
{
    float r = *(float *)(*(char **)(c + 0x20) + 0x28);

    return distSq(c + 0x40, c + 0x4F0) <= r * r;
}

static int func_0009BDC8(char *c)
{
    int ok;
    int last;
    int *node;
    register char *t __asm__("$5");
    register int v0 __asm__("$2");
    int a0;
    register int a1 __asm__("$4");
    register int x __asm__("$2");
    register int v1 __asm__("$3");
    char *o;

    if (*(int *)(c + 0x2C) != 0) {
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

                        if (id == *(int *)(c + 8) && id != -1) {
                            int a3 = *(int *)(o + 0x500);

                            if (*(int *)(c + 0x540) != a3 && *(int *)(c + 0x560) != a3) {
                                int x = *(int *)(c + 0x1AC) ^ *(int *)(o + 0x1AC);
                                int y = *(int *)(c + 0x500) ^ a3;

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
    if (*(int *)(c + 0x28) != 0 && (t = *(char **)(c + 0x30)) != 0) {
        if (*(int *)(c + 0x1A0) != 4 && *(int *)(c + 0x19C) != 4) {
            a0 = *(int *)(c + 0x500);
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
static inline int near30(char *c)
{
    float r = *(float *)(*(char **)(c + 0x20) + 0x30);

    return distSq(c + 0x40, c + 0x4F0) <= r * r;
}

/* The shared `ret0` label keeps gcc from folding both result tails into sltu/sltiu: the Original branches to separate li 1 / li 0 blocks. */
static int func_0009BFA0(char *c)
{
    int ok;
    int last;
    int *node;
    register char *t __asm__("$5");
    int a0;
    register int a1 __asm__("$4");
    register int x __asm__("$2");
    int nr;
    char *o;

    if (*(int *)(c + 0x2C) != 0) {
        ok = 1;
        last = 0;
        for (node = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); node != 0; node = isysGroupForNext(node, 0)) {
            last = *node;
            o = *(char **)(GetScriptCharacterClass(last) + 0x1200);
            if (o != 0 && *(int *)o == 4) {
                int id = *(int *)(o + 8);

                if (id == *(int *)(c + 8) && id != -1) {
                    int a3 = *(int *)(o + 0x500);

                    if (*(int *)(c + 0x540) != a3 && *(int *)(c + 0x560) != a3) {
                        int xx = *(int *)(c + 0x1AC) ^ *(int *)(o + 0x1AC);
                        int y = *(int *)(c + 0x500) ^ a3;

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
        if (*(int *)(c + 0x270) == 0)
            goto ret0;
        if (near30(c) != 0)
            goto ret0;
        return 1;
    }
    a1 = 0;
    if (*(int *)(c + 0x28) != 0 && (t = *(char **)(c + 0x30)) != 0) {
        if (*(int *)(c + 0x1A0) != 4 && *(int *)(c + 0x19C) != 4) {
            a0 = *(int *)(c + 0x500);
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

static int func_0009C190(BatStep *s)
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

static void func_0009C2F0(BatStep *s)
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
        if (func_0009C190(s))
            s->next = 6;
        break;
    }
}
static void func_0009C4D8(char *s)
{
    int th = (int)isysGetThisSubThread();
    int st;
    int m;

    *(int *)(s + 0x1B0) = 0;
    st = *(int *)(s + 0x1A0);
    switch (st) {
    case 0:
        if (*(int *)(s + 0x190) == 0xC) {
            *(int *)(s + 0x1B0) = 1;
            *(int *)(s + 0x19C) = 0;
        }
        break;
    case 1:
        if (*(int *)(s + 0x190) == 0xD) {
            *(int *)(s + 0x19C) = 1;
            *(int *)(s + 0x1B0) = 1;
        }
        break;
    case 2:
        if (*(int *)(s + 0x190) == 0xD) {
            *(int *)(s + 0x19C) = st;
            *(int *)(s + 0x1B0) = 1;
        }
        break;
    case 3:
        if (*(int *)(s + 0x190) == 0xD) {
            *(int *)(s + 0x19C) = st;
            *(int *)(s + 0x1B0) = 1;
        }
        break;
    }
    m = *(int *)(s + 0x1A4);
    if (m == 4 || m == 6) {
        *(int *)(s + 0x19C) = m;
        *(int *)(s + 0x1B0) = 1;
    }
    if (*(int *)(s + 0x19C) < 5) {
        if (AI_CheckDamage_Bow(0, th) || AI_CheckDamage_Sword(0, th) || AI_CheckDamage_SoundBow(0, th)
            || (*(int *)(s + 0x274) != 0 && AI_CheckDamage_Impact(0, th))) {
            *(int *)(s + 0x19C) = 5;
            *(int *)(s + 0x1B0) = 1;
        }
    }
}
static void func_0009C638(char *o, float *v, float t)
{
    float ab[4] __attribute__((aligned(16)));
    float d;
    float b;
    int idx;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v), "r"(o + 0x160) : "$2");
    if (d >= 0.99f) {
        *(float *)(o + 0x260) = 0.0f;
    } else if (d <= -0.99f) {
        iosAbsVector(ab, o + 0x160);
        *(float *)(o + 0x260) = 3.1415927f;
        if (!(ab[0] > ab[1]) || !(ab[0] > ab[2])) {
            if (!(ab[1] > ab[2]))
                idx = 2;
            else
                idx = 1;
        } else
            idx = 0;
        switch (idx) {
        case 0: *(s128 *)(o + 0x250) = YUnitVector.q; break;
        case 1: *(s128 *)(o + 0x250) = ZUnitVector.q; break;
        case 2: *(s128 *)(o + 0x250) = XUnitVector.q; break;
        }
    } else {
        *(float *)(o + 0x260) = iosGetACosfExact(d);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vopmula.xyz ACC, vf5, vf6\n"
                             "vopmsub.xyz vf7, vf6, vf5\n"
                             "vsub.w vf7, vf7, vf7\n"
                             "sqc2 vf7, 0x0(%0)\n"
                             : : "r"(o + 0x250), "r"(v), "r"(o + 0x160) : "memory");
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(o + 0x250) : "memory");
    b = AI_GetAccelB(0.0f, 0.0f, *(float *)(o + 0x260), t);
    *(float *)(o + 0x268) = b;
    *(float *)(o + 0x264) = AI_GetAccelA(0.0f, 0.0f, t, b);
}
/* t2 is pinned to $s2 so case 2 gets the Original register assignment. The
   0x1F0 offset through new_var2 (from the permuter) fixes the copy's load base. */
inline static void randomTargetOld(char *o, Vec4 *t, char *base, char *layout, Vec4 *inv0)
{

    register Vec4 *inv asm("$2");
  float r;
  float a;
  r = iosGetRandom() * (*((float **) (o + 0x20)))[1];
  a = iosGetRandom() * 3.1415926f;
  a = a + a;
  t->f[0] = r * iosGetSinf(a);
  t->f[1] = r * iosGetCosf(a);
  t->f[2] = (*((float **) (o + 0x20)))[2];
  if ((*((float *) (base + 0x40))) < t->f[2])
    t->f[2] = *((float *) (base + 0x40));
  t->f[3] = 1.0f;
  inv = inv0;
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
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
lqc2 vf6, 0x0(%1)
vadd.xyz vf5, vf5, vf6
sqc2 vf5, 0x0(%1)" : : "r"(*(Vec4 **)(layout + 0x134)), "r"(t) : "memory");
}

inline static void conj(Vec4 *out, Vec4 *q)
{
__asm__ __volatile__("lqc2 vf11, 0x0(%1)
vsubw.x vf5, vf0, vf0w
vmulx.xyz vf11, vf11, vf5x
sqc2 vf11, 0x0(%0)" : : "r"(out), "r"(q) : "memory");
}

static void func_0009C820(char *o, int unused)
{
  unsigned long new_var2;
  Vec4 q;
  char *new_var;
  Vec4 inv;
  void *th;
  th = isysGetThisSubThread();
  if ((*((int *) (o + 0x198))) == (*((int *) (o + 0x19C))))
  {
    return;
  }
  *((int *) (o + 0x1BC)) = 0;
  *((int *) (o + 0x234)) = 0;
  switch (*((int *) (o + 0x19C)))
  {
    case 0:
      *((float *) (o + 0x1B8)) = 3.0f;
      *((s128 *) (o + 0x220)) = ZeroVector.q;
      break;

    case 1:
    {
      char *b1 = o + 0xA0;
      Vec4 *t1;
      char *l1;
      Vec4 *i1;
      *((float *) (o + 0x1B8)) = AI_GetTimeOfCurrMotion(GetCharacterClass(th), 1.0f) * 0.9f;
      *((s128 *) (o + 0x220)) = ZeroVector.q;
      *((s128 *) (o + 0x200)) = *((s128 *) (o + 0x1F0));
      t1 = (Vec4 *) (o + 0x1F0);
      l1 = GetLayoutClass(isysGetThisSubThread());
      GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, o + 0xC0, &YUnitVector);
      i1 = &inv;
      conj(i1, &q);
      randomTargetOld(o, t1, b1, l1, i1);
      *((int *) (o + 0x1D0)) = 0;
      break;
    }

    case 2:
    {
      register Vec4 *t2 asm("$18");
      char *b2;
      char *l2;
      Vec4 *i2;
      *((int *) (o + 0x494)) = 1;
      new_var2 = 0x1F0;
      *((float *) (o + 0x1B8)) = 1.0f;
      new_var = o + new_var2;
      func_0009C638(o, &YUnitVector, 1.0f);
      *((s128 *) (o + 0x200)) = *((s128 *) (o + 0x1F0));
      t2 = (Vec4 *) new_var;
      b2 = o + 0xA0;
      new_var = o;
      l2 = GetLayoutClass(isysGetThisSubThread());
      GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, new_var + 0xC0, &YUnitVector);
      i2 = &inv;
      conj(i2, &q);
      randomTargetOld(o, t2, b2, l2, i2);
      *((int *) (o + 0x1D0)) = 0;
      break;
    }

    case 3:
      *((float *) (o + 0x1B8)) = 5.0f;
      break;

    case 4:
      *((float *) (o + 0x1B8)) = 1.0f;
      func_0009C638(o, o + 0x240, 1.0f);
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
#define VU_QUAT_MUL(dst, a, b)     __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"                          "lqc2 vf12, 0x0(%1)\n"                          "vmul.xyzw vf13, vf11, vf12\n"                          "vaddy.x vf13, vf13, vf13y\n"                          "vaddz.x vf13, vf13, vf13z\n"                          "vsubx.w vf13, vf13, vf13x\n"                          "vmulw.xyz vf14, vf12, vf11w\n"                          "vmulw.xyz vf15, vf11, vf12w\n"                          "vopmula.xyz ACC, vf12, vf11\n"                          "vopmsub.xyz vf16, vf11, vf12\n"                          "vadd.xyz vf13, vf14, vf15\n"                          "vadd.xyz vf13, vf13, vf16\n"                          "sqc2 vf13, 0x0(%2)\n"                          : : "r"(a), "r"(b), "r"(dst) : "memory")

#define W(type, o) (*(type *)(ai + (o)))

static void func_0009CC50(char *ai)
{
    float q[4] __attribute__((aligned(16)));
    char *layout;
    float v;

    if (W(float, 0x1BC) <= W(float, 0x1B8)) {
        layout = GetLayoutClass(isysGetThisSubThread());
        v = AI_GetVelocity2(W(float, 0x264), W(float, 0x268), 0, W(float, 0x1BC));
        SetQuaternionByAxisRotateVWithNoRegularize(
            q, (int)(v * *(float *)((char *)&gcGlobalVar + 0x190) * 32768.0f / 3.1415926f), ai + 0x250);
        VU_QUAT_MUL(*(float **)(layout + 0x13C), q, *(float **)(layout + 0x13C));
    }
    AI_UpdateVelocity((float *)(ai + 0x220), W(float, 0x210), *(float *)(W(char *, 0x20) + 0x10));
    AI_UpdateVelocity((float *)(ai + 0x224), W(float, 0x214), *(float *)(W(char *, 0x20) + 0x10));
    AI_UpdateVelocity((float *)(ai + 0x228), W(float, 0x218), *(float *)(W(char *, 0x20) + 0x10));
    W(int, 0x234) = 0;
}
static void func_0009CD78(char *ai, char *dir)
{
    float q[4] __attribute__((aligned(16)));
    char *layout;
    float a;
    float v;
    float scale;

    AI_UpdateVelocity((float *)(ai + 0x220), W(float, 0x210), *(float *)(W(char *, 0x20) + 0x10));
    AI_UpdateVelocity((float *)(ai + 0x224), W(float, 0x214), *(float *)(W(char *, 0x20) + 0x10));
    AI_UpdateVelocity((float *)(ai + 0x228), W(float, 0x218), *(float *)(W(char *, 0x20) + 0x10));
    scale = 32768.0f;
    a = iosGetACosfExact(*(float *)(dir + 0x50));
    v = AI_GetRotVelocity(W(float, 0x234) * 90.0f * 3.1415926f / 180.0f,
                          a * (float)AI_GetSideSignalFromDirLev(ai + 0x180, dir + 0x30), 3.0f, 0.099999997f);
    v *= 180.0f;
    v /= 282.74333f;
    W(float, 0x234) = v;
    v *= 90.0f;
    layout = GetLayoutClass(isysGetThisSubThread());
    v *= *(float *)((char *)&gcGlobalVar + 0x190);
    if (v < 0.0f ? v < -170.0f : 170.0f < v)
        v = v < 0.0f ? -170.0f : 170.0f;
    SetQuaternionByAxisRotateVWithNoRegularize(q, (int)(v * scale / 180.0f), &YUnitVector);
    VU_QUAT_MUL(*(float **)(layout + 0x13C), q, *(float **)(layout + 0x13C));
}
static inline int canStartFirst(char *ai)
{
    if (W(int, 0x500) < 0)
        return 0;
    if (W(float, 0xE0) < *(float *)(W(char *, 0x20) + 0x48))
        return 1;
    return 0;
}

static inline int canStartKite(char *ai)
{
    if (W(int, 0x2C)) {
        if (W(int, 0x500) != W(int, 0x520))
            return 1;
    } else if (W(int, 0x36C))
        return 1;
    return 0;
}

static void func_0009CF80(char *ai)
{
    int event;
    int ok;

    isysGetThisSubThread();
    if (W(int, 0x1AC) != 8)
        return;
    event = W(int, 0x504);
    switch (event) {
    case 0:
        ok = canStartFirst(ai);
        if (ok) {
            W(int, 0x1AC) = event;
            Kite_StartEventCheck(ai + 0x590, W(int, 0x500));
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
            W(int, 0x1AC) = event;
            Kite_StartEventCheck(ai + 0x590, W(int, 0x500));
        }
        break;
    case 7:
        break;
    case 8:
        W(int, 0x1AC) = W(int, 0x524);
        break;
    }
}
static inline void startEvent(char *ai)
{
    Kite_StartEventCheck(ai + 0x590, W(int, 0x500));
}

static void func_0009D088(char *ai)
{
    switch (W(int, 0x1A8)) {
    case 0:
        W(int, 0x1AC) = 8;
        Kite_EndEventCheck(ai + 0x590);
        break;
    case 1:
        if (func_0009BC48(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 2:
        if (func_0009BDC8(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 3:
        if (func_0009BFA0(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 4:
        if (func_0009BC48(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 5:
        if (func_0009BDC8(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 6:
        if (func_0009BFA0(ai)) {
            W(int, 0x1AC) = 8;
            Kite_EndEventCheck(ai + 0x590);
        }
        break;
    case 7: {
        int ok = W(int, 0x190) == 0xC;
        if (ok) {
            W(int, 0x1AC) = W(int, 0x504);
            startEvent(ai);
        }
        break;
    }
    }
}
#undef W
/* The 0x270/0x1C0 stores go through a union so gcc keeps them in the
   Original's order around the ZeroVector copy (strict aliasing would
   reorder them otherwise); All1Vector is pinned to $v0. */
static void func_0009D208(char *c)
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
        __asm__ __volatile__("" : : : "memory");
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
        __asm__ __volatile__("" : : : "memory");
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
        __asm__ __volatile__("" : : : "memory");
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
            __asm__ __volatile__("mfc1 $2, %1\n"
                                 "lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni $2, vf6\n"
                                 "vmulx.xyzw vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(c), "f"(two) : "$2", "memory");
        }
        {
        register char *one __asm__("$2") = (char *)All1Vector;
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
        }
        __asm__ __volatile__("mfc1 $2, %1\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyzw vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c), "f"(f20) : "$2", "memory");
        break;
    default:
        break;
    }
}
/* Copies the passage work for this frame, refreshes the target passages and, in states 4 to 6, picks a new random wander direction when its timer runs out. */
#define W(o) (*(int *)(w + (o)))
#define F(o) (*(float *)(w + (o)))
#define P(o) (*(Pass *)(w + (o)))

static inline void vecScaleW(float *dst, float *v, float s)
{
    __asm__ __volatile__("mfc1 $2, %2\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v), "f"(s) : "$2", "memory");
}

static inline void vecSubXYZ(float *out, float *a, float *b)
{
    register float *bb asm("$2") = b;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(bb) : "memory");
}

static void func_0009D3C8(char *w)
{
    void *th = isysGetThisSubThread();
    Pass *a, *b;

    *(s128 *)(w + 0x350) = *(s128 *)(w + 0x4D0);
    if (W(0x2C) != 0 || W(0x34) == 2) {
        Kite_GetPassageWork(th, W(0x278), w + 0x280, w + 0x280, 1);
    } else {
        char *t = *(char **)(w + 0x30);
        int id = *(int *)(t + 0x278);
        P(0x310) = *(Pass *)(t + 0x4F0);
        P(0x330) = *(Pass *)(t + 0x530);
        Kite_GetPassageWork(th, id, t + 0x280, w + 0x280, W(0x494) == 0);
    }
    a = (Pass *)(w + 0x2B0);
    b = (Pass *)(w + 0x290);
    if (a->i[4] != -1)
        P(0x550) = *a;
    if (b->i[4] != -1) {
        W(0x490) = 1;
        P(0x510) = *b;
        func_0009CF80(w);
        func_0009D088(w);
        func_0009D208(w);
    switch (W(0x1AC)) {
    case 4:
    case 5:
    case 6:
        if (F(0x1CC) >= F(0x1C8)) {
            float *v = (float *)(w + 0x4D0);
            float len;
            F(0x1C8) = *(float *)(*(char **)(w + 0x20) + 0x24) * iosGetRandom();
            len = *(float *)(*(char **)(w + 0x20) + 0x20);
            v[0] = iosGetRandom();
            v[1] = iosGetRandom();
            v[2] = iosGetRandom();
            v[3] = iosGetRandom();
            vecScaleW(v, v, 2.0f);
            vecSubXYZ(v, v, All1Vector);
            normalizeXYZ(v, v);
            vecScaleW(v, v, len);
            F(0x1CC) = 0.0f;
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
    if (W(0x1AC) == 8) {
        if (W(0x500) != W(0x520))
            P(0x570) = P(0x4F0);
        P(0x4F0) = P(0x510);
        P(0x530) = P(0x550);
    }
    if (W(0x500) == W(0x520) && W(0x540) != W(0x560))
        P(0x530) = P(0x550);
    } else {
        W(0x490) = 0;
        W(0x504) = 0;
    }
}
#undef W
#undef F
#undef P
static void func_0009D6C8(BatObj *o)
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
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define BB(p, o) (*(Pass *)((char *)(p) + (o)))

static void func_0009D788(char *w)
{
    int self = (int)isysGetThisSubThread();
    register int had __asm__("$20");
    int found;
    char *k;
    char *s;
    char *c;

    had = I(w, 0x2C);
    found = (int)isysGetThisSubThread();

    if (I(w, 8) != -1) {
        int cur = 0;
        int *it;
        for (it = isysGroupForFirst((char *)&gcGlobalVar + 0x2BC, 0); it != 0; it = isysGroupForNext(it, 0)) {
            cur = *it;
            k = P(GetScriptCharacterClass(cur), 0x1200);
            if (k != 0 && I(k, 0) == 4 && I(k, 8) == I(w, 8) && I(k, 4) == I(w, 4) && I(k, 0x34) != 2
                && I(k, 0x19C) < 5) {
                found = cur;
                break;
            }
        }
        if (cur != 0)
            isysGroupForExit(cur, 0);
    }
    I(w, 0x28) = found;
    c = P(GetScriptCharacterClass(found), 0x1200);
    P(w, 0x30) = c;
    if (I(w, 0x19C) < 5) {
        if (I(w, 0x28) == self || I(w, 0x28) == 0 || c == 0) {
            I(w, 0x34) = 0;
            I(w, 0x2C) = 1;
            I(w, 0x494) = 1;
            if (!had)
                func_0009D6C8(w);
            goto tail;
        }
    }
    I(w, 0x2C) = 0;
    I(w, 0x34) = 1;
    if (had && I(w, 0x284) >= 0 && P(w, 0x278) != 0) {
        iosFree(P(w, 0x278));
        P(w, 0x278) = 0;
    }
tail:
    if (I(w, 0x494) == 0 && (s = P(w, 0x30)) != 0) {
        BB(w, 0x570) = BB(s, 0x570);
        BB(w, 0x4F0) = BB(s, 0x4F0);
        BB(w, 0x530) = BB(s, 0x530);
        BB(w, 0x510) = BB(s, 0x510);
        BB(w, 0x550) = BB(s, 0x550);
        I(w, 0x1AC) = I(s, 0x1AC);
        Kite_SucceedKitePathWork(w + 0x280, s + 0x280);
    }
}
#undef I
#undef P
#undef BB
static inline int near2C(char *c)
{
    float r = *(float *)(*(char **)(c + 0x20) + 0x2C);

    if (distSq(c + 0x40, c + 0x4F0) <= r * r)
        return 1;
    return 0;
}

/* In case 3 the copy is pinned to v1 and the empty asm keeps both flag stores
 * ahead of the sq, which fills the branch delay slot as in the Original. */
static void func_0009DA40(char *c, char *out0)
{
    register char *out __asm__("$7") = out0;
    float r;
    float off;

    switch (*(int *)(c + 0x1AC)) {
    case 1:
    case 2:
        *(s128 *)out = *(s128 *)(c + 0x4F0);
        return;
    case 3:
        if (near2C(c)) {
            { register s128 t __asm__("$3") = *(s128 *)(c + 0x40);
            *(int *)(c + 0x270) = 1;
            *(int *)(c + 0x26C) = 1;
            __asm__ __volatile__("");
            *(s128 *)out = t; }
            off = 0.5f;
            goto add;
        }
        *(int *)(c + 0x26C) = 0;
        *(s128 *)out = *(s128 *)(c + 0x4F0);
        return;
    case 4:
    case 5:
        break;
    case 6:
        if (near2C(c)) {
            *(int *)(c + 0x270) = 1;
            *(s128 *)out = *(s128 *)(c + 0x40);
            __asm__ __volatile__("" : : : "memory");
            off = 1.0f;
        add:
            *(float *)(out + 4) = *(float *)(out + 4) + off;
            return;
        }
        break;
    }
    *(s128 *)out = *(s128 *)(c + 0x4A0);
}
/* Small bat AI step: picks the control mode, updates the bat's axes, and every time the old target is reached (or the character asks for it) picks a new random target around the player layout. */
inline static void randomTarget(char *o, Vec4 *t, char *base, char *layout, Vec4 *inv0, Vec4 *ta)
{

    register Vec4 *inv asm("$2");
  float r;
  float a;
  r = iosGetRandom() * (*((float **) (o + 0x20)))[1];
  a = iosGetRandom() * 3.1415926f;
  a = a + a;
  t->f[0] = r * iosGetSinf(a);
  t->f[1] = r * iosGetCosf(a);
  t->f[2] = (*((float **) (o + 0x20)))[2];
  if ((*((float *) (base + 0x40))) < t->f[2])
    t->f[2] = *((float *) (base + 0x40));
  t->f[3] = 1.0f;
  inv = inv0;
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
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
lqc2 vf6, 0x0(%1)
vadd.xyz vf5, vf5, vf6
sqc2 vf5, 0x0(%1)" : : "r"(*(Vec4 **)(layout + 0x134)), "r"(ta) : "memory");
}

inline static void quatRotateVector(Vec4 *out, Vec4 *quat0, Vec4 *vec0)
{

    register Vec4 *quat asm("$3") = quat0;
    register Vec4 *vec asm("$2") = vec0;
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
__asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

inline static void vadd3(Vec4 *out, Vec4 *a, Vec4 *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void vscale(Vec4 *out, Vec4 *in, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

inline static void newTarget(char *o, char *b)
{
  Vec4 q;
  Vec4 inv;
  char *l;
  Vec4 *t;
  Vec4 *ta;
  *((s128 *) (o + 0x200)) = *((s128 *) (o + 0x1F0));
  t = (Vec4 *) (o + 0x1F0);
  ta = t;
  __asm__("" : "+r"(ta));
  l = GetLayoutClass(isysGetThisSubThread());
  GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, o + 0xC0, &YUnitVector);
  conj(&inv, &q);
  randomTarget(o, t, b, l, &inv, ta);
  *((int *) (o + 0x1D0)) = 0;
  *((int *) (o + 0x230)) = 1;
}
static void func_0009DB78(char *o)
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
  myl = GetLayoutClass(*((void **) (o + 0x24)));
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
  *((int *) (o + 0x190)) = mode;
  quatRotateVector((Vec4 *) (o + 0x170), *((Vec4 **) (selfl + 0x13C)), &ZUnitVector);
  quatRotateVector((Vec4 *) (o + 0x160), *((Vec4 **) (selfl + 0x13C)), &YUnitVector);
  ((Vec4 *) (o + 0x180))->q = ((Vec4 *) (o + 0x170))->q;
  ((Vec4 *) (o + 0x180))->f[1] = 0.0f;
  normalizeXYZ((float *) (o + 0x180), (float *) (o + 0x180));
  conj((Vec4 *) (o + 0x1E0), *((Vec4 **) (selfl + 0x13C)));
  func_0009D3C8(o);
  vadd3((Vec4 *) (o + 0x4A0), (Vec4 *) (o + 0x4F0), (Vec4 *) (o + 0x4D0));
  vadd3((Vec4 *) (o + 0x4B0), (Vec4 *) (o + 0x570), (Vec4 *) (o + 0x4D0));
  vadd3((Vec4 *) (o + 0x4C0), (Vec4 *) (o + 0x530), (Vec4 *) (o + 0x4D0));
  func_0009DA40(o, &sp);
  b = o + 0xA0;
  AI_GetSmallAnimalAIParam(b, &sp, *((void **) (selfl + 0x134)), o + 0x1E0, o + 0x170, o + 0x180);
  if (((*((int *) (o + 0x230))) == 0) || ((*((int *) (cc + 0xFF0))) != 0))
    newTarget(o, b);
  if ((*((float *) (o + 0x140))) <= 0.09999999404f)
  {
    *((int *) (o + 0x230)) = 0;
  }
  else
    if ((*((float **) (o + 0x20)))[3] < (*((float *) (o + 0x1D0))))
  {
    *((int *) (o + 0x230)) = 0;
  }
  else
  {
    *((int *) (o + 0x230)) = 1;
  }
  AI_GetSmallAnimalAIParam(o + 0x40, *((void **) (myl + 0x134)), *((void **) (selfl + 0x134)), o + 0x1E0, o + 0x170, o + 0x180);
  AI_GetSmallAnimalAIParam(o + 0x100, o + 0x1F0, *((void **) (selfl + 0x134)), o + 0x1E0, o + 0x170, o + 0x180);
  vscale((Vec4 *) (o + 0x210), (Vec4 *) (o + 0x120), (*((float **) (o + 0x20)))[0]);
}
#define I(x) (*(int *)(o + (x)))
#define F(x) (*(float *)(o + (x)))
#define DT (gcGlobalVar.dt)

static inline void vscale4(Vec4 *out, Vec4 *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}
static inline void quatMul(Vec4 *dst, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(dst) : "memory");
}

static void func_0009E060(char *o0)
{
    register char *o asm("$17") = o0;
    Vec4 q;
    Vec4 a;
    Vec4 b;
    void *th;
    void *t;
    char *l;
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
    p590 = o + 0x590;
    p224 = o + 0x224;
    p228 = o + 0x228;
    pa0 = o + 0xA0;
    for (;;) {
        while (1.0f <= gcGlobalVar.dt)
            scrRunM(1);
        if ((*(float **)(GetLayoutClass(th) + 0x134))[1] < -1000.0f) {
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
        if (I(0x2C) != 0 && (I(0x1AC) == 8 || I(0x500) == I(0x520)))
            f1 = 1;
        if (f1)
            AI_UpdateLeaderPathWork(I(0x278), o + 0x280);
        else if (I(0x278) != 0)
            setDataHeaderFromAreaIdx(I(0x278));
        }
        {
        int f2 = 0;
        if (I(0x2C) == 0 && (I(0x1AC) == 8 || I(0x500) == I(0x520)))
            f2 = 1;
        if (f2)
            AI_UpdateChildPathWork(o + 0x280);
        }
        func_0009D788(o);
        func_0009DB78(o);
        func_0009C2F0((BatStep *)o);
        func_0009C4D8(o);
        func_0009C820(o, 0);
        {
            void *t2 = isysGetThisSubThread();
            int k;
            v = I(0x19C);
            if (v == 4)
                f = 1;
            else if (v == 5)
                f = 1;
            else {
                k = I(0x1AC);
                if ((unsigned)(k - 1) < 3)
                    f = v != 0;
                else if (k == 6)
                    f = I(0x26C) != 0;
                else
                    f = 0;
            }
            SetCharacterObjCollisionProcFlag(t2, f);
        }
        switch (I(0x19C)) {
        case 0:
            if (I(0x1A4) == 1)
                I(0x1B4) = 9;
            break;
        case 1:
            AI_UpdateVelocity((float *)(o + 0x220), F(0x210), *(float *)(*(char **)(o + 0x20) + 0x10));
            AI_UpdateVelocity((float *)(p224), F(0x214), *(float *)(*(char **)(o + 0x20) + 0x10));
            AI_UpdateVelocity((float *)(p228), F(0x218), *(float *)(*(char **)(o + 0x20) + 0x10));
            if (I(0x1A4) == 2)
                I(0x1B4) = 9;
            break;
        case 2:
            func_0009CC50(o);
            if (I(0x1A4) == 3)
                I(0x1B4) = 9;
            break;
        case 3:
            func_0009CD78(o, pa0);
            if (I(0x1A4) == 4)
                I(0x1B4) = 9;
            break;
        case 4:
            if (F(0x1BC) <= F(0x1B8)) {
                l = GetLayoutClass(isysGetThisSubThread());
                s = AI_GetVelocity2(F(0x264), F(0x268), 0.0f, F(0x1BC));
                SetQuaternionByAxisRotateVWithNoRegularize(&q, (int)(s * DT * 32768.0f / 3.1415926f), o + 0x250);
                quatMul(*(Vec4 **)(l + 0x13C), &q, *(Vec4 **)(l + 0x13C));
            }
            I(0x234) = 0;
            ((Vec4 *)(o + 0x220))->q = ZeroVector.q;
            if (I(0x1A4) == 0)
                I(0x1B4) = 10;
            break;
        case 5:
            I(0x1B4) = 11;
            break;
        case 6:
            I(0x1B4) = 7;
            break;
        }
        switch (I(0x1B4)) {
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
        if (I(0x19C) < 5) {
            l = GetLayoutClass(th);
            {
            Vec4 *cv = (Vec4 *)(GetCharacterClass(th) + 0x9E0);
            vscale4(&a, (Vec4 *)(o + 0x220), DT);
            quatRotateVector(&b, *(Vec4 **)(l + 0x13C), cv);
            }
            vadd3(&a, &a, &b);
            vadd3(*(Vec4 **)(l + 0x134), *(Vec4 **)(l + 0x134), &a);
        }
        t = isysGetThisSubThread();
        c = GetCharacterClass(t);
        AI_OptFloatFrameSample(t, o + 0x14);
        if (I(0x19C) == 5) {
            SetCharacterObjCollisionProcFlag(t, 1);
            c[0x53B] = 0;
        } else {
            SetCharacterObjCollisionProcFlag(t, 0);
            c[0x53B] = 1;
        }
        I(0x198) = I(0x19C);
        I(0x1A0) = I(0x1A4);
        I(0x194) = I(0x190);
        I(0x1A8) = I(0x1AC);
        F(0x1BC) += DT;
        F(0x1C4) += DT;
        F(0x1CC) += DT;
        F(0x1D0) += DT;
        isysGetThisSubThread();
        scrRunM(1);
    }
}
#undef I
#undef F
#undef DT
static void func_0009E6C0(char *o)
{
    void *t = isysGetThisSubThread();
    SObjNode *n = getSObjNode(t);

    if (n != 0) {
        if (SH_SmallAnimalTypeDEFAULT.types != 0) {
            *(int *)(o + 0x274) = SH_SmallAnimalTypeDEFAULT.types[n->type].layout;
        }
        Kite_SetAnimalLayout(o + 0x380, n->pos, n->f30, n->f40, *(float *)(*(char **)(o + 0x20) + 0x14));
        ((IS *)(o + 0x8))->i = n->s52;
        *(int *)(o + 0x4) = n->s50;
    } else {
        char *l = GetLayoutClass(t);

        Kite_SetAnimalLayout(o + 0x380, *(void **)(l + 0x134), 10.0f, 3.0f, *(float *)(*(char **)(o + 0x20) + 0x14));
        *(int *)(o + 0x8) = 0;
        *(int *)(o + 0x4) = -1;
    }
}
void nico_SmallBatStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x5D3);
    char *c;
    char *w;
    s128 v;

    *(int *)(GetScriptCharacterClass((int)th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass((int)th);
    w = _SCRMallocAlign(part, 0x5A0, 0x10);
    *(char **)(c + 0x1200) = w;
    CharaCtrlResetCtrlStatus(th);
    *(char **)(w + 0x20) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    while ((*(void **)(w + 0x24) = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 4);
    AI_InitAnimalOptimize(w + 0x14);
    *(int *)(w + 0x34) = 1;
    *(int *)(w + 0x198) = -1;
    *(int *)(w + 0x1A8) = -1;
    *(int *)(w + 0x1B4) = 7;
    *(int *)(w + 0x1AC) = 8;
    *(int *)(w + 0x19C) = 0;
    *(int *)(w + 0x1A0) = 0;
    *(int *)(w + 0x1A4) = 0;
    *(int *)(w + 0x28) = 0;
    *(int *)(w + 0x30) = 0;
    *(int *)(w + 0x2C) = 0;
    *(int *)(w + 0x234) = 0;
    *(int *)(w + 0x1B8) = 0;
    *(int *)(w + 0x1BC) = 0;
    *(int *)(w + 0x1C0) = 0;
    *(int *)(w + 0x1C4) = 0;
    *(int *)(w + 0x1C8) = 0;
    *(int *)(w + 0x1CC) = 0;
    *(int *)(w + 0x1D0) = 0;
    ((Vec4 *)(w + 0x170))->q = ZUnitVector.q;
    ((Vec4 *)(w + 0x210))->q = ZeroVector.q;
    ((Vec4 *)(w + 0x220))->q = ZeroVector.q;
    ((Vec4 *)(w + 0x1F0))->q = ZeroVector.q;
    ((Vec4 *)(w + 0x200))->q = ZeroVector.q;
    *(int *)(w + 0x230) = 0;
    Kite_InitKitePathPoint(w + 0x4F0);
    Kite_InitKitePathPoint(w + 0x530);
    Kite_InitKitePathPoint(w + 0x570);
    Kite_InitKitePathPoint(w + 0x510);
    Kite_InitKitePathPoint(w + 0x550);
    Kite_InitEventCheck(w + 0x590);
    *(int *)(w + 0x490) = 0;
    *(int *)(w + 0x494) = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(w + 0x4D0) : "memory");
    v = **(s128 **)(GetLayoutClass(th) + 0x134);
    ((Vec4 *)(w + 0x4E0))->q = v;
    ((Vec4 *)(w + 0x4A0))->q = v;
    ((Vec4 *)(w + 0x4C0))->q = v;
    ((Vec4 *)(w + 0x4B0))->q = v;
    ((Vec4 *)(w + 0x4F0))->q = v;
    ((Vec4 *)(w + 0x570))->q = ((Vec4 *)(w + 0x4E0))->q;
    *(int *)(w + 0x274) = 1;
    *(int *)(w + 0x490) = 0;
    *(int *)(w + 0x494) = 0;
    *(int *)(w + 0x26C) = 0;
    *(int *)(w + 0x270) = 0;
    ((Vec4 *)(w + 0x250))->q = XUnitVector.q;
    ((Vec4 *)(w + 0x160))->q = YUnitVector.q;
    *(int *)(w + 0x260) = 0;
    *(int *)(w + 0x278) = 0;
    Kite_InitKitePathWork(w + 0x280, th, *(float *)(*(char **)(w + 0x20) + 0x48), *(float *)(*(char **)(w + 0x20) + 0x4C));
    Kite_SetAnimalID_KitePathWork(w + 0x280, 4);
    func_0009E6C0(w);
    SetScriptObjDeleteCallBackFunc(isysGetThisSubThread(), func_0009EA40, w);
    isysJumpSubThread((void (*)(void))func_0009E060, w);
}

static void func_0009EA40(void *unused, char *work)
{
    if (work && *(void **)(work + 0x278))
        iosFree(*(void **)(work + 0x278));
}
