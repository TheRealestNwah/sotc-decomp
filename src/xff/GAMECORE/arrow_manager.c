/* The in-game demo playback thread, the last-battle demo callbacks, and the arrow manager: setup, the thread that
   runs every arrow in flight, water and sticking effects, and the queries other files make about arrows. */

#include "gamecore/arrow_manager.h"
#include "vu0.h"

extern GcGlobal gcGlobalVar;
extern ArrowMgr B_001889A0;
extern int DldSysUndefSymbol;
extern int B_00188984;
extern Ent *B_00188988;
extern Ent *B_0018898C;
extern Ent *B_00188990;
extern int B_00188994;
extern float B_00188998;
extern int D_0017A978;
extern Vec4 YUnitVector, XUnitVector, IdentityQuaternion, ZeroVector;
extern char ZeroPoint[];
extern char rootPtn[];
extern float RO_0017CEF0[], RO_0017CF00[];
extern const union {
    int i;
    float f;
} RO_0017CFA4;
extern int *SkelFocusDef_PLAYER_HAND_A_L, *SkelFocusDef_PLAYER_HAND_A_R;
extern int LayoutObjDef_BASE_ARROW, LayoutObjDef_BASE_EXPARROW, LayoutObjDef_BASE_SOUNDARROW, LayoutObjDef_BASE_HARPOON;
extern int ScriptRequestEffectDef_BOWHIT, ScriptRequestEffectDef_HARPOONHIT;
extern int ScriptAnimationObjDef_ARROW_REBOUND, ScriptAnimationObjDef_ARROW_HIT;
extern int ScriptAnimationObjDef_HARPOON_REBOUND, ScriptAnimationObjDef_HARPOON_HIT;
extern int ScriptAnimationObjDef_ARROW_SOUND_REBOUND, ScriptAnimationObjDef_ARROW_EXP_HIT;
extern int ScriptAnimationObjDef_ARROW_EFF_WATER, ScriptAnimationObjDef_ARROW_EFF_BUBBLE;
extern int ScriptAnimationObjDef_ARROW_SHOOT, ScriptAnimationObjDef_ARROW_EXP_SHOOT;
extern int ScriptAnimationObjDef_ARROW_SOUND_SHOOT, ScriptAnimationObjDef_HARPOON_SHOOT;
extern float *ScrParam_bow_speed, *ScrParam_bow_range;
extern float *ScrParam_bombbow_speed, *ScrParam_bombbow_range;
extern float *ScrParam_harpoon_speed, *ScrParam_harpoon_range;

