/* func_0001BB48: Parked attempt, 70 diffs, same size. Permuter draft (do/while(0)) plus one empty asm (sweep). Remaining: register allocation. */
#ifdef NONMATCHING

extern int DldSysUndefSymbol;
extern int _SkelFocusDef;
extern int _LayoutObjDef;
extern int GetSkeletonFocusNode(unsigned int *);
extern int GetCharacterClass(void *);
extern int GetScriptAnimationClass(void *);
extern void *GetScriptAnimationObjChildObjWithName(void *, int);
extern void *GetLayoutObjChildWithName(void *, int);
inline static char *dldResolve(unsigned int *h)
{
  unsigned int v = *h;
  int off = v & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? ((*((char **) (t + 0x10))) + (((v >> 18) & 0xFFF) * (*((int *) ((*((char **) (t + 8))) + 0xC))))) : (0);
}

inline static char *dldClass(unsigned int *h)
{
  int off = (*h) & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? (t) : (0);
}

inline static int dldCount(unsigned int *h)
{
  int off = (*h) & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? (*((int *) (t + 0xC))) : (0);
}

void *func_0001B9A8(int *out, void *obj, unsigned int *node);
typedef int s128 __attribute__((mode(TI)));
typedef struct 
{
  float x;
  float y;
  float z;
  float w;
} __attribute__((aligned(8))) Vec;
typedef struct 
{
  int unk0;
  Vec *pos;
  void *rot;
  Vec *scale;
  int unk10;
  char *res;
  float unk18;
  int unk1C;
  void *geo;
  int unk24;
  int unk28;
  int unk2C;
  int unk30;
  int unk34;
  int unk38;
} LoadReq;
typedef struct 
{
  int enable;
  int name;
  int unk8;
  unsigned int parent;
  unsigned int node;
  int unk14;
  float pos[3];
  float rot[3];
  float scale[3];
  unsigned int res;
  float unk40;
  int unk44;
  int obj;
} LayoutRec;
extern s128 IdentityQuaternion;
extern s128 ZeroPoint;
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void SetGeometryPointerNodePosState(void *, void *, int, s128 *, s128 *);
extern int loadObj(void *, LoadReq *, void *, void *, int, int);
inline static Vec makeVec(float *s)
{
  Vec v;
  v.x = s[0];
  v.y = s[1];
  v.z = s[2];
  v.w = 1.0f;
  return v;
}

static void func_0001BB48(unsigned int *h, void *ptn, void *grp, int mode)
{
  LoadReq req;
  Vec pos;
  float rot[4] __attribute__((aligned(16)));
  Vec scale;
  char *t;
  int n;
  LayoutRec *recs;
  LayoutRec *rec;
  LayoutRec *p;
  int i;
  int retry;
  n = dldCount(h);
  recs = (LayoutRec *) dldResolve(h);
  for (i = 0; i < n; i++)
  {
    recs[i].obj = 0;
  }

  for (i = 0; i < n; i++)
  {
    if ((dldResolve(&recs[i].parent) == 0) && (recs[i].enable != 0))
    {
      scale = makeVec(recs[i].scale);
      pos.x = -recs[i].pos[0];
      pos.y = recs[i].pos[1];
      pos.z = -recs[i].pos[2];
      pos.w = 1.0f;
      GetQuaternionByDegEulerYXZ(rot, recs[i].rot[0], -recs[i].rot[1], recs[i].rot[2]);
      req.pos = &pos;
      req.scale = &scale;
      __asm__ volatile("");
      req.unk0 = 0;
      req.rot = rot;
      req.geo = 0;
      req.unk10 = recs[i].unk8;
      req.res = dldResolve(&recs[i].res);
      req.unk18 = recs[i].unk40;
      req.unk1C = recs[i].unk44;
      req.unk24 = 0;
      req.unk28 = 0;
      req.unk2C = 1;
      req.unk30 = recs[i].unk14;
      req.unk34 = 0;
      req.unk38 = 0;
      recs[i].obj = loadObj(&recs[i].name, &req, ptn, grp, 0, mode);
    }
  }

  do
  {
    retry = 0;
    for (i = 0; i < n; i++)
    {
      p = (LayoutRec *) dldResolve(&recs[i].parent);
      if ((p != 0) && (recs[i].enable != 0))
      {
        if (p->obj != 0)
        {
          char geo[0x40] __attribute__((aligned(16)));
          int node;
 do { SetGeometryPointerNodePosState(geo, func_0001B9A8(&node, (void *) p->obj, &recs[i].node), node, &IdentityQuaternion, &ZeroPoint); scale = makeVec(recs[i].scale); pos.x = -recs[i].pos[0]; pos.y = recs[i].pos[1]; pos.z = -recs[i].pos[2]; pos.w = 1.0f; GetQuaternionByDegEulerYXZ(rot, recs[i].rot[0], -recs[i].rot[1], recs[i].rot[2]); req.pos = &pos; req.scale = &scale; req.geo = geo; } while (0);
          req.unk0 = 0;
          req.rot = rot;
          req.unk10 = recs[i].unk8;
          req.res = dldResolve(&recs[i].res);
          req.unk18 = recs[i].unk40;
          req.unk1C = recs[i].unk44;
          req.unk24 = 0;
          req.unk28 = 0;
          req.unk2C = 1;
          req.unk30 = recs[i].unk14;
          req.unk34 = 0;
          req.unk38 = 0;
          recs[i].obj = loadObj(&recs[i].name, &req, ptn, grp, 0, mode);
        }
        else
        {
          retry = 1;
        }
      }
    }

  }
  while (retry);
}

#endif
