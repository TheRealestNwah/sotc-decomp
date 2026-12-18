#ifdef NONMATCHING

typedef int s128 __attribute__((mode(TI)));
typedef union 
{
  s128 q;
  float f[4];
} Vec4;
typedef struct 
{
  float x;
  float y;
  float z;
  float w;
} F4 __attribute__((aligned(8)));
inline static void rotatePoint(void *out, void *point, void *quaternion)
{
__asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n" "lqc2 vf11, 0x0(%1)\n" "vmr32.w vf14, vf0\n" "vmr32.w vf15, vf0\n" "vmr32.w vf16, vf0\n" "vopmula.xyz ACC, vf11, vf12\n" "vmadd.xyz vf11, vf0, vf0\n" "vmadd.xyz vf10, vf11, vf12\n" "vmul.xyz vf13, vf11, vf10\n" "vopmula.xyz ACC, vf11, vf10\n" "vmaddw.xyz vf15, vf10, vf11w\n" "vmsubw.xyz vf16, vf10, vf11w\n" "vopmula.xyz ACC, vf13, vf12\n" "vmadd.xyz vf17, vf13, vf12\n" "vopmula.xyz ACC, vf15, vf12\n" "vmadd.xyz vf15, vf0, vf0\n" "vsub.xyz vf14, vf12, vf17\n" "vmove.yz vf17, vf14\n" "vmove.y vf14, vf16\n" "vmove.y vf16, vf15\n" "vmove.y vf15, vf17\n" "vmove.z vf14, vf15\n" "vmove.z vf15, vf16\n" "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quaternion), "r"(point));
}

inline static void rotatePoint3(void *out0, void *point, void *quaternion)
{
  register void *out __asm__("$3") = out0;
__asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n" "lqc2 vf11, 0x0(%1)\n" "vmr32.w vf14, vf0\n" "vmr32.w vf15, vf0\n" "vmr32.w vf16, vf0\n" "vopmula.xyz ACC, vf11, vf12\n" "vmadd.xyz vf11, vf0, vf0\n" "vmadd.xyz vf10, vf11, vf12\n" "vmul.xyz vf13, vf11, vf10\n" "vopmula.xyz ACC, vf11, vf10\n" "vmaddw.xyz vf15, vf10, vf11w\n" "vmsubw.xyz vf16, vf10, vf11w\n" "vopmula.xyz ACC, vf13, vf12\n" "vmadd.xyz vf17, vf13, vf12\n" "vopmula.xyz ACC, vf15, vf12\n" "vmadd.xyz vf15, vf0, vf0\n" "vsub.xyz vf14, vf12, vf17\n" "vmove.yz vf17, vf14\n" "vmove.y vf14, vf16\n" "vmove.y vf16, vf15\n" "vmove.y vf15, vf17\n" "vmove.z vf14, vf15\n" "vmove.z vf15, vf16\n" "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quaternion), "r"(point));
}

inline static void transformPoint(void *out, void *point, void *quaternion, void *pos)
{
__asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n" "lqc2 vf11, 0x0(%1)\n" "vmr32.w vf14, vf0\n" "vmr32.w vf15, vf0\n" "vmr32.w vf16, vf0\n" "vopmula.xyz ACC, vf11, vf12\n" "vmadd.xyz vf11, vf0, vf0\n" "vmadd.xyz vf10, vf11, vf12\n" "vmul.xyz vf13, vf11, vf10\n" "vopmula.xyz ACC, vf11, vf10\n" "vmaddw.xyz vf15, vf10, vf11w\n" "vmsubw.xyz vf16, vf10, vf11w\n" "vopmula.xyz ACC, vf13, vf12\n" "vmadd.xyz vf17, vf13, vf12\n" "vopmula.xyz ACC, vf15, vf12\n" "vmadd.xyz vf15, vf0, vf0\n" "vsub.xyz vf14, vf12, vf17\n" "vmove.yz vf17, vf14\n" "vmove.y vf14, vf16\n" "vmove.y vf16, vf15\n" "vmove.y vf15, vf17\n" "vmove.z vf14, vf15\n" "vmove.z vf15, vf16\n" "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quaternion), "r"(point), "r"(pos) : "memory");
}