extern void *isysGetThisSubThread(void);
extern void isysRequestDeleteObj(void *);
extern void isysJumpSubThread(void (*)(void), void *);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern int iosCreatePartition(void *, int);
extern float iosGetRandom(void);
extern float iosGetACosfExact(float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern char *iosgluGetCameraContext(void);
extern void modelResetSurface(int);
extern void glLoadMatrixf(float *);
extern void glEnable(int);
extern void glDisable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glVertex3f(float, float, float);
extern int memcmp(const void *, const void *, unsigned int);
extern void scrRun(void);
extern void scrRunM(int);
extern void scrInit(void *);
extern int createScriptObj(void (*)(void), int, void *, int, int, int, int, int);
extern char *getActivedemoStage(void);
extern int chkActiveDemoStart(void);
extern void activedemoflowDemoEnd(void);
extern void demoManBootRequest(int);
extern int demoManBootChk(int);
extern void demoManStart(int, void *);
extern int demoManChkLoadFinish(int);
extern void demoManSkip(int, void *);
extern void demoManEnd(int);
extern int demoscrCheckDemoCutSkip(void);
extern void *get_main_cameraman(void);
extern void *get_main_cameraman_camera_obj(void);
extern void *get_game_camera(void *);
extern void begin_stream_lws_movie_playing_game_camera(void *);
extern void end_stream_lws_movie_playing_game_camera(void *);
extern void *PlayDemoCameraOrient(void *, void *, void *, int, int, float);
extern int CheckDemoCameraOrientFinished(void *);
extern void FinishDemoCameraOrient(void *);
extern void *_SCRStartLwsDemoOrient(void *, void *, void *, int);
extern char *GetLayoutClass(void *);
extern char *GetScriptLayoutClass(void *);
extern void SetScriptLayoutObjLetterProcMode(void *, int);
extern int *_SCRMallocAlign(int, int, int);
extern void *SCRGetFirstObj(void *);
extern char *GetScriptCharacterClass(void *);
extern void SetCharacterObjDemoMotionMode(void *, void *, void *, float);
extern void SetScriptObjDeleteCallBackFunc(int, void *, void *);
extern void gStatUnloadHorseChara(void);
extern void gameflowSetPos(void *, float, float, float, float, float, float);
extern void nico_ResetPlayerHorseRidingControl(void *);
extern void nico_resetHorseRidingStatusForHorse(int);
extern void nico_setHorseRidingStatusForHorseIndep(void *, void *, int, float *, int, float *);
extern void setLayoutClassInitParam(void *, char *, void *, int, ArrowInit *);
extern int GetLayoutObjWorkSize(void *);
extern void *initLayoutObj(void *, int, int, ArrowInit *);
extern void SetLayoutObjSubDispFunc(void *, void *, void *);
extern void SetLayoutObjAccessSwitchThisObjOnly(void *, int);
extern void UpdateLayoutClassPastGeometry(void *);
extern void UpdateLayoutClassGeometry(void *);
extern void ParentLayoutObj(void *, void *);
extern int _SCRSetupLWS(int, void *, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int *);
extern char *GetScriptAnimationClass(int);
extern void SCRSetLWSGeometry(int, int, void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void ConvertGeometryPointerZNormalMode(void *, void *);
extern void CopyGeometryPointer(void *, void *);
extern unsigned long nico_GetGeometryPointerAttr(void *);
extern void *GetGeometryPointerObject(void *);
extern unsigned long *GetCollisionDBAttributeAdr(void *);
extern int SCRGetCollisionCallBack(void *, void *, void *, void *, int (*)(void *), int);
extern int ClipCollisionVariableXZSurface(void *, void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetStabYRotQuaternion(void *, void *);
extern void GetScaleQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern void GetAdjustQuaternion(void *, void *, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void ExecEff(int, int, void *, int, void *);
extern int SendCharaAttackMsg(void *, void *, void *, int, float);
extern void EnableArrowWater(void *);
extern void EndArrowWater(void *);
extern void getArrowPos(void *, void *);
extern void getArrowInfo(void *, int);
extern float getValueInterp(float, float, float, float);
extern float getRatioFromInterp(float, float);
extern float getNowPowerRatio(void);
extern void resetAttackPower(void);

static void activeDemoDeleteCallBack(void *unused, void **d);
static void lastBattleDemoEnd(void);
static void lastBattleDemoSetPos(void);
static void arrowRelease(Arrow *a);
static void arrowManagerThread(void);
static void arrowDispFunc(void *a0, void *a1, Arrow *a);
static void arrowEnterWater(Arrow *a, void *geometry);
static void arrowStickUpdate(Arrow *a);
static void arrowDispOn(Arrow *a);
static void arrowSetMatrix(void *obj, Arrow *a);
static void arrowUpdatePastGeometry(Arrow *a);
static void arrowUpdateGeometry(Arrow *a);
static int arrowClipSurface(void *geometry, void *a, void *b, void *c);
static void arrowStick(Arrow *a);
static void arrowShootDeleteCallBack(int unused, Arrow *a);

inline static char *DldGetTable(unsigned int *h)
{
  int off = (*h) & 0x3FFFF;
  return (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
}

inline static char *DldGetPtr(unsigned int *h)
{
  unsigned int v = *h;
  int off = v & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? ((*((char **) (t + 0x10))) + (((v >> 18) & 0xFFF) * (*((int *) ((*((char **) (t + 8))) + 0xC))))) : (0);
}

inline static char *DldGetPtr2(unsigned int *h)
{
  int off = (*h) & 0x3FFFF;
  char *t = (off != 0) ? (*((char **) (((char *) h) - off))) : (0);
  return ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? ((*((char **) (t + 0x10))) + ((((*h) >> 18) & 0xFFF) * (*((int *) ((*((char **) (t + 8))) + 0xC))))) : (0);
}
void st_activedemo(void **d)
{
  int th;
  char *p;
  char *tbl;
  char *p1;
  char *p2;
  char *p3;
  char *p4;
  char *t;
  int cnt;
  int n;
  int i;
  int j;
  float f;
  th = (int)isysGetThisSubThread();
  p = getActivedemoStage();
  p1 = DldGetPtr((unsigned int *) (p + 4));
  p2 = DldGetPtr2((unsigned int *) (p1 + 0));
  p3 = DldGetPtr((unsigned int *) (p2 + 4));
  B_00188984 = *((int *) (p3 + 8));
  p4 = DldGetPtr2((unsigned int *) (p3 + 0));
  p = DldGetPtr((unsigned int *) (p4 + 0x30));
  tbl = DldGetPtr((unsigned int *) (p + 4));
  t = DldGetTable((unsigned int *) (p + 4));
  cnt = ((t != 0) && (t != ((char *) DldSysUndefSymbol))) ? (*((int *) (t + 0xC))) : (0);
  f = *((float *) (p + 0x10));
  n = cnt - 2;
  if (cnt < 2)
    n = 0;
  B_00188998 = f;
  B_00188988 = (Ent *) tbl;
  B_0018898C = (((Ent *) tbl) + cnt) - 1;
  B_00188994 = n;
  B_00188990 = ((Ent *) tbl) + 1;
  demoManBootRequest(B_00188984);
  while (demoManBootChk(B_00188984) != 1)
  {
    scrRun();
  }

  while (chkActiveDemoStart() == 0)
  {
    scrRun();
  }

  i = 0;
  d[0] = PlayDemoCameraOrient(get_main_cameraman_camera_obj(), &B_00188988->b, *((void **) (GetLayoutClass(th) + 0x134)), th, B_00188984, B_00188998);
  begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
  for (; i < B_00188994; i++)
  {
    Ent *e = B_00188990 + i;
    char *r = DldGetPtr(&e->h);
    void *obj;
    if (r != 0)
    {
      obj = *((void **) (r + 8));
    }
    else
    {
      obj = SCRGetFirstObj(&gcGlobalVar.x2B0[1]);
    }
    *((int *) (GetScriptCharacterClass(obj) + 0x1204)) = 1;
    SetCharacterObjDemoMotionMode(obj, &e->b, *((void **) (GetLayoutClass(th) + 0x134)), 0.0f);
    isysAddGroupWithLinkParam(obj, d[0], 0, 0);
  }

  d[1] = _SCRStartLwsDemoOrient(d[0], &B_0018898C->b, *((void **) (GetLayoutClass(th) + 0x134)), th);
  demoManStart(B_00188984, d[0]);
  SetScriptObjDeleteCallBackFunc(th, activeDemoDeleteCallBack, d);
  while (CheckDemoCameraOrientFinished(d[0]) == 0)
  {
    if ((demoscrCheckDemoCutSkip() != 0) && (demoManChkLoadFinish(B_00188984) != 0))
    {
      demoManSkip(B_00188984, d[0]);
    }
    scrRun();
  }

  for (j = 0; j < B_00188994; j++)
  {
    Ent *e = B_00188990 + j;
    char *r = DldGetPtr(&e->h);
    void *obj;
    if (r != 0)
    {
      obj = *((void **) (r + 8));
    }
    else
    {
      obj = SCRGetFirstObj(&gcGlobalVar.x2B0[1]);
    }
    SetCharacterObjDemoMotionMode(obj, 0, 0, 0.0f);
    *((int *) (GetScriptCharacterClass(obj) + 0x1204)) = 0;
  }

  isysRequestDeleteObj(d[1]);
  FinishDemoCameraOrient(d[0]);
  end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
  activedemoflowDemoEnd();
  if (d[2] != 0)
  {
    ((void (*)(void)) d[2])();
  }
  SetScriptObjDeleteCallBackFunc(th, 0, 0);
}

void active_demo_end(void)
{
    demoManEnd(B_00188984);
}

static void activeDemoDeleteCallBack(void *unused, void **d)
{
    int i;

    for (i = 0; i < B_00188994; i++) {
        Ent *e = B_00188990 + i;
        char *r = DldGetPtr(&e->h);
        void *obj;

        if (r != 0)
            obj = *(void **)(r + 8);
        else
            obj = SCRGetFirstObj(&gcGlobalVar.x2B0[1]);
        SetCharacterObjDemoMotionMode(obj, 0, 0, 0.0f);
        *(int *)(GetScriptCharacterClass(obj) + 0x1204) = 0;
    }
    isysRequestDeleteObj(d[1]);
    FinishDemoCameraOrient(d[0]);
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    activedemoflowDemoEnd();
    if (d[2] != 0)
        ((void (*)(void))d[2])();
}

void st_unload_horse_char(void)
{
    void *t = isysGetThisSubThread();

    gStatUnloadHorseChara();
    isysRequestDeleteObj(t);
}

void demo_last_battle1(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x43);
    char *c;
    int *m;

    *(int *)(GetScriptLayoutClass(th) + 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    c = GetScriptLayoutClass(th);
    m = _SCRMallocAlign(part, 0x10, 0x10);
    *(int **)(c + 0x2D8) = m;
    m[2] = (int)lastBattleDemoEnd;
    m[3] = (int)lastBattleDemoSetPos;
    isysJumpSubThread((void (*)(void))st_activedemo, m);
}

void demo_brige_resetHorseParent(void)
{
    nico_ResetPlayerHorseRidingControl(SCRGetFirstObj(&gcGlobalVar.x2B0[1]));
}

void demo_brige_resetHorseBridle(void)
{
    nico_resetHorseRidingStatusForHorse((int)SCRGetFirstObj(&gcGlobalVar.x2B0[1]));
}

void demo_bridge_setHorseBridle(void)
{
    void *p = SCRGetFirstObj(&gcGlobalVar.x2B0[1]);
    nico_setHorseRidingStatusForHorseIndep(p, SCRGetFirstObj(gcGlobalVar.x2B0), SkelFocusDef_PLAYER_HAND_A_L[2], RO_0017CEF0, SkelFocusDef_PLAYER_HAND_A_R[2], RO_0017CF00);
}

static void lastBattleDemoEnd(void)
{
    nico_ResetPlayerHorseRidingControl(SCRGetFirstObj(&gcGlobalVar.x2B0[1]));
    createScriptObj(st_unload_horse_char, 0, rootPtn, 0x1000, 0, 1, 0, 1);
}

static void lastBattleDemoSetPos(void)
{
    gameflowSetPos(SCRGetFirstObj(gcGlobalVar.x2B0), 348.0f, -59.0f, -2047.0f, 0.0f, 0.0f, 0.0f);
}

static inline int arrowListRemove(ArrowList *l, Arrow *n)
{
    Arrow *p;
    Arrow *prev;

    if (l->head != 0) {
        p = l->head;
        prev = 0;
        for (; p != 0; p = p->next) {
            if (p == n) {
                if (prev != 0)
                    prev->next = n->next;
                if (l->head == n)
                    l->head = n->next;
                if (l->tail == n)
                    l->tail = prev;
                l->count--;
                return 1;
            }
            prev = p;
        }
    }
    return 0;
}

static inline void arrowListAppend(ArrowList *l, Arrow *n)
{
    if (n != 0) {
        if (l->tail != 0)
            l->tail->next = n;
        else
            l->head = n;
        *(int *)&n->next = 0;
        l->tail = n;
        l->count++;
    }
}

static void arrowRelease(Arrow *n)
{
    if (n->bubble != 0 && n->bubbleKeep == 0)
        isysRequestDeleteObj((void *)n->bubble);
    n->bubble = 0;
    n->bubbleKeep = 0;
    if (n->xA8 != 0)
        EndArrowWater(n->obj);
    isysRequestDeleteObj(n->obj);
    if (n != 0 && arrowListRemove(&B_001889A0.active, n)) {
        arrowListAppend(&B_001889A0.free, n);
        n->obj = 0;
    }
}

static inline void vecMove(void *d, void *v, void *b, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%2)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyzw vf6, vf4, vf5x\n"
                         "vadd.xyzw vf5, vf6, vf7\n"
                         "vmove.w vf5, vf0\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(v), "r"(b), "f"(s) : "$8", "memory");
}

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quat), "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(pos), "r"(out) : "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}
static inline void quatRotY(void *dst, void *q)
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
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatIdentity(void *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
}

static inline void quatNormalize(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void lerpNorm(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    lerp4(out, a, b, t);
    quatNormalize(out, out);
}

/* out = normalize(lerp(b, a, t)) the short way round. TMP is a scratch copy of b, negated when it points away from a.
   A macro because the Original addresses the scratch vector directly here but through a pointer in the final step. */
#define BLEND(out, a, b, t, tmp) \
    { \
        union { float f; int i; } d_; \
        Vec4 *to_ = &(tmp); \
        Vec4 *from_ = a; \
        Vec4 *out_ = out; \
        (tmp).q = (b)->q; \
        d_.f = dot4(from_, &(tmp)); \
        if (d_.i < 0) \
            vu0_scale4(&(tmp), &(tmp), -1.0f); \
        lerpNorm(out_, from_, to_, t); \
    }

static inline unsigned long flag(unsigned long b) { return b; }

static inline void setRot(void *q, short angle, void *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, -angle, axis);
}
/* All bits of b set in the surface attribute of g? */
#define attrHas(g, b) (at = nico_GetGeometryPointerAttr(g) & flag(b), at == flag(b))

static inline void clearBubble(Arrow *a)
{
    if (a->bubble != 0 && a->bubbleKeep == 0)
        isysRequestDeleteObj((void *)a->bubble);
    a->bubble = 0;
    a->bubbleKeep = 0;
}
static void arrowManagerThread(void)
{
    Arrow *a;
    unsigned long at;
    Vec4 dir;
    union { char geom[0x40]; Vec4 v[4]; } u;
    Vec4 p;
    Vec4 w;
    Vec4 c;
    void *thread = isysGetThisSubThread();
    Arrow *next;

    for (;;) {
        for (a = B_001889A0.active.head; a != 0; a = next) {
            Layout *lay = (Layout *)GetLayoutClass(a->obj);

            next = a->next;
            a->time += gcGlobalVar.x190;
            if (gcGlobalVar.x190 == 0.0f) {
                if (a->state == 0)
                    arrowDispOn(a);
                continue;
            }
        again:
            switch (a->state) {
            case 0: {
                int hit;

                arrowUpdatePastGeometry(a);
                if (a->inWater == 0) {
                    float dt = gcGlobalVar.dt;
                    vecMove(lay->pos, &a->vel, lay->old, dt);
                    if (a->x44 * a->xB0 < a->time) {
                        a->xA4 = 1;
                        a->vel.v.y += dt * -14.699999f;
                    }
                    vu0_normalize3(&dir, &a->vel);
                    GetQuaternionByAxisDirZY(a, &dir, &YUnitVector);
                } else {
                    vu0_scale3(&a->vel, &a->vel, 0.3f);
                    vecMove(lay->pos, &a->vel, lay->old, gcGlobalVar.dt);
                }
                getArrowPos(SCRGetFirstObj(gcGlobalVar.x2B0), lay->pos);
                getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 1);
                hit = SCRGetCollisionCallBack(a->geom, lay->old, lay->pos, gcGlobalVar.x260, arrowFilter, 0);
                if (a->inWater == 0) {
                    if (hit != 0)
                        GetGeometryPointerPosition(&p, a->geom);
                    else
                        p.q = lay->pos->q;
                    if (arrowClipSurface(u.geom, lay->old, &p, gcGlobalVar.x260) != 0) {
                        if (a->kind == 5)
                            ExecEff(ScriptRequestEffectDef_HARPOONHIT, 0, thread, 0, u.geom);
                        else
                            ExecEff(ScriptRequestEffectDef_BOWHIT, 0, thread, 0, u.geom);
                        arrowEnterWater(a, u.geom);
                    }
                }
                if (hit != 0) {

                    ConvertGeometryPointerZNormalMode(a->geom, a->geom);
                    if (a->kind == 5)
                        ExecEff(ScriptRequestEffectDef_HARPOONHIT, 0, thread, 0, a->geom);
                    else
                        ExecEff(ScriptRequestEffectDef_BOWHIT, 0, thread, 0, a->geom);
                    a->result = 0;
                    GetGeometryPointerQuaternion(&u.v[0], a->geom);
                    GetGeometryPointerPosition(&u.v[1], a->geom);
                    DivQuaternion(&a->hitRot, a, &u.v[0]);
                    quatNormalize(&a->hitRot, &a->hitRot);
                    clearBubble(a);
                    if (attrHas(a->geom, 1)) {
                        if (a->inWater == 0) {
                            if (a->kind == 4 || a->kind == 6) {
                                if ((at = nico_GetGeometryPointerAttr(a->geom) & flag(0xF800UL << 20)) != flag(0xB000UL << 19)) {
                                    if (a->kind == 4)
                                        SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 1, a->xA4);
                                    else
                                        SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 3, a->xA4);
                                    if (attrHas(a->geom, 8))
                                        a->result = 1;
                                }
                            } else if (a->kind == 5 || a->kind == 7) {
                                if (a->kind == 5)
                                    SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 2, -1.0f);
                                else
                                    SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 4, -1.0f);
                                if (attrHas(a->geom, 8))
                                    a->result = 1;
                            }
                        }
                    } else if (attrHas(a->geom, 8)) {
                        if (a->kind == 4)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 1, -1.0f);
                        else if (a->kind == 6)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 3, -1.0f);
                        else if (a->kind == 7)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 4, -1.0f);
                        else if (a->kind == 5)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 2, -1.0f);
                        a->result = 1;
                    } else {
                        switch (nico_GetGeometryPointerAttr(a->geom) & 0x7C00) {
                        case 0x800:
                        case 0x1800:
                        case 0x1C00:
                        case 0x2000:
                        case 0x2800:
                        case 0x3800:
                        case 0x4000:
                            a->result = 1;
                            break;
                        }
                    }
                    if (a->kind == 4) {
                        switch (a->result) {
                        case 0:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_ARROW_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        case 1:
                            a->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_HIT, a->geom, ZeroPoint, &a->hitRot, 0);
                            _SCRStartLWS(a->bubble, -1, 3, &a->bubbleKeep);
                            break;
                        }
                    } else if (a->kind == 5) {
                        switch (a->result) {
                        case 0:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_HARPOON_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        case 1:
                            a->bubble = _SCRSetupLWS(ScriptAnimationObjDef_HARPOON_HIT, a->geom, ZeroPoint, &a->hitRot, 0);
                            _SCRStartLWS(a->bubble, -1, 3, &a->bubbleKeep);
                            break;
                        }
                    } else if (a->kind == 7) {
                        switch (a->result) {
                        case 0:
                        case 1:
                            if (*(signed char *)(GetScriptAnimationClass(B_001889A0.expHit) + 0x364) != 1)
                                _SCRStartLWS(B_001889A0.expHit, -1, 1, 0);
                            SCRSetLWSGeometry(B_001889A0.expHit, 0, &u.v[1], a);
                            _SCRStartLWS(B_001889A0.expHit, -1, 6, 0);
                            break;
                        }
                    } else if (a->kind == 6) {
                        switch (a->result) {
                        case 0:
                        case 1:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_ARROW_SOUND_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        }
                    }
                    if (a->result == 0 || a->result == 1) {
                        SetLayoutObjAccessSwitchThisObjOnly(a->obj, 0);
                        ((Layout *)GetLayoutClass(a->obj))->pos->q = u.v[1].q;
                        arrowStick(a);
                        arrowSetMatrix(a->obj, a);
                        arrowUpdateGeometry(a);
                        goto again;
                    }
                    getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 0);
                }
                if (20.0f < a->time) {
                    getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 0);
                    a->state = 9;
                } else if (a->inWater != 0 && vu0_length3(&a->vel) < 0.1f) {

                    a->timer = 0;
                    a->state = 6;
                    a->startY = lay->pos->v.y;
                    a->spin = iosGetRandom() * 7.5f * 2.0f - 7.5f;
                    p.q = lay->pos->q;
                    p.v.y += 50.0f;
                    clearBubble(a);
                    if (arrowClipSurface(u.geom, &p, lay->pos, gcGlobalVar.x260) != 0) {
                        GetGeometryPointerPosition(&w, u.geom);
                        a->waterY = w.v.y;
                    } else {
                        a->state = 8;
                    }
                }
                arrowSetMatrix(a->obj, a);
                arrowUpdateGeometry(a);
                if (a->inWater == 0)
                    arrowDispOn(a);
                break;
            }
            case 1:
                a->timer += gcGlobalVar.dt;
                if (a->timer >= 3.0f)
                    a->state = 9;
                break;
            case 6:
                a->timer += gcGlobalVar.dt;
                if (lay->pos->v.y < a->waterY) {
                    float ratio;

                    arrowUpdatePastGeometry(a);
                    lay->pos->v.y += gcGlobalVar.dt * 0.5f;
                    if (a->waterY < lay->pos->v.y)
                        lay->pos->v.y = a->waterY;
                    ratio = (a->waterY - lay->pos->v.y) / (a->waterY - a->startY);
                    {
                        Vec4 *r = lay->rot;
                        short ang = a->spin * gcGlobalVar.dt * 32768.0f / 180.0f;
                        setRot(&u.v[0], ang, &YUnitVector);
                        vu0_quatMul(r, r, &u.v[0]);
                    }
                    GetStabYRotQuaternion(&w, lay->rot);
                    BLEND(lay->rot, lay->rot, &w, ratio, u.v[1]);
                    quatToMatrix(lay->mtx, lay->rot, lay->pos);
                    arrowUpdateGeometry(a);
                } else if (a->xA8 == 0) {
                    EnableArrowWater(a->obj);
                    a->xA8 = 1;
                }
                if (a->timer >= 180.0f)
                    a->state = 9;
                break;
            case 8: {
                Layout *l = (Layout *)GetLayoutClass(a->obj);

                if (a->timer == 0.0f) {
                    a->turning = 0;
                    if (((Layout *)GetLayoutClass(a->obj))->x124 != 0) {
                        GetGeometryPointerQuaternion(&w, a->geom);
                        if (memcmp(&a->x20, &w, 0x10) != 0) {
                            a->turning = 1;
                            DivQuaternion(&a->x20, &w, &a->x20);
                            quatNormalize(&a->x20, &a->x20);
                            GetScaleQuaternion(&a->x20, &a->x20, gcGlobalVar.rate);
                            quatNormalize(&a->x20, &a->x20);
                            GetLimitationQuaternion(&a->x20, &a->x20, 0.52359876f);
                            if (__builtin_fabsf(iosGetACosfExact(a->x20.v.w) * 2.0f) < 0.26179937f)
                                GetAdjustQuaternion(&a->x20, &a->x20, 0.26179937f);
                        } else {
                            quatIdentity(&a->x20);
                        }
                    } else {
                        quatIdentity(&a->x20);
                    }
                    if (20.0f < vu0_length3(&l->vel)) {
                        vu0_normalize3(&l->vel, &l->vel);
                        vu0_scale3(&l->vel, &l->vel, 20.0f);
                    } else if (vu0_length3(&l->vel) < 2.0f) {
                        vu0_normalize3(&l->vel, &l->vel);
                        vu0_scale3(&l->vel, &l->vel, 2.0f);
                    }
                }
                a->timer += gcGlobalVar.dt;
                arrowUpdatePastGeometry(a);
                l->vel.v.x = getValueInterp(l->vel.v.x, 0.0f, 10.0f, gcGlobalVar.dt);
                l->vel.v.y = getValueInterp(l->vel.v.y, -15.0f, 2.0f, gcGlobalVar.dt);
                l->vel.v.z = getValueInterp(l->vel.v.z, 0.0f, 10.0f, gcGlobalVar.dt);
                vu0_scale3(&w, &l->vel, gcGlobalVar.dt);
                vu0_add3(l->pos, l->pos, &w);
                if (a->turning != 0) {
                    float r;
                    float rate;

                    r = getRatioFromInterp(5.0f, gcGlobalVar.dt);
                    BLEND(&a->x20, &IdentityQuaternion, &a->x20, r, u.v[1]);
                    rate = gcGlobalVar.dt;
                    BLEND(&u.v[0], &a->x20, &IdentityQuaternion, rate, u.v[2]);
                    vu0_quatMul(l->rot, l->rot, &a->x20);
                } else {
                    static const Vec down = { 0.0f, -1.0f, 0.0f, 1.0f };
                    float r;
                    *(Vec *)&u.v[3] = down;
                    quatRotY(&u.v[2], l->rot);
                    GetDifferencialQuaternionWithNoRegularize(&u.v[1], &u.v[3], &u.v[2], &XUnitVector);
                    vu0_quatMul(&u.v[1], &u.v[1], l->rot);
                    quatNormalize(&u.v[1], &u.v[1]);
                    r = getRatioFromInterp(1.0f, gcGlobalVar.dt);
                    BLEND(l->rot, &u.v[1], l->rot, r, c);
                }
                quatToMatrix(l->mtx, l->rot, l->pos);
                arrowUpdateGeometry(a);
                if (a->timer >= 5.0f)
                    a->state = 9;
                break;
            }
            case 4:
                a->timer += gcGlobalVar.dt;
                if (a->timer >= 30.0f)
                    a->state = 9;
                break;
            case 2:
                a->timer += gcGlobalVar.dt;
                arrowStickUpdate(a);
                if (((Layout *)GetLayoutClass(a->obj))->x124 != 0 ||
                    (a->bubble != 0 && ((Layout *)GetLayoutClass((void *)a->bubble))->x124 != 0)) {
                    if (a->timer >= 180.0f) {
                        a->state = 8;
                        a->timer = 0;
                        clearBubble(a);
                    }
                } else {
                    a->state = 9;
                }
                break;
            case 5:
                a->timer += gcGlobalVar.dt;
                arrowStickUpdate(a);
                if (((Layout *)GetLayoutClass(a->obj))->x124 != 0 ||
                    (a->bubble != 0 && ((Layout *)GetLayoutClass((void *)a->bubble))->x124 != 0)) {
                    if (a->timer >= 180.0f) {
                        a->state = 8;
                        a->timer = 0;
                        clearBubble(a);
                    }
                } else {
                    a->state = 9;
                }
                break;
            case 9:
                arrowRelease(a);
                break;
            case 3:
            case 7:
                break;
            }
        }
        scrRunM(1);
    }
}

