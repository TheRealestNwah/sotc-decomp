/* The GAMECORE bonus item Source group (nico_delOmakeItem .. demo_op1). */

#include "port.h"
#include "game_object.h"
#include "demo_object.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "script_class.h"
#include "gamecore/omake_item.h"

extern int D_0017AD3C;
extern void gameflowSetPauseEnable(int);
extern void isysRequestDeleteObj(int);
extern GameObject *GameObject_BIRD_B_DEMO;
extern GameObject *GameObject_GIRL_B;
extern GameObject *GameObject_OP1_LEAF;
extern GameObject *GameObject_DEMO_OP1_STARTER;
extern int D_0017AD48;
extern int SetCharacterObjDemoMotionMode(void *, int, int, float);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void *SCRGetFirstObj(void *);
extern void FinishDemoCameraOrient(void *);
extern void demoManEnd(void *);
extern void ReleaseGame(int);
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
extern ScriptLayout *GetScriptLayoutClass(void *);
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
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif

extern char IdentityQuaternion[];
extern int ScriptAnimationObjDef_HOME_ITEM_LIGHTNING_END;
extern int SCRGetGetGeometryPointerLegalParentObj(void *);
extern int _SCRSetupLWS(int, int, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void gStatGobjDispGflagSet(unsigned int *);
extern int getGameHardMode(void);
extern int nico_CreatePlayerGetItemObject(int, char *);

/* Gives the player the item of an omake object, starts its effect and deletes it. */
void nico_getOmakeItem(int obj, int arg)
{
    ObjLayout *lay = GetLayoutClass((void *)obj);
    ObjLayout *parent = GetLayoutClass((void *)SCRGetGetGeometryPointerLegalParentObj(lay->parentPoint));
    unsigned int *gobj = (unsigned int *)dldResolveReload((unsigned int *)((char *)parent->releaseArg + 0x10));
    unsigned int *item;
    int hard;
    char *res;
    unsigned int v, *p;

    gStatGobjDispGflagSet(gobj);
    item = (unsigned int *)dldResolveReload(gobj);
    hard = getGameHardMode();
    if (hard != 0)
        v = item[2];
    else
        v = item[0];
    if (v != 0) {
        if (hard == 0)
            res = dldResolveReload(&item[1]);
        else
            res = dldResolveReload(&item[3]);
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

static void omakeDemoFinish(void *unused, void **demo)
{
    SetCharacterObjDemoMotionMode(GameObject_BIRD_B_DEMO->obj, 0, 0, 0.0f);
    GetScriptCharacterClass(GameObject_BIRD_B_DEMO->obj)->demo = 0;
    SetCharacterObjDemoMotionMode(GameObject_GIRL_B->obj, 0, 0, 0.0f);
    GetScriptCharacterClass(GameObject_GIRL_B->obj)->demo = 0;
    SetCharacterObjDemoMotionMode(GameObject_OP1_LEAF->obj, 0, 0, 0.0f);
    GetScriptCharacterClass(GameObject_OP1_LEAF->obj)->demo = 0;
    if (D_0017AD48 != 0) {
        SetCharacterObjDemoMotionMode(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]), 0, 0, 10.0f);
        GetScriptCharacterClass(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]))->demo = 0;
        SetCharacterObjDemoMotionMode(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]), 0, 0, 10.0f);
        GetScriptCharacterClass(SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE]))->demo = 0;
    }
    isysRequestDeleteObj(demo[1]);
    FinishDemoCameraOrient(demo[0]);
    demoManEnd(GameObject_DEMO_OP1_STARTER->obj);
    ReleaseGame(1);
}