inline static void addXYZ(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void subXYZ(void *out, void *a, void *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

inline static void scaleXYZ(void *out, void *a, float s)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

inline static void quatAxisY(void *out, void *q)
{
__asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

extern int DldSysUndefSymbol;
extern char *GetCharacterClass(void *);
extern int charrootdyn_edgepointstab(float, void *, void *, void *, int *, char *, float, float, int, int, int, int, int);
extern int charrootdyn_detectCharClimbableWall(void *, float, float, void *, int, void *, void *, float, float, void *);
extern int charrootdyn_detectCharClimbableWallContinue(void *, void *, int, void *, void *, float, float, void *);
extern void *GetCollisionDBPlane(void *);
extern void GetPlaneTopDir(void *, void *);
extern void *GetGeometryPointerCollisionDB(void *);
extern void ParentLayoutObj(void *, void *);
extern void charrootdyn_updateParentPointGPInfo(char *);
extern void charrootdyn_getUpperEdgeEffectiveHeight(void *, char *, void *, float, float);
extern void SetLayoutClassRootQuaternion(char *, void *);
extern void GetGeometryPointerPosition(void *, void *);
typedef struct 
{
  Vec4 pad[4];
  Vec4 pos;
} Edge;
inline static unsigned int *dldElem(unsigned int *h)
{
  unsigned int v = *h;
  unsigned int off = v & 0x3FFFF;
  int *t = (off != 0) ? (*((int **) (((char *) h) - off))) : (0);
  if ((t != 0) && (t != ((int *) DldSysUndefSymbol)))
    return (unsigned int *) (t[4] + (((v >> 18) & 0xFFF) * ((int *) t[2])[3]));
  return 0;
}

static int func_00068328(void *obj, void *unused, Vec4 *rot)
{
  Vec4 v;
  unsigned int *new_var;
  Vec4 q;
  Edge edge[2];
  int has[4];
  Vec4 plane;
  Vec4 tmp;
  char buf[0xA0];
  Vec4 top;
  Vec4 ydir;
  Vec4 p;
  Vec4 gpos;
  char *c;
  char *gp;
  Vec4 *pos;
  void *quat;
  unsigned int *e;
  char *wall;
  Vec4 *rp;
  Edge *ed;
  char *col;
  int ok;
  float r;
  c = GetCharacterClass(obj);
  gp = c + 0xC0;
  quat = *((void **) (c + 0x13C));
  rp = (Vec4 *) (c + 0x6D0);
  col = c + 0xE20;
  pos = *((Vec4 **) (c + 0x134));
  new_var = dldElem((unsigned int *) ((*((char **) (c + 0x1C0))) + 0xC));
  e = new_var;
  rotatePoint(&tmp, rp, quat);
  subXYZ(&v, pos, &tmp);
  {
    float h = *((float *) ((*((char **) (c + 0x1140))) + 0xC4));
    int flag;
    ed = edge;
    if (e)
    {
      flag = (*e) >> 1;
      flag &= 1;
    }
    else
    {
      flag = 1;
    }
    if (!charrootdyn_edgepointstab(h, &q, &plane, ed, has, c, h, -0.3f, flag, 0, 0, 0, 0))
    {
      return 0;
    }
  }
  ok = 0;
  r = *((float *) (c + 0x410));
  quatAxisY(&ydir, &q);
  scaleXYZ(&ydir, &ydir, -1.0f);
  if (has[0])
  {
    GetPlaneTopDir(&top, GetCollisionDBPlane(ed));
    scaleXYZ(&top, &top, 0.3f);
    addXYZ(&p, &edge[0].pos, &top);
    *((char *) (c + 0xA94)) = charrootdyn_detectCharClimbableWall(buf, r, r, ed, 1, &p, pos, 0.5f, (-(*((float *) ((*((char **) (c + 0x1140))) + 0xC4)))) * 0.5f, col);
    wall = c + 0x5F0;
    ok = charrootdyn_detectCharClimbableWall(wall, r, r, ed, 1, &v, pos, 0.5f, 0.0f, col) != 0;
  }
  else
  {
    wall = c + 0x5F0;
  }
  ed = &edge[1];
  if (has[1])
  {
    GetPlaneTopDir(&top, GetCollisionDBPlane(ed));
    scaleXYZ(&top, &top, 0.3f);
    addXYZ(&p, &edge[1].pos, &top);
    *((char *) (c + 0xA95)) = charrootdyn_detectCharClimbableWall(buf, r, r, ed, 1, &p, pos, 0.5f, (-(*((float *) ((*((char **) (c + 0x1140))) + 0xC4)))) * 0.5f, col);
    if (ok)
    {
      charrootdyn_detectCharClimbableWallContinue(wall, ed, 1, &v, pos, 0.5f, 0.0f, col);
    }
    else
    {
      ok = charrootdyn_detectCharClimbableWall(wall, r, r, ed, 1, &v, pos, 0.5f, 0.0f, col) != 0;
    }
  }
  if (ok || charrootdyn_detectCharClimbableWall(wall, r, r, GetGeometryPointerCollisionDB(gp), 1, &v, pos, 0.5f, 0.0f, col))
  {
    ParentLayoutObj(obj, c + 0x630);
    charrootdyn_updateParentPointGPInfo(c);
    charrootdyn_getUpperEdgeEffectiveHeight(wall, c, pos, *((float *) (c + 0x3E4)), (*((float *) (c + 0xE34))) + (*((float *) (c + 0xE34))));
  }
  SetLayoutClassRootQuaternion(c, &q);
  (*rp).q = rot->q;
  rotatePoint3(&p, rp, quat);
  GetGeometryPointerPosition(&gpos, gp);
  {
    Vec4 *pq = &p;
    __asm__("" : "+r"(pq));
    addXYZ(pos, &gpos, pq);
  }
  return 1;
}
#endif
