/* func_000372D8: Parked attempt, 170 diffs, same size (with the split tail). Was dropped at 171; one empty asm (sweep). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
#define NONMATCHING

typedef int s128 __attribute__((mode(TI)));
typedef union 
{
  s128 q;
  float f[4];
  int i[4];
} Vec4;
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
                         : : "r"(out), "r"(quat) : "memory");
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(out + 12) : "memory");
}

inline static void quatToMatrixQ(float *out, float *quat)
{
__asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(quat), "r"(out) : "memory");
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(out + 12) : "memory");
}

inline static void matApply(float *out, float *m, float *v)
{
__asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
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

inline static void vsub4(float *out, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void vscalexz(float *out, float *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(s), "r"(out) : "memory");
}

inline static void quatMul(float *out, float *a, float *b)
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
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void vzero(float *out)
{
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(out) : "memory");
}

typedef struct 
{
  int obj;
  int pad[3];
  int x10;
  unsigned int node;
} FootIK;
extern void *DldSysUndefSymbol;
extern char *GetCharacterClass(int);
extern void *GetAnimObjResource(void *);
extern float GetMotionOptionNodeNextSwitchFrameDirectResource(float, int, void *, unsigned int, int);
extern int GetMotionResourceFrames(void *);
extern void GetMotionDirectResourceNodeQuaternionPosFloatFrame(float *, float *, int, void *, unsigned int, float);
extern void GetMotionRootFloatFrame(float *, void *, float);
extern void GetMotionRootIntFrame(float *, void *, int);
extern int GetMotionRootDirInfo(float *, void *, float);
extern float GetQuaternionAxisRotInfo(float *, float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
inline static char *dldElem(unsigned int *h)
{
  unsigned int v = *h;
  int off = v & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? ((*((char **) (t + 0x10))) + (((v >> 18) & 0xFFF) * (*((int *) ((*((char **) (t + 8))) + 0xC))))) : (0);
}

static float func_000372D8(float *out, FootIK *f, float *opt)
{
  struct 
  {
    Vec4 q;
    Vec4 pos;
    Vec4 mat[4];
    Vec4 d60;
    Vec4 d70;
    Vec4 d80;
    Vec4 d90;
    Vec4 dA0;
    Vec4 dB0;
    Vec4 dC0;
    Vec4 m2[4];
  } L;
  char *cc = GetCharacterClass(f->obj);
  char **ctrl = (char **) (cc + 0x1C0);
  unsigned int node = f->node & 0xFFFEFFFF;
  char *m = *ctrl;
  char *mot = m + 0x50;
  void *res = GetAnimObjResource(mot);
  float cur = *((float *) (((char *) ctrl) + 8));
  float fr = GetMotionOptionNodeNextSwitchFrameDirectResource(cur, f->x10, res, node, 1);
  int flag;
  int frames;
  char *nx;
  char *mot2;
  float *quat;
  float scl;
  float r;
  float k;
  float s;
  if (0.0f <= fr)
  {
    flag = fr < cur;
    frames = (flag) ? (GetMotionResourceFrames(mot)) : (0);
    quat = *((float **) (cc + 0x13C));
    scl = *((float *) (cc + 0x570));
    nx = dldElem((unsigned int *) (m + 0x64));
    if (flag && nx)
    {
      mot2 = nx + 0x50;
      res = GetAnimObjResource(mot2);
      fr = GetMotionOptionNodeNextSwitchFrameDirectResource(fr, f->x10, res, node, 1);
    }
    else
    {
      mot2 = mot;
    }
    quatToMatrixQ(L.mat[0].f, quat);
    L.pos.q = *((s128 *) (*((char **) (cc + 0x134))));
    GetMotionDirectResourceNodeQuaternionPosFloatFrame(L.q.f, out, f->x10, res, f->node, fr);
    GetMotionRootFloatFrame(L.d80.f, mot, cur);
    GetMotionRootIntFrame(L.d90.f, mot2, (int) fr);
    if (flag)
    {
      GetMotionRootIntFrame(L.dA0.f, mot, frames);
      GetMotionRootIntFrame(L.dC0.f, mot2, 0);
      vsub(L.dB0.f, L.d90.f, L.dC0.f);
      vadd(L.d70.f, L.dA0.f, L.dB0.f);
    }
    else
    {
      L.d70.q = L.d90.q;
    }
    vsub(L.d60.f, L.d70.f, L.d80.f);
    vscale(L.d60.f, L.d60.f, scl);
    matApply(L.d60.f, L.mat[0].f, L.d60.f);
    vadd(L.pos.f, L.pos.f, L.d60.f);
    if ((GetMotionRootDirInfo(L.d70.f, mot2, fr) != 0) && ((r = *((float *) (cc + 0x574))) != 1.0f))
    {
      k = r - 1.0f;
      SetQuaternionByAxisRotateVWithNoRegularize(L.d80.f, (int) (((GetQuaternionAxisRotInfo(L.d90.f, L.d70.f) * k) * 32768.0f) / 3.14159255f), L.d90.f);
      if (flag)
      {
        GetMotionRootDirInfo(L.dA0.f, mot, (float) frames);
        SetQuaternionByAxisRotateVWithNoRegularize(L.dB0.f, (int) (((GetQuaternionAxisRotInfo(L.d90.f, L.dA0.f) * k) * 32768.0f) / 3.14159255f), L.d90.f);
        quatMul(L.d80.f, L.d80.f, L.dB0.f);
      }
      quatMul(L.d70.f, L.d70.f, L.d80.f);
      quatToMatrix(L.m2[0].f, L.d80.f);
      matApply(out, L.m2[0].f, out);
      s = *((float *) (cc + 0x90));
      __asm__ volatile("");
    }
    else
    {
      vzero(L.d70.f);
      s = *((float *) (cc + 0x90));
    }
    vscale(out, out, s);
    L.mat[3].q = L.pos.q;
    matApply(out, L.mat[0].f, out);
    if (opt)
    {
      quatMul(L.d70.f, quat, L.d70.f);
      quatPosApply(L.d80.f, opt, L.d70.f, L.pos.f);
      vsub4(out, out, L.d80.f);
      vscalexz(out, out, scl);
      vadd(out, L.d80.f, out);
    }
    {
      float d = (float) (*((int *) ((*ctrl) + 0x5C)));
      if (flag)
      {
        return (((fr + ((float) frames)) - cur) * 30.0f) / d;
      }
      flag = (((fr + 0.0f) - cur) * 30.0f) / d;
      return flag;
    }
  }
  return -1.0f;
}

#endif