static inline void listInit(ArrowList *l)
{
    l->count = 0;
    *(int *)&l->head = 0;
    *(int *)&l->tail = 0;
}

void arrowManagerInit(void)
{
    char param[0x80];
    ArrowInit ini;
    Arrow *n;
    int i;
    int j;
    int size;
    int work;

    scrInit(isysGetThisSubThread());
    listInit(&B_001889A0.active);
    n = B_001889A0.pool;
    listInit(&B_001889A0.free);
    for (j = 24; j >= 0; j--, n++)
        arrowListAppend(&B_001889A0.free, n);
    ini.f0 = 0;
    ini.pos = ZeroPoint;
    ini.rot = &IdentityQuaternion;
    ini.f0C = 0;
    ini.f20 = 0;
    ini.f10 = 0;
    ini.f14 = 0;
    ini.f18 = 0;
    ini.f1C = 1;
    ini.f24 = 0;
    ini.f28 = 0;
    ini.f2C = 1;
    ini.f30 = 0;
    ini.f34 = 0;
    ini.f38 = 0;
    setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_ARROW, &ini);
    size = GetLayoutObjWorkSize(param) + 0x279;
    for (i = 0; i < 3; i++) {
        if (i == 0)
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_EXPARROW, &ini);
        else if (i == 1)
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_SOUNDARROW, &ini);
        else
            setLayoutClassInitParam(param, "arrow_obj", rootPtn, LayoutObjDef_BASE_HARPOON, &ini);
        work = GetLayoutObjWorkSize(param) + 0x279;
        if (size < work)
            size = work;
    }
    D_0017A978 = iosCreatePartition(rootPtn, size * 27);
    B_001889A0.expHit = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_EXP_HIT, 0, &ZeroVector, &IdentityQuaternion, 0);
    _SCRStartLWS(B_001889A0.expHit, -1, 1, 0);
    isysJumpSubThread(arrowManagerThread, 0);
}

