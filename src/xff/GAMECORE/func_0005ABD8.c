/* func_0005ABD8: Parked attempt, 180 diffs. Was dropped at 217 (structure and constants right; permuter draft). Swapping two declarations (sweep) took it to 180. Remaining: register allocation. */
#ifdef NONMATCHING

typedef float Vec4[4] __attribute__((aligned(16)));
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *GetCharacterClass(void *);
extern float GetPlaneSlopeDegree(void *);
extern float iosGetATan2fExact(float, float);
extern float adjustAnglePI(float);
extern void func_0005BD98(void *, float *, float *, void *, void *);
extern int func_0005A320(void *, float *, char *, float);
extern char *ScriptCtrlDef_SCRGoL;
extern char *ScriptCtrlDef_SCRGoR;
extern char *ScriptCtrlDef_SCRHorseWallStopL;
extern char *ScriptCtrlDef_SCRHorseWallStopR;
extern char *ScriptCtrlDef_SCRHorseTouchWallL;
extern char *ScriptCtrlDef_SCRHorseTouchWallR;
extern float RO_0017D4EC;
int func_0005ABD8(void *obj, void *plane, void *tgt, int skip, int flag, int *out, float *slot, char *ctrl, float f12, float f13, float f14, float f15, float f16, float *outDist, float *outAng)
{
  Vec4 v;
  float dist;
  float ang;
  char *cc = GetCharacterClass(obj);
  char *ai = GetSCRCharaAIWorkPtr(obj);
  float lim;
  float r;
  float a;
  float s;
  float t;
  float lo;
  int hit;
  int right;
  unsigned long d;
  *out = 0;
  lim = (*((float *) (cc + 0x400))) * 57.29578f;
  if (flag == 0)
  {
    skip = 1;
  }
  if (!(lim <= __builtin_fabsf(GetPlaneSlopeDegree(plane))))
  {
    return 0;
  }
  hit = 0;
  r = (*((float **) (ai + 0x41C4)))[1];
  if (skip != 0)
  {
    r = 0;
  }
  func_0005BD98(obj, &dist, &ang, tgt, plane);
  a = (0 <= ang) ? (ang - (1.5707963f - (r * 0.017453293f))) : (ang + (1.5707963f - (r * 0.017453293f)));
  *outDist = dist;
  *outAng = a;
  if (skip == 0)
  {
    if ((dist < f16) || (0.29999999f <= (*((float *) (ai + 0x41C8)))))
    {
      d = *((unsigned long *) (ctrl + 0x1C0));
      right = 1;
      if (((int) ((d >> (*((int *) (ScriptCtrlDef_SCRGoR + 4)))) & 1)) == 0)
      {
        right = 0;
        if (((int) ((d >> (*((int *) (ScriptCtrlDef_SCRGoL + 4)))) & 1)) == 0)
        {
          s = slot[2];
          if (__builtin_fabsf(s) <= (*((float **) (ai + 0x41C4)))[0])
          {
            if (0 < ang)
            {
              right = 1;
            }
          }
          else
          {
            right = 1;
            if (!(0 <= s))
            {
              hit = 1;
              right = 0;
            }
          }
        }
      }
      hit = 1;
      if (right != 0)
      {
        *((unsigned long *) (ctrl + 0x1C0)) = d | (1L << (*((int *) (ScriptCtrlDef_SCRHorseWallStopR + 4))));
      }
      else
      {
        *((unsigned long *) (ctrl + 0x1C0)) = d | (1L << (*((int *) (ScriptCtrlDef_SCRHorseWallStopL + 4))));
      }
      *out = hit;
    }
    else
      if (dist <= f14)
    {
      t = f15 * 0.017453293f;
      lo = t + (-3.1415926f);
      if ((ang <= lo) || ((3.1415926f - t) <= ang))
      {
        d = *((unsigned long *) (ctrl + 0x1C0));
        right = 0;
        if (((int) ((d >> (*((int *) (ScriptCtrlDef_SCRGoR + 4)))) & 1)) != 0)
        {
          right = 1;
        }
        else
          if (((int) ((d >> (*((int *) (ScriptCtrlDef_SCRGoL + 4)))) & 1)) == 0)
        {
          s = slot[2];
          if ((__builtin_fabsf(s) <= (*((float **) (ai + 0x41C4)))[0]) ? (lo <= ang) : (0 <= s))
          {
            right = 1;
          }
        }
        *((unsigned long *) (ctrl + 0x1C0)) = d | (1L << (*((int *) (((right != 0) ? (ScriptCtrlDef_SCRHorseWallStopR) : (ScriptCtrlDef_SCRHorseWallStopL)) + 4))));
        *out = hit;
      }
    }
  }
  if ((dist <= f12) && (hit == 0))
  {
    hit = 1;
    if ((skip == 0) && (dist <= f13))
    {
      t = (*((float **) (ai + 0x41C4)))[0x98 / 4] * 0.017453293f;
      if (t < a)
      {
        *((unsigned long *) (ctrl + 0x1C0)) |= 1L << (*((int *) (ScriptCtrlDef_SCRHorseTouchWallR + 4)));
        *out = hit;
      }
      else
        if (a < (-t))
      {
        *((unsigned long *) (ctrl + 0x1C0)) |= 1L << (*((int *) (ScriptCtrlDef_SCRHorseTouchWallL + 4)));
        *out = hit;
      }
    }
  }
  if (hit != 0)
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
                             : : "r"(v), "r"(cc + 0x470) : "memory");
    v[1] = 0;
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(v), "r"(v) : "memory");
    *((float *) (ai + 0x4224)) = adjustAnglePI(iosGetATan2fExact(v[0], v[2]) + a);
    func_0005A320(obj, slot, ctrl, a);
  }
  if (flag == 0)
  {
    *((float *) (ai + 0x4224)) = RO_0017D4EC;
  }
  return hit;
}

#endif