void demo_op1(void)
{
    void *obj = GameObject_DEMO_OP1_STARTER->obj;
    void *th = isysGetThisSubThread();
    void *part = iosCreatePartition(rootPtn, 0x3B);
    ScriptLayout *lc;
    void **m;
    void *cam;
    ObjLayout *lay;
    float f;
    char *g;
    void *o;

    /* The empty asm statements below keep each GameObject pointer in its own register (lui $v1, lw $v0), as the Original does. */
    *(void * *)&GetScriptLayoutClass(th)->partition = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    lc = GetScriptLayoutClass(th);
    m = _SCRMallocAlign(part, 8, 0x10);
    lc->work = m;
    demoManBootRequest(obj);
    while (demoManBootChk(obj) != 1)
        scrRun();
    while (((volatile struct { char pad[0x1AC]; int x; } *)((char *)&gcGlobalVar))->x != 0)
        scrRun();
    opflowSetDemoFrame(0.0f);
    cam = get_main_cameraman_camera_obj();
    lay = GetLayoutClass(th);
    if (GetScriptLayoutClass(GameObject_DEMO_OP1_STARTER->obj)->data != 0)
        f = *(float *)(dldResolveReload(GetScriptLayoutClass(GameObject_DEMO_OP1_STARTER->obj)->data) +
                       0x10);
    else
        f = 1.0f;
    g = &gcGlobalVar.objGroups[OBJ_PLAYER];
    m[0] = PlayDemoCameraOrient(cam, SDemoStationedMotOriData_OPDEMO1_CAMERA + 4, (int)lay->worldPos, th,
                                GameObject_DEMO_OP1_STARTER->obj, f);
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    { void *t = SCRGetFirstObj(g); o = t; }
    GetScriptCharacterClass(o)->demo = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_PLAYER + 4, (int)GetLayoutClass(th)->worldPos,
                                  0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    o = SCRGetFirstObj(g + 4);
    GetScriptCharacterClass(o)->demo = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_HORSE + 4, (int)GetLayoutClass(th)->worldPos,
                                  0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { GameObject *gg = GameObject_BIRD_B_DEMO; ASM_BARRIER("" : "+r"(gg)); o = gg->obj; }
    GetScriptCharacterClass(o)->demo = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_BIRD_B + 4, (int)GetLayoutClass(th)->worldPos,
                                  0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { GameObject *gg = GameObject_GIRL_B; ASM_BARRIER("" : "+r"(gg)); o = gg->obj; }
    GetScriptCharacterClass(o)->demo = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_GIRL_B + 4, (int)GetLayoutClass(th)->worldPos,
                                  0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    { GameObject *gg = GameObject_OP1_LEAF; ASM_BARRIER("" : "+r"(gg)); o = gg->obj; }
    GetScriptCharacterClass(o)->demo = 1;
    SetCharacterObjDemoMotionMode(o, SDemoStationedMotOriData_OPDEMO1_LEAF + 4, (int)GetLayoutClass(th)->worldPos,
                                  0.0f);
    isysAddGroupWithLinkParam(o, m[0], 0, 0);
    m[1] = _SCRStartLwsDemoOrient(m[0], SDemoStationedMotOriData_OPDEMO1_LWS + 4, (int)GetLayoutClass(th)->worldPos,
                                  th);
    demoManStart(GameObject_DEMO_OP1_STARTER->obj, m[0]);
    while (demoManChkStart(GameObject_DEMO_OP1_STARTER->obj) != 0)
        scrRun();
    setNowLoadingMessageDisplayFlag(0);
    { register float one REGPIN("$f12"); one = 1.0f; fadeIn(0, 0, one); }
    SetScriptObjDeleteCallBackFunc(th, 0, m);
    while (!CheckDemoCameraOrientFinished(m[0]) && !(D_0017AD48 = demoscrCheckDemoFinish())) {
        opflowSetDemoFrame(((DemoCamObj *)m[0])->time);
        if (demoscrCheckDemoCutSkip() && demoManChkLoadFinish(GameObject_DEMO_OP1_STARTER->obj))
            demoManSkip(GameObject_DEMO_OP1_STARTER->obj, m[0]);
        scrRun();
    }
    if (D_0017AD48) {
        opflowOpCancel = 1;
        PauseGame(1);
        fadeOut(1, 0, 0.4f);
        omakeDemoFinish(th, m);
    }
    opflowOp1End();
    while (!opflowOpDeleteReq)
        scrRun();
    if (!D_0017AD48)
        omakeDemoFinish(th, m);
}
