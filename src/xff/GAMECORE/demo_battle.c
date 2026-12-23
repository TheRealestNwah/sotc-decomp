/* Battle demo Source group: IsGeoColStatus, the demo end handler func_00060F78 and demo_battle. */

#include "script_class.h"
#include "gc_global.h"
#include "gamecore/demo_battle.h"

extern int nico_GetGeometryPointerAttr(void *);
extern int *DldSysUndefSymbol;
extern DemoEnt *B_0018AF70;
extern int B_0018AF74;
extern int B_0018AF64;
extern int B_0018AF78;
extern int SCRGetFirstObj(void *);
extern void SetCharacterObjDemoMotionMode(int, int, int, float);
extern ScriptCharacter *GetScriptCharacterClass(int);
extern void isysRequestDeleteObj(int);
extern void FinishDemoCameraOrient(void *);
extern int get_main_cameraman(void);
extern int get_game_camera(int);
extern void end_stream_lws_movie_playing_game_camera(int);
extern void demoManEnd(int);
extern void jumphokoraflowDemoEnd(int);

int IsGeoColStatus(void *g, int mask, int value)
{
    return (nico_GetGeometryPointerAttr(g) & mask) == value;
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static void func_00060F78(void *unused, int *w)
{
    int flow;
    int i;
    int obj;
    char *e;
    DemoEnt *ent;

    flow = *(int *)(*(char **)w + 0x40) + 1;
    for (i = 0; i < B_0018AF74; i++) {
        ent = B_0018AF70;
        ent += i;
        e = dldElem(&ent->h);
        if (e != 0)
            obj = *(int *)(e + 8);
        else
            obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
        SetCharacterObjDemoMotionMode(obj, 0, 0, 0.0f);
        GetScriptCharacterClass(obj)->demo = 0;
    }
    isysRequestDeleteObj(w[1]);
    FinishDemoCameraOrient((void *)w[0]);
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    demoManEnd(B_0018AF64);
    jumphokoraflowDemoEnd(B_0018AF78 == 0 ? 0 : flow);
}

/* demo_battle: the Original recomputes tab + 4 for the count lookup; the barrier on tab
 * inside the d lookup stops gcc reusing it without adding an issue slot to the count block. */
extern int rootPtn;
extern char SH_StageDataDEFAULT[];
extern char *B_0018AF68;
extern char *B_0018AF6C;
extern float B_0018AF7C;
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptLayout *GetScriptLayoutClass(void *);
extern char *GetLayoutClass(void *);
extern void SetScriptLayoutObjLetterProcMode(void *, int);
extern int *_SCRMallocAlign(int, int, int);
extern void jumphokoraGetDemoInfo(int *, int *);
extern void demoManBootRequest(int);
extern int demoManBootChk(int);
extern void scrRun(void);
extern int jumphokoraflowDemoStart(void);
extern int get_main_cameraman_camera_obj(void);
extern int PlayDemoCameraOrient(int, char *, int, void *, int, float);
extern void begin_stream_lws_movie_playing_game_camera(int);
extern int isysAddGroupWithLinkParam(int, int, int, int);
extern int _SCRStartLwsDemoOrient(int, char *, int, void *);
extern void demoManStart(int, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void *, int *), int *);
extern int CheckDemoCameraOrientFinished(int);
extern int demoscrCheckDemoFinish(void);
extern int demoscrCheckDemoCutSkip(void);
extern int demoManChkLoadFinish(int);
extern void demoManSkip(int, int);
extern void fadeOut(int, int, float);

static inline int dldCount(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
}

/* The two references at offset zero reload the encoded index after resolving the module. */
#define DEMO_DATA(dst, ref, reload) { \
    unsigned int *handle = (unsigned int *)(ref); \
    unsigned int encoded = *handle; \
    int offset = encoded & 0x3FFFF; \
    char *module = offset ? *(char **)((char *)handle - offset) : 0; \
    dst = module && module != (char *)DldSysUndefSymbol \
        ? *(char **)(module + 0x10) + (((reload ? *handle : encoded) >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC) \
        : 0; \
}

