/* st_activedemo: Parked attempt, 67 diffs, same size. The demo count (cnt < 2 ? 0 : cnt - 2) is stored to B_00188994 and passed to demoManBootRequest, like the Original (an earlier draft stored an uninitialized local at 65). Remaining: tbl in t0 vs a2, the count in v1 vs a1 (extra copies), d in s4 vs s3 (prologue swap), second loop condition v0 vs v1. */
#ifdef NONMATCHING

extern int DldSysUndefSymbol;
extern char gcGlobalVar[];
typedef struct 
{
  int a;
  int b;
  unsigned int h;
} Ent;
extern int B_00188984;
extern Ent *B_00188988;
extern Ent *B_0018898C;
extern Ent *B_00188990;
extern int B_00188994;
extern float B_00188998;
extern void func_00031418(void *, void **);
extern int isysGetThisSubThread(void);
extern char *getActivedemoStage(void);
extern void demoManBootRequest(int, int, Ent *);
extern int demoManBootChk(int);
extern int chkActiveDemoStart(void);
extern void scrRun(void);
extern void *get_main_cameraman_camera_obj(void);
extern void *PlayDemoCameraOrient(void *, void *, void *, int, float);
extern char *GetLayoutClass(int);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void begin_stream_lws_movie_playing_game_camera(void *);
extern void end_stream_lws_movie_playing_game_camera(void *);
extern void *SCRGetFirstObj(void *);
extern char *GetScriptCharacterClass(void *);
extern void SetCharacterObjDemoMotionMode(void *, void *, void *, float);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *_SCRStartLwsDemoOrient(void *, void *, void *, int);
extern void demoManStart(int, void *);
extern void SetScriptObjDeleteCallBackFunc(int, void (*)(void *, void **), void *);
extern int CheckDemoCameraOrientFinished(void *);
extern int demoscrCheckDemoCutSkip(void);
extern int demoManChkLoadFinish(int);
extern void demoManSkip(int, void *);
extern void isysRequestDeleteObj(void *);
extern void FinishDemoCameraOrient(void *);
extern void activedemoflowDemoEnd(void);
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
  th = isysGetThisSubThread();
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
  n = (cnt < 2) ? (0) : (cnt - 2);
  B_0018898C = (((Ent *) tbl) + cnt) - 1;
  B_00188998 = f;
  B_00188994 = n;
  B_00188990 = ((Ent *) tbl) + 1;
  B_00188988 = (Ent *) tbl;
  demoManBootRequest(B_00188984, n, (Ent *) tbl);
  while (demoManBootChk(B_00188984) != 1)
  {
    scrRun();
  }

  while (chkActiveDemoStart() == 0)
  {
    scrRun();
  }

  i = 0;
  d[0] = PlayDemoCameraOrient(get_main_cameraman_camera_obj(), &B_00188988->b, *((void **) (GetLayoutClass(th) + 0x134)), th, B_00188998);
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
      obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    }
    *((int *) (GetScriptCharacterClass(obj) + 0x1204)) = 1;
    SetCharacterObjDemoMotionMode(obj, &e->b, *((void **) (GetLayoutClass(th) + 0x134)), 0.0f);
    isysAddGroupWithLinkParam(obj, d[0], 0, 0);
  }

  d[1] = _SCRStartLwsDemoOrient(d[0], &B_0018898C->b, *((void **) (GetLayoutClass(th) + 0x134)), th);
  demoManStart(B_00188984, d[0]);
  SetScriptObjDeleteCallBackFunc(th, func_00031418, d);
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
      obj = SCRGetFirstObj(gcGlobalVar + 0x2B4);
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

#endif
