/* func_0005ABD8: Parked attempt, 8 diffs (was 180), same size, built with -fno-strict-aliasing. Rewritten on the shape of func_0005A750: the AI work pointer is fetched before the character class, the skip override comes after *out = 0, the slope limit is computed inside the test, each wall-stop arm sets hit, the control word and *out itself (cross-jumping merges them as in the Original), the second side test is a nested if, and the touch-wall angle is a block local. A permuter variant that wraps the first a assignment in a bogus if (slot) scores 1 but is not kept (it changes meaning). Remaining: tgt and skip swap $s5/$s6 (7 words), and the final flag test is a bnez where the Original has bnel. tgt ranks 0.0606 against 0.0622 for skip, one instruction too long. A second permuter run found nothing. */
#ifdef NONMATCHING

typedef float Vec4[4] __attribute__((aligned(16)));
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *GetCharacterClass(void *);
extern float GetPlaneSlopeDegree(void *);
extern float iosGetATan2fExact(float, float);
extern float adjustAnglePI(float);
extern void func_0005BD98(void *, float *, float *, void *, void *);
extern int func_0005A320(void *, float, float *, char *);
typedef struct {
    int pad0;
    int status;
} ScriptCtrlDef;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGoR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseWallStopL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseWallStopR;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTouchWallL;
extern ScriptCtrlDef *ScriptCtrlDef_SCRHorseTouchWallR;
extern float RO_0017D4EC;
#define BIT(d, def) ((int)(((d) >> (def)->status) & 1))
#define DEG 0.017453293f
int func_0005ABD8(void *obj, void *plane, void *tgt, int skip, int flag, int *out, float *slot, char *ctrl, float f12, float f13, float f14, float f15, float f16, float *outDist, float *outAng)
{
  Vec4 v;
  float dist;
  float ang;
  char *ai = GetSCRCharaAIWorkPtr(obj);
  char *cc = GetCharacterClass(obj);
  float r;
  float a;
  float s;
  float t;
  float lo;
  int hit;

  *out = 0;
  if (flag == 0)
    skip = 1;
  if (!(*(float *)(cc + 0x400) * 57.29578f <= __builtin_fabsf(GetPlaneSlopeDegree(plane))))
    return 0;
  hit = 0;
  r = (*(float **)(ai + 0x41C4))[1];
  if (skip != 0)
    r = 0;
  func_0005BD98(obj, &dist, &ang, tgt, plane);
  if (0 <= ang)
    a = ang - (1.5707963f - r * DEG);
  else
    a = ang + (1.5707963f - r * DEG);
  *outDist = dist;
  *outAng = a;
  if (skip == 0) {
    if (dist < f16 || 0.29999999f <= *(float *)(ai + 0x41C8)) {
      unsigned long d;
      int right;

      d = *(unsigned long *)(ctrl + 0x1C0);
      if (BIT(d, ScriptCtrlDef_SCRGoR))
        right = 1;
      else if (BIT(d, ScriptCtrlDef_SCRGoL))
        right = 0;
      else {
        s = slot[2];
        if (__builtin_fabsf(s) <= (*(float **)(ai + 0x41C4))[0]) {
          if (0 < ang)
            right = 1;
          else
            right = 0;
        } else {
          if (0 <= s)
            right = 1;
          else
            right = 0;
        }
      }
      if (right != 0) {
        hit = 1;
        *(unsigned long *)(ctrl + 0x1C0) = d | (1L << ScriptCtrlDef_SCRHorseWallStopR->status);
        *out = hit;
      } else {
        hit = 1;
        *(unsigned long *)(ctrl + 0x1C0) = d | (1L << ScriptCtrlDef_SCRHorseWallStopL->status);
        *out = hit;
      }
    } else if (dist <= f14) {
      t = f15 * DEG;
      lo = t + -3.1415926f;
      if (ang <= lo || 3.1415926f - t <= ang) {
        unsigned long d;
        int right;

        d = *(unsigned long *)(ctrl + 0x1C0);
        right = 0;
        if (BIT(d, ScriptCtrlDef_SCRGoR))
          right = 1;
        else if (!BIT(d, ScriptCtrlDef_SCRGoL)) {
          s = slot[2];
          if (__builtin_fabsf(s) <= (*(float **)(ai + 0x41C4))[0]) {
            if (lo <= ang)
              right = 1;
          } else {
            if (0 <= s)
              right = 1;
          }
        }
        if (right != 0) {
          hit = 1;
          *(unsigned long *)(ctrl + 0x1C0) = d | (1L << ScriptCtrlDef_SCRHorseWallStopR->status);
          *out = hit;
        } else {
          hit = 1;
          *(unsigned long *)(ctrl + 0x1C0) = d | (1L << ScriptCtrlDef_SCRHorseWallStopL->status);
          *out = hit;
        }
      }
    }
  }
  if (dist <= f12 && hit == 0) {
    hit = 1;
    if (skip == 0 && dist <= f13) {
      float u = (*(float **)(ai + 0x41C4))[0x98 / 4] * DEG;

      if (u < a) {
        *(unsigned long *)(ctrl + 0x1C0) |= 1L << ScriptCtrlDef_SCRHorseTouchWallR->status;
        *out = hit;
      } else if (a < -u) {
        *(unsigned long *)(ctrl + 0x1C0) |= 1L << ScriptCtrlDef_SCRHorseTouchWallL->status;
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
    func_0005A320(obj, a, slot, ctrl);
  }
  if (flag == 0)
  {
    *((float *) (ai + 0x4224)) = RO_0017D4EC;
  }
  return hit;
}

#endif
