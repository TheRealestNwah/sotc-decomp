/* The GAMECORE bird boss script Source group (nico_birdBossStart .. SCRFuncBirdSetAttainPosForPathData). */

#include "gamecore/bird_script.h"

extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern char *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern void setReductionCosUserPathWork(void *, float);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern char *getSCRDataCtrlWork(void *);
extern void scrRunM(int);
static void func_00034C98();

void nico_birdBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4213);
    char *c;
    int *w;
    int r;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41E0, 0x10);
    *(int **)(c + 0x1200) = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, *(int *)(GetScriptClass(th) + 0x48));
    setReductionCosUserPathWork(w + 4, 2.09439504f);
    w[0x41B4 / 4] = 0;
    w[0x41B8 / 4] = 0;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"((char *)w + 0x41C0) : "memory");
    w[0x41D4 / 4] = 0;
    w[0x41D8 / 4] = 0;
    isysJumpSubThread(func_00034C98, w);
}

/* Bird path attain: looks up the two event points, follows each one's connecting line to its neighbour, takes the dot of the normalized directions (layout->point, point->neighbour) and sets the attainment position to the point with the larger dot. The loop walks pts/dot through a pointer pinned to s4 with the counter pinned to s5 (an int counter otherwise loses the strength-reduced pointer; char adds a sign extension), and the first VU subtraction pins its operands. The counter and the d0/d1 addresses (held in q0/q1) are set before the loop's pp init, so s4 is set after them as in the Original. An empty asm after the getPointData call keeps the p move into a1 ahead of the pts load, as in the Original. */

extern int GetSCRCharaAIWorkPtr(void);
extern char *GetLayoutClass(int);
extern PathInfo *getPathInfo(int);
extern int getPointDataFromEvent(int, int, int *);
extern short *getConnectLineArray(int, int);
extern short *getLineData(int, short);
extern float *getPointData(int, short);
extern void setAttainmentPos(int, int);
static inline void normalize3(float *v)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

/* returns no value; a void return type moves the scheduling (3 more diffs) */
static inline short sub4(float *d, float *a, float *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float dot3(float *a, float *b)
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

void SCRFuncBirdSetAttainPosForPathData(int obj, int ev0, int ev1)
{
  int pts[2];
  int ids[2];
  float dot[2];
  float d0[4];
  float d1[4];
  int work = GetSCRCharaAIWorkPtr() + 0x10;
  char *lay = GetLayoutClass(obj);
  register PathInfo *info __asm__("$19") = getPathInfo(work);
  register int i __asm__("$21");
  register int *pp __asm__("$20");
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
    __asm__ volatile("");
    {
    register float *pa __asm__("$4") = (float *) *pp;
    register float *lp __asm__("$2") = *((float **) (lay + 0x134));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(q0), "r"(pa), "r"(lp) : "memory");
    }
    sub4(q1, p, (float *) *pp);
    normalize3(q0);
    normalize3(q1);
    *(float *)(pp + 8) = dot3(q0, q1);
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

static void func_00034C98(char *w)
{
    void *th = isysGetThisSubThread();

    while (1) {
        void *t = isysGetThisSubThread();
        char *layout;
        char *other;
        float d;

        SCRExecBossPreProcess(*(int *)w);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        *(float *)(w + 0x41D8) = *(float *)(w + 0x41D4);
        layout = GetLayoutClass((int)th);
        other = *(char **)(getSCRDataCtrlWork(th) + 0x407C);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyzw vf7, vf5, vf6\n"
                             "vmul.xz vf7, vf7, vf7\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "vsqrt Q, vf7x\n"
                             "vwaitq\n"
                             "cfc2 $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(d) : "r"(*(float **)(layout + 0x134)), "r"(*(float **)(other + 0x134))
                             : "$2");
        *(float *)(w + 0x41D4) = d;
        isysGetThisSubThread();
        SCRExecBossPostProcess(*(int *)w);
        scrRunM(1);
    }
}
