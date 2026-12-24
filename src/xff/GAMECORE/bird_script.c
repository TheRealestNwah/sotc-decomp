#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The GAMECORE bird boss script Source group (nico_birdBossStart .. SCRFuncBirdSetAttainPosForPathData). */

#include "port.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/bird_script.h"

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern ScriptClass *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern void setReductionCosUserPathWork(void *, float);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern void scrRunM(int);
static void birdMain(BirdWork *w);

void nico_birdBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4213);
    ScriptCharacter *c;
    BirdWork *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (BirdWork *)_SCRMallocAlign(part, sizeof(BirdWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    setReductionCosUserPathWork(&w->script, 2.09439504f);
    w->x41B4 = 0;
    w->x41B8 = 0;
    vu0_clear(w->x41C0);
    w->playerDist = 0.0f;
    w->lastPlayerDist = 0.0f;
    isysJumpSubThread(birdMain, w);
}

/* Bird path attain: looks up the two event points, follows each one's connecting line to its neighbour, takes the dot of the normalized directions (layout->point, point->neighbour) and sets the attainment position to the point with the larger dot. The loop walks pts/dot through a pointer pinned to s4 with the counter pinned to s5 (an int counter otherwise loses the strength-reduced pointer; char adds a sign extension), and the first VU subtraction pins its operands. The counter and the d0/d1 addresses (held in q0/q1) are set before the loop's pp init, so s4 is set after them as in the Original. An empty asm after the getPointData call keeps the p move into a1 ahead of the pts load, as in the Original. */

extern int GetSCRCharaAIWorkPtr(PS2_VOID());
extern ObjLayout *GetLayoutClass(int);
extern PathInfo *getPathInfo(int);
extern int getPointDataFromEvent(int, int, int *);
extern short *getConnectLineArray(int, int);
extern short *getLineData(int, short);
extern float *getPointData(int, short);
extern void setAttainmentPos(int, int);
/* returns no value; a void return type moves the scheduling (3 more diffs) */
static inline short sub4(float *d, float *a, float *b)
{
#ifdef TARGET_PC
{
    EeReg o0 = EE_REG(d);
    EeReg o1 = EE_REG(a);
    EeReg o2 = EE_REG(b);
    vu0_load(5, EE_ADDR(o1, 0x0));
    vu0_load(6, EE_ADDR(o2, 0x0));
    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
    vu0_store(EE_ADDR(o0, 0x0), 7);
}
#else
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
#endif
}

void SCRFuncBirdSetAttainPosForPathData(int obj, int ev0, int ev1)
{
#ifdef TARGET_PC
  /* One block, as the PS2's frame lays these out: the loop reaches dot through
   * a pointer into pts. */
  struct { int pts[2]; int ids[2]; float dot[2]; float d0[4]; float d1[4]; } frame;
  int *const pts = frame.pts;
  int *const ids = frame.ids;
  float *const dot = frame.dot;
  float *const d0 = frame.d0;
  float *const d1 = frame.d1;
#else
  int pts[2];
  int ids[2];
  float dot[2];
  float d0[4];
  float d1[4];
#endif
  int work = GetSCRCharaAIWorkPtr(PS2_IMPLICIT(obj)) + 0x10;
  char *lay = GetLayoutClass(obj);
  register PathInfo *info REGPIN("$19") = getPathInfo(work);
  register int i REGPIN("$21");
  register int *pp REGPIN("$20");
  pts[0] = getPointDataFromEvent(work, ev0, &ids[0]);
  pts[1] = getPointDataFromEvent(work, ev1, &ids[1]);
  if (pts[0] == 0)
  {
    return;
  }
  if (pts[1] == 0)
  {
    setAttainmentPos(work, pts[0]);
    return;
  }
  {
  float *q0, *q1;
  i = 0; q0 = d0; q1 = d1;
  for (pp = pts; i < 2; i++, pp++)
  {
    short *line = getLineData(info->lines, *getConnectLineArray(info->pts, ids[i]));
    short next;
    float *p;
    if (line == 0)
    {
      return;
    }
    next = line[0];
    if (ids[i] == next)
    {
      next = line[1];
    }
    p = getPointData(info->pts, next);
    ASM_BARRIER_VOLATILE("");
    {
    register float *pa REGPIN("$4") = (float *) *pp;
    register float *lp REGPIN("$2") = *((float **) (lay + 0x134));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q0);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(lp);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(q0), "r"(pa), "r"(lp) : "memory");
#endif
    }
    sub4(q1, p, (float *) *pp);
    vu0_unit3(q0);
    vu0_unit3(q1);
    *(float *)(pp + 8) = vu0_dot3(q0, q1);
  }

  }
  if (dot[0] > dot[1])
  {
    setAttainmentPos(work, pts[0]);
  }
  else
  {
    setAttainmentPos(work, pts[1]);
  }
}

static void birdMain(BirdWork *w)
{
    void *th = isysGetThisSubThread();

    while (1) {
        void *t = isysGetThisSubThread();
        ObjLayout *layout;
        char *other;
        float d;

        SCRExecBossPreProcess(w->boss);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        w->lastPlayerDist = w->playerDist;
        layout = GetLayoutClass((int)th);
        other = (char *)getSCRDataCtrlWork(th)->playerLayout;
        d = vu0_distXZ(layout->worldPos, ((ObjLayout *)other)->worldPos);
        w->playerDist = d;
        isysGetThisSubThread();
        SCRExecBossPostProcess(w->boss);
        scrRunM(1);
    }
}
