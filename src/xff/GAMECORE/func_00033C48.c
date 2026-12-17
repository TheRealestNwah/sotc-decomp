
typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
extern char *GetLayoutClass(void *);
extern void SetLayoutObjAccessSwitchThisObjOnly(void *, int);
extern void isysRequestDeleteObj(void *);
extern void UpdateLayoutClassPastGeometry(char *);
extern void UpdateLayoutClassGeometry(char *);
extern void GetGeometryPointerQuaternion(float *, void *);
extern void GetGeometryPointerPosition(float *, void *);
extern void ParentLayoutObj(void *, void *);
extern struct 
{
  char pad[0x180];
  float scale;
  float rate;
} gcGlobalVar;
extern s128 ZeroVector;
inline static void quatRotY(float *dst, float *q)
{
__asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

inline static void vecScaleXYZ(float *dst, float *src, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

inline static void vecAddXYZ(float *dst, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

inline static void vecSub(float *dst, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

inline static void quatMul(float *dst, float *a, float *b)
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

inline static void quatNormalize(float *dst, float *src)
{
__asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

inline static void quatPosToRot(float *pos, float *quat, float *out)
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
                         : : "r"(quat));
__asm__ __volatile__("sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(pos), "r"(out) : "memory");
}

inline static void updateVelocity(char *c)
{
  UpdateLayoutClassGeometry(c);
  if (gcGlobalVar.scale != 0.0f)
  {
    vecSub((float *) (c + 0x30), *((float **) (c + 0x134)), *((float **) (c + 0x138)));
    vecScaleXYZ((float *) (c + 0x30), (float *) (c + 0x30), gcGlobalVar.rate);
  }
  else
    *((s128 *) (c + 0x30)) = ZeroVector;
}

typedef union
{
  s128 q;
  float *p[4];
} UQ;
#ifdef NONMATCHING /* Parked: 2 diffs. The first quatPosToRot call loads lc+0x158 before lc+0x134 in the Original (the second call loads 0x134 first); the Original cross-jumps the first block's stores into the second block's tail, and any change at the first call site splits that tail (204-206 diffs). */
static void func_00033C48(char *o)
{
  Vec4 tmp;
  int done = 0;
  char *lc = GetLayoutClass(*((void **) (o + 0x94)));
  if ((*((void **) (o + 0x90))) != 0)
  {
    if ((*((int *) (GetLayoutClass(*((void **) (o + 0x90))) + 0x124))) != 0)
    {
      if ((*((int *) (o + 0x9C))) != 0)
      {
        SetLayoutObjAccessSwitchThisObjOnly(*((void **) (o + 0x94)), 1);
        if (((*((void **) (o + 0x90))) != 0) && ((*((int *) (o + 0x9C))) == 0))
        {
          isysRequestDeleteObj(*((void **) (o + 0x90)));
        }
        *((void **) (o + 0x90)) = 0;
        *((int *) (o + 0x9C)) = 0;
      }
      do
      {
        char *c_;
        UpdateLayoutClassPastGeometry(GetLayoutClass(*((void **) (o + 0x94))));
        c_ = GetLayoutClass(*((void **) (o + 0x94)));
        GetGeometryPointerQuaternion(*((float **) (c_ + 0x13C)), o + 0x50);
        *((s128 *) (o + 0x20)) = *(*((s128 **) (c_ + 0x13C)));
        GetGeometryPointerPosition(((UQ *) (c_ + 0x134))->p[0], o + 0x50);
        quatMul(*((float **) (c_ + 0x13C)), *((float **) (c_ + 0x13C)), (float *) (o + 0x10));
        quatNormalize(*((float **) (c_ + 0x13C)), *((float **) (c_ + 0x13C)));
        quatRotY(tmp, *((float **) (c_ + 0x13C)));
        if ((*((int *) (o + 0x48))) != 5)
        {
          vecScaleXYZ(tmp, tmp, -0.5f);
        }
        else
        {
          vecScaleXYZ(tmp, tmp, -0.5f);
        }
        vecAddXYZ(*((float **) (c_ + 0x134)), *((float **) (c_ + 0x134)), tmp);
      }
      while (0);
      ParentLayoutObj(*((void **) (o + 0x94)), o + 0x50);
      quatPosToRot(*((float **) (lc + 0x134)), *((float **) (lc + 0x13C)), *((float **) (lc + 0x158)));
      updateVelocity(GetLayoutClass(*((void **) (o + 0x94))));
      done = 1;
    }
  }
  else
    if ((*((int *) (GetLayoutClass(*((void **) (o + 0x94))) + 0x124))) != 0)
  {
    do
    {
      char *c_;
      UpdateLayoutClassPastGeometry(GetLayoutClass(*((void **) (o + 0x94))));
      c_ = GetLayoutClass(*((void **) (o + 0x94)));
      GetGeometryPointerQuaternion(*((float **) (c_ + 0x13C)), o + 0x50);
      *((s128 *) (o + 0x20)) = *(*((s128 **) (c_ + 0x13C)));
      GetGeometryPointerPosition(((UQ *) (c_ + 0x134))->p[0], o + 0x50);
      quatMul(*((float **) (c_ + 0x13C)), *((float **) (c_ + 0x13C)), (float *) (o + 0x10));
      quatNormalize(*((float **) (c_ + 0x13C)), *((float **) (c_ + 0x13C)));
      quatRotY(tmp, *((float **) (c_ + 0x13C)));
      if ((*((int *) (o + 0x48))) != 5)
      {
        vecScaleXYZ(tmp, tmp, -0.5f);
      }
      else
      {
        vecScaleXYZ(tmp, tmp, -0.5f);
      }
      vecAddXYZ(*((float **) (c_ + 0x134)), *((float **) (c_ + 0x134)), tmp);
    }
    while (0);
    quatPosToRot(*((float **) (lc + 0x134)), *((float **) (lc + 0x13C)), *((float **) (lc + 0x158)));
    updateVelocity(GetLayoutClass(*((void **) (o + 0x94))));
    done = 1;
  }
  if (!done)
  {
    UpdateLayoutClassPastGeometry(GetLayoutClass(*((void **) (o + 0x94))));
    updateVelocity(GetLayoutClass(*((void **) (o + 0x94))));
  }
}
#endif