static inline Arrow *arrowAlloc(ArrowMgr *pool)
{
    Arrow *n = pool->free.head;

    if (n != 0 && arrowListRemove(&pool->free, n)) {
        arrowListAppend(&B_001889A0.active, n);
        return n;
    }
    return 0;
}

void SCRSetupArrow1ByPlayer2(int unused, int type, Vec *dir, Vec *pos)
{
    Vec rot;
    Vec p;
    Vec d;
    ArrowInit li;
    Vec v;
    Vec gp[4];
    Arrow *n;
    ArrowMgr *pool;
    char *lc;
    void *q;
    float *speed;
    float *range;
    float sp, rg;
    float r1, r2;

    *(s128 *)&d = *(s128 *)dir;
    GetQuaternionByAxisDirZY(&rot, &d, &YUnitVector);
    pool = &B_001889A0;
    *(s128 *)&p = *(s128 *)pos;
    __asm__ __volatile__("" : : "r"(pool));
    n = arrowAlloc(pool);
    if (n == 0) {
        arrowRelease(B_001889A0.active.head);
        n = arrowAlloc(&B_001889A0);
    }
    li.pos = &p;
    li.f0 = 0;
    li.rot = &rot;
    li.f0C = 0;
    li.f20 = 0;
    li.f10 = 0;
    li.f14 = 0;
    li.f18 = 0;
    li.f1C = 1;
    li.f2C = 1;
    li.f24 = 0;
    li.f28 = 0;
    li.f30 = 0;
    li.f34 = 0;
    li.f38 = 0;
    switch (type) {
    case 4:
        n->obj = initLayoutObj("arrow_obj", D_0017A978, LayoutObjDef_BASE_ARROW, &li);
        break;
    case 7:
        n->obj = initLayoutObj("arrow_obj", D_0017A978, LayoutObjDef_BASE_EXPARROW, &li);
        break;
    case 6:
        n->obj = initLayoutObj("arrow_obj", D_0017A978, LayoutObjDef_BASE_SOUNDARROW, &li);
        break;
    case 5:
        n->obj = initLayoutObj("arrow_obj", D_0017A978, LayoutObjDef_BASE_HARPOON, &li);
        break;
    }
    if (n->obj == 0) {
        if (n != 0 && arrowListRemove(&B_001889A0.active, n)) {
            arrowListAppend(&B_001889A0.free, n);
            n->obj = 0;
        }
        return;
    }
    isysAddGroupWithLinkParam(n->obj, &gcGlobalVar.x260[8], 0, 0);
    SetLayoutObjSubDispFunc(n->obj, arrowDispFunc, n);
    lc = GetLayoutClass(n->obj);
    n->kind = type;
    n->result = -1;
    n->time = 0;
    n->state = 0;
    n->xA2 = 1;
    n->xAA = 1;
    n->bubbleKeep = 0;
    n->xA4 = 0;
    n->inWater = 0;
    n->waterY = 0;
    n->startY = 0;
    n->spin = 0;
    n->xA8 = 0;
    n->timer = 0;
    if (getNowPowerRatio() > 1.0f) {
        n->xB0 = getNowPowerRatio();
    } else {
        r1 = getNowPowerRatio();
        r2 = getNowPowerRatio();
        n->xB0 = r1 * r2 * getNowPowerRatio();
    }
    resetAttackPower();
    q = &v;
    sp = 0.0f;
    n->x44 = sp;
    rg = sp;
    __asm__ __volatile__("" : : : "memory");
    quatRotY(q, *(Vec **)(lc + 0x13C));
    switch (n->kind) {
    case 4:
    case 6:
        sp = ScrParam_bow_speed[1];
        rg = ScrParam_bow_range[1];
        break;
    case 7:
        sp = ScrParam_bombbow_speed[1];
        rg = ScrParam_bombbow_range[1];
        break;
    case 5:
        sp = ScrParam_harpoon_speed[1];
        rg = ScrParam_harpoon_range[1];
        break;
    }
    if (sp != 0.0f)
        n->x44 = rg / (sp / 3.6f);
    vu0_scale3(&n->vel, &v, sp * 1000.0f / 3600.0f);
    SetGeometryPointerNodePosState(gp, n->obj, 0, &IdentityQuaternion, ZeroPoint);
    n->bubble = 0;
    switch (n->kind) {
    case 4:
        n->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_SHOOT, gp, ZeroPoint, &IdentityQuaternion, 0);
        break;
    case 7:
        n->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_EXP_SHOOT, gp, ZeroPoint, &IdentityQuaternion, 0);
        break;
    case 6:
        n->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_SOUND_SHOOT, gp, ZeroPoint, &IdentityQuaternion, 0);
        break;
    case 5:
        n->bubble = _SCRSetupLWS(ScriptAnimationObjDef_HARPOON_SHOOT, gp, ZeroPoint, &IdentityQuaternion, 0);
        break;
    }
    if (n->bubble != 0) {
        _SCRStartLWS(n->bubble, -1, 5, &n->bubbleKeep);
        SetScriptObjDeleteCallBackFunc(n->bubble, arrowShootDeleteCallBack, n);
    }
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out), "r"(quat));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}
static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}
/* A position pointer read as part of a quadword, so the load may alias a preceding quadword store. */
typedef union {
    s128 q;
    float *p[4];
} UQ;

