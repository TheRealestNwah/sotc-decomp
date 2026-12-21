/* Parked: 48 diffs with -fno-strict-aliasing (config/ee_cflags.json), same size. Sets up the
   fallen-leaf effect work: leaves are scattered either in a circle (AI_GetRandomCircleOfsXZ plus
   the base position through VU0) or on a jittered grid, each with a random angle, sin/cos and
   two random factors (initLeaf), then the groups after the leaves are cleared and chained
   through +0x38. base and row are one-element s128 arrays so they sit at sp+0 and sp+0x10 in
   memory; w[1] is read once for both grp and leaf; the circle loop's count goes in i and its
   counter in n (the Original shares registers with the grid loop's i). Statement order is
   from a permuter run. Remaining: the group loop's next link is a movn in the C but a branch
   in the Original, and register choices in the grid loop. */
#ifdef NONMATCHING

typedef int s128 __attribute__((mode(TI)));
#define I(b, o) (*(int *)((char *)(b) + (o)))
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define Q(b, o) (*(s128 *)((char *)(b) + (o)))
extern int *getSpecialEffectObjWork(void *);
extern void func_00052EA8(void *, void *);
extern void AI_GetRandomCircleOfsXZ(void *, float, float);
extern float iosGetRandom(void);
extern void iosGetSinCosf(void *, float);
inline static void zeroVec(void *p)
{
__asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory");
}

inline static void initLeaf(char *l, int *w)
{
  float a;
  char *q;
  a = iosGetRandom() * 6.2831853f;
  F(l, 0x1C) = a;
  iosGetSinCosf(l + 0x30, a);
  zeroVec(l + 0x50);
  q = l + 0x60;
  zeroVec(q);
  I(q, 0x10) = 0;
  I(q, 0x14) = 0;
  I(q, 0x18) = 1;
  I(l, 0x8) = 0;
  I(l, 0xC) = 0;
  I(l, 0x14) = 0;
  F(l, 0x10) = 1.0f;
  I(l, 0x18) = 0;
  Q(l, 0x40) = Q(l, 0x20);
  F(l, 0x4) = iosGetRandom();
  I(l, 0x0) = w[0];
  F(l, 0x8) = iosGetRandom();
}

void fallenLeafInit(char *obj)
{
  int *w = getSpecialEffectObjWork(obj);
  char *s6 = ((char *) w) + 0x10;
  char *leaf;
  char *grp;
  char *a;
  char *g;
  char *v;
  char *next;
  s128 base[1];
  s128 row[1];
  int i;
  int j;
  int n;
  float r0;
  float r1;
  w[1] = (int) (((char *) w) + 0x170);
  w[0] = (int) s6;
  func_00052EA8(s6, obj);
  grp = ((char *) w[1]) + ((I(s6, 0xF4)) << 7);
  leaf = (char *) w[1];
  w[2] = (int) grp;
  a = *((char **) (obj + 0x1C));
  base[0] = Q(obj, 0x20);
  if ((I(a, 0x30)) != 0)
  {
    n = I(a, 0x3C);
    r1 = F(a, 0x38);
    r0 = F(a, 0x34);
    for (i = 0; i < n; i++)
    {
      char *p = leaf + 0x20;
      AI_GetRandomCircleOfsXZ(p, r0, r1);
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vadd.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%1)\n"
                                 : : "r"(base), "r"(p) : "memory");
      initLeaf(leaf, w);
      leaf += 0x80;
    }

  }
  else
  {
    ((float *) base)[0] -= (F(*(char **)(obj + 0x1C), 0x20)) * 0.5f;
    ((float *) base)[2] -= (F(*(char **)(obj + 0x1C), 0x24)) * 0.5f;
    for (j = 0; j < (I(*(char **)(obj + 0x1C), 0x2C)); j++)
    {
      row[0] = base[0];
      for (i = 0; i < (I((a = *((char **) (obj + 0x1C))), 0x28)); i++)
      {
        Q(leaf, 0x20) = row[0];
        F(leaf, 0x20) += iosGetRandom() * (F(*(char **)(obj + 0x1C), 0x20));
        F(leaf, 0x28) += iosGetRandom() * (F(*(char **)(obj + 0x1C), 0x24));
        initLeaf(leaf, w);
        leaf += 0x80;
      }

    }

  }
  g = s6 + 0x120;
  v = grp;
  I(g, 4) = (int) v;
  for (i = 0; i < (I(g, 0)); v = next)
  {
    zeroVec(v);
    I(v, 0x38) = 0;
    next = v + 0x40;
    I(v, 0x20) = 0;
    I(v, 0x24) = 0;
    I(v, 0x28) = 0;
    I(v, 0x30) = 0;
    I(v, 0x2C) = 0;
    if ((i++) < ((I(g, 0)) - 1))
    {
      I(v, 0x38) = (int) next;
    }
    else
    {
      I(v, 0x38) = 0;
    }
  }

}
#endif
