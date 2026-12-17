/* Path-follow state entry: when o+0x38 changes, resets the per-state fields and sets up the state (1: path points from o+0xB0 along o+0xC0 scaled by -o+0x7C, plus the AI_GetAccel curve; 2: func_00045F40; 3/7: zero the 0x1B0..0x240 work area; 4: func_00045A20 towards the layout position; 5-10: timers). Two function-level Vec4 slots are shared by states 1 and 4 (frame 0x70); b is a plain s128 so its address isn't CSE'd across calls. Needs -fno-strict-aliasing. */

typedef int s128 __attribute__((mode(TI)));
typedef union 
{
  s128 q;
  float f[4];
} Vec4;
typedef union 
{
  float f[4];
  s128 q;
} Vec4F;
typedef struct 
{
  char pad[0x190];
  float dt;
} GcGlobal;
extern GcGlobal gcGlobalVar;
extern Vec4 ZUnitVectorInv;
extern Vec4 ZeroVector;
extern char *GetLayoutClass(int);
extern void func_00044BD0(void *);
extern void func_000456D8(char *, void *, void *);
extern void func_00045F40(char *, char *);
extern float func_00045A20(char *, char *, void *, float, float);
extern void func_00044D08(char *, char *);
extern void AI_GetAccelA3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelB3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetAccelC3XYZ(void *, void *, void *, void *, void *, void *, float);
inline static void rotate(void *v, void *q)
{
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(q) : "memory");
}