/* Debug draw of a grab line: copies (or, in mode 5, offsets by -0.65 along the layout's Y rotation) the two layout positions at 0x134/0x138, builds a matrix looking from the camera along the segment (GetQuaternionByAxisDirZY, quatPosToMatrix), and draws a fading two-colour strip in layer 0x12. The second position pointer is read through a union with the quadword type so it may alias the first copy's store and stays after it. */
static void arrowDispFunc(void *a0, void *a1, Arrow *arg)
{
    FVec4 m[4];
    FVec4 p0;
    FVec4 p1;
    FVec4 tmp;
    FVec4 axis;
    FVec4 quat;
    FVec4 inv[4];
    FVec4 dir;
    FVec4 inv2[4];
    FVec4 lp;
    char *lc;

    lc = GetLayoutClass(arg->obj);
    if (arg->xAA == 0)
        return;
    iosDlPushLayer(0x12);
    modelResetSurface(0x12);
    if (arg->kind != 5) {
        *(s128 *)p0 = **(s128 **)(lc + 0x134);
        *(s128 *)p1 = *(s128 *)((UQ *)(lc + 0x138))->p[0];
    } else {
        quatRotY(tmp, *(float **)(lc + 0x13C));
        vu0_scale3(tmp, tmp, -0.65f);
        vu0_add3(p0, *(float **)(lc + 0x134), tmp);
        vu0_add3(p1, *(float **)(lc + 0x138), tmp);
    }
    matInverse(inv[0], (float *)(iosgluGetCameraContext() + 0x1A0));
    vu0_sub3(dir, inv[3], p0);
    vu0_normalize3(dir, dir);
    vu0_sub4(axis, p0, p1);
    vu0_scale4(axis, axis, 1.0f / vu0_length3(axis));
    GetQuaternionByAxisDirZY(quat, axis, dir);
    quatPosToMatrix(m[0], quat, p1);
    glLoadMatrixf(m[0]);
    glEnable(3);
    glEnable(7);
    glEnable(8);
    glDisable(0);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(5);
    matInverse(inv2[0], m[0]);
    vu0_apply(lp, inv2[0], p0);
    glColor4f(0.7f, 0.7f, 0.7f, 0.0f);
    glVertex3f(-0.01f, 0.0f, 0.0f);
    glVertex3f(0.01f, 0.0f, 0.0f);
    glColor4f(0.7f, 0.7f, 0.7f, 1.0f);
    glVertex3f(-0.01f, 0.0f, lp[2]);
    glVertex3f(0.01f, 0.0f, lp[2]);
    glEnd();
    iosDlPopLayer();
    arg->xAA = 0;
}

