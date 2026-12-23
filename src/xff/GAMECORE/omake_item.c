/* The GAMECORE bonus item Source group (nico_delOmakeItem .. demo_op1). */

#include "gc_global.h"
#include "object_class.h"
#include "gamecore/omake_item.h"

extern int D_0017AD3C;
extern void gameflowSetPauseEnable(int);
extern void isysRequestDeleteObj(int);
extern char *GameObject_BIRD_B_DEMO;
extern char *GameObject_GIRL_B;
extern char *GameObject_OP1_LEAF;
extern char *GameObject_DEMO_OP1_STARTER;
extern int D_0017AD48;
extern int SetCharacterObjDemoMotionMode(void *, int, int, float);
extern char *GetScriptCharacterClass(void *);
extern void *SCRGetFirstObj(void *);
extern void FinishDemoCameraOrient(void *);
extern void demoManEnd(void *);
extern void ReleaseGame(int);
extern int DldSysUndefSymbol;
extern int SDemoStationedMotOriData_OPDEMO1_BIRD_B;
extern int SDemoStationedMotOriData_OPDEMO1_CAMERA;
extern int SDemoStationedMotOriData_OPDEMO1_GIRL_B;
extern int SDemoStationedMotOriData_OPDEMO1_HORSE;
extern int SDemoStationedMotOriData_OPDEMO1_LEAF;
extern int SDemoStationedMotOriData_OPDEMO1_LWS;
extern int SDemoStationedMotOriData_OPDEMO1_PLAYER;
extern int opflowOpCancel;
extern int opflowOpDeleteReq;
extern char rootPtn[];
extern int CheckDemoCameraOrientFinished(void *);
extern ObjLayout *GetLayoutClass(void *);
extern char *GetScriptLayoutClass(void *);
extern void PauseGame(int);
extern void *PlayDemoCameraOrient(void *, int, int, void *, void *, float);
extern void SetScriptLayoutObjLetterProcMode(void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void *, void *);
extern void *_SCRMallocAlign(void *, int, int);
extern void *_SCRStartLwsDemoOrient(void *, int, int, void *);
extern void begin_stream_lws_movie_playing_game_camera(void *);
extern int demoManBootChk(void *);
extern void demoManBootRequest(void *);
extern int demoManChkLoadFinish(void *);
extern int demoManChkStart(void *);
extern void demoManSkip(void *, void *);
extern void demoManStart(void *, void *);
extern int demoscrCheckDemoCutSkip(void);
extern int demoscrCheckDemoFinish(void);
extern void fadeIn(int, int, float);
extern void fadeOut(int, int, float);
extern void *get_game_camera(void *);
extern void *get_main_cameraman(void);
extern void *get_main_cameraman_camera_obj(void);
extern void *iosCreatePartition(void *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *isysGetThisSubThread(void);
extern void opflowOp1End(void);
extern void opflowSetDemoFrame(float);
extern void scrRun(void);
extern void setNowLoadingMessageDisplayFlag(int);

extern char IdentityQuaternion[];
extern int ScriptAnimationObjDef_HOME_ITEM_LIGHTNING_END;
extern int SCRGetGetGeometryPointerLegalParentObj(void *);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void gStatGobjDispGflagSet(unsigned int *);
extern int getGameHardMode(void);
extern int nico_CreatePlayerGetItemObject(int, char *);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;

    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

static inline char *dldResolve(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;

    return (t != 0 && t != (char *)DldSysUndefSymbol)
        ? *(char **)(t + 0x10) + ((*h >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
        : 0;
}

/* Gives the player the item of an omake object, starts its effect and deletes it. */
void nico_getOmakeItem(int obj, int arg)
{
    ObjLayout *lay = GetLayoutClass((void *)obj);
    ObjLayout *parent = GetLayoutClass((void *)SCRGetGetGeometryPointerLegalParentObj(lay->parentPoint));
    unsigned int *gobj = (unsigned int *)dldResolve((unsigned int *)((char *)parent->releaseArg + 0x10));
    unsigned int *item;
    int hard;
    char *res;
    unsigned int v, *p;

    gStatGobjDispGflagSet(gobj);
    item = (unsigned int *)dldResolve(gobj);
    hard = getGameHardMode();
    if (hard != 0)
        v = item[2];
    else
        v = item[0];
    if (v != 0) {
        if (hard == 0)
            res = dldResolve(&item[1]);
        else
            res = dldResolve(&item[3]);
        D_0017AD3C = nico_CreatePlayerGetItemObject((int)SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]), res);
    }
    _SCRStartLWS(_SCRSetupLWS(
        ScriptAnimationObjDef_HOME_ITEM_LIGHTNING_END, 0, lay->worldPos, IdentityQuaternion, arg), -1, 3, 0);
    isysRequestDeleteObj(obj);
}

void nico_delOmakeItem(void)
{
    gameflowSetPauseEnable(1);
    isysRequestDeleteObj(D_0017AD3C);
}

static void func_00070E48(void *unused, void **demo)
{
    SetCharacterObjDemoMotionMode(*(void **)(GameObject_BIRD_B_DEMO + 8), 0, 0, 0.0f);
    *(int *)(GetScriptCharacterClass(*(void **)(GameObject_BIRD_B_DEMO + 8)) + 0x1204) = 0;
    SetCharacterObjDemoMotionMode(*(void **)(GameObject_GIRL_B + 8), 0, 0, 0.0f);
    *(int *)(GetScriptCharacterClass(*(void **)(GameObject_GIRL_B + 8)) + 0x1204) = 0;
    SetCharacterObjDemoMotionMode(*(void **)(GameObject_OP1_LEAF + 8), 0, 0, 0.0f);
    *(int *)(GetScriptCharacterClass(*(void **)(GameObject_OP1_LEAF + 8)) + 0x1204) = 0;
    if (D_0017AD48 != 0) {
        SetCharacterObjDemoMotionMode(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]), 0, 0, 10.0f);
        *(int *)(GetScriptCharacterClass(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER])) + 0x1204) = 0;
        SetCharacterObjDemoMotionMode(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]), 0, 0, 10.0f);
        *(int *)(GetScriptCharacterClass(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE])) + 0x1204) = 0;
    }
    isysRequestDeleteObj(demo[1]);
    FinishDemoCameraOrient(demo[0]);
    demoManEnd(*(void **)(GameObject_DEMO_OP1_STARTER + 8));
    ReleaseGame(1);
}