inline static void vadd3(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void normalize(void *v)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

inline static void vsub4(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static float vlen(void *v)
{
  float d;
__asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
  return d;
}

inline static void vscale4(void *out, void *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

inline static void vadd4(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vadd.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void vzero(void *v)
{
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

inline static void vscale4_nm(void *out, void *v, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "qmtc2.ni %2, vf6
"
                         "vmulx.xyzw vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(v), "r"(s));
}

static void func_00047570(char *o)
{
  Vec4 a;
  s128 b;
  if ((*((int *) (((char *) o) + 0x38))) == (*((int *) (((char *) o) + 0x3C))))
  {
    return;
  }
  *((int *) (((char *) o) + 0x48)) = 0;
  switch (*((int *) (((char *) o) + 0x38)))
  {
    case 1:
    {
      char *w;
      float t;
      s128 *src;
      s128 *dst;
      int i;
      float h;
      *((int *) (((char *) o) + 0x98)) = 0;
      *((int *) (((char *) o) + 0x8C)) = 1;
      *((int *) (((char *) o) + 0x9C)) = 0;
      *((int *) (((char *) o) + 0x94)) = 0;
      *((int *) (((char *) o) + 0x90)) = 0;
      *((int *) (((char *) o) + 0x88)) = 0;
      w = o + 0x100;
      func_00044BD0(w);
      *((int *) (((char *) o) + 0x4C)) = 0;
      *((int *) (((char *) o) + 0x80)) = 2;
      *((float *) (((char *) o) + 0x354)) = (*((float *) (((char *) o) + 0x350)) = 0.1f);
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      a.q = *((s128 *) (((char *) o) + 0xC0));
      *((float *) (((char *) o) + 0x358)) = 0.0f;
      *((float *) (((char *) o) + 0x35C)) = 0.0f;
      *((float *) (((char *) o) + 0x360)) = 0.0f;
      src = *((s128 **) (o + 0x70));
      dst = *((s128 **) (o + 0x74));
      vscale4(&a, &a, -(*((float *) (((char *) o) + 0x7C))));
      h = 0.5f;
      *src = *((s128 *) (((char *) o) + 0xB0));
      ((float *) src)[3] = h;
      i = 1;
      goto check;
      loop:
    vadd4(src, src - 1, &a);

      ((float *) src)[3] = h;
      i++;
      check:
    *(dst++) = *(src++);

      if (i < (*((int *) (((char *) o) + 0x84))))
    {
      goto loop;
    }
      *((s128 *) (((char *) w) + 0x30)) = *((s128 *) (((char *) o) + 0xC0));
      *((s128 *) (((char *) w) + 0x50)) = *((s128 *) (((char *) o) + 0xB0));
      vzero(o + 0x170);
      func_000456D8(o, o + 0x160, &b);
      vscale4(o + 0x140, &b, 2.0f);
      *((s128 *) (((char *) w) + 0x80)) = *((s128 *) (((char *) o) + 0xB0));
      *((s128 *) (((char *) w) + 0x90)) = ZeroVector.q;
      t = *((float *) (((char *) o) + 0x44));
      *((float *) (((char *) w) + 0xA0)) = t;
      *((float *) (((char *) w) + 0xA4)) = gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)));
      if (t < (gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)))))
    {
      *((float *) (((char *) w) + 0xA0)) = gcGlobalVar.dt * (*((float *) (((char *) o) + 0x350)));
    }
      {
        register char *a5 __asm__("$9") = o + 0x170;
      AI_GetAccelC3XYZ(o + 0x120, o + 0x130, o + 0x140, o + 0x150, o + 0x160, a5, *((float *) (((char *) w) + 0xA0)));
      }
      AI_GetAccelA3XYZ(w, o + 0x130, o + 0x150, o + 0x160, o + 0x170, o + 0x120, *((float *) (((char *) w) + 0xA0)));
      AI_GetAccelB3XYZ(o + 0x110, o + 0x130, o + 0x140, o + 0x150, o + 0x160, o + 0x120, *((float *) (((char *) w) + 0xA0)));
      *((s128 *) (((char *) o) + 0x310)) = *((s128 *) (((char *) o) + 0x180));
      break;
    }

    case 2:
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      func_00045F40(o, o + 0x100);
      return;

    case 3:
    {
      char *p;
      *((int *) (((char *) o) + 0x88)) = 1;
      if (*((int *) (((char *) o) + 0x8C)))
    {
      *((int *) (((char *) o) + 0x90)) = *((int *) (((char *) o) + 0x340));
    }
      *((float *) (((char *) o) + 0x350)) = 3.0f;
      *((float *) (((char *) o) + 0x35C)) = 3.0f;
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      func_00044D08(o, o + 0x100);
      p = o + 0x1B0;
      vzero(p);
      vzero(o + 0x1C0);
      vzero(o + 0x1D0);
      vzero(o + 0x1E0);
      vzero(o + 0x1F0);
      vzero(o + 0x200);
      vzero(o + 0x210);
      vzero(o + 0x220);
      vzero(o + 0x230);
      vzero(o + 0x240);
      *((float *) (((char *) p) + 0xA0)) = 0.0f;
      *((float *) (((char *) p) + 0xA4)) = 0.0333667f;
      *((s128 *) (((char *) o) + 0x190)) = *((s128 *) (((char *) o) + 0x330));
      *((s128 *) (((char *) o) + 0x180)) = *((s128 *) (((char *) o) + 0x320));
      break;

    }
    case 4:
    {
      char *w4 = o + 0x100;

      *((float *) (((char *) o) + 0x350)) = 3.0f;
      *((float *) (((char *) o) + 0x35C)) = 3.0f;
      a.q = *((s128 *) (o + 0x180));
      b = *(*((s128 **) (GetLayoutClass(*((int *) (((char *) o) + 8))) + 0x134)));
      *((float *) (((char *) o) + 0x44)) = func_00045A20(o, w4, &b, 2.0f, 3.0f);
      a.q = *((s128 *) (o + 0x180));
      break;
    }
    case 5:
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      *((float *) (((char *) o) + 0x44)) = 5.0f;
      *((int *) (((char *) o) + 0x8C)) = 0;
      *((float *) (((char *) o) + 0x360)) = 0.0f;
      *((float *) (((char *) o) + 0x35C)) = 0.0f;
      *((float *) (((char *) o) + 0x358)) = vlen(o + 0x330) * (*((float *) (((char *) o) + 0x354)));
      break;

    case 6:
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      *((float *) (((char *) o) + 0x44)) = *((float *) (((char *) o) + 0x1A0));
      break;

    case 7:
    {
      char *p;
      *((float *) (((char *) o) + 0x44)) = *((float *) (((char *) o) + 0x1A0));
      *((float *) (((char *) o) + 0x350)) = 1.0f;
      func_00044D08(o, o + 0x100);
      p = o + 0x1B0;
      vzero(p);
      vzero(o + 0x1C0);
      vzero(o + 0x1D0);
      vzero(o + 0x1E0);
      vzero(o + 0x1F0);
      vzero(o + 0x200);
      vzero(o + 0x210);
      vzero(o + 0x220);
      vzero(o + 0x230);
      vzero(o + 0x240);
      *((float *) (((char *) p) + 0xA0)) = 0.0f;
      *((float *) (((char *) p) + 0xA4)) = 0.0333667f;
      *((s128 *) (((char *) o) + 0x190)) = *((s128 *) (((char *) o) + 0x330));
      *((s128 *) (((char *) o) + 0x180)) = *((s128 *) (((char *) o) + 0x320));
      break;

    }
    case 8:
      break;

    case 9:
      *((float *) (((char *) o) + 0x44)) = 0.0f;
      break;

    case 10:
      *((float *) (((char *) o) + 0x44)) = 3.0f;
      break;

  }

}
