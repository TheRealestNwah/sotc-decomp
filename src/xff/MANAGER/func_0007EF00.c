#ifdef NONMATCHING
/* Parked: 6 diffs, same length (141 words incl. the func_0007F100 tail). The dld decode uses func_00081388's ternary helper, and the second loop rereads w+0x3FC in its condition. Recovered: for each active entry (stride 0x80, state at +0x44 != -2) whose resource key (ref at entry+4 -> +8) equals the requested key, call the static func_0007E9B8 with the matched entry's data; the share factor is 1/activeCount when w+0x418 is set. Uses the dld reference decode (0x3FFFF offset, DldSysUndefSymbol) like func_00081388. Reading the table through an inline address helper, a copy of it for both loop starts, and computing t3 before t2 give the Original's copy registers (a2/a3). Remaining: table and n load in swapped order in the prologue, and f14 loads before t2 instead of after it. */

extern void *DldSysUndefSymbol;
typedef struct DldType {
    char pad[0xC];
    int size;
} DldType;
typedef struct DldTable {
    char pad[8];
    DldType *type;
    int count;
    char *data;
} DldTable;
static inline char *fieldAddr(char *w)
{
  return w + 0x30C;
}

static inline char *resourceData(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

extern void func_0007E9B8(int, int, int, void *, void *, void *, void *, void *, int, int, int, float, float, float);
static void func_0007EF00(int arg0, int arg1, int arg2, char *w, char *key, int e1, int e2, float scale)
{
  char *copy;
  char *table = *((char **) fieldAddr(w));
  int n = *((int *) (w + 0x3FC));
  int count = 0;
  char **new_var;
  int i;
  char *e;
  float inv;
 do { copy = table; e = copy; for (i = 0; i < n; i++) { if ((*((int *) (e + 0x44))) != (-2)) { count++; } e += 0x80; } if (count == 0) { return; }  } while (0);
  inv = 1.0f;
  if ((*((int *) (w + 0x418))) != 0)
  {
    inv = 1.0f / ((float) count);
  }
  e = copy;
  for (i = 0; i < *((int *) (w + 0x3FC)); i++)
  {
    new_var = (char **) (e + 4);
    if ((*((int *) (e + 0x44))) >= 0)
    {
      char *t0 = *new_var;
      if (resourceData((unsigned int *) (t0 + 8)) == key)
      {
        char *tab2 = *((char **) (w + 0x30C));
        int t5 = *((int *) ((*((char **) (w + 0x304))) + (i * 4)));
        float f14 = *((float *) ((tab2 + (i * 0x80)) + 0x54));
        char *t3 = (tab2 + (i * 0x80)) + 0x70;
        char *t2 = (tab2 + (i * 0x80)) + 0x60;
        char *t1 = resourceData((unsigned int *) (t0 + 0x28));
        if (t0 != ((char *) (-0x50)))
        {
          func_0007E9B8(arg0, arg1, arg2, e + 4, t0, t1, t2, t3, t5, e1, e2, scale, inv, f14);
        }
      }
    }
    e += 0x80;
  }

}
#endif
