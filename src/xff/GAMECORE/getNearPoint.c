/* getNearPoint: Parked attempt, 18 diffs with -fno-strict-aliasing (25 before; the empty do-while ahead of the mode == 1 tail stores is from the permuter), same size. Remaining: prologue store scheduling (two separate -1 constants, list+4 early), point loaded before area in the found block, v0/v1 swaps in the loop increment and the return. */
#ifdef NONMATCHING

typedef struct 
{
  float x;
  float y;
  float z;
  float w;
} Vec4 __attribute__((aligned(16)));
typedef struct 
{
  short area;
  short point;
  int pad;
} PointRef;
typedef struct 
{
  unsigned int n;
  PointRef e[1];
} PointList;
extern int func_000FA870(char *, int, int, Vec4 *, int, int, int, int *);
extern int func_000FAD88(char *, Vec4 *, Vec4 *);
extern int func_000FAF18(char *, Vec4 *, int, int, float *, int *, int *, float);
extern Vec4 *getPointDataByAreaIdx(char *, int, int);
extern const float RO_001812D8;
inline static float distanceXYZ(Vec4 *a, Vec4 *b)
{
  float len;
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(a), "r"(b) : "$2");
  return len;
}

int getNearPoint(char *w, int mode, int *outArea, int *outPoint, PointList *list, Vec4 *pos, int arg6, int arg7)
{
  struct 
  {
    int cnt;
    float dist;
    int area;
    int point;
    int arg6;
    unsigned int i;
  } s;
  PointRef *p;
  PointRef *e;
  Vec4 *pt;
  float best;
  s.area = -1;
  e = list->e;
  best = RO_001812D8;
  *outArea = (s.point = -1);
  *outPoint = -1;
  s.arg6 = arg6;
  s.cnt = 0;
  if (e != 0)
  {
    s.dist = best;
    p = e;
    for (s.i = 0; s.i < list->n; s.i++, p++)
    {
      {
        if (func_000FA870(w, p->area, p->point, pos, mode, s.arg6, arg7, &s.cnt) == 0)
        {
          goto next;
        }
        pt = getPointDataByAreaIdx(w, p->area, p->point);
        if (arg7 != 0)
        {
          goto found;
        }
        if (func_000FAD88(w, pos, pt) == 0)
        {
          if ((mode == 1) && (func_000FAF18(w, pos, p->area, p->point, &s.dist, &s.area, &s.point, *((float *) (w + 0x3B4))) != 0))
          {
            goto found;
          }
          if (mode != 0)
          {
            goto unset;
          }
          found:
          *outArea = p->area;

          *outPoint = p->point;
          return 1;
        }
        if (mode != 0)
        {
          goto unset;
        }
        if (pt == 0)
        {
          goto next;
        }
        if (best == RO_001812D8)
        {
          s.area = p->area;
          s.point = p->point;
          best = distanceXYZ(pt, pos);
          goto next;
        }
        if ((best + (*((float *) (w + 0x3C0)))) < distanceXYZ(pt, pos))
        {
          *outArea = s.area;
          *outPoint = s.point;
          return 1;
        }
        goto next;
        unset:
        if ((s.area == (-1)) || (s.point == (-1)))
        {
          s.area = p->area;
          s.point = p->point;
        }

        next:
        if ((*((int *) (w + 0x3BC))) <= s.cnt)
        {
          break;
        }

      }
    }

    if (best != RO_001812D8)
    {
      done:
      *outArea = s.area;

      *outPoint = s.point;
      return 1;
    }
  }
  if (mode == 1)
  {
    if ((s.area != (-1)) && (s.point != (-1)))
    {
      do { } while (0);
      *outArea = s.area;
      *outPoint = s.point;
      return 1;
    }
    return 0;
  }
  return 0;
}

#endif
