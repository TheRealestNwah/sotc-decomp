/* Small bat AI step: picks the control mode, updates the bat's axes, and every time the old target is reached (or the character asks for it) picks a new random target around the player layout. */

typedef int s128 __attribute__((mode(TI)));
typedef union 
{
  s128 q;
  float f[4];
} Vec4;
extern Vec4 ZeroVector;
extern char YUnitVector[];
extern char ZUnitVector[];
extern void *isysGetThisSubThread(void);
extern void *GetCharacterClass(void *);
extern void *GetLayoutClass(void *);
extern float AI_GetTimeOfCurrMotion(void *, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float iosGetRandom(void);
extern float iosGetSinf(float);
extern float iosGetCosf(float);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(void *, float);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern int ControlMode_BAT_DEFAULT;
extern int ControlMode_BAT_FLY;
extern int ControlMode_BAT_DEATH;
extern void func_0009D3C8(char *);
extern void func_0009DA40(char *, void *);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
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

inline static void conj(Vec4 *out, Vec4 *q)
{
__asm__ __volatile__("lqc2 vf11, 0x0(%1)
vsubw.x vf5, vf0, vf0w
vmulx.xyz vf11, vf11, vf5x
sqc2 vf11, 0x0(%0)" : : "r"(out), "r"(q) : "memory");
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

inline static void normalizeXYZ(Vec4 *output, Vec4 *input)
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
  GetDifferencialQuaternionWithNoRegularize(&q, ZUnitVector, o + 0xC0, YUnitVector);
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
  quatRotateVector((Vec4 *) (o + 0x170), *((Vec4 **) (selfl + 0x13C)), (Vec4 *) ZUnitVector);
  quatRotateVector((Vec4 *) (o + 0x160), *((Vec4 **) (selfl + 0x13C)), (Vec4 *) YUnitVector);
  ((Vec4 *) (o + 0x180))->q = ((Vec4 *) (o + 0x170))->q;
  ((Vec4 *) (o + 0x180))->f[1] = 0.0f;
  normalizeXYZ((Vec4 *) (o + 0x180), (Vec4 *) (o + 0x180));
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
