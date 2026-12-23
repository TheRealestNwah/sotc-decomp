#include "port.h"
#include "game_object.h"
#include "gc_global.h"
#include "object_class.h"
#include "gamecore/initgcchartest.h"
#include "gamecore/script_main.h"

extern int rootPtn;
extern int D_00179E90;
extern int D_00179E94;
extern int D_00179E98;
extern char RO_0017C910[];
extern char padManagerData[];
extern s128 ZeroVector;
extern void *DldSysUndefSymbol;
extern GameObject *GameObject_LAKE_ENV;
extern int SCRJudgeVolumeDef_PLAYER_WHISTLE_AREA;

extern EE_LONG iosGetTCountExtension(void);
extern void *isysGetThisSubThread(void);
extern void *gcCreateScriptObj(void *, int, void *, int, int, int, char *);
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(int);

/* Cameraman manager. */
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void *create_cameraman(void *, float, void *, void *, void *, void *, int, int);
#ifdef TARGET_PC
#define create_cameraman(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, int, int, int, float))create_cameraman)(a0, a2, a3, a4, a5, a6, a7, a1)
#endif
extern void init_cameraman_manager(void);
extern void *get_camera_obj(void *);
extern void *get_clip_screen(void *);
extern void set_scissor_screen_size(void *, int, int, int);
extern void update_clip_screen(void *);
extern void *employ_cameraman(void *);
extern void change_main_cameraman(void *);
extern void *get_main_cameraman(void);
extern void *get_main_cameraman_camera_obj(void);
extern void doit_cameraman_manager(float);

/* Object groups. */
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern int *isysGetGroupSrhNext(int *);
extern void _isysDeleteGroup(int, void *, int);
extern void isysAddGroupRelativeWithLinkParam(int, void *, int *, int, int, int);
extern void isysRequestDeleteObj(void *);
extern int SCRGetGetGeometryPointerLegalParentObj(void *);
extern int GetGeometryPointerObject(void *);
extern void *GetScriptPriorityGroup(int);
extern void updatePathInfo(void);

/* Task setup. */
extern void setScriptAnimationObjChildStatus();
extern void st_gameflow();
extern void st_controltarget();
extern void st_camfinalizer();
extern void nico_soundScriptStart();
extern void st_reloadtask();
extern void SetScriptAnimationGlobalBaseInfo(void *);
extern void SetScriptCharDefaultScriptFunc(void *);
extern void createBinaryMemoryInfoWindow(void);
extern void initSortDisplayObj(void);
extern void CreateStageManager(int);
extern void CreateStageBoundaryManager(int);
extern void CreateBgmThread(void *);
extern void scrDemoInit(void);
extern void setBossPathColiGroup(void *);
extern void setHorsePathColiGroup(void *);

