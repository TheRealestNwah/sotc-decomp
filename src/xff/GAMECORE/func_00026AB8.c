/* Parked: 17 diffs with -fno-strict-aliasing, same length (21 before). The sub index is worked out once for the
 * lookup and again into its own local, which gives the Original's copy. Remaining: temporaries between the
 * lookup and the part flag store ($v1/$a0/$t0), and the copy to $s4 scheduled later than the Original's. */
#ifdef NONMATCHING
typedef struct
{
  int pad0[2];
  unsigned int slot[37];
} StageArea;
extern StageArea *D_0017A86C;
extern int *DldSysUndefSymbol;
extern char SH_StageDataDEFAULT[];
extern void sheetMgrLoadSegmentIndex(void *, int, int *);
extern void sheetMgrNopSegmentIndex(int);
extern void initstage(void *, int, int, int, int, int);
extern char rootPtn[];
extern void scrRun(void);
inline static char *dldResolve(unsigned int *h)
{
  unsigned int v = *h;
  int off = v & 0x3FFFF;
  int *t = (off != 0) ? (*((int **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != DldSysUndefSymbol)) ? (((char *) t[4]) + (((v >> 18) & 0xFFF) * ((int *) t[2])[3])) : (0);
}

static void func_00026AB8(int id)
{
  StageArea *sl;
  char *base, *part, *t, *e, *root;
  int idx, area, sub, status;
  sl = &D_0017A86C[(id >> 5) & 0x3FF];
  base = dldResolve(&sl->slot[0]); part = base + ((id << 27) >> 27) * 0x3C;
  idx = (id >> 15) & 0x3FFF;
  area = (id >> 5) & 0x3FF;
  *((int *) (part + 4)) &= ~1;
  t = (SH_StageDataDEFAULT != ((char *) DldSysUndefSymbol)) ? (SH_StageDataDEFAULT) : (0);
  sub = (id << 27) >> 27;
  root = rootPtn;
  e = (t != 0) ? ((*((char **) (t + 0x10))) + (idx * 20)) : (0);
  if ((++(*((unsigned short *) (e + 0x10)))) == 1)
  {
    sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, idx, &status);
    sheetMgrNopSegmentIndex(0);
    while (((unsigned int) (status - 0xDEAF)) >= 2)
    {
      scrRun();
    }

    if (status != 0xDEB0)
    {
      initstage(root, idx, area, sub, 1, 0);
    }
  }
  *((int *) (part + 4)) = ((*((int *) (part + 4))) & (~3)) | 5;
}
#endif
