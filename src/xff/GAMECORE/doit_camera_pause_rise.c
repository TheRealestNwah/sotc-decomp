/* doit_camera_pause_rise: Parked attempt, 53 diffs, same size (67 before s was pinned to $s1). Permuter draft plus one empty asm (sweep). Remaining: the Original computes the matrix address fresh (v1, then s0) around the quaternion-to-matrix asm where ours keeps it in a saved register, and the interp calls load their float arguments in a different order. */
#ifdef NONMATCHING

typedef float Vec4[4] __attribute__((aligned(16)));
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern struct 
{
  char pad[0x170];
  float speed;
} gcGlobalVar;
extern float RO_00181008;
extern void *memset(void *, int, unsigned int);
extern float func_000D8C70(void *);
extern float func_000D8CE8(void *);
extern void func_000D8D60(float *, void *);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);
extern void iosApplyRotMatrix(float *, float *, float *);
extern void CAM_get_camera_position_by_look_at(float *, float *, float *, float);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, float *, float *);
extern void set_camera_parameter_cameraman(void *, float *, float *, float *, float);
typedef struct 
{
  int state;
  float time;
  char pad08[0x18];
  Vec4 look;
  float f30;
  float f34;
  float f38;
  char pad3C[4];
  float f40;
  float f44;
  float f48;
} PauseRise;
inline static void quatToMatrix(Vec4 *m, float *q)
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
                         : "+r"(m) : "r"(q) : "memory");
__asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m[3]) : "memory");
}

inline static void vecSub(float *dst, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

inline static void vecScale(float *dst, float *src, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

inline static void vecAdd(float *dst, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

void doit_camera_pause_rise(PauseRise *s_, int *g, void *arg)
{
  register PauseRise *s asm("$17") = s_;
  Vec4 pos;
  Vec4 fwd;
  Vec4 up;
  Vec4 dir;
  Vec4 quat;
  Vec4 m[4];
  Vec4 rot;
  Vec4 tgt;
  Vec4 tmp;
  float dist;
  float a;
  float b;
  float len;
  len = 4.5f;
  dist = len;
  memset(rot, 0, 16);
  memset(tgt, 0, 16);
 do { if (s->state == 0) { s->time = 0.0f; } else { s->time += gcGlobalVar.speed; } a = func_000D8C70(s); b = func_000D8CE8(s); len = GAMEUTIL_get_interp_value(100.0f, s->f40, a); func_000D8D60(tgt, s); rot[0] = GAMEUTIL_get_interp_yaw(s->f30, tgt[0], a); rot[1] = GAMEUTIL_get_interp_pitch(s->f34, tgt[1], a); rot[2] = GAMEUTIL_get_interp_yaw(s->f38, tgt[2], b); GetQuaternionByEulerYXZ(quat, -rot[1], rot[0], rot[2]); quatToMatrix(m, quat); iosApplyRotMatrix(fwd, m[0], ZUnitVector); iosApplyRotMatrix(up, m[0], YUnitVector); } while (0);
  CAM_get_camera_position_by_look_at(pos, fwd, s->look, len);
  __asm__ volatile("");
  vecSub(dir, pos, s->look);
  dir[1] = 0.0f;
  if ((GAMEUTIL_check_and_get_normalize_vector(dir, &dist, dir) == 1) && (dist > s->f44))
  {
    vecSub(tmp, pos, s->look);
    vecScale(tmp, tmp, s->f44 / dist);
    vecAdd(pos, s->look, tmp);
  }
  set_camera_parameter_cameraman(arg, pos, fwd, up, s->f48);
  if ((s->state == 2) && (RO_00181008 <= s->time))
  {
    s->state = 0;
  }
}

#endif
