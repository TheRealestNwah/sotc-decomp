/* func_00037C90: Parked attempt, 310 diffs, same size. Archived draft (dropped at 319) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING

typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
extern int character_ikcolattrfilter(void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);
extern void SetQuaternionByAxisRotateV(float *q, short angle, float *axis);
inline static void vscale(float *out, float *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(v), "r"(s), "r"(out)
                         : "memory");
}

inline static void vadd(float *out, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(a), "r"(b), "r"(out)
                         : "memory");
}

inline static void vsub(float *out, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"(a), "r"(b), "r"(out)
                         : "memory");
}

inline static void vcross(float *out, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         :
                         : "r"(a), "r"(b), "r"(out)
                         : "memory");
}

inline static void vnormal(float *out, float *v)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         :
                         : "r"(v), "r"(out)
                         : "memory");
}

inline static void quatPosApply(float *out, float *v, float *q, float *pos)
{
__asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         :
                         : "r"(out), "r"(v), "r"(q), "r"(pos)
                         : "memory");
}

extern float *out;
static int func_00037C90(float *out_, float *a1, float *a2, float *a3, float *dir, int u1, int u2, int flag, void *finder, float s2, float s1)
{
  struct 
  {
    Vec4 s;
    Vec4 e;
    Vec4 t;
    Vec4 c;
    Vec4 d;
    Vec4 v;
    Vec4 ax;
    Vec4 q;
    Vec4 hp;
    char hit[0x50];
  } L;
  struct 
  {
    Vec4 s;
    Vec4 e;
    Vec4 t;
    Vec4 c;
    Vec4 d;
    Vec4 v;
    Vec4 ax;
    Vec4 q;
    Vec4 hp;
    char hit[0x50];
  } *new_var;
  short ang;
  short step;
  short angA;
  int i;
  int r;

    register float *out __asm__("$21") = out_;
  vscale(L.t, dir, s1);
  new_var = &L;
  vadd((*new_var).s, a2, L.t);
  vadd((*new_var).e, a3, (*new_var).t);
  __asm__ volatile("");
  vsub((*new_var).d, (*new_var).e, (*new_var).s);
  vcross((*new_var).c, (*new_var).d, dir);
  vnormal(L.c, L.c);
  ang = 0x2000;
  step = 0x2000;
  vscale(L.v, (*new_var).d, 1.0f);
  vscale(L.ax, (*new_var).c, -1.0f);
  L.v[3] = 1.0f;
  for (i = 4; i != (-1); i--)
  {
    SetQuaternionByAxisRotateV((*new_var).q, ang, L.ax);
    quatPosApply((*new_var).hp, (*new_var).v, (*new_var).q, L.s);
    step >>= 1;
    if (flag != 0)
    {
      r = ClipCollisionDirectCallBack(L.hit, (*new_var).s, (*new_var).hp, finder, 0, 0, 0, character_ikcolattrfilter, 0);
    }
    else
    {
      r = ClipCollisionFinderCallBack((*new_var).hit, L.s, L.hp, finder, character_ikcolattrfilter, 0);
    }
    ang = (r) ? (ang + step) : (ang - step);
  }

  angA = ang;
  ang = 0x2000;
  step = 0x2000;
  vscale(L.v, (*new_var).d, -1.0f);
  vscale(L.ax, (*new_var).c, 1.0f);
  L.v[3] = 1.0f;
  for (i = 4; i != (-1); i--)
  {
    SetQuaternionByAxisRotateV((*new_var).q, ang, L.ax);
    quatPosApply(L.hp, L.v, L.q, (*new_var).e);
    step >>= 1;
    if (flag != 0)
    {
      r = ClipCollisionDirectCallBack((*new_var).hit, (*new_var).e, L.hp, finder, 0, 0, 0, character_ikcolattrfilter, 0);
    }
    else
    {
      r = ClipCollisionFinderCallBack(L.hit, (*new_var).e, (*new_var).hp, finder, character_ikcolattrfilter, 0);
    }
    ang = (r) ? (ang + step) : (ang - step);
  }

  L.d[3] = 1.0f;
  SetQuaternionByAxisRotateV(L.v, -angA, L.c);
  quatPosApply(out, L.d, (*new_var).v, a2);
  vscale((*new_var).ax, L.d, -1.0f);
  SetQuaternionByAxisRotateV((*new_var).v, ang, L.c);
  quatPosApply(a1, (*new_var).ax, L.v, a3);
  vscale(L.d, dir, s2);
  vadd(out, out, L.d);
  *((s128 *) a1) = *((s128 *) out);
  return 1;
}

#endif