void demo_battle(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(&rootPtn, 0x3B);
    ScriptLayout *c;
    int *m;
    char *tab;
    char *e;
    char *d;
    int n, count;
    float speed;
    int i;
    int obj;
    DemoEnt *ent;
    char *stage, *info, *starter, *demo;
    int idx;
    int skip;

    GetScriptLayoutClass(th)->partition = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    c = GetScriptLayoutClass(th);
    m = _SCRMallocAlign(part, 8, 0x10);
    c->work = m;

    tab = *(char **)(SH_StageDataDEFAULT + 0x10);
    B_0018AF78 = 0;
    jumphokoraGetDemoInfo(&idx, &skip);
    tab += idx * 0x14;
    tab += 4;
    {
        unsigned int encoded = *(unsigned int *)tab;
        int offset = encoded & 0x3FFFF;
        tab = offset ? *(char **)(tab - offset) : 0;
        stage = tab && tab != (char *)DldSysUndefSymbol
            ? *(char **)(tab + 0x10) + ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(tab + 8) + 0xC)
            : 0;
    }
    DEMO_DATA(info, stage, 1);
    DEMO_DATA(starter, info + 4, 0);
    B_0018AF64 = *(int *)(starter + 8);
    DEMO_DATA(demo, starter, 1);
    DEMO_DATA(tab, demo + 0x30, 0);
    {
        unsigned int *handle = (unsigned int *)(tab + 4);
        unsigned int encoded = *handle;
        int offset = encoded & 0x3FFFF;
        char *module = offset ? *(char **)((char *)handle - offset) : 0;
        asm("" : "+r"(tab));
        d = module && module != (char *)DldSysUndefSymbol
            ? *(char **)(module + 0x10) + ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC) : 0;
    }
    n = dldCount((unsigned int *)(tab + 4));
    speed = B_0018AF7C = *(float *)(tab + 0x10);
    count = n - 2;
    if (n < 2)
        count = 0;
    B_0018AF6C = d + n * 12 - 12;
    B_0018AF68 = d;
    B_0018AF74 = count;
    B_0018AF70 = (DemoEnt *)(d + 12);

    demoManBootRequest(B_0018AF64);
    while (demoManBootChk(B_0018AF64) != 1)
        scrRun();
    while (!jumphokoraflowDemoStart())
        scrRun();

    m[0] = PlayDemoCameraOrient(get_main_cameraman_camera_obj(), B_0018AF68 + 4,
                                *(int *)(GetLayoutClass(th) + 0x134), th, B_0018AF64, B_0018AF7C);
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    for (i = 0; i < B_0018AF74; i++) {
        ent = B_0018AF70 + i;
        e = dldElem(&ent->h);
        if (e != 0)
            obj = *(int *)(e + 8);
        else
            obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]);
        GetScriptCharacterClass(obj)->demo = 1;
        SetCharacterObjDemoMotionMode(obj, (int)&ent->b, *(int *)(GetLayoutClass(th) + 0x134), 0.0f);
        isysAddGroupWithLinkParam(obj, m[0], 0, 0);
    }

    m[1] = _SCRStartLwsDemoOrient(m[0], B_0018AF6C + 4, *(int *)(GetLayoutClass(th) + 0x134), th);
    demoManStart(B_0018AF64, m[0]);
    SetScriptObjDeleteCallBackFunc(th, func_00060F78, m);
    while (!CheckDemoCameraOrientFinished(m[0]) && !(B_0018AF78 = demoscrCheckDemoFinish())) {
        if (demoscrCheckDemoCutSkip() && demoManChkLoadFinish(B_0018AF64))
            demoManSkip(B_0018AF64, m[0]);
        scrRun();
    }
    if (skip || B_0018AF78)
        fadeOut(1, 0, 1.0f);
    func_00060F78(th, m);
    SetScriptObjDeleteCallBackFunc(th, 0, 0);
}
#undef DEMO_DATA
