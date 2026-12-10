/* Looks up the sprite-set entry table behind obj+0x60 (dld ref: count at target+0xC, data at target+0x10), finds entries whose id (+8) equals obj+0xC, and for each loads the sprite, positions/scales it, sets the UV rectangle and draws it with the draw-params block dp (alpha scaled by 0.6 when the flag at dp+8 bit 20 is clear and dp+0x38 & 0x1FF is set; y gets the screen-height offset when the screen is shorter than 0x1C0). The Original reloads *ref for the data lookup (here a volatile read plus a memory barrier) and copies count/data into separate loop variables. The out pointer for spriteSetPosition is copied into a $a0-pinned local before the out[0] store, so a0 is set first as in the Original. */
extern int *DldSysUndefSymbol;
extern int getDrawScreenHeight(void);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetScale(void *, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
typedef struct DldTable {
    char pad[0xC];
    int count;
    char *data;
} DldTable;
static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}
static inline char *dldData(unsigned int *h)
{
    unsigned int off = *(volatile unsigned int *)h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data : 0;
}

static void func_00095218(int *out, char *dp, char *obj, float alpha)
{
  unsigned int *ref = (unsigned int *) (obj + 0x60);
  int n;
  char *e;
  float y;
  int i;
  char *p;
  float x;
  n = dldCount(ref);
  e = dldData(ref);
  if (e == 0)
  {
    return;
  }
  if (n <= 0)
  {
    return;
  }
  for (p = e, i = n; i != 0; i--, p += 0x80)
  {
    int h;
    float a;
    unsigned int fl;
    if ((*((int *) (p + 8))) != (*((int *) (obj + 0xC))))
    {
      continue;
    }
    {
    register int *o4 __asm__("$4");
    int v = ((int *) dldData((unsigned int *) p))[3];
    o4 = out;
    out[0] = v;
    __asm__ __volatile__("");
    spriteSetPosition(o4, (*((float *) (obj + 0x1C))) + (*((float *) (p + 0x1C))), (*((float *) (obj + 0x20))) + (*((float *) (p + 0x20))));
    }
    spriteSetScale(out, *((float *) (p + 0x24)), *((float *) (p + 0x28)));
    spriteSetTextureCoordinateUV(out, *((float *) (p + 0x2C)), *((float *) (p + 0x30)), *((float *) (p + 0x34)), *((float *) (p + 0x38)));
    h = (getDrawScreenHeight() < 0x1C0) ? (*((int *) ((*((char **) dp)) + 8))) : (0);
    y = (*((float *) (dp + 0x20))) + ((float) h);
    fl = *((unsigned int *) (dp + 8));
    x = *((float *) (dp + 0x1C));
    spriteDrawSprite(out, *((int *) (dp + 0x24)), x, y, *((float *) (dp + 0x28)), *((float *) (dp + 0x2C)), *((float *) (dp + 0x30)), ((((fl >> 20) & 1) == 0) && (((*((unsigned int *) (dp + 0x38))) & 0x1FF) != 0)) ? alpha * 0.6f : alpha, (fl >> 14) & 0xF, *((int *) (obj + 0x70)));
  }

}
