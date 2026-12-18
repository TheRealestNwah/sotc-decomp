/* func_0007E608: Parked attempt, 133 diffs, same size. Archived draft (dropped at 135) plus edits from tools/sweep.py (empty asm / register pin). Remaining: register allocation and scheduling. */
#ifdef NONMATCHING

typedef int s128 __attribute__((mode(TI)));
typedef float Vec[4] __attribute__((aligned(16)));
extern unsigned long *GetCollisionDBAttributeAdr(void *surface);
extern void GetCollisionDBLastPointOnCurrentPlane(void *out, void *surface, void *p);
extern void GetCollisionDBEdgeInfo(void *out, void *surface);
extern void GetCollisionDBEdgeVertexPoint(void *out, void *surface, int index);
extern void CompletePlaneD(void *plane, void *point);
extern float GetPointDistanceFromPlane(void *plane, void *point);
extern int GetPlaneCrossPos(void *out, void *plane, void *a, void *b);
extern int GetCollisionEdgePointerOtherSideCollisionEdge(void *out, void *edge);
extern void *GetCollisionDBPlane(void *surface);
extern void charrootdyn_getEdgeEffectivityCheckRayPosition(void *, void *, void *, void *, void *, void *, void *, float);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern void MakeGeometryPointerCollisionEdgeInfo(int, void *, int, float);
extern float YUnitVector[];
extern float RO_0017E260[];
inline static void vsub(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void vadd(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void vcross(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void bary(void *a, void *b, void *p, float *ps, float *pt)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "lqc2 vf6, 0x0(%1)
"
                         "lqc2 vf7, 0x0(%2)
"
                         "vopmula.xyz ACC, vf5, vf6
"
                         "vopmsub.xyz vf8, vf6, vf5
"
                         "vsub.w vf8, vf8, vf8
"
                         "vopmula.xyz ACC, vf8, vf6
"
                         "vopmsub.xyz vf9, vf6, vf8
"
                         "vsub.w vf9, vf9, vf9
"
                         "vaddw.x vf10, vf0, vf0w
"
                         "vmul.xyz vf11, vf9, vf7
"
                         "vaddax.x ACC, vf0, vf11x
"
                         "vmadday.x ACC, vf10, vf11y
"
                         "vmaddz.x vf10, vf10, vf11z
"
                         "qmfc2.ni $2, vf10
"
                         "mtc1 $2, $f2
"
                         "vaddw.x vf10, vf0, vf0w
"
                         "vmul.xyz vf11, vf9, vf5
"
                         "vaddax.x ACC, vf0, vf11x
"
                         "vmadday.x ACC, vf10, vf11y
"
                         "vmaddz.x vf10, vf10, vf11z
"
                         "qmfc2.ni $2, vf10
"
                         "mtc1 $2, $f3
"
                         "div.s $f0, $f2, $f3
"
                         "vopmula.xyz ACC, vf8, vf5
"
                         "vopmsub.xyz vf9, vf5, vf8
"
                         "vsub.w vf9, vf9, vf9
"
                         "vaddw.x vf10, vf0, vf0w
"
                         "vmul.xyz vf11, vf9, vf7
"
                         "vaddax.x ACC, vf0, vf11x
"
                         "vmadday.x ACC, vf10, vf11y
"
                         "vmaddz.x vf10, vf10, vf11z
"
                         "qmfc2.ni $2, vf10
"
                         "mtc1 $2, $f2
"
                         "vaddw.x vf10, vf0, vf0w
"
                         "vmul.xyz vf11, vf9, vf6
"
                         "vaddax.x ACC, vf0, vf11x
"
                         "vmadday.x ACC, vf10, vf11y
"
                         "vmaddz.x vf10, vf10, vf11z
"
                         "qmfc2.ni $2, vf10
"
                         "mtc1 $2, $f3
"
                         "div.s $f1, $f2, $f3
"
                         "swc1 $f0, 0x0(%3)
"
                         "swc1 $f1, 0x0(%4)
"
                         : : "r"(a), "r"(b), "r"(p), "r"(ps), "r"(pt) : "$2", "$f0", "$f1", "$f2", "$f3", "memory");
}

inline static int ok(float *s, float *t)
{
  float m = -0.00002f;
  return (((*s) > m) && ((*t) > m)) && ((((*s) + (*t)) - 1.0f) < 0.00002f);
}

inline static float xzDist2(void *a, void *b)
{
  float f;
__asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "vmul.xz vf7, vf7, vf7
"
                         "vaddz.x vf7, vf7, vf7z
"
                         "qmfc2.ni $2, vf7
"
                         "mtc1 $2, %0
"
                         : "=f"(f)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
  return f;
}

inline static float fsqrt(float x)
{
  float r;
__asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
  return r;
}

inline static void vnormal(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "lqc2 vf6, 0x0(%1)
"
                         "vsub.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%2)
"
                         "lqc2 vf5, 0x0(%2)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%2)
"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

inline static void vlerp(void *out, void *a, void *b, float t)
{
__asm__ __volatile__("qmtc2.ni %3, vf7
"
                         "lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsubx.w vf8, vf0, vf7x
"
                         "vmulax.xyz ACC, vf5, vf7x
"
                         "vmaddw.xyz vf5, vf6, vf8w
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(out), "r"(a), "r"(b), "r"(t) : "memory");
}

inline static int hitEdge(s128 **vp, void *p, int i, void *hit, void *last, void *a, void *b)
{
  Vec v0;
  Vec e;
  Vec e2;
  Vec plane;
  Vec cross;
  Vec d;
  float s;
  float t;
  int r;
  GetCollisionDBEdgeVertexPoint(vp, p, i);
  *((s128 *) v0) = *vp[0];
  vsub(e, vp[1], v0);
  vcross(plane, e, YUnitVector);
  vadd(e2, e, RO_0017E260);
  CompletePlaneD(plane, v0);
  if (GetPointDistanceFromPlane(plane, b) > 0.0f)
  {
    if (GetPlaneCrossPos(cross, plane, b, last) || ((a != 0) && GetPlaneCrossPos(cross, plane, b, a)))
    {
      vsub(d, cross, v0);
      bary(e, e2, d, &s, &t);
      r = ok(&s, &t);
      if (!r)
      {
        bary(e2, RO_0017E260, d, &s, &t);
        r = ok(&s, &t);
      }
      if (r)
      {
        *((s128 *) hit) = *((s128 *) cross);
        return 1;
      }
      return 0;
    }
    return 0;
  }
  return 0;
}

int func_0007E608(int geom, int *col, void *a, void *b)
{
  Vec edges[3];
  float *new_var2;
  Vec last;
  Vec hit;
  s128 *vp[2];
  int n;
  char *p;
  char *edge;
  int i;
  Vec *new_var;
  int r;
  unsigned long attr;
  unsigned long m1;
  unsigned long m2;
  float f;
  void *pl;
  s128 *p0;
  s128 *p1;
  new_var = edges;
  n = col[0];
  if (col[1] < n)
  {
    n = col[1];
  }
  if (n != 0)
  {
    p = (char *) col[3];
    while ((n--) != 0)
    {
      if ((*((int *) p)) != 0)
      {
        attr = *GetCollisionDBAttributeAdr(p);
        m1 = attr & (0xF800UL << 20);
        m2 = attr & (0xFE00UL << 38);
        if ((m1 == (0xA000UL << 20)) || (m2 == (0x8C00UL << 38)))
        {
          edge = (char *) new_var;
          GetCollisionDBLastPointOnCurrentPlane(last, p, a);
          GetCollisionDBEdgeInfo(new_var, p);
          for (i = 0; i < 3; i++, edge += 0x10)
          {
            if ((*((int *) (edge + 0xC))) == 0)
            {
              continue;
            }
            r = hitEdge(vp, p, i, hit, last, a, b);
            if (r == 0)
            {
              continue;
            }
            {
              Vec other;
              Vec dir;
              Vec r0;
              Vec r1;
              Vec r2;
              char clip[0x50];
              p0 = vp[0];
              p1 = vp[1];
              f = 1.0f - fsqrt(xzDist2(hit, p0) / xzDist2(p1, p0));
              if (GetCollisionEdgePointerOtherSideCollisionEdge(other, edge))
              {
                pl = GetCollisionDBPlane(p);
                vnormal(dir, p1, p0);
                new_var2 = r2;
                vlerp(hit, p0, p1, f);
                charrootdyn_getEdgeEffectivityCheckRayPosition(r0, r1, new_var2, pl, GetCollisionDBPlane(other), hit, dir, 0.1f);
                __asm__ volatile("");
                if (ClipCollisionFinder(clip, r1, r0, col))
                {
                  continue;
                }
                if (ClipCollisionFinder(clip, r0, r2, col))
                {
                  continue;
                }
              }
              MakeGeometryPointerCollisionEdgeInfo(geom, edge, 0, f);
              return 1;
            }
          }

        }
      }
      p += 8;
    }

  }
  return 0;
}

#endif