/* Per-frame tasks. */
extern void iosCopyMatrix(void *, void *);
extern void iosSetCurrentMatrix(void *);
extern void iosRotCurrentMatrixZ(float);
extern void iosGetCurrentMatrix(void *);
extern float getFadeValue(void);
extern void DispDispObjGroupModel(void *);
extern unsigned int __gameMode;
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void UpdateLayoutClassParentGeometry(char *, int, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void GetLayoutClassWindGeometry(char *, void *);
extern void GetClothDynamics(void *, int, int, float, float);
#ifdef TARGET_PC
#define GetClothDynamics(a0, a1, a2, a3, a4) \
    ((int (*)(int, float, float, int, int))GetClothDynamics)(a0, a3, a4, a1, a2)
#endif
extern int CheckUnderVariableXZSurface(void *, void *, void *, void *);
extern void doit_wind_manager(float);
extern void ptclmanFrameInit(void);
extern void *GAMEUTIL_get_player_obj(void);
extern void doit_particle_manager(void *, void *, void *, int, float, float);
extern void disp_particle_manager(void);
extern void updateSpecialEffectManager(void);
extern void *GAMEUTIL_get_boss_obj(void);
extern void GAMEUTIL_set_auto_get_flag_boss_interest_position(int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern void CharaCtrlResetAllScriptCtrlStatus(void *thread);
extern void InitFogColMan(void);
extern void CreateFogColMan(void *);
extern void ExecFogColMan(void *);
extern int CheckPositionInsideOfJudgeVolumeObjectByLabel(void *out, int obj, int label, int pos);

static void dispTask(void);
static void windTask(void);
static void particleTask(void);
static void cameramanManagerTask(void);
static void commonTask(void);
static void beforeObjGeoTask(void);
static void afterObjGeoTask(void);
static void fogColManTask(void);
static int isOutsideWhistleArea(void);
static void deleteObjShiftCallBack(void *obj);

/* Creates the main cameraman and starts the cameraman manager task. */
static void startCameramanManager(int arg)
{
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight();
    void *cm = create_cameraman(&rootPtn, 45.0f, &gcGlobalVar.grp274, &gcGlobalVar.collisionGroups[1], &gcGlobalVar.collisionGroups[OBJ_PLAYER],
                                &gcGlobalVar.collisionGroups[OBJ_PLAYER], w, h);
    void *clip;

    gcCreateScriptObj(cameramanManagerTask, 0, &rootPtn, 0x3000, 0, arg, "cameraman_manager_task");
    init_cameraman_manager();
    clip = get_clip_screen(get_camera_obj(cm));
    set_scissor_screen_size(clip, 0, D_00179E90, D_00179E90);
    set_scissor_screen_size(clip, 1, D_00179E94, D_00179E94);
    update_clip_screen(clip);
    change_main_cameraman(employ_cameraman(cm));
}

/* Reorders a priority group so that objects follow their geometry parents and
 * the first kind 2 character follows the last kind 3 or 4 one. */
static void sortGroupByParent(void *group)
{
    int o = 0;
    int done = 0;
    int *g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        ObjLayout *lc;

        o = *g;
        lc = GetLayoutClass((void *)o);
        if (lc != 0 && lc->hasParent != 0) {
            int parent = SCRGetGetGeometryPointerLegalParentObj(lc->parentPoint);
            int *n;

            if (parent == 0)
                continue;
            for (n = g; n != 0; n = isysGetGroupSrhNext(n)) {
                if (*n == parent) {
                    _isysDeleteGroup(o, group, 0);
                    isysAddGroupRelativeWithLinkParam(o, group, n, 1, 0, 0);
                    goto next;
                }
            }
        } else if (done == 0) {
            ScrCharClass *cc = GetCharacterClass(o);

            if (cc != 0 && cc->state == 2) {
                int found = 0;
                int *fn = 0;
                int *n;

                for (n = g; n != 0; n = isysGetGroupSrhNext(n)) {
                    int c = *n;
                    ScrCharClass *k = GetCharacterClass(c);
                    ObjLayout *l;

                    if (k != 0 && (unsigned short)(k->state - 3) < 2) {
                        found = c;
                        fn = n;
                    } else {
                        l = GetLayoutClass((void *)c);
                        if (l != 0 && l->hasParent != 0) {
                            k = GetCharacterClass(GetGeometryPointerObject(l->parentPoint));
                            if (k != 0 && k->state == 4) {
                                found = c;
                                fn = n;
                            }
                        }
                    }
                }
                if (found != 0) {
                    done = 1;
                    _isysDeleteGroup(o, group, 0);
                    isysAddGroupRelativeWithLinkParam(o, group, fn, 1, 0, 0);
                }
            }
        }
    next:;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

/* The st_initgcchartest task: sets up script animation and starts the game tasks. */
static void gcMainTask(void)
{
    void *info[11] = {
        &gcGlobalVar.collisionGroups[0], &gcGlobalVar.grp280, &gcGlobalVar.grp284, &gcGlobalVar.grp278,
        &gcGlobalVar.grp27C, &gcGlobalVar.grp270, st_playObjAnim, (void *)4,
        &gcGlobalVar.objGroups[1], setScriptAnimationObjChildStatus, gcGlobalVar.grp288,
    };

    SetScriptAnimationGlobalBaseInfo(info);
    SetScriptCharDefaultScriptFunc(st_defaultAI);
    createBinaryMemoryInfoWindow();
    initSortDisplayObj();
    gcCreateScriptObj(dispTask, 0, &rootPtn, 0x1000, 0, 9, "st_disp");
    gcCreateScriptObj(st_gameflow, 0, &rootPtn, 0x2000, 0, 1, "st_gameflow");
    gcCreateScriptObj(st_controltarget, 0, &rootPtn, 0x4000, 0, 2, "st_controltarget");
    startCameramanManager(7);
    gcCreateScriptObj(fogColManTask, 0, &rootPtn, 0x2000, 0, 8, "st_fogcolman");
    initdefaultaitask();
    gcCreateScriptObj(st_camfinalizer, 0, &rootPtn, 0x1000, 0, 7, "st_camfinalizer");
    gcCreateScriptObj(windTask, 0, &rootPtn, 0x1000, 0, 2, "wind_task");
    gcCreateScriptObj(particleTask, 0, &rootPtn, 0x2800, 0, 8, "particle_task");
    CreateStageManager(2);
    CreateStageBoundaryManager(8);
    gcCreateScriptObj(beforeObjGeoTask, 0, &rootPtn, 0x1000, 0, 3, "beforeobjgeo");
    gcCreateScriptObj(afterObjGeoTask, 0, &rootPtn, 0x1000, 0, 5, "afterobjgeo");
    gcCreateScriptObj(nico_soundScriptStart, 0, &rootPtn, 0x2000, 0, 4, "soundscript");
    CreateBgmThread(&rootPtn);
    gcCreateScriptObj(commonTask, 0, &rootPtn, 0x1000, 0, 1, "common_task");
    scrDemoInit();
    setBossPathColiGroup(&gcGlobalVar.collisionGroups[7]);
    setHorsePathColiGroup(&gcGlobalVar.collisionGroups[13]);
    gcCreateScriptObj(st_reloadtask, 0, &rootPtn, 0x2000, 0, 1, "st_reloadtask");
}

static inline unsigned char *getGlobals(void)
{
    return (unsigned char *)&gcGlobalVar;
}

void st_defaultAI(void)
{
    int self = (int)isysGetThisSubThread();
    float last = 0.0f;
    GetLayoutClass((void *)self);
    for (;;) {
        float now = ((GcGlobalVar *)getGlobals())->gameTime;
        if (now - last > 10.0f) {
            last = now;
        }
        scrRun();
    }
}

void *testGetCamPos(s128 *pos, void *matrix)
{
    void *camera = get_main_cameraman_camera_obj();

    if (camera != 0) {
        GcLayoutClass *layout = GetLayoutClass(camera);

        iosCopyMatrix(matrix, layout->matrix);
        *pos = *layout->pos;
    } else {
        *pos = ZeroVector;
    }
    return camera;
}

void nico_kimurateststart(void)
{
    ObjLayout *l;
    char *pd;
    l = GetLayoutClass(isysGetThisSubThread());
    scrRun();
    pd = padManagerData;
    for (;;) {
        if (*(int *)(pd + 0xF98) & 2) {
            iosSetCurrentMatrix(l->matrices);
            iosRotCurrentMatrixZ(0.0034888885f);
            iosGetCurrentMatrix(l->matrices);
        }
        scrRun();
    }
}

/* The st_disp task: draws the object groups unless the screen is faded out. */
static void dispTask(void)
{
    for (;;) {
        gcGlobalVar.ticks[2].start = iosGetTCountExtension();
        if (getFadeValue() != 1.0f) {
            DispDispObjGroupModel(get_main_cameraman_camera_obj());
        }
        gcGlobalVar.ticks[2].end = iosGetTCountExtension();
        while (__gameMode & 0x10) {
            scrRun();
        }
        scrRun();
    }
}

void nico_clothdrive(void)
{
    void *th = isysGetThisSubThread();
    ObjLayout *c = GetLayoutClass(th);
    GcGlobalVar *g = &gcGlobalVar;

    for (;;) {
        if (c->hasParent != 0) {
            UpdateLayoutClassPastSimpleGeometry(c);
            UpdateLayoutClassParentGeometry(c, 0, 0);
            UpdateLayoutClassSimpleGeometry(c, g->gameRate);
        }
        GetLayoutClassWindGeometry(c, c->vel);
        GetClothDynamics(th, 1, 0, g->gameDelta, g->gameRate);
        scrRun();
    }
}

int nico_individualClothOverSurfDetectFunc(char *p, void *pos)
{
    char buf[0x50];
    void *s = *(void **)(*(char **)(p + 0xC) + 0x10);

    return CheckUnderVariableXZSurface(buf, s, s, pos) == 0;
}

/* The wind_task. */
static void windTask(void)
{
    for (;;) {
        gcGlobalVar.ticks[9].start = iosGetTCountExtension();
        doit_wind_manager(gcGlobalVar.gameDelta);
        gcGlobalVar.ticks[9].end = iosGetTCountExtension();
        scrRun();
    }
}

/* The particle_task. */
static void particleTask(void)
{
    void *player;

    for (;;) {
        ptclmanFrameInit();
        gcGlobalVar.ticks[4].start = iosGetTCountExtension();
        player = GAMEUTIL_get_player_obj();
        doit_particle_manager(&gcGlobalVar.collisionGroups[OBJ_PLAYER], &gcGlobalVar.collisionGroups[6], player,
                              isOutsideWhistleArea(), gcGlobalVar.gameDelta,
                              gcGlobalVar.realDelta);
        disp_particle_manager();
        gcGlobalVar.ticks[4].end = iosGetTCountExtension();
        updateSpecialEffectManager();
        scrRun();
    }
}

void *getCullingScreenSize(void)
{
    return &D_00179E90;
}

void *getScissoringScreenSize(void)
{
    return &D_00179E94;
}

void *getPlayerAliveInPauseFlag(void)
{
    return &D_00179E98;
}

/* The cameraman_manager_task. */
static void cameramanManagerTask(void)
{
    float f;
    void *clip;

    for (;;) {
        gcGlobalVar.ticks[5].start = iosGetTCountExtension();
        f = gcGlobalVar.gameDelta;
        clip = get_clip_screen(get_camera_obj(get_main_cameraman()));
        set_scissor_screen_size(clip, 0, D_00179E90, D_00179E90);
        set_scissor_screen_size(clip, 1, D_00179E94, D_00179E94);
        update_clip_screen(clip);
        doit_cameraman_manager(f);
        gcGlobalVar.ticks[5].end = iosGetTCountExtension();
        scrRun();
    }
}

/* The common_task. */
static void commonTask(void)
{
    for (;;) {
        if (GAMEUTIL_get_boss_obj() == 0) {
            GAMEUTIL_set_auto_get_flag_boss_interest_position(1);
        }
        scrRun();
    }
}

void nico_defaultAI(void)
{
    for (;;) {
        scrRun();
    }
}

void nico_volatileDefaultAI(void)
{
    for (;;) {
        scrRun();
    }
}

void nico_deleteMyself(void *character)
{
    RequestCharacterMotionShiftFunc(character, &deleteObjShiftCallBack);
}

void nico_ResetScriptCtrlAI(void)
{
    for (;;) {
        CharaCtrlResetAllScriptCtrlStatus(isysGetThisSubThread());
        scrRun();
    }
}

/* The beforeobjgeo task. */
static void beforeObjGeoTask(void)
{
    void *group = GetScriptPriorityGroup(4);

    for (;;) {
        sortGroupByParent(group);
        updatePathInfo();
        gcGlobalVar.ticks[6].start = iosGetTCountExtension();
        scrRun();
    }
}

/* The afterobjgeo task. */
static void afterObjGeoTask(void)
{
    for (;;) {
        gcGlobalVar.ticks[6].end = iosGetTCountExtension();
        scrRun();
    }
}

/* The st_fogcolman task. */
static void fogColManTask(void)
{
    InitFogColMan();
    CreateFogColMan(&rootPtn);
    for (;;) {
        ExecFogColMan(get_main_cameraman_camera_obj());
        scrRun();
    }
}

void *initgcchartest(void)
{
    return gcCreateScriptObj(gcMainTask, 0, gcGlobalVar.ptn, 0x10000, 0, 1, RO_0017C910);
}

/* Returns 0 when the player is inside the lake's whistle area. */
static int isOutsideWhistleArea(void)
{
    char buf[0x60];
    int outside = 1;

    if (DldSysUndefSymbol != &GameObject_LAKE_ENV &&
        DldSysUndefSymbol != &SCRJudgeVolumeDef_PLAYER_WHISTLE_AREA &&
        GameObject_LAKE_ENV->obj != 0) {
        char *cls = GetLayoutClass(GAMEUTIL_get_player_obj());
        outside = CheckPositionInsideOfJudgeVolumeObjectByLabel(buf, (int)GameObject_LAKE_ENV->obj,
                                                               SCRJudgeVolumeDef_PLAYER_WHISTLE_AREA,
                                                               (int)((ObjLayout *)cls)->worldPos) != 1;
    }
    return outside;
}

static void deleteObjShiftCallBack(void *obj)
{
    isysRequestDeleteObj(obj);
}
