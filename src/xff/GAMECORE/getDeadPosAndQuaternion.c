/* Parked attempt: full length (237 words), 32 differing words (was 55), with no forced stack variable or barrier. The retry is a goto (as a do/while pass gets a register and outQ is spilled), ps, found and pass are declared in spill slot order and assigned pass first, and the outPos copy goes through a union so the layout rotation pointer is reloaded after it. Remaining: best and radius swap $f21/$f22, and the order of the hoisted constants before the angle loop. */
#ifdef NONMATCHING

typedef int s128 __attribute__((mode(TI)));
typedef struct 
{
  int n;
} DeadList;
typedef struct 
{
  char pad0[0x1C];
  DeadList *dead;
  char pad20[0x4];
} Area;
typedef struct 
{
  Area area[4];
  char pad90[0x0];
} PathSetHead;
typedef struct 
{
  char pad0[0x90];
  int n;
  char pad94[0x4];
} PathSet;
extern PathSet B_001A57E8[];
typedef union { s128 q; float f[4]; } QV;
extern float RO_001812E8;
extern char *GetLayoutClass(int);
extern char *getDeadPointData(DeadList *, int);
extern int getPathColiGroupByType(int);
extern void *func_000FAEC8(char *);
extern int func_000FACB0(void *, void *, void *, int, void *, void *);
extern int pathJudgeFunc();
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
inline static void quatDir(void *out, void *q)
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
                         : : "r"(out), "r"(q) : "memory");
}

inline static float distSq(void *a, void *b)
{
  float r;
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
  return r;
}

inline static float dot(void *a, void *b)
{
  float r;
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
  return r;
}

int getDeadPosAndQuaternion(int layout, char *g, s128 *outPos, s128 *outQ, int id, float radius)
{
  float best;
  PathSet *ps;
  char *found;
  int pass;
  char *cls;
  int i;
  unsigned int j;
  Area *a;
  char *pt;
  float d;
  int ok;
  s128 tmp[5];
  best = RO_001812E8;
  pass = 2;
  found = 0;
  ps = &B_001A57E8[*((int *) (g + 0x3C50))];
  cls = GetLayoutClass(layout);
retry:
  {
    for (i = 0; i < ps->n; i++)
    {
      a = (Area *) ps + i;
      if (a->dead == 0)
      {
        continue;
      }
      for (j = 0; j < a->dead->n;)
      {
        pt = getDeadPointData(a->dead, j);
        d = distSq(*((void **) (cls + 0x134)), pt);
        j++;
        if (((d < best) && (d < (radius * radius))) && (id == (*((short *) (pt + 0x18)))))
        {
          ok = 0;
          if ((pass != 2) || (func_000FACB0(tmp, *((void **) (cls + 0x134)), pt, getPathColiGroupByType(*((int *) (g + 0x3C50))), func_000FAEC8(g), pathJudgeFunc) == 0))
          {
            ok = 1;
          }
          if (ok)
          {
            found = pt;
            best = d;
          }
        }
      }

    }

    if (found != 0)
    {
      short *ang;
      int k;
      int first;
      ((QV *) outPos)->q = ((QV *) found)->q;
      first = 0;
      *outQ = *(*((s128 **) (cls + 0x13C)));
      quatDir(&tmp[0], *((void **) (cls + 0x13C)));
      ang = (short *) (found + 0x10);
      for (k = 3; k >= 0; k--, ang++)
      {
        float deg;
        if ((*ang) == (-1))
        {
          continue;
        }
        deg = *ang;
        if (180.0f < deg)
        {
          deg += -360.0f;
        }
        GetQuaternionByDegEulerYXZ(&tmp[1], 0.0f, deg, 0.0f);
        if (first == 0)
        {
          first = 1;
          *outQ = tmp[1];
        }
        else
        {
          quatDir(&tmp[2], outQ);
          quatDir(&tmp[3], &tmp[1]);
          if (dot(&tmp[2], &tmp[0]) < dot(&tmp[3], &tmp[0]))
          {
            *outQ = tmp[1];
          }
        }
      }

      return 1;
    }
  }
  if ((--pass) > 0)
    goto retry;
  return 0;
}
#endif