static void arrowEnterWater(Arrow *work, void *geometry)
{
    Vec4 rotation;
    char node[0x40];
    Vec4 position;

    GetGeometryPointerPosition(&position, geometry);
    work->waterY = position.v.y;
    SetLayoutObjAccessSwitchThisObjOnly(work->obj, 1);
    SetGeometryPointerNodePosState(node, work->obj, 0, &IdentityQuaternion, ZeroPoint);
    GetStabYRotQuaternion(&rotation, work);
    _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_ARROW_EFF_WATER, 0, &position, &IdentityQuaternion, 0), -1, 3, 0);
    work->inWater = 1;
    work->result = -1;
    if (work->bubble && !work->bubbleKeep)
        isysRequestDeleteObj((void *)work->bubble);
    work->bubble = 0;
    work->bubbleKeep = 0;
    work->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_EFF_BUBBLE, node, ZeroPoint, &IdentityQuaternion, 0);
    _SCRStartLWS(work->bubble, -1, 5, 0);
}

/* Kept apart from quatToMatrix and quatPosToMatrix: the Original loads pos, quat and out into $4, $2 and $3 here. */
static inline void quatPosToRot(float *pos0, float *quat0, float *out0)
{
    register float *pos asm("$4") = pos0;
    register float *quat asm("$2") = quat0;
    register float *out asm("$3") = out0;
__asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quat));
__asm__ __volatile__("sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(pos), "r"(out) : "memory");
}