void demo_op1(void)
{
    void *obj = *(void **)(GameObject_DEMO_OP1_STARTER + 8);
    void *th = isysGetThisSubThread();
    void *part = iosCreatePartition(rootPtn, 0x3B);
    char *lc;
    void **m;
    void *cam;
    char *lay;
    float f;
    char *g;
    void *o;

    /* The empty asm statements below keep each GameObject pointer in its own register (lui $v1, lw $v0), as the Original does. */
    *(void **)(GetScriptLayoutClass(th) + 0x2D4) = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    lc = GetScriptLayoutClass(th);
    m = _SCRMallocAlign(part, 8, 0x10);
    *(void ***)(lc + 0x2D8) = m;
    demoManBootRequest(obj);
    while (demoManBootChk(obj) != 1)
        scrRun();
    while (((volatile struct { char pad[0x1AC]; int x; } *)((char *)&gcGlobalVar))->x != 0)
        scrRun();
    opflowSetDemoFrame(0.0f);
    cam = get_main_cameraman_camera_obj();
    lay = GetLayoutClass(th);
    if (*(unsigned int **)(GetScriptLayoutClass(*(void **)(GameObject_DEMO_OP1_STARTER + 8)) + 0x2DC) != 0)
        f = *(float *)(resourceData(*(unsigned int **)(GetScriptLayoutClass(*(void **)(GameObject_DEMO_OP1_STARTER + 8)) + 0x2DC)) + 0x10);
    else
        f = 1.0f;
    g = &gcGlobalVar.objGroups[OBJ_PLAYER];
    m[0] = PlayDemoCameraOrient(cam, SDemoStationedMotOriData_OPDEMO1_CAMERA + 4, *(int *)(lay + 0x134), th, *(void **)(GameObject_DEMO_OP1_STARTER + 8), f);
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    { void *t = SCRGetFirstObj(g); o = t; }
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_PLAYER + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), 0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    o = SCRGetFirstObj(g + 4);
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_HORSE + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), 0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { char *gg = GameObject_BIRD_B_DEMO; __asm__("" : "+r"(gg)); o = *(void **)(gg + 8); }
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_BIRD_B + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), 0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { char *gg = GameObject_GIRL_B; __asm__("" : "+r"(gg)); o = *(void **)(gg + 8); }
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_GIRL_B + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), 0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { char *gg = GameObject_OP1_LEAF; __asm__("" : "+r"(gg)); o = *(void **)(gg + 8); }
    *(int *)(GetScriptCharacterClass(o) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_LEAF + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), 0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    m[1] = _SCRStartLwsDemoOrient(m[0], SDemoStationedMotOriData_OPDEMO1_LWS + 4, *(int *)((char *)GetLayoutClass(th) + 0x134), th);
    demoManStart(*(void **)(GameObject_DEMO_OP1_STARTER + 8), m[0]);
    while (demoManChkStart(*(void **)(GameObject_DEMO_OP1_STARTER + 8)) != 0)
        scrRun();
    setNowLoadingMessageDisplayFlag(0);
    { register float one __asm__("$f12"); one = 1.0f; fadeIn(0, 0, one); }
    SetScriptObjDeleteCallBackFunc(th, 0, m);
    while (!CheckDemoCameraOrientFinished(m[0]) && !(D_0017AD48 = demoscrCheckDemoFinish())) {
        opflowSetDemoFrame(*(float *)((char *)m[0] + 0x3C));
        if (demoscrCheckDemoCutSkip() && demoManChkLoadFinish(*(void **)(GameObject_DEMO_OP1_STARTER + 8)))
            demoManSkip(*(void **)(GameObject_DEMO_OP1_STARTER + 8), m[0]);
        scrRun();
    }
    if (D_0017AD48) {
        opflowOpCancel = 1;
        PauseGame(1);
        fadeOut(1, 0, 0.4f);
        func_00070E48(th, m);
    }
    opflowOp1End();
    while (!opflowOpDeleteReq)
        scrRun();
    if (!D_0017AD48)
        func_00070E48(th, m);
}
