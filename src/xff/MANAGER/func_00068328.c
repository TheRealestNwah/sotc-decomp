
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

#ifdef NONMATCHING
static int func_00068328(void *obj, void *unused, Vec4 *rot, float s)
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
#else
extern int func_00068328(void *, void *, Vec4 *, float);
#endif

typedef struct {
    s128 q0;
    s128 q10;
    s128 q20;
    s128 q30;
    s128 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

extern s128 ZeroPoint;
extern s128 ZeroVector;
extern char *GetCharacterClass(void *);
extern void charrootdyn_updateCharacterClassParentGeometry(char *, s128 *, char *);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, void *, void *, void *, int, float);
extern void charrootdyn_getInterpVector(void *, void *, void *, float);
extern int charrootdyn_slidecollision(void *, void *, void *, void *, void *, int, int, float, float);
extern void charrootdyn_setkeepcolhitstatus(char *, void *, void *, void *, void *, float);
extern char *GetLayoutClass(int);
extern void ForceUnparentLayoutObj(void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);
extern int charrootdyn_checkIYplane4D(void *, char *, float, float);
extern void charrootdyn_setHColFindStatus(char *, void *, float);
extern void charrootdyn_getWaterStatus(char *, void *, void *, void *, void *, float);
extern void charrootdyn_getvelocity(void *, void *, void *, float);

inline static void scaleXYZW(void *out, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

void edgexz(void *id, s128 *vel, float *yaw, float t, float s, float dt)
{
    struct {
        Vec4 iv;
        s128 v;
        Vec4 a;
        Vec4 b;
        SlideResult r;
        Vec4 off;
    } L;
    char *c;
    char *geom;
    char *db;
    s128 *pos;
    char *finder;
    s128 *quat;
    float radius;
    int parent;
    s128 *prev;
    int off6d0;

    c = GetCharacterClass(id);
    geom = c + 0x6D0;
    db = c + 0xE20;
    pos = *(s128 **)(c + 0x134);
    finder = c + 0x4C0;
    quat = *(s128 **)(c + 0x13C);
    radius = *(float *)(c + 0xE34);
    parent = *(int *)(c + 0x1C0);
    prev = *(s128 **)(c + 0x138);
    if (*(int *)(c + 0x124) != 0) {
        charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, geom);
        {
            /* $v1, as in the Original. */
            register s128 tv __asm__("$3") = *vel;
            L.v = tv;
        }
        *(int *)&L.v = 0;
        charrootdyn_getInterpVector(&L.iv, &L.v, geom, t);
        charrootdyn_getRegularColFinderPosition(finder, c, quat, pos);
        charrootdyn_getCollisionDB(db, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, id, finder, c + 0x4D0, parent, radius);
        L.b.q = ZeroVector;
        L.b.f[0] = *yaw;
        *(s128 *)(c + 0x6F0) = L.b.q;
        rotatePoint(&L.a, c + 0x6F0, quat);
        scaleXYZW(&L.a, &L.a, s);
        addXYZ(pos, pos, &L.a);
        if (func_00068328(id, yaw, &L.iv, s) == 0)
            *(char *)(c + 0x35F) = 1;
        rotatePoint(&L.off, c + 0xE00, quat);
        addXYZ(&L.a, prev, &L.off);
        addXYZ(&L.b, pos, &L.off);
        if (charrootdyn_slidecollision(&L.r, &L.a, &L.b, &ZeroVector, db, 0, parent, *(float *)(c + 0xE0C), 0.01f) != 0) {
            charrootdyn_setkeepcolhitstatus(c, &L.r.q20, &L.r, &L.r.q30, &L.r.q40, *(float *)(c + 0x3E4));
            subXYZ(prev, &L.r.q10, &L.off);
            subXYZ(pos, &L.r, &L.off);
            if (*(int *)(*(char **)(GetLayoutClass(*(int *)GetGeometryPointerCollisionDB(c + 0xC0)) + 0x174) + 0x20) < L.r.x80) {
                ForceUnparentLayoutObj(id);
                goto unparent;
            }
        }
        /* Through a variable, so gcc keeps the %hi of ZeroVector in a saved register like the Original. */
        off6d0 = 0x6D0;
        charrootdyn_getLocalOffsetFromParentGP(c + off6d0, *(void **)(c + 0x13C), *(void **)(c + 0x134), c + 0xC0);
    } else {
    unparent:
        *(char *)(c + 0x35F) = 1;
        *(char *)(c + 0x531) = 1;
    }
    if (charrootdyn_checkIYplane4D(&L.r, c, 0.0f, 0.0f) != 0)
        charrootdyn_setHColFindStatus(c, &L.r, 0.0f);
    if (*(char *)(*(char **)(c + 0x1C0) + 0x6B) & 1)
        charrootdyn_getWaterStatus(c, &L.r, *(char **)(c + 0xE38) + *(short *)(c + 0x370) * 4, db, pos, -*(float *)(c + 0x3DC));
    charrootdyn_getvelocity(c + 0x30, pos, prev, dt);
}