static inline void updateVelocity(char *c)
{
    UpdateLayoutClassGeometry(c);
    if (gcGlobalVar.dt != 0.0f) {
        vu0_sub4(c + 0x30, *(float **)(c + 0x134), *(float **)(c + 0x138));
        vu0_scale3(c + 0x30, c + 0x30, gcGlobalVar.rate);
    } else
        *(s128 *)(c + 0x30) = ZeroVector.q;
}

static void arrowStickUpdate(Arrow *o)
{
    FVec4 tmp;
    int done = 0;
    char *lc = GetLayoutClass(o->obj);
    if ((void *)o->bubble != 0) {
        if (*(int *)(GetLayoutClass((void *)o->bubble) + 0x124) != 0) {
            if (o->bubbleKeep != 0) {
                SetLayoutObjAccessSwitchThisObjOnly(o->obj, 1);
                if ((void *)o->bubble != 0 && o->bubbleKeep == 0)
                    isysRequestDeleteObj((void *)o->bubble);
                o->bubble = 0;
                o->bubbleKeep = 0;
            }
            do {
                char *c_;
                UpdateLayoutClassPastGeometry(GetLayoutClass(o->obj));
                c_ = GetLayoutClass(o->obj);
                GetGeometryPointerQuaternion(*(float **)(c_ + 0x13C), o->geom);
                o->x20.q = **(s128 **)(c_ + 0x13C);
                GetGeometryPointerPosition(((UQ *)(c_ + 0x134))->p[0], o->geom);
                vu0_quatMul(*(float **)(c_ + 0x13C), *(float **)(c_ + 0x13C), &o->hitRot);
                quatNormalize(*(float **)(c_ + 0x13C), *(float **)(c_ + 0x13C));
                quatRotY(tmp, *(float **)(c_ + 0x13C));
                if (o->kind != 5) {
                    vu0_scale3(tmp, tmp, -0.5f);
                } else {
                    vu0_scale3(tmp, tmp, -0.5f);
                }
                vu0_add3(*(float **)(c_ + 0x134), *(float **)(c_ + 0x134), tmp);
            } while (0);
            ParentLayoutObj(o->obj, o->geom);
            __asm__ __volatile__("");
            quatPosToRot(*(float **)(lc + 0x134), *(float **)(lc + 0x13C), *(float **)(lc + 0x158));
            updateVelocity(GetLayoutClass(o->obj));
            done = 1;
        }
    } else if (*(int *)(GetLayoutClass(o->obj) + 0x124) != 0) {
        do {
            char *c_;
            UpdateLayoutClassPastGeometry(GetLayoutClass(o->obj));
            c_ = GetLayoutClass(o->obj);
            GetGeometryPointerQuaternion(*(float **)(c_ + 0x13C), o->geom);
            o->x20.q = **(s128 **)(c_ + 0x13C);
            GetGeometryPointerPosition(((UQ *)(c_ + 0x134))->p[0], o->geom);
            vu0_quatMul(*(float **)(c_ + 0x13C), *(float **)(c_ + 0x13C), &o->hitRot);
            quatNormalize(*(float **)(c_ + 0x13C), *(float **)(c_ + 0x13C));
            quatRotY(tmp, *(float **)(c_ + 0x13C));
            if (o->kind != 5) {
                vu0_scale3(tmp, tmp, -0.5f);
            } else {
                vu0_scale3(tmp, tmp, -0.5f);
            }
            vu0_add3(*(float **)(c_ + 0x134), *(float **)(c_ + 0x134), tmp);
        } while (0);
        quatPosToRot(*(float **)(lc + 0x134), *(float **)(lc + 0x13C), *(float **)(lc + 0x158));
        updateVelocity(GetLayoutClass(o->obj));
        done = 1;
    }
    if (!done) {
        UpdateLayoutClassPastGeometry(GetLayoutClass(o->obj));
        updateVelocity(GetLayoutClass(o->obj));
    }
}

int arrowFilter(void *surface)
{
    unsigned long attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned long flags = attribute & (0xF800UL << 20);
    unsigned long material = attribute & 0x7C000000UL;
    unsigned long mode = attribute & (0xF000UL << 30);

    if (material == 0x04000000UL || material == 0x64000000UL || material == 0x68000000UL ||
        material == 0x6C000000UL)
        return 0;
    if (material == 0x24000000UL || flags == (0x8000UL << 18) || flags == (0xB800UL << 20) ||
        flags == (0xC000UL << 18) || flags == (0xA000UL << 19) || flags == (0xE000UL << 18) ||
        flags == (0xA000UL << 18) || mode == (0x8000UL << 28))
        return 0;
    return 1;
}

int getSoundBowPos(s128 *out, float *pos)
{
    float best;
    Arrow *e;
    Arrow *next;

    isysGetThisSubThread();
    best = RO_0017CFA4.f;
    for (e = B_001889A0.active.head; e != 0; e = next) {
        char *c = GetLayoutClass(e->obj);

        next = e->next;
        if (e->kind == 6 && e->state == 0) {
            float d = vu0_distSq(*(float **)(c + 0x134), pos);

            if (d < best) {
                best = d;
                *out = **(s128 **)(c + 0x134);
            }
        }
    }
    if (best == RO_0017CFA4.f)
        return 0;
    return 1;
}

int existSoundBow(void)
{
    Arrow *e;
    Arrow *next;

    isysGetThisSubThread();
    for (e = B_001889A0.active.head; e != 0; e = next) {
        next = e->next;
        if (e->kind == 6) {
            if (e->state == 0)
                return 1;
        }
    }
    return 0;
}

int chkNearStickArrow(s128 *out, float *pos, float range)
{
    Arrow *p;
    float r2;

    isysGetThisSubThread();
    r2 = range * range;
    p = B_001889A0.active.head;
    while (p != 0) {
        Arrow *next;
        char *c = GetLayoutClass(p->obj);

        next = p->next;
        if (p->state == 1 || p->state == 2 || p->state == 4 || p->state == 5 || p->state == 6) {
            float *v = *(float **)(c + 0x134);
            if (vu0_distSq(v, pos) < r2 && p->timer <= 0.5f) {
                *out = *(s128 *)v;
                return 1;
            }
        }
        p = next;
    }
    return 0;
}

void allArrowRelease(void)
{
    Arrow *next;
    Arrow *a;

    a = B_001889A0.active.head;
    if (a != NULL) {
        do {
            next = a->next;
            arrowRelease(a);
            a = next;
        } while (a != NULL);
    }
}

int arrowObjThrustParent(void *parent)
{
    Arrow *p = B_001889A0.active.head;

    while (p != 0) {
        Arrow *next = p->next;
        char *c = GetLayoutClass(p->obj);

        if (*(int *)(c + 0x124) != 0 && parent == GetGeometryPointerObject(c + 0xC0)) {
            short t = p->state;

            if (t == 2 || t == 5) {
                p->timer = 180.0f;
                return 1;
            }
        }
        p = next;
    }
    return 0;
}

int getArrowObjParent(void *parent)
{
    Arrow *p = B_001889A0.active.head;
    int n = 0;

    while (p != 0) {
        Arrow *next = p->next;
        char *c = GetLayoutClass(p->obj);

        if (*(int *)(c + 0x124) != 0 && parent == GetGeometryPointerObject(c + 0xC0)) {
            short t = p->state;

            if (t == 2 || t == 5)
                n++;
        }
        p = next;
    }
    return n;
}

static void arrowDispOn(Arrow *p)
{
    p->xAA = 1;
}

static void arrowSetMatrix(void *obj, Arrow *p)
{
    char *layout = GetLayoutClass(obj);
    FVec4 dir;

    vu0_normalize3(dir, &p->vel);
    GetQuaternionByAxisDirZY(*(float **)(layout + 0x13C), dir, &YUnitVector);
    quatPosToMatrix(*(float **)(layout + 0x158), *(float **)(layout + 0x13C), *(float **)(layout + 0x134));
}

static void arrowUpdatePastGeometry(Arrow *a)
{
    UpdateLayoutClassPastGeometry(GetLayoutClass(a->obj));
}

static void arrowUpdateGeometry(Arrow *a)
{
    char *lc = GetLayoutClass(a->obj);
    GcGlobal *g;

    UpdateLayoutClassGeometry(lc);
    g = &gcGlobalVar;
    if (g->dt != 0.0f) {
        float *v = (float *)(lc + 0x30);
        vu0_sub4(v, *(float **)(lc + 0x134), *(float **)(lc + 0x138));
        vu0_scale3(v, v, g->rate);
    } else {
        *(s128 *)(lc + 0x30) = ZeroVector.q;
    }
}

static int arrowClipSurface(void *geometry, void *a, void *b, void *c)
{
    char buf[0x50];
    if (ClipCollisionVariableXZSurface(buf, a, b, c) == 0) {
        return 0;
    }
    CopyGeometryPointer(geometry, buf);
    return 1;
}

static void arrowStick(Arrow *o)
{
    int kind;

    o->timer = 0;
    SetLayoutObjAccessSwitchThisObjOnly(o->obj, 0);
    switch (o->result) {
    case 0:
    case 2:
        o->state = 1;
        break;
    case 1:
        kind = o->kind;
        if (kind == 4 || kind == 6) {
            o->state = 2;
        } else if (kind == 7) {
            o->state = 4;
        } else if (kind == 5) {
            o->state = kind;
        }
        break;
    }
}

static void arrowShootDeleteCallBack(int unused, Arrow *a)
{
    a->bubble = 0;
    a->bubbleKeep = 0;
}
