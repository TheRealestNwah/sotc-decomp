#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The debug controls of GAMECORE: debug overlays, snapshot and camera helpers, warp and reset tools, and the
 * debug variables they toggle. Needs -fno-strict-aliasing (config/ee_cflags.json). */
#include "port.h"
#include "damage_class.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "motion_class.h"
#include "gamecore/debug_control.h"
#include "vu0_ext.h"
#include "kernel/sincos_pair.h"

#ifdef TARGET_PC
#define PORT_iosSetKPrintfColorContext_1(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, float, float, float, float))iosSetKPrintfColorContext)(a0, a5, a1, a2, a3, a4)
#else
#define PORT_iosSetKPrintfColorContext_1 \
    ((void (*)(void *, float, float, float, float, int))iosSetKPrintfColorContext)
#endif
#ifdef TARGET_PC
#define PORT_iosInitKPrintfContext_2(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, float, float, float, float, float, float))iosInitKPrintfContext)(a0, a7, a8, a1, a2, a3, a4, a5, a6)
#else
#define PORT_iosInitKPrintfContext_2 \
    ((void (*)(void *, float, float, float, float, float, float, int, int))iosInitKPrintfContext)
#endif
#ifdef TARGET_PC
#define PORT_iosInitKPrintfContext3D_3(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, float, float, float, float))iosInitKPrintfContext3D)(a0, a1, a6, a7, a2, a3, a4, a5)
#else
#define PORT_iosInitKPrintfContext3D_3 \
    ((int (*)(void *, void *, float, float, float, float, int, int))iosInitKPrintfContext3D)
#endif
#ifdef TARGET_PC
#define PORT_iosInitKPrintfContext_4(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, float, float, float, float, float, float))iosInitKPrintfContext)(a0, a1, a8, a2, a3, a4, a5, a6, a7)
#else
#define PORT_iosInitKPrintfContext_4 \
    ((void(*)(void *, int, float, float, float, float, float, float, int))iosInitKPrintfContext)
#endif
#ifdef TARGET_PC
#define PORT_iosInitKPrintfContext3D_5(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, float, float, float, float))iosInitKPrintfContext3D)(a3, a4, a5, a6, a0, a1, a2, a7)
#else
#define PORT_iosInitKPrintfContext3D_5 \
    ((int (*)(float, float, float, KPrintfContext *, V4f *, int, int, float))iosInitKPrintfContext3D)
#endif

extern char UnitMatrix[];
extern char iosDefaultPadData[];
extern float ZeroPoint[];
extern s128 ZeroVector;
extern char IdentityQuaternion[];
extern V4 ZUnitVector;
extern V4 XUnitVector;
extern V4 YUnitVector;
extern int MotRootDyn_XZ;

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define Q(p) (*(s128 *)(p))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define DEADZONE(v, lim, dead) \
    { \
        float r_; \
\
        if (!(FABS(v) < (dead))) \
            r_ = ((v) < 0.0f ? -1.0f : 1.0f) * ((FABS(v) - (dead)) * ((lim) / ((lim) - (dead)))); \
        else \
            r_ = 0.0f; \
        (v) = r_; \
    }

extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern int vsprintf(char *, const char *, va_list);
extern EE_LONG iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(unsigned EE_LONG);
extern float iosGetATan2fExact2(float, float);
extern void iosGetSinCosf(float *, float);
extern void iosGetClock(unsigned char *);
extern int iosSPrintf(char *, const char *, ...);
extern void iosFree(void *);
extern void *iosMallocAlign(void *, int, int);
extern void iosUnitMatrix(void *);
extern void iosRotMatrixX(void *, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosPadGetXZInputL(V4u *, void *);
extern void iosPadGetXZInputR(V4u *, void *);
extern void iosInitKPrintfContext(void *, int, int, float, float, float, float, float, float);
extern int iosInitKPrintfContext3D(void *, void *, int, int, float, float, float, float);
extern void iosSetKPrintfColorContext(void *, int, float, float, float, float);
extern void iosSetKPrintfLocateContext(void *, float, float);
extern void iosSetKPrintfLocateContextRelativePosition(void *, float, float);
/* Some functions were built against prototypes with another argument order. */
#define COLOR PORT_iosSetKPrintfColorContext_1
#define INIT2D PORT_iosInitKPrintfContext_2
#define INIT3D PORT_iosInitKPrintfContext3D_3
extern void kprintfContext(void *, const char *, ...);
extern void kprintfContextCentering(void *, const char *, ...);

extern void glBegin(int);
extern void glEnd(void);
extern void glEnable(int);
extern void glDisable(int);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glColor4fv(const void *);
extern void glVertex3f(float, float, float);
extern void glVertex3fv(const void *);
extern void glLoadMatrixf(void *);
extern void glZOffset(float);
extern int *GetGlDebugSw(void);

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int isysGetLinkNum(void);
extern int isysGetLinkMax(void);
extern void *isysGroupForFirst(void *, int);
extern void *isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern void scrRun(void);
extern void initVuColiDispWork(void *);
extern void doit_debug_utility(float);
extern void disp_debug_utility(void);
extern void updateVuColiDispWork(void);
extern void dispVuColiDispWork(void);
extern void drawGazeTool(float);
extern void scrRunM(int);
extern void *createScriptObj(void *, void *, void *, int, int, int, int, int);
extern void *gcCreateScriptObj(void *, int, void *, int, int, int, const char *);
extern int checkUser(const char *);
extern char *username(void);
extern char *getDemoCutName(void);
extern int *gcGetStageData(int);

extern ObjLayout *GetLayoutClass(void *);
extern char *GetLayoutClassObjectName(char *);
extern ObjCharacter *GetCharacterClass(void *);
extern void *GetDamageClass(void *);
extern void ResetDamageClass(void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern int GAMEUTIL_is_player_obj(void *);
extern void *GAMEUTIL_get_riding_horse_object(void *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern char *nico_GetPlayerCharacterRidingHorseObject(char *);
extern void GetStageCenter(V4f *, void *);
extern void GetStageName(char *);
extern int stagemanager_getSegmentVariation(void);
extern void getStageAreaName(char *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern char *GetGeometryPointerObject(void *);
extern void GetQuaternionByAxisDirZY(V4 *, V4 *, V4 *);
extern void GetEulerYXZFromQuaternion(float *, void *);
extern void GetMoveVectorOnWV(V4u *, V4u *, V4u *, int, float);
extern int GetMotionResourceFrames(char *);
extern const char *DEBUG_get_cur_using_anb_file_name(char *, const char *);
extern void GetCharacterClassControlFrontDirection(V4f *, char *);
extern void GetCharacterClassMotionFrontDirection(V4f *, char *);

extern void *get_main_cameraman(void);
extern void *get_main_cameraman_camera_obj(void);
extern void *get_game_camera(void *);
extern void reset_game_camera(void *);
extern void *get_cur_camera_target(void *);
extern void *get_camera_target_group(void *);
extern void get_camera_parameter_cameraman(float *, float *, float *, float *, void *);
extern char *get_camera_obj_layout_class(char *);
extern int get_cur_camera_mode(void *);
extern char *iosgluGetCameraContext(void);
extern void set_debug_camera_move_diff(float, float);
extern void SetCameraResetSw(int);
extern int *getDebugCameraBlurSw(void);
extern void SnapShotDebug(char *, int, int, int, int);
extern void SnapShotHigh(int, int, int, int);
extern void GetRayVolumeUncollisionPointForCamera(void *, void *, void *, void *, void *, void *, float);
#ifdef TARGET_PC
#define GetRayVolumeUncollisionPointForCamera(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, int, int, float, int, int))GetRayVolumeUncollisionPointForCamera)(a0, a1, a2, a3, a6, a4, a5)
#endif

extern void DebugSetTurnFront(void *, float);
extern void DebugDispArc(float, float, float, float, float);
extern void DebugDispRadiusIndicator(void *, float, int);
extern void DebugDispArrow(void *, void *, float, int);
extern void DebugDispCollisionEdge(void *, int);
extern void DebugDispLineCircle(void *, float);
extern void DebugDispCollisionDB(void *, int);
extern void DEBUG_get_2d_font_disp_position(float *, float *, float, float);
extern float DEBUG_get_2d_font_default_height_offset(void);
extern void DEBUG_disp_object_info(int, void *, float, float, float);
#ifdef TARGET_PC
#define DEBUG_disp_object_info(a0, a1, a2, a3, a4) \
    ((float (*)(int, int, float, float, float))DEBUG_disp_object_info)(a0, a1, a2, a3, a4)
#endif
extern float DEBUG_disp_collision_name(int, void *, float, float, float);
extern void DEBUG_disp_collision_attribute_info_extend(void *, void *, float, float, float);
#ifdef TARGET_PC
#define DEBUG_disp_collision_attribute_info_extend(a0, a1, a2, a3, a4) \
    ((float (*)(int, int, float, float, float))DEBUG_disp_collision_attribute_info_extend)(a0, a1, a2, a3, a4)
#endif
extern void DEBUG_set_update_position_method_pointer(void *);

extern void FlushCollisionWork(int);
extern void charrootdyn_getRegularColFinderPosition(void *, void *, void *, void *);
extern void charrootdyn_getCollisionDB(void *, void *, int, void *, int, int, float);
extern void charrootdyn_getChainStatus(int);
extern int ClipCollisionFinder(void *, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int, int, int, int (*)(), int);
extern int SlideCollisionFinder4D(void *, int, void *, void *, int, float, float);
extern void ForceUnparentLayoutObj(void *);
extern void CallLayoutObjDebugResetFunc(void *);
extern void StabilizeToYRotQuaternion(int);
extern void ForceAcceptMotion(void *, int, float);
extern void ForceAcceptMotionControlChange(void *, void *);
extern void DebugCallCharacterObjMotionLeaveFunc(void *);
extern void DebugResetCharacterObjControlTarget(void *, void *);
extern void ResetCharacterClassSyncMode(void *);
extern void ResetCharacterClassMotInterpInfo(void *);
extern void ResetCharacterClassIKInfo(void *);
extern void ResetCharacterClassFallDownInfo(void *);
extern void SetCharacterClassWindDynamics(void *, int);
extern void ResetCharacterClassCtrlRelationInfos(void *);
extern void ResetCharacterClassDynamicsElement(void *);
extern void ResetCharacterClassSlideStatus(void *);
extern void ResetCharacterClassPositionMemoryInfo(void *);
extern void ResetCharacterClassWaterStatus(void *);
extern void ResetCharacterClassMotionInterpRootOfs(void *);
extern void ReleaseCharacterClassMotSyncAnim(void *);
extern void ResetCharacterObjGeoDynamics(int);
extern void GetCharaVCollisionStatus(void *);
extern void UpdateCharacterClassGeometry(char *);
extern void UpdateCharacterClassPastGeometry(char *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void GetClothDynamics(void *, float, int, int, float);
#ifdef TARGET_PC
#define GetClothDynamics(a0, a1, a2, a3, a4) \
    ((int (*)(int, float, float, int, int))GetClothDynamics)(a0, a1, a4, a2, a3)
#endif
extern void SetLayoutClassRootQuaternion(char *, void *);
extern void DEBUG_update_position(void *, void *);
extern int DEBUG_is_locking_debug_camera(void);
extern void GAMEUTIL_get_local_directionX(void *, void *);
extern void GAMEUTIL_get_local_directionY(void *, void *);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern void iosRotMatrixAxis(void *, float, void *, int);
extern void create_original_view_matrix(void *, void *, void *, void *);
extern void iosInverseMatrix(void *, void *);
extern void GetQuaternionFromMatrix(void *, void *);
extern void DebugDispCollisionDBColor(void *, float, float, float, float);
extern void DebugDispCollisionFinder(void *, int, int);
extern void DebugDispCollisionFinderKeep(void *, float);
extern void *GetGeometryPointerCollisionDB(void *);
extern void DebugDispCollisionDBShine(void *, float);
extern int InitializeCollisionFinder(void *, void *, void *, int, int);
extern void GetCollisionDBCallBack(void *, int, void *, void *, int, int, int, int (*)(), int, float);
extern void FlushCollisionFinder(void *);
extern int glGetZTest(void);
extern void debugLineObjectSetup(void);
extern void debugLineObjectSetMatrix(void *);
extern void debugLineObjectDisp(int);
extern void debugLineObjectCreateAndSetAttributreIfChange(float, float, float, float, int, int, int);
extern void iosScaleMatrixV(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void CharaCtrlAIControl(void *, void *, float, float);
extern void CharaCtrlPlayableControl(void *, void *, int, float);

void ResetCharacterObj(void *obj);
void DebugSetHorsePositionWithTargetOfs(int obj, s128 *ofs);
int DebugGetGlobalDiffWith2ndController(V4u *out);
int DebugGlobalMoveWith2ndController(float *out, float *in);
void disphalfarc(void *color, float angle, float radius);
static int debugWaterColJudge();
static void debugGridThread(void);
static void debugTask(void);
static int debugCameraColJudge(void *surface);
static void debugDispColAttribute(void *obj, void *col, float x, float y, float z);

static const char RO_0017C078[];
static const char RO_0017C080[];
static const char RO_0017C098[];
static const char RO_0017C0A8[];
static const char RO_0017C0B0[];
static const char RO_0017C0C0[];
static const char RO_0017C0D0[];
static const char RO_0017C0D8[];

/* The file's .data, in the Original's order. */
static int D_001798B0 = 0;
static void *D_001798B4 = 0;
static int D_001798B8 = 0;
static int D_001798BC = 0;
static int D_001798C0 = 0;
static float D_001798C4 = 1.0f;
static int D_001798C8 = 0;
static int D_001798CC = 0;
static int D_001798D0 = 0;
static int D_001798D4 = 0;
static int D_001798D8 = 0;
static int D_001798DC = 0;
static float D_001798E0[2] = { 0.0f, 0.0f };
static const char *D_001798E8[8] = { RO_0017C0D8, RO_0017C0D0, RO_0017C0C0, RO_0017C0B0, RO_0017C0A8, RO_0017C098, RO_0017C080, RO_0017C078 };
static int D_00179908 = 0;
static int D_0017990C = 1;
static int D_00179910 = 1;
static float D_00179914 = 5.0f;
static int D_00179918 = 1;
static int D_0017991C = 400;
static float D_00179920 = 0.0f;
static Message D_00179930[6] __attribute__((aligned(16))) = {
    { 0 },
    { 0.0f, 0.5f, 1.0f, 1.0f, "\xca\xfd\xb8\xfe\xc0\xdf\xc4\xea" },
    { 0.0f, 1.0f, 0.5f, 1.0f, "\xa5\xe9\xa5\xb8\xa5\xb3\xa5\xf3" },
    { 0.5f, 1.0f, 0.0f, 1.0f, "\xbc\xd0\xcc\xcc\xbe\xe5\xca\xfd" },
    { 0.5f, 0.0f, 1.0f, 1.0f, "\xbc\xd0\xcc\xcc\xb2\xbc\xca\xfd" },
    { 1.0f, 0.5f, 0.0f, 1.0f, "\xb6\xf5\xb5\xa4\xc4\xf1\xb9\xb3" },
};
static int D_00179A50 = 0;
static int D_00179A54 = 0;
static int D_00179A58 = 0;
static int D_00179A5C = 1;
static V4 D_00179A60 = { 0.0f, 0.0f, 0.0f, 0.0f };
static V4 D_00179A70 = { 0.0f, 0.0f, 0.0f, 1.0f };
static V4 D_00179A80 = { 0.0f, 0.0f, 0.0f, 1.0f };
static V4 D_00179A90 = { 0.0f, 0.0f, 0.0f, 1.0f };
static V4 D_00179AA0 = { 0.0f, 0.0f, 0.0f, 1.0f };
static V4 D_00179AB0 = { 0.0f, 0.0f, 0.0f, 1.0f };
static float D_00179AC0 = 1.0f;
static int D_00179AC4 = 14;
static int D_00179AC8 = 0;
static float D_00179ACC = 0.0f;
static char B_00183B20[0x10];

void ResetCharacterObj(void *obj)
{
    ObjCharacter *cc = GetCharacterClass(obj);
    char *ctrl;

    if (cc == 0)
        return;
    if (dldResolve((unsigned int *)(cc->tuning + 0xEC)) != 0)
        ctrl = dldResolve((unsigned int *)(cc->tuning + 0xEC));
    else
        ctrl = (char *)cc->orients;
    DebugCallCharacterObjMotionLeaveFunc(obj);
    ForceAcceptMotion(cc, (int)cc->defaultMotion, 0.0f);
    ForceAcceptMotionControlChange(cc, ctrl);
    ResetCharacterClassSyncMode(cc);
    ResetCharacterClassMotInterpInfo(cc);
    ResetCharacterClassIKInfo(cc);
    ResetCharacterClassFallDownInfo(cc);
    SetCharacterClassWindDynamics(cc, 0);
    DebugResetCharacterObjControlTarget(obj, obj);
    ResetCharacterClassCtrlRelationInfos(cc);
    ResetCharacterClassDynamicsElement(cc);
    ResetCharacterClassSlideStatus(cc);
    ResetCharacterClassPositionMemoryInfo(cc);
    ResetCharacterClassWaterStatus(cc);
    ResetCharacterClassMotionInterpRootOfs(cc);
    ReleaseCharacterClassMotSyncAnim(obj);
    *(char *)((char *)cc + 0x52A) = 5;
    ResetDamageClass(GetDamageClass(obj));
}

/* A pin on $3 for the 0x358 test (the Original loads it into v1), a local struct for the frame layout, a float third arg for ForceAcceptMotion, an extra int arg for SlideCollisionFinder4D. */

#ifdef TARGET_PC
#define RADIUS_IF(a, b, c) DebugDispRadiusIndicator(a, c, b)
#else
#define RADIUS_IF ((void (*)(void *, int, float))DebugDispRadiusIndicator)
#endif

static void func_00000218(int obj, int unused)
{
    s128 *sp;
    register int f358 REGPIN("$3");
    ObjCharacter *c = ((char *(*)())GetCharacterClass)(PS2_IMPLICIT(obj));
    int dmg = GetDamageClass(obj);
    char *db;
    int *q = (int *)(c->anim);
    struct { char res[0x40]; s128 hit; s128 end; char mtx[0x40]; s128 slide; s128 pad; char dbg[0x60]; } L;

    FlushCollisionWork(obj);
    f358 = (int)c->skeleton;
    if (f358) {
        char *pos = c->finderPos;
        db = c->finder;
        charrootdyn_getRegularColFinderPosition(pos, c, c->worldQuat, c->worldPos);
        charrootdyn_getCollisionDB(db, (char *)c->finderGroups + c->type * 4, obj, pos, (int)(c->finderLastPos), *q, c->finderRadius);
    } else {
        db = c->finder;
        charrootdyn_getCollisionDB(db, (char *)c->finderGroups + c->type * 4, obj, c->worldPos, (int)c->lastWorldPos, *q, c->finderRadius);
    }
    L.end = *(s128 *)c->worldPos;
    ((float *)&L.end)[1] -= c->finderRadius;
    if (ClipCollisionFinder(L.res, c->worldPos, &L.end, db) != 0) {
        L.end = L.hit;
        glEnable(7);
        RADIUS_IF(&L.hit, 1, 0.05f);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        iosUnitMatrix(L.mtx);
        iosRotMatrixX(L.mtx, 1.5707963f);
        *(s128 *)(L.mtx + 0x30) = L.hit;
        DebugDispLineCircle(L.mtx, 1.0f);
    } else {
        glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
    }
    glEnable(3);
    glLoadMatrixf(UnitMatrix);
    iosDlPushLayer(0x17);
    glBegin(1);
    glVertex3fv(c->worldPos);
    glVertex3fv(&L.end);
    glEnd();
    iosDlPopLayer();
    ForceUnparentLayoutObj(obj);
    StabilizeToYRotQuaternion((int)c->worldQuat);
    ForceAcceptMotion(c, (int)c->defaultMotion, 0.0f);
    ForceAcceptMotionControlChange(c, (int)c->orients);
    *(s128 *)((char *)c + 0x1150) = *(s128 *)c->worldPos;
    F(c, 0x1154) = F(c, 0x1154) - F(c, 0x394);
    ResetCharacterClassSyncMode(c);
    ResetCharacterClassMotInterpInfo(c);
    ResetCharacterClassIKInfo(c);
    ResetCharacterClassFallDownInfo(c);
    SetCharacterClassWindDynamics(c, 0);
    DebugResetCharacterObjControlTarget(obj, obj);
    ResetCharacterClassCtrlRelationInfos(c);
    ResetCharacterClassDynamicsElement(c);
    ResetCharacterClassSlideStatus(c);
    ResetCharacterClassPositionMemoryInfo(c);
    ResetCharacterClassWaterStatus(c);
    ResetCharacterClassMotionInterpRootOfs(c);
    ResetCharacterObjGeoDynamics(obj);
    ResetDamageClass(dmg);
    CallLayoutObjDebugResetFunc(obj);
    *(char *)((char *)c + 0x9C4) = 1;
    sp = &L.slide;
    if (SlideCollisionFinder4D(sp, (int)c->lastWorldPos, c->worldPos, db, 0, c->finderSphere[3], 0.01f) != 0) {
        *(s128 *)c->worldPos = *sp;
        RADIUS_IF(sp, 1, 0.1f);
        DebugDispCollisionDB(L.dbg, 0);
    }
    GetCharaVCollisionStatus(c);
    charrootdyn_getChainStatus(obj);
}

static inline void setGeo(void *obj, void *quat, V4 *pos)
{
    ObjLayout *l;
    ObjCharacter *c;

    l = GetLayoutClass(obj);
    if (l == 0)
        return;
    Q(l->worldPos) = Q(pos);
    Q((char *)l + 0x40) = Q(pos);
    Q(l->vel) = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c->finderPos, c, l->worldQuat, l->worldPos);
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, 100.0f);
        GetClothDynamics(obj, 0.01f, 1, 0, 100.0f);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

/* Moves an object with the second controller's sticks. Nothing calls it. */
static void func_00000568(void *obj, void *camera, float dt)
{
    V4 mv;
    V4 pos;
    V4 a;
    V4 b;
    V4 t;
    ObjLayout *lay = GetLayoutClass(obj);
    ObjLayout *cam = GetLayoutClass(camera);
    float len;
    float size;

    {
        size = 0.0f;

        b.x = -((float)padManagerData.rx / 127.5f - 1.0f);
        b.y = size;
        b.z = (float)padManagerData.ry / 127.5f - 1.0f;
        b.w = size;
        a = b;
    }
    memset(&t, 0, 0x10);
    t.y = (padManagerData.trg & 3) != 0 ? (float)padManagerData.ly / 127.5f - 1.0f : 0.0f;
    b = t;
    len = a.x * a.x + a.z * a.z;
    if (len < 0.15999997f) {
        a.x = a.z = 0.0f;
    } else {
        float m = vu0_sqrt(len);
        float s = 1.0f / m;
        float nx;
        float nz;

        nx = a.x * s;
        nz = a.z * s;

        if (m > 1.0f) {
            a.x = nx;
            a.z = nz;
        } else {
            float lx = FABS(nx);
            float lz = FABS(nz);
            float dedx = lx * 0.4f;
            float dedz = lz * 0.4f;

            DEADZONE(a.x, lx, dedx)
            DEADZONE(a.z, lz, dedz)
        }
    }
    DEADZONE(b.y, 1.0f, 0.39999998f)
    size = vu0_lengthSqXZ(&a);
    if (size > 0.63999988f || (b.y < 0.0f ? b.y < -0.8f : 0.8f < b.y))
        D_001798C4 += gcGlobalVar.realDelta;
    else
        D_001798C4 = 1.0f;
    if (cam != 0)
        GetMoveVectorOnWV(&mv, &a, &b, (int)cam->inverseMatrices, dt * 30.0f * D_001798C4);
    else
        Q(&mv) = Q(&ZUnitVector);
    Q(lay->lastWorldPos) = Q(lay->worldPos);
    DEBUG_update_position(&pos, lay->worldPos);
    vu0_add3(&pos, &pos, &mv);
    {
        char *quat = lay->worldQuat;

        ForceUnparentLayoutObj(obj);
        CallLayoutObjDebugResetFunc(obj);
        ResetCharacterObj(obj);
        setGeo(obj, quat, &pos);
    }
}

/* Turns an object with the second controller's right stick while the debug camera is locked. Nothing calls it. */
static void func_00000B18(void *obj, float dt)
{
    V4 axis;
    V4 up;
    V4 upOut;
    V4 front;
    V4 frontOut;
    float m[4][4] __attribute__((aligned(16)));
    ObjLayout *lay;
    float turn;
    float tilt;
    float len;

    if (DEBUG_is_locking_debug_camera() != 1)
        return;
    if ((padManagerData.trg & 3) != 0 || (padManagerData.trig & 3) != 0)
        return;
    lay = GetLayoutClass(obj);
    tilt = (float)padManagerData.rx2 / 127.5f - 1.0f;
    turn = -((float)padManagerData.ry2 / 127.5f - 1.0f);
    len = tilt * tilt + turn * turn;
    if (len < 0.15999997f) {
        tilt = turn = 0.0f;
    } else {
        float mag = vu0_sqrt(len);
        float s = 1.0f / mag;
        float nx;
        float ny;

        ny = tilt * s;
        nx = turn * s;

        if (mag > 1.0f) {
            tilt = ny;
            turn = nx;
        } else {
            float ly = FABS(ny);
            float lx = FABS(nx);
            float dedy = ly * 0.4f;
            float dedx = lx * 0.4f;

            DEADZONE(tilt, ly, dedy)
            DEADZONE(turn, lx, dedx)
        }
    }
    tilt = tilt < 0.0f ? tilt * -tilt : tilt * tilt;
    turn = turn < 0.0f ? turn * -turn : turn * turn;
    tilt *= dt * 6.5f;
    turn *= dt * 6.5f;
    GAMEUTIL_get_local_directionY(&up, obj);
    GAMEUTIL_get_local_directionZ(&front, obj);
    if (FABS(tilt) > FABS(turn)) {
        GAMEUTIL_get_local_directionY(&axis, obj);
        iosRotMatrixAxis(m, tilt, &axis, 0);
    } else {
        GAMEUTIL_get_local_directionX(&axis, obj);
        iosRotMatrixAxis(m, turn, &axis, 0);
    }
    vu0_apply(&upOut, m, &up);
    vu0_apply(&frontOut, m, &front);
    create_original_view_matrix(m, ZeroPoint, &frontOut, &upOut);
    iosInverseMatrix(m, m);
    GetQuaternionFromMatrix(lay->worldQuat, m);
    UpdateLayoutClassPastSimpleGeometry(lay);
    UpdateLayoutClassSimpleGeometry(lay, gcGlobalVar.gameDelta);
}

static void func_00000F38(void *obj)
{
    KPrintfContext ctx;
    float eul[4] __attribute__((aligned(16)));
    ObjLayout *lc = GetLayoutClass(obj);
    float x;
    float y;
    float dy;
    float *p;

    if (D_001798C8 == 0 || lc == 0)
        return;
    x = getDrawScreenWidth() * 0.15f;
    y = getDrawScreenHeight() * -0.445f;
    dy = getDrawScreenHeight() * 0.05f;
    iosDlPushLayer(0x1D);
    iosInitKPrintfContext(&ctx, 0, 1, x, y, 0.5f, 1.0f, 0.5f, 1.0f);
    iosSetKPrintfLocateContext(&ctx, x, y);
    if (((char *)lc)[0x150] != 0)
        kprintfContext(&ctx, "\245\307\245\320\245\303\245\260\260\334\306\260\245\342\241\274\245\311");
    else
        kprintfContext(&ctx, "\304\314\276\357\260\334\306\260\245\342\241\274\245\311");
    y += dy;
    iosSetKPrintfLocateContext(&ctx, x, y);
    p = lc->worldPos;
    y += dy;
    kprintfContext(&ctx, "\260\314\303\326 %.2f %.2f %.2f", -p[0], p[1], -p[2]);
    GetEulerYXZFromQuaternion(eul, lc->worldQuat);
    iosSetKPrintfLocateContext(&ctx, x, y);
    kprintfContext(&ctx, "\262\363\305\276 %.2f %.2f %.2f", eul[0] * 57.29578f, -(eul[1] * 57.29578f), eul[2] * 57.29578f);
    iosDlPopLayer();
}

/* Strings of func_00000568, func_00000B18 and func_00001170 (still asm), then ones shared below. */
static const char RO_0017C078[] = "SE";
static const char RO_0017C080[] = "DANGER_FLOOR+\xa5\xa8\xa5\xc3\xa5\xb8";
static const char RO_0017C098[] = "\xc1\xb4\xc9\xbd\xbc\xa8+HORSE_AT";
static const char RO_0017C0A8[] = "\xa5\xa8\xa5\xc3\xa5\xb8";
static const char RO_0017C0B0[] = "\xa5\xad\xa1\xbc\xa5\xd7(\xc6\xa8\xa4\xb7)";
static const char RO_0017C0C0[] = "\xc1\xb4\xc9\xbd\xbc\xa8+\xba\xc7\xc2\xe7\xbf\xf4";
static const char RO_0017C0D0[] = "\xc1\xb4\xc9\xbd\xbc\xa8";
static const char RO_0017C0D8[] = "\xa5\xaa\xa5\xd5";
static const char RO_0017C0E0[] = "\xa5\xb3\xa5\xea\xa5\xb8\xa5\xe7\xa5\xf3\xc9\xbd\xbc\xa8:%s\n";
static const char RO_0017C0F8[] = "%+.3f";
static const char RO_0017C100[] = "%s";
static const char RO_0017C108[] = "%s\n";
static const char RO_0017C110[] = "\xa5\xd7\xa5\xec\xa5\xa4\xa5\xe4";

typedef struct {
    int count;
    int max;
    int x8;
    char *entries;
} Finder;

/* Debug view of a character's collision work; a pad button steps through the eight modes. Nothing calls it. */
static void func_00001170(void *obj)
{
    char ctx[0x40] __attribute__((aligned(16)));
    ObjCharacter *c;
    ObjCharacter *who;
    void *horse;
    int n;
    char *db;

    c = GetCharacterClass(obj);
    if (c == 0)
        return;
    if ((padManagerData.fA0 & 0x80) != 0) {
        D_001798E0[0] = gcGlobalVar.realTime;
        D_001798CC = (D_001798CC + 1) % 8;
    }
    if (gcGlobalVar.realTime - D_001798E0[0] < 3.0f) {
        iosDlPushLayer(0x1E);
        iosInitKPrintfContext(ctx, 0, 1, 0.0f, -getDrawScreenHeight() * 0.5f + 8.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C0E0, D_001798E8[D_001798CC]);
        iosDlPopLayer();
    }
    if (D_001798CC == 0)
        return;
    who = c;
    horse = nico_GetPlayerCharacterRidingHorseObject(obj);
    if (horse != 0)
        who = GetCharacterClass(horse);
    if (D_001798CC == 7) {
        Finder *f7 = (Finder *)(who->finder);

        n = f7->count;
        if (f7->max < n)
            n = f7->max;
        if (n != 0) {
            db = f7->entries;
            while (n-- != 0) {
                if (I(db, 0) != 0) {
                    switch (*(EE_LONG *)GetCollisionDBAttributeAdr(db) & 0x600000000000000) {
                    case 0:
                        DebugDispCollisionDBColor(db, 0.0f, 0.0f, 1.0f, 0.2f);
                        break;
                    case 0x200000000000000:
                        DebugDispCollisionDBColor(db, 1.0f, 1.0f, 0.0f, 0.2f);
                        break;
                    case 0x400000000000000:
                        DebugDispCollisionDBColor(db, 0.0f, 1.0f, 0.0f, 0.2f);
                        break;
                    case 0x600000000000000:
                        DebugDispCollisionDBColor(db, 1.0f, 0.0f, 0.0f, 0.2f);
                        break;
                    }
                }
                db += 8;
            }
        }
    } else if (D_001798CC == 6) {
        Finder *f = (Finder *)(who->finder);

        n = f->count;
        if (f->max < n)
            n = f->max;
        if (n != 0) {
            db = f->entries;
            while (n-- != 0) {
                if (I(db, 0) != 0 && (*(EE_LONG *)GetCollisionDBAttributeAdr(db) & 0xF80000000) == 0xA00000000)
                    DebugDispCollisionDB(db, 0);
                db += 8;
            }
        }
        DebugDispCollisionFinder(f, 2, 0);
    } else if (D_001798CC == 3) {
        DebugDispCollisionFinderKeep(who->finder, c->finderSphere[3]);
    } else {
        int mode = 0;

        if (D_001798CC == 2)
            mode = 1;
        else if (D_001798CC == 4)
            mode = 2;
        DebugDispCollisionFinder(who->finder, mode, 0);
        if (mode < 2 && c->hasParent != 0 && (unsigned int)(I(c, 0xF0) - 2) < 3)
            DebugDispCollisionDBShine(GetGeometryPointerCollisionDB(c->parentPoint), 0.18f);
        if (D_001798CC == 5) {
            int finder[8];
            int entries[0x200];
            int nodes[0x300];

            InitializeCollisionFinder(finder, entries, nodes, 0x100, -1);
            GetCollisionDBCallBack(finder, (int)who->finderGroups + who->type * 4, who->worldPos, who->lastWorldPos,
                                   0, 0, 0, debugWaterColJudge, 0, who->finderRadius);
            DebugDispCollisionFinder(finder, 0, 0);
            FlushCollisionFinder(finder);
        }
    }
}

/* q = q * b */
static inline void quatMulBy(void *q, void *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(q);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(b);
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_load(12, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o0, 0x0), 13);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(q), "r"(q), "r"(b) : "memory");
#endif
}

/* quatPosToMatrix with pos listed twice, which puts it in $2 for the first ring. */
static inline void quatPosToMatrixFirst(void *m, void *q, void *pos)
{
    ASM_BARRIER("" : : "r"(m));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(pos);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos), "r"(pos));
#endif
}

static inline void quatPosToMatrix(void *m, void *q, void *pos)
{
    ASM_BARRIER("" : : "r"(m));
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(pos);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos));
#endif
}

/* Draws one rotation ring in the frame q, then turns q by its angle. */
static inline short angle16(float x)
{
    short a = x * 32768.0f / 3.1415927f;

    return -a;
}

#define ANGLE(x) angle16(x)

static inline void setAxis(void *rot, short angle, void *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(rot, angle, axis);
}

/* quatMul with the source pointer in $2, as the first ring needs it. */
static inline void quatMulFirst(void *d, void *a, void *b)
{
    register void *p REGPIN("$2") = a;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(p);
        EeReg o2 = EE_REG(b);
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_load(12, EE_ADDR(o2, 0x0));
        vu0_mul(&VF(13), VU0_XYZW, VF(11), VF(12));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 1));
        vu0_add(&VF(13), VU0_X, VF(13), vu0_bc(VF(13), 2));
        vu0_sub(&VF(13), VU0_W, VF(13), vu0_bc(VF(13), 0));
        vu0_mul(&VF(14), VU0_XYZ, VF(12), vu0_bc(VF(11), 3));
        vu0_mul(&VF(15), VU0_XYZ, VF(11), vu0_bc(VF(12), 3));
        vu0_opmula(VF(12), VF(11));
        vu0_opmsub(&VF(16), VF(11), VF(12));
        vu0_add(&VF(13), VU0_XYZ, VF(14), VF(15));
        vu0_add(&VF(13), VU0_XYZ, VF(13), VF(16));
        vu0_store(EE_ADDR(o0, 0x0), 13);
    }
#else
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(d), "r"(p), "r"(b) : "memory");
#endif
}

static inline void quatMulInto(void *d, void *a, void *b)
{
    vu0_quatMul(d, a, b);
}

#define RING(MUL, MAT, q, pos, scale, ztest, pre, preAxis, r, g, b, angle, axis) \
    { \
        float m_[4][4] __attribute__((aligned(16))); \
        V4f t_; \
        V4f rot_; \
\
        setAxis(&rot_, pre, preAxis); \
        MUL(&t_, q, &rot_); \
        MAT(m_, &t_, pos); \
        iosScaleMatrixV(m_, m_, scale); \
        debugLineObjectCreateAndSetAttributreIfChange(r, g, b, 1.0f, 1, ztest, 0); \
        debugLineObjectSetMatrix(m_); \
        debugLineObjectDisp(7); \
        setAxis(&rot_, angle, axis); \
        quatMulBy(q, &rot_); \
    }

/* Draws the rotation of every bone of a character, one ring per Euler axis. Nothing calls it. */
static void func_00001620(void *obj)
{
    ObjCharacter *c = GetCharacterClass(obj);
    ObjLayout *lay;
    char *joint;
    char *quat;
    char *mtx;
    int i;
    int ztest;

    if (D_001798B8 == 0 || c == 0 || c->skeleton == 0)
        return;
    joint = P(c->skeleton, 8);
    lay = GetLayoutClass(obj);
    i = lay->nodeCount;
    mtx = lay->matrices;
    quat = lay->nodeQuats;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    iosDlPushLayer(0x17);
    ztest = glGetZTest();
    {
        V4f scale;

        scale.f[0] = 0.05f;
        scale.f[1] = 0.05f;
        scale.f[2] = 0.05f;
        scale.f[3] = 1.0f;
        debugLineObjectSetup();
        for (i--; i != -1; i--) {
            V4f q;
            V4f inv;
            V4f local;
            V4f e;

            Q(&q) = Q(I(joint, 0x38) < 0 ? lay->worldQuat : (char *)lay->nodeQuats + I(joint, 0x38) * 16);
            vu0_quatConj(&inv, &q);
            vu0_quatMul(&local, &inv, quat);
            GetEulerYXZFromQuaternion(&e, &local);
            RING(quatMulFirst, quatPosToMatrixFirst, &q, mtx + 0x30, &scale, ztest, -0x4000, &XUnitVector, 1.0f, 0.0f, 0.0f, ANGLE(e.f[1]), &YUnitVector)
            RING(quatMulInto, quatPosToMatrix, &q, mtx + 0x30, &scale, ztest, -0x4000, &YUnitVector, 0.0f, 1.0f, 0.0f, ANGLE(e.f[0]), &XUnitVector)
            RING(quatMulInto, quatPosToMatrix, &q, mtx + 0x30, &scale, ztest, 0, &XUnitVector, 0.0f, 0.0f, 1.0f, ANGLE(e.f[2]), &ZUnitVector);
            mtx += 0x40;
            joint += 0x40;
            quat += 0x10;
        }
    }
    iosDlPopLayer();
}

static void func_00001D18(ObjLayout *o)
{
    float ctx[16];
    int n = 15;
    int off;
    float dy;
    float y = 128.0f;
    float *flag;
    float v = *(float *)(o->dynamics + 0x88);
    char *gv;

    while (1) {
        if (iosInitKPrintfContext3D(ctx, (int)o->worldPos, 1, 0,
                                    v < 0.0f ? 0.2f : 1.0f,
                                    v < 0.0f ? 0.5f : 0.2f,
                                    v < 0.0f ? 1.0f : 0.2f, 1.0f)) {
            ctx[0] += 60.0f;
            dy = y;
            ctx[2] += 60.0f;
            ctx[1] += dy;
            iosDlPushLayer(0x18);
            glEnable(3);
            kprintfContextCentering(ctx, RO_0017C0F8, v);
            iosDlPopLayer();
        }
        off = 0x180;
        gv = (char *)&gcGlobalVar + off;
        if (*(flag = (float *)gv) != 0.0f) {
            n--;
            y -= 16.0f;
        }
        if (n < 0)
            return;
        scrRun();
    }
}

int DebugGetGlobalDiffWith2ndController(V4u *out)
{
    V4u a;
    V4u pad;
    V4u b;
    ObjLayout *cls;
    int r = 0;

    cls = GetLayoutClass(get_main_cameraman_camera_obj());
    memset(&b, 0, 0x10);
    if (padManagerData.trig & 2) {
        r = 1;
        b.f[1] = padManagerData.ry2 / 127.5f - 1.0f;
    }
    iosPadGetXZInputL(&pad, iosDefaultPadData + 0x78);
    pad.f[0] = pad.f[0] < 0.0f ? pad.f[0] * -pad.f[0] : pad.f[0] * pad.f[0];
    pad.f[2] = pad.f[2] < 0.0f ? pad.f[2] * -pad.f[2] : pad.f[2] * pad.f[2];
    pad.f[1] = pad.f[3] = 0.0f;
    a.q = pad.q;
    {
        float v = b.f[1];
        float r;
        if (!(v < 0.0f ? -0.39999998f < v : v < 0.39999998f))
            r = (b.f[1] < 0.0f ? -1.0f : 1.0f) * ((b.f[1] < 0.0f ? -0.39999998f - b.f[1] : b.f[1] - 0.39999998f) * (1.0f / (1.0f - 0.39999998f)));
        else
            r = 0.0f;
        b.f[1] = r;
    }
    b.f[1] = b.f[1] < 0.0f ? b.f[1] * -b.f[1] : b.f[1] * b.f[1];
    a.f[0] = -a.f[0];
    GetMoveVectorOnWV(out, &a, &b, (int)cls->inverseMatrices, 1.0f);
    return r;
}

int DebugGlobalMoveWith1stController(V4u *out, V4u *in)
{
    V4u a;
    V4u pad;
    V4u b;
    V4u mv;
    ObjLayout *cls;

    cls = GetLayoutClass(get_main_cameraman_camera_obj());
    memset(&a, 0, 0x10);
    memset(&b, 0, 0x10);
    iosPadGetXZInputR(&pad, iosDefaultPadData);
    pad.f[0] = pad.f[0] < 0.0f ? pad.f[0] * -pad.f[0] : pad.f[0] * pad.f[0];
    pad.f[2] = pad.f[2] < 0.0f ? pad.f[2] * -pad.f[2] : pad.f[2] * pad.f[2];
    pad.f[1] = pad.f[3] = 0.0f;
    vu0_add3(&a, &a, &pad);
    {
        float v = b.f[1];
        float r;
        if (!(v < 0.0f ? -0.39999998f < v : v < 0.39999998f))
            r = (b.f[1] < 0.0f ? -1.0f : 1.0f) * ((b.f[1] < 0.0f ? -0.39999998f - b.f[1] : b.f[1] - 0.39999998f) * (1.0f / (1.0f - 0.39999998f)));
        else
            r = 0.0f;
        b.f[1] = r;
    }
    b.f[1] = b.f[1] < 0.0f ? b.f[1] * -b.f[1] : b.f[1] * b.f[1];
    a.f[0] = -a.f[0];
    GetMoveVectorOnWV(&mv, &a, &b, (int)cls->inverseMatrices, gcGlobalVar.realDelta * 30.0f);
    vu0_add3(out, in, &mv);
    return 0;
}

void DebugPrintf3D_Context(void *ctx, const char *fmt, ...)
{
    char buf[0x100];
    va_list ap;
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    kprintfContextCentering(ctx, buf);
}

void DebugPrintf3D(float *pos, const char *fmt, ...)
{
    KPrintfContext3D ctx;
    char buf[0x100];
    va_list ap;

    if (iosInitKPrintfContext3D(&ctx, pos, 0, 1, 0.5f, 0.75f, 1.0f, 1.0f) != 0) {
        va_start(ap, fmt);
        vsprintf(buf, fmt, ap);
        kprintfContextCentering(&ctx, buf);
    }
}

/* Draw the outline and fill between zero and the signed angle. Keeping
   start in $f24 and constraining zero only on the clamp path lets the EE
   compiler compare angle before saving $s2 and $f24. */
void disphalfarc(void *color, float angle, float radius)
{
    float v[4] __attribute__((aligned(16)));
    float sc[4] __attribute__((aligned(16)));
    register float start REGPIN("$f24");
    float end;
    float cur;

    {
        float z = 0.0f;
        start = angle;
        if (!(angle <= z)) {
            ASM_BARRIER("" : "+f"(z) : "f"(start));
            start = z;
            z = 0.0f;
            ASM_BARRIER("" : "+f"(z));
        }
        if (z <= angle)
            end = angle;
        else
            end = z;
    }

    memset(v, 0, 16);
    v[3] = 1.0f;
    iosGetSinCosf(sc, angle);
    iosDlPushLayer(0x17);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glColor4f(0.5f, 0.5f, 0.5f, 1.0f);
    glBegin(1);
    {
        float zero = 0.0f;

        ASM_BARRIER("" : "+f"(zero));
        if (angle < zero ? -3.1415927f < angle : angle < 3.1415927f) {
            glVertex3fv(ZeroPoint);
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        }
    }
    cur = start;
    ASM_BARRIER("" : "+f"(cur));
    glVertex3fv(ZeroPoint);
    v[0] = 0.0f;
    v[2] = radius;
    glVertex3fv(v);
    glEnd();
    glBegin(2);
    if (start < end) {
        do {
            iosGetSinCosf(sc, cur);
            cur += 0.15707961f;
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        } while (cur < end);
    }
    iosGetSinCosf(sc, end);
    cur = start;
    v[0] = sc[1] * radius;
    v[2] = sc[0] * radius;
    glVertex3fv(v);
    glEnd();
    glColor4fv(color);
    glBegin(6);
    glVertex3fv(ZeroPoint);
    if (cur < end) {
        do {
            iosGetSinCosf(sc, cur);
            cur += 0.15707961f;
            v[0] = sc[1] * radius;
            v[2] = sc[0] * radius;
            glVertex3fv(v);
        } while (cur < end);
    }
    iosGetSinCosf(sc, end);
    v[0] = sc[1] * radius;
    v[2] = sc[0] * radius;
    glVertex3fv(v);
    glEnd();
    iosDlPopLayer();
}

/* Draws a half-arc pillar (or a wedge when in is 0) from angle 0 to ang: top and bottom faces in one colour, then the walls in the other. Each loop has its own t: with one shared variable gcc compares t instead of from at the loop entries. */

#define FAN(v, r, y) v[0] = sc[1] * (r); v[1] = (y); v[2] = sc[0] * (r); glVertex3fv(v)
#define WALL(v, r) v[0] = sc[1] * (r); v[2] = sc[0] * (r); glVertex3f(v[0], h, v[2]); glVertex3f(v[0], -h, v[2])

void disphalfarcpillar(float ang, float out, float in, float h, float *line, float *side)
{
    V4arr a;
    V4arr b;
    float sc[SINCOS_PAIR];
    float from = ang <= 0.0f ? ang : 0.0f;
    float to = 0.0f <= ang ? ang : 0.0f;

    memset(a, 0, 0x10);
    a[3] = 1.0f;
    memset(b, 0, 0x10);
    b[3] = 1.0f;
    iosGetSinCosf(sc, ang);
    iosDlPushLayer(0x17);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glColor4fv(side);
    if (in == 0.0f) {
        glBegin(6);
        glVertex3f(0.0f, h, 0.0f);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(b, out, h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(b, out, h);
        glEnd();
        glBegin(6);
        glVertex3f(0.0f, -h, 0.0f);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(b, out, -h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(b, out, -h);
        glEnd();
    } else {
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(a, in, h);
                FAN(b, out, h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(a, in, h);
        FAN(b, out, h);
        glEnd();
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                FAN(a, in, -h);
                FAN(b, out, -h);
            }
        }
        iosGetSinCosf(sc, to);
        FAN(a, in, -h);
        FAN(b, out, -h);
        glEnd();
    }
    glColor4fv(line);
    glBegin(5);
    if (ang < 0.0f ? ang > -3.1415927f : ang < 3.1415927f) {
        a[0] = sc[1] * in;
        a[2] = sc[0] * in;
        b[0] = sc[1] * out;
        b[2] = sc[0] * out;
        glVertex3f(a[0], h, a[2]);
        glVertex3f(b[0], h, b[2]);
        glVertex3f(a[0], -h, a[2]);
        glVertex3f(b[0], -h, b[2]);
    }
    glEnd();
    glBegin(5);
    {
        float t;

        for (t = from; t < to; t += 0.31415924f) {
            iosGetSinCosf(sc, t);
            WALL(b, out);
        }
    }
    iosGetSinCosf(sc, to);
    WALL(b, out);
    glEnd();
    if (in > 0.0f) {
        glBegin(5);
        {
            float t;

            for (t = from; t < to; t += 0.31415924f) {
                iosGetSinCosf(sc, t);
                WALL(a, in);
            }
        }
        iosGetSinCosf(sc, to);
        WALL(a, in);
        glEnd();
    }
    iosDlPopLayer();
}

/* Clamps s to [-lim, lim] into d; the first two arcs use it in place, the
   last two through clampAngle (register allocation differs). */
#define CL(d, s, lim) \
    do { \
        if ((s) < 0.0f ? (s) <= -(lim) : (lim) <= (s)) { \
            d = (lim); \
            if ((s) < 0.0f) \
                d = -(lim); \
        } else \
            d = (s); \
    } while (0)

static inline float clampAngle(float s, float lim)
{
    float d;

    if (s < 0.0f ? s <= -lim : lim <= s) {
        d = lim;
        if (s < 0.0f)
            d = -lim;
    } else
        d = s;
    return d;
}

/* Debug overlay: draws the angle arcs for o and prints them. */
static void debugDispAngles(ObjCharacter *o, void *ctx)
{
    float mtx[16] __attribute__((aligned(16)));
    typedef struct { float f[4]; } __attribute__((aligned(16))) Col;
    char **sub = (char **)(o->anim);
    float t, a, r;

    if (*GetGlDebugSw() != 0) {
    {
    register float *m REGPIN("$2") = mtx;
    register void *q REGPIN("$3") = o->worldQuat;
    register void *p REGPIN("$4") = o->worldPos;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(p);
        EeReg o2 = EE_REG(q);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o2, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(p), "r"(q)
                         : "memory");
#endif
    }
    glLoadMatrixf(mtx);
    glEnable(3);
    glEnable(7);
    glDisable(8);
    if (*sub != 0) {
    t = *(int *)(*sub + 0x74);

    a = t < 0.0f ? 3.1415926f : t * 0.0174532933f;
    CL(r, a, 3.1415926f);
    {
    Col c0 = { { 0.099999996f, 0.29999999f, 0.19999999f, 0.099999996f } };
    disphalfarc(&c0, r, o->finderRadius);
    disphalfarc(&c0, -r, o->finderRadius);
    }

    a = t < 0.0f ? 3.1415926f : t * 0.0174532933f / 30.0f;
    CL(r, a, 3.1415926f);
    {
    Col c1 = { { 0.099999996f, 0.59999998f, 0.19999999f, 0.29999999f } };
    disphalfarc(&c1, r, o->finderRadius);
    disphalfarc(&c1, -r, o->finderRadius);
    }

    a = -(o->turnRate * 0.0174532933f);
    r = clampAngle(a, 6.2831852f);
    {
    Col c2 = { { 0.099999996f, 0.29999999f, 0.5f, 0.39999999f } };
    disphalfarc(&c2, r, o->finderRadius * 0.7f);
    }

    a = -(o->turnRate * 0.0174532933f) / 30.0f;
    r = clampAngle(a, 6.2831852f);
    {
    Col c3 = { { 0.099999996f, 0.19999999f, 0.29999999f, 0.59999998f } };
    disphalfarc(&c3, r, o->finderRadius * 0.7f);
    }

    if (t < 0.0f)
        kprintfContextCentering(ctx, "\xb2\xf3\xc5\xbe\xa5\xea\xa5\xdf\xa5\xc3\xa5\xc8: \xa1\xe7/ \xc9\xc3\n");
    else
        kprintfContextCentering(ctx, "\xb2\xf3\xc5\xbe\xa5\xea\xa5\xdf\xa5\xc3\xa5\xc8: %.2f\xa1\xeb/\xc9\xc3(%.2f)\n", t,
                                o->turnRate);
    }
    }
}

static const char RO_0017C198[] = "LINK: %d/%d\n";
static const char RO_0017C1A8[] = "TARGET: ";
static const char RO_0017C1B8[] = "OBJECT: ";
static const char RO_0017C1C8[] = " AREA: ";
static const char RO_0017C1D0[] = "%d";
static const char RO_0017C1D8[] = " VARIATION: ";
static const char RO_0017C1E8[] = "  X: ";
static const char RO_0017C1F0[] = "  Y: ";
static const char RO_0017C1F8[] = "  Z: ";
static const char RO_0017C200[] = "%+.3f\n";
static const char RO_0017C208[] = " GLOBAL:\n";
static const char RO_0017C218[] = "FINDER: ";
static const char RO_0017C228[] = "%d/%d\n";
static const char RO_0017C230[] = "   RAD: ";
static const char RO_0017C240[] = "%.2f\n";
static const char RO_0017C248[] = "\xb6\xaf\xc0\xa9\xb0\xdc\xc6\xb0\xc3\xe6\n";
static const char RO_0017C258[] = "\n";
static const char RO_0017C260[] = "\xa5\xd6\xa5\xec\xa5\xf3\xa5\xc9\xa4\xca\xa4\xce\xa4\xc7\xca\xa3\xbf\xf4";
static const char RO_0017C278[] = "NULL";
static const char RO_0017C280[] = "\xa4\xca\xa4\xb7";
static const char RO_0017C288[] = "\xc1\xab\xb0\xdc\xa5\xea\xa5\xaf\xa5\xa8\xa5\xb9\xa5\xc8: %s\n";
static const char RO_0017C2A0[] = "%.4ffr/%d(\xc1\xb4%dfr) PLAY:%.4ff\n";
static const char RO_0017C2C0[] = "\xb2\xc4\xca\xd1\xba\xc6\xc0\xb8: %.2f (\xb8\xfb\xc7\xdb:%.2f)\n";
static const char RO_0017C2E0[] = "\xb2\xc4\xca\xd1\xba\xc6\xc0\xb8\xa4\xca\xa4\xb7\n";
static const char RO_0017C2F0[] = "\xb2\xc4\xca\xd1\xb2\xf3\xc5\xbe\xba\xc6\xc0\xb8\xa4\xca\xa4\xb7\n";
static const char RO_0017C308[] = "\xb2\xc4\xca\xd1\xb2\xf3\xc5\xbe\xba\xc6\xc0\xb8: %.2f\n";
static const char RO_0017C320[] = "\xca\xe4\xb4\xd6\xbd\xe8\xcd\xfd\xa4\xca\xa4\xb7\n";
static const char RO_0017C330[] = "\xca\xe4\xb4\xd6\xbd\xe8\xcd\xfd\xc3\xe6: %.2f/%.2f\n";
static const char RO_0017C348[] = "\xa5\xeb\xa1\xbc\xa5\xc8\xb0\xdc\xc6\xb0:%s\n";
static const char RO_0017C358[] = "%.2f %.2f %.2f\n";
static const char RO_0017C368[] = "\xa5\xda\xa5\xa2\xa5\xec\xa5\xf3\xa5\xc8\xc3\xe6\n";
static const char RO_0017C378[] = "\xa5\xda\xa5\xa2\xa5\xec\xa5\xf3\xa5\xc8\xcc\xcc\xb7\xb9\xbc\xd0(\xca\xbf\xb6\xd1): %.2f(%.2f)deg\n";
static const char RO_0017C3A0[] = "\xbc\xd0\xcc\xcc\xbe\xe5\xca\xfd\xa4\xab\xa4\xe9\xa4\xce\xb3\xd1\xc5\xd9(\xca\xbf\xb6\xd1): %.2f(%.2f)deg\n";
static const char RO_0017C3D0[] = "\xa5\xda\xa5\xa2\xa5\xec\xa5\xf3\xa5\xc8\xcc\xcc\xa4\xce\xbe\xe5\xca\xfd\xa4\xcb\xa5\xa8\xa5\xc3\xa5\xb8\xa4\xac\xa4\xa2\xa4\xeb(\xa5\xa8\xa5\xc3\xa5\xb8\xb7\xb9\xbc\xd0:%.2fdeg)\n";
static const char RO_0017C408[] = "\xa5\xda\xa5\xa2\xa5\xec\xa5\xf3\xa5\xc8\xcc\xcc\xa4\xce\xbe\xe5\xa4\xcb\xcc\xcc\xa4\xac\xa4\xa2\xa4\xeb(\xcc\xcc\xb7\xb9\xbc\xd0:%.2fdeg)\n";
static const char RO_0017C438[] = "PGP\n";
static const char RO_0017C440[] = "VGP";
static const char RO_0017C448[] = "EGP";
static const char RO_0017C450[] = "\xa4\xc4\xa4\xab\xa4\xde\xa4\xec\xa4\xeb\xca\xc9\xa4\xf2\xb8\xa1\xc3\xce(\xbe\xe5\xa4\xcb\xcc\xcc\xa4\xac\xa4\xa2\xa4\xeb)\n";
static const char RO_0017C478[] = "\xa5\xa8\xa5\xc3\xa5\xb8\xb9\xe2:%.2f \xa5\xa8\xa5\xc3\xa5\xb8\xcd\xad\xb8\xfa\xb9\xe2\xc5\xd9:%.2f \xb5\xf7\xce\xa5:%.2f\n";
static const char RO_0017C4A8[] = "\xca\xc9\xb7\xb9\xbc\xd0:%.2f \xa5\xa8\xa5\xc3\xa5\xb8\xb7\xb9\xbc\xd0:%.2f \xbe\xe5\xcc\xcc\xb7\xb9\xbc\xd0:%.2f \n";
static const char RO_0017C4D8[] = "\xa4\xc4\xa4\xab\xa4\xde\xa4\xec\xa4\xeb\xca\xc9\xa4\xf2\xb8\xa1\xc3\xce(\xbe\xe5\xa4\xcb\xcc\xcc\xa4\xcf\xa4\xca\xa4\xa4)\n";
static const char RO_0017C500[] = "\xca\xc9\xb7\xb9\xbc\xd0:%.2f \xa5\xa8\xa5\xc3\xa5\xb8\xb7\xb9\xbc\xd0:%.2f\n";
static const char RO_0017C520[] = "\xca\xc9\xa4\xf2\xc8\xaf\xb8\xab(\xb5\xf7\xce\xa5:%.2f)\n";
static const char RO_0017C538[] = "HGP\n";
static const char RO_0017C540[] = "\xbe\xb2\xa4\xf2\xc8\xaf\xb8\xab\n";
static const char RO_0017C550[] = "NGP\n";
static const char RO_0017C558[] = "\xb6\xb4\xa4\xdf\xb9\xfe\xa4\xdf\xcc\xcc\xa4\xf2\xc8\xaf\xb8\xab(\xb5\xf7\xce\xa5:%.2f \xb7\xb9\xbc\xd0%.2f\xc5\xd9)\n";
static const char RO_0017C580[] = "DMGLOCK\xbb\xc4\xa4\xea:%.2f\xc9\xc3\n";
static const char RO_0017C598[] = "\xbf\xe5\xb0\xe8\xb8\xa1\xc3\xce: \xbf\xe5\xbf\xbc%.2f \xbf\xaf\xc6\xfe:%.2f\n";

#define WHITE(c) COLOR(c, 1.0f, 1.0f, 1.0f, 1.0f, 0)
#define BLUE(c) COLOR(c, 0.25f, 0.75f, 1.0f, 1.0f, 0)

static inline float fsqrtInPlace(float x)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG((float)(x));
        o0.f[0] = __builtin_sqrtf(__builtin_fabsf(o0.f[0]));
        EE_OUT(x, o0);
    }
#else
    __asm__ __volatile__("sqrt.s %0, %0\n" : "+f"(x));
#endif
    return x;
}

static inline void item(void *ctx, const char *title, const char *value)
{
    WHITE(ctx);
    kprintfContext(ctx, RO_0017C100, title);
    BLUE(ctx);
    kprintfContext(ctx, RO_0017C108, value);
}

static inline void axisName(void *ctx, int i)
{
    switch (i) {
    case 0:
        kprintfContext(ctx, RO_0017C1E8);
        break;
    case 1:
        kprintfContext(ctx, RO_0017C1F0);
        break;
    case 2:
        kprintfContext(ctx, RO_0017C1F8);
        break;
    }
}

static inline void ggp(V4f *out, void *gp)
{
    GetGeometryPointerPosition(out, gp);
}

#define MARK(p) \
    { \
        void *v = p; \
\
        DebugDispRadiusIndicator(v, 0.1f, 1); \
        DebugDispRadiusIndicator(v, 0.03f, 1); \
    }

static inline void geomMark(void *gp)
{
    V4f p;

    ggp(&p, gp);
    MARK(&p)
}

static inline void gpinfo(const char *name, void *gp, float r, float g, float b)
{
    V4f pos;
    KPrintfContext ctx;
    V4f p;

    GetGeometryPointerPosition(&pos, gp);
    if (INIT3D(&ctx, &pos, r, g, b, 1.0f, 0, 1) != 0)
        kprintfContextCentering(&ctx, RO_0017C108, name);
    glColor4f(r, g, b, 1.0f);
    ggp(&p, gp);
    MARK(&p)
}

#define TEXT3P(p, name, r, g, b) \
    { \
        KPrintfContext c3; \
\
        if (INIT3D(&c3, p, r, g, b, 1.0f, 0, 1) != 0) \
            kprintfContextCentering(&c3, name); \
    }

#define TEXT3D(p, name, r, g, b) \
    { \
        KPrintfContext c3; \
\
        if (INIT3D(&c3, p, r, g, b, 1.0f, 0, 1) != 0 && (kprintfContextCentering(&c3, name), 1)) \
            ; \
    }

static inline void printAxis(void *ctx, int i, float d)
{
    const char *fmt = RO_0017C200;

    if (i != 1)
        d = -d;
    kprintfContext(ctx, fmt, d);
}

#define TO_RADIUS(v) \
    { \
        vu0_scale3(v, v, chara->finderRadius); \
        vu0_add3(v, P(lay, 0x134), v); \
    }

#define ARROW_A(l) \
    { \
        V4f a_; \
        V4f b_; \
        V4f t_; \
\
        GetGeometryPointerPosition(&a_, (l) + 0xC0); \
        vu0_scale3(&t_, P(l, 0x19C) + 0x30, 0.1f); \
        vu0_add3(&b_, &a_, &t_); \
        glColor4f(0.8f, 0.8f, 0.8f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 0); \
        glColor4f(0.0f, 0.3f, 1.0f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 1); \
    }

#define ARROW_B(l) \
    { \
        V4f a_; \
        V4f b_; \
\
        GetGeometryPointerPosition(&a_, (l) + 0xC0); \
        vu0_add3(&b_, &a_, P(l, 0x19C)); \
        glColor4f(0.8f, 0.8f, 0.8f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 0); \
        glColor4f(0.0f, 1.0f, 0.3f, 1.0f); \
        DebugDispArrow(&a_, &b_, 0.3f, 1); \
    }

#define CLIMB(chara) ((ClimbInfo *)(chara)->edgeInfo)

static inline int resFrames(char *mot, char *res)
{
    int frames = -1;

    if (res != 0)
        frames = (int)((float)GetMotionResourceFrames(res) * ((MotionState *)mot)->inverseStretch);
    return frames;
}

static void debugDispCharaInfo(void *ctx, char *obj, int mode, float time, float frame)
{
    V4f center;
    char name[16];
    V4f pos;
    char *lay;
    ObjCharacter *chara;
    char *horse;
    char *sub;
    int i;

    lay = GetLayoutClass(obj);
    chara = GetCharacterClass(obj);
    horse = nico_GetPlayerCharacterRidingHorseObject(obj);
    if (horse != 0) {
        lay = GetLayoutClass(horse);
        chara = GetCharacterClass(horse);
    }
    kprintfContext(ctx, RO_0017C198, isysGetLinkNum(), isysGetLinkMax());
    item(ctx, RO_0017C1A8, ((ObjLayout *)lay)->name);
    item(ctx, RO_0017C1B8, GetLayoutClassObjectName(lay));
    glEnable(7);
    GetStageCenter(&center, ((ObjLayout *)lay)->worldPos);
    GetStageName(name);
    item(ctx, RO_0017C1C8, name);
    iosSPrintf(name, RO_0017C1D0, stagemanager_getSegmentVariation());
    item(ctx, RO_0017C1D8, name);
    for (i = 0; i < 3; i++) {
        WHITE(ctx);
        axisName(ctx, i);
        BLUE(ctx);
        printAxis(ctx, i, ((ObjLayout *)lay)->worldPos[i] - center.f[i]);
    }
    kprintfContext(ctx, RO_0017C208);
    for (i = 0; i < 3; i++) {
        WHITE(ctx);
        axisName(ctx, i);
        BLUE(ctx);
        printAxis(ctx, i, ((ObjLayout *)lay)->worldPos[i]);
    }
    if (chara != 0) {
        WHITE(ctx);
        kprintfContext(ctx, RO_0017C218);
        BLUE(ctx);
        kprintfContext(ctx, RO_0017C228, *(int *)chara->finder, chara->finderCount);
        WHITE(ctx);
        kprintfContext(ctx, RO_0017C230);
        BLUE(ctx);
        kprintfContext(ctx, RO_0017C240, chara->finderRadius);
        GetCharacterClass(obj);
    }
    if (mode == 10)
        return;
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    if (INIT3D(ctx, ((ObjLayout *)lay)->worldPos, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1) == 0)
        return;
    {
        float y = 64.0f;

        if (mode == 0)
            y = 0.0f;
        iosSetKPrintfLocateContextRelativePosition(ctx, 0.0f, y);
    }
    if (mode != 0 && B(lay, 0x150) != 0) {
        if (((int)(time * 4.0f) & 3) != 0)
            kprintfContextCentering(ctx, RO_0017C248);
        else
            kprintfContextCentering(ctx, RO_0017C258);
    }
    if (chara != 0) {
        glColor4f(0.3f, 0.1f, 0.0f, 1.0f);
        glDisable(8);
        DebugSetTurnFront(((ObjLayout *)lay)->worldPos, chara->finderRadius);
        DebugDispArc((float)*(int *)chara->finder / (float)chara->finderCount, 0.0f, 0.02f, 0.8f, 0.95f);
    }
    sub = chara->damage;
    {
        char *mot = chara->anim;

        if (chara != 0 && mot != 0) {
            char *res = P(mot, 0) ? P(mot, 0) + 0x50 : 0;
            int frames = resFrames(mot, res);
            const char *anb;

            ASM_BARRIER("" : "+r"(res));
            if (res != 0)
                anb = DEBUG_get_cur_using_anb_file_name(obj, RO_0017C260);
            else
                anb = RO_0017C278;
            glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
            DebugDispRadiusIndicator(((ObjLayout *)lay)->worldPos, chara->finderRadius, 1);
            if (mode != 0) {
                kprintfContextCentering(ctx, RO_0017C108, *(char**)&chara->controlMode ? P(*(char**)&chara->controlMode, 8) : RO_0017C280);
                kprintfContextCentering(ctx, RO_0017C288, chara->requestCount ? P(*(char* *)chara->request, 8) : RO_0017C280);
                COLOR(ctx, 0.5f, 0.8f, 1.0f, 1.0f, 0);
                kprintfContextCentering(ctx, RO_0017C108, P(mot, 0) ? P(P(mot, 0), 0) : RO_0017C278);
                kprintfContextCentering(ctx, RO_0017C108, anb);
                WHITE(ctx);
                kprintfContextCentering(ctx, RO_0017C2A0, ((MotionState *)mot)->frame, frames, frames + 1,
                                        ((MotionState *)mot)->totalFrames);
                WHITE(ctx);
                if (chara->shiftable != 0) {
                    COLOR(ctx, 0.0f, 1.0f, 1.0f, 1.0f, 0);
                    kprintfContextCentering(ctx, RO_0017C2C0, ((MotionState *)mot)->rate, chara->rateSlope);
                } else {
                    kprintfContextCentering(ctx, RO_0017C2E0);
                }
                if (chara->rootTurnScale != 1.0f) {
                    WHITE(ctx);
                    kprintfContextCentering(ctx, RO_0017C2F0);
                } else {
                    COLOR(ctx, 0.0f, 1.0f, 1.0f, 1.0f, 0);
                    kprintfContextCentering(ctx, RO_0017C308, chara->rootTurnScale);
                }
                WHITE(ctx);
                if (chara->interpRatio < 0.0f || chara->interpRatio >= 1.0f) {
                    kprintfContextCentering(ctx, RO_0017C320);
                } else {
                    float len;
                    float cur;

                    COLOR(ctx, 1.0f, 1.0f, 0.0f, 1.0f, 0);
                    len = chara->interpLength;
                    cur = len * chara->interpRatio;
                    if (P(mot, 0) != 0)
                        cur *= ((MotionState *)mot)->inverseStretch;
                    kprintfContextCentering(ctx, RO_0017C330, cur, len);
                }
                WHITE(ctx);
                kprintfContextCentering(ctx, RO_0017C348, *(char **)&chara->rootDyn ? P(*(char **)&chara->rootDyn, 4) : RO_0017C278);
                kprintfContextCentering(ctx, RO_0017C358, chara->parentOffset[0], chara->parentOffset[1],
                                        chara->parentOffset[2]);
            }
            if (((ObjLayout *)lay)->hasParent != 0) {
                glColor4f(0.0f, 0.0f, 1.0f, 1.0f);
                kprintfContextCentering(ctx, RO_0017C368);
                if (mode != 0) {
                    kprintfContextCentering(ctx, RO_0017C378, chara->surfaceSlope, chara->surfaceSlopeMean);
                    kprintfContextCentering(ctx, RO_0017C3A0, chara->uphillAngle, chara->uphillAngleMean);
                    if (chara->upperEdge != 0)
                        kprintfContextCentering(ctx, RO_0017C3D0, chara->upperEdgeSlope);
                    if (chara->upperSurface != 0)
                        kprintfContextCentering(ctx, RO_0017C408, chara->upperSurfaceSlope);
                }
                GetGeometryPointerPosition(&pos, lay + 0xC0);
                TEXT3D(&pos, RO_0017C438, 1.0f, 1.0f, 1.0f)
                geomMark(lay + 0xC0);
                ARROW_A(lay)
                ARROW_B(lay)
            }
            {
                V4f front;
                V4f axis;
                V4f motion;
                char *quat;

                GetCharacterClassControlFrontDirection(&front, chara);
                TO_RADIUS(&front)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &front, chara->finderRadius * 0.2f, 0);
                glColor4f(0.07f, 0.07f, 0.0f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &front, chara->finderRadius * 0.2f, 1);
                quat = chara->motionQuat;
                vu0_axisZ(&axis, quat);
                TO_RADIUS(&axis)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &axis, chara->finderRadius * 0.2f, 0);
                glColor4f(0.0f, 0.07f, 0.07f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &axis, chara->finderRadius * 0.2f, 1);
                vu0_axisY(&axis, quat);
                TO_RADIUS(&axis)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &axis, chara->finderRadius * 0.2f, 0);
                glColor4f(0.0f, 0.07f, 0.07f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &axis, chara->finderRadius * 0.2f, 1);
                GetCharacterClassMotionFrontDirection(&motion, chara);
                TO_RADIUS(&motion)
                glColor4f(0.4f, 0.4f, 0.4f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &motion, chara->finderRadius * 0.2f, 0);
                glColor4f(0.15f, 0.03f, 0.0f, 1.0f);
                DebugDispArrow(((ObjLayout *)lay)->worldPos, &motion, chara->finderRadius * 0.2f, 1);

                if (CLIMB(chara)->wall != 0)
                    {
                        gpinfo(RO_0017C440, CLIMB(chara)->wallPoint, 0.0f, 1.0f, 1.0f);
                    }
                if (CLIMB(chara)->edge != 0) {
                    gpinfo(RO_0017C448, CLIMB(chara)->edgePoint, 1.0f, 0.7f, 1.0f);
                    if (mode != 0) {
                        if (CLIMB(chara)->top != 0) {
                            kprintfContextCentering(ctx, RO_0017C450);
                            kprintfContextCentering(ctx, RO_0017C478, CLIMB(chara)->edgeHeight,
                                                    CLIMB(chara)->wallDistance, CLIMB(chara)->x98);
                            kprintfContextCentering(ctx, RO_0017C4A8, CLIMB(chara)->wallSlope,
                                                    CLIMB(chara)->edgeSlope, CLIMB(chara)->topSlope);
                        } else {
                            kprintfContextCentering(ctx, RO_0017C4D8);
                            kprintfContextCentering(ctx, RO_0017C478, CLIMB(chara)->edgeHeight,
                                                    CLIMB(chara)->wallDistance, CLIMB(chara)->x98);
                            kprintfContextCentering(ctx, RO_0017C500, CLIMB(chara)->wallSlope, CLIMB(chara)->edgeSlope);
                        }
                        DebugDispCollisionEdge(CLIMB(chara)->edgeLink, 1);
                    }
                } else if (CLIMB(chara)->wall != 0) {
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C520, CLIMB(chara)->wallDistance);
                }
                if (((FloorInfo *)chara->parentInfo)->found != 0) {
                    V4f fp;

                    GetGeometryPointerPosition(&fp, chara->parentInfo);
                    TEXT3P(&fp, RO_0017C538, 1.0f, 1.0f, 0.0f)
                    geomMark(chara->parentInfo);
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C540);
                }
                if (*(int *)chara->interpInfo != 0) {
                    char *g = chara->interpInfo;

                    TEXT3P(((PinchInfo *)chara->interpInfo)->pos, RO_0017C550, 0.0f, 1.0f, 0.0f)
                    MARK(((PinchInfo *)chara->interpInfo)->pos)
                    if (mode != 0)
                        kprintfContextCentering(ctx, RO_0017C558, fsqrtInPlace(((PinchInfo *)g)->distanceSq),
                                                ((PinchInfo *)g)->slope);
                }
                if (((DamageClass *)sub)->lockPriority >= 0)
                    kprintfContextCentering(ctx, RO_0017C580, ((DamageClass *)sub)->lockTime);
                if (chara->underwater != 0)
                    kprintfContextCentering(ctx, RO_0017C598, chara->waterDepth, chara->waterAboveHead);
                debugDispAngles(chara, ctx);
            }
        }
    }
}

#ifdef TARGET_PC
#include "gamecore/debug_snapshot_name.inc.h"
#endif

void DebugSnapShot(void)
{
    char buf[0x100];
    unsigned EE_LONG clk; /* clock bytes; an 8-byte scalar keeps the 16-byte frame slot shared with blur's spill */
    int blur;
    char *user;
    int i;
    int mode;
    int sel;
    /* Nested in the Original: callers pass the static chain in $v0, and the
       nested function saves it in its frame. The asm name keeps gcc's ".0"
       suffix off so the splice step can place it. */
#ifndef TARGET_PC
    auto int func_00004868(char *out, char *tag) __asm__("func_00004868");

#include "gamecore/debug_snapshot_name.inc.h"
#endif

    if (0.0f < D_00179920 && 0.29999998211860657f <= gcGlobalVar.realTime - D_00179920) {
        D_00179920 = 0.0f;
        return;
    }
    if (padManagerData.f8 & 0x400) {
        if (!(0.0f < D_00179920)) {
            D_00179920 = gcGlobalVar.realTime;
            return;
        }
        if (gcGlobalVar.realTime - D_00179920 < 0.29999998211860657f) {
            if (getDemoCutName() != 0) {
                user = username();
                iosGetClock((unsigned char *)&clk);
                iosSPrintf(B_00183B20, "%02x%02x", ((unsigned char *)&clk)[6], ((unsigned char *)&clk)[5]);
                iosSPrintf(buf, "%s_%s_demo %s", user, B_00183B20, getDemoCutName());
                SnapShotDebug(buf, 0x200, 0x180, 0x5A, 3);
            } else if (func_00004868(buf, "") != 0) {
                sel = D_001798CC >= 1;
                if (padManagerData.trg & 8)
                    sel = D_001798CC < 1;
                if (sel) {
                    func_00004868(buf, "col");
                    SnapShotDebug(buf, 0x200, 0x180, 0x5A, 2);
                } else {
                    func_00004868(buf, "stg");
                    SnapShotDebug(buf, 0x200, 0x180, 0x5A, 1);
                }
            }
        }
        D_00179920 = 0.0f;
        return;
    }
    if (padManagerData.fA0 & 0x400) {
        if (padManagerData.trig & 2) {
            if (func_00004868(buf, "local") != 0)
                SnapShotDebug(buf, D_0017991C, D_0017991C * 3 / 4, 0x46, 0);
            return;
        }
        if (D_00179910 >= 2) {
            mode = 0;
            blur = *getDebugCameraBlurSw();
            if (get_cur_camera_mode(get_main_cameraman()) == 6)
                mode = 0x10E;
            scrRunM(10);
            set_debug_camera_move_diff(D_00179914 * 0.017453292f, 0.0f);
            scrRunM(2);
            *getDebugCameraBlurSw() = 0;
            for (i = 0; i < D_00179910 && (padManagerData.trig & 0x900) != 0x900;) {
                i++;
                SetCameraResetSw(1);
                SnapShotHigh(1 << D_00179908, D_0017990C, mode, D_00179918);
                scrRun();
            }
            set_debug_camera_move_diff(0.0f, 0.0f);
            *getDebugCameraBlurSw() = blur;
        } else {
            SnapShotHigh(1 << D_00179908, D_0017990C, 0, D_00179918);
        }
    }
}

static const char RO_0017C638[] = " L2\xa4\xc7%s\xa4\xd8\n";
static const char RO_0017C648[] = "\xb6\xaf\xc0\xa9\xb0\xdc\xc6\xb0\xa5\xbf\xa1\xbc\xa5\xb2\xa5\xc3\xa5\xc8:\n";

static void debugMessageThread(Message *src)
{
    Message m = *src;
    float y = 128.0f;
    KPrintfContext3D ctx;

    for (;;) {
        if (gcGlobalVar.gameDelta != 0.0f) {
            m.alpha -= 0.1f;
            y -= 16.0f;
        }
        if (m.alpha < 0.0f)
            break;
        if (iosInitKPrintfContext3D(&ctx, m.font.i, 0, 1, m.x, m.y, m.z, m.alpha) != 0) {
            ctx.x += 120.0f;
            ctx.z += 120.0f;
            ctx.y += y;
            kprintfContextCentering(&ctx, RO_0017C100, m.text);
        }
        scrRun();
    }
}

typedef struct {
    char pad0[0x130];
    char *name;
} LayoutClass;

/* Lists every layout object with kprintf and returns the one at the selected index D_00179A54 (reset to 0 when
   past the end). The first iosInitKPrintfContext goes through a cast prototype with the second int last (EABI
   assigns int and float registers separately) so a2 = 0 is set before the 1.0f copy, as in the Original. The hit
   flag is computed before GetLayoutClass and goes through an empty asm, so gcc materialises it with xor/sltiu
   before the branch like the Original. The colour call's first two arguments are pinned to $a1/$a0 ahead of the
   branch, so a1 = 0 is set before a0 = ctx. */
static inline void disp(char *ctx, int hit, LayoutClass *cls)
{
    register int z REGPIN("$5") = 0;
    register char *c REGPIN("$4") = ctx;
    if (hit) {
        iosSetKPrintfColorContext(c, z, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C638, cls->name);
    }
}
static void *debugSelectBoss(void)
{
    char ctx[0x40];
    int count = 0;
    void *sel = 0;
    void **link;
    void *obj;
    LayoutClass *cls;
    void *ob2;
    void **lk2;

    if (*GetGlDebugSw() != 0) {
        PORT_iosInitKPrintfContext_4(ctx, 0, 100.0f, -120.0f, 1.0f, 0.5f, 0.0f, 1.0f, 0);
        kprintfContext(ctx, RO_0017C648);
    }
    obj = 0;
    for (link = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); link != 0; link = isysGroupForNext(link, 0)) {
        obj = *link;
        count++;
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
    if (D_00179A54 >= count) {
        D_00179A54 = 0;
    }
    count = 0;
    ob2 = 0;
    for (lk2 = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); lk2 != 0; lk2 = isysGroupForNext(lk2, 0)) {
        ob2 = *lk2;
        { int d = D_00179A54; int h; h = count == d; cls = GetLayoutClass(ob2); ASM_BARRIER("" : "+r"(h)); disp(ctx, h, cls); }
        if (count == D_00179A54) {
            sel = ob2;
        }
        count++;
    }
    if (ob2 != 0) {
        isysGroupForExit(ob2, 0);
    }
    return sel;
}

static const char RO_0017C660[] = "STAGE: ";
static const char RO_0017C668[] = "ssuzuki";
static const char RO_0017C670[] = "hniwa";
static const char RO_0017C678[] = "aterada";
static const char RO_0017C680[] = "nicotest005";

/* Inlined copy of DebugSetObjectGeometry, which is defined further down. */

static inline void inl_DebugSetObjectGeometry(void *obj, void *quat, s128 *pos)
{
    ObjLayout *l;
    ObjCharacter *c;
    float scale;

    ForceUnparentLayoutObj(obj);
    CallLayoutObjDebugResetFunc(obj);
    scale = 100.0f;
    ResetCharacterObj(obj);
    l = GetLayoutClass(obj);

    if (l == 0)
        return;
    *(s128 *)((ObjLayout *)l)->worldPos = *pos;
    *(s128 *)((ObjLayout *)l)->x40 = *pos;
    *(s128 *)l->vel = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c->finderPos, c, l->worldQuat, (s128 *)l->worldPos);
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, scale);
        GetClothDynamics(obj, 0.01f, 1, 0, scale);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

static void debugMoveToObj(void *obj, void *id)
{
    ObjLayout *lc = GetLayoutClass(id);
    V4u pos;

    if (lc) {
        pos.q = *(s128 *)lc->worldPos;
        pos.f[1] += 10.0f;
        inl_DebugSetObjectGeometry(obj, lc->worldQuat, &pos.q);
        D_00179A54 += 1;
        reset_game_camera(get_game_camera(get_main_cameraman()));
    }
}

static void debugDispTargetInfo(void)
{
    char ctx[0x40];
    char ctx2[0x40];
    float px, py;
    int target;
    int user;
    void *sel;
    float one = 1.0f;

    target = get_cur_camera_target(get_main_cameraman());
    iosDlPushLayer(0x1D);
    INIT2D(ctx, -250.0f, -200.0f, one, one, one, one, 0, 0);
    if ((unsigned)(D_001798B8 - 1) < 2 && gcGlobalVar.stage != -1
        && gcGetStageData(gcGlobalVar.stage) != 0) {
        const char *title = RO_0017C660;
        int name = *gcGetStageData(gcGlobalVar.stage);
        COLOR(ctx, one, one, one, one, 0);
        kprintfContext(ctx, RO_0017C100, title);
        COLOR(ctx, 0.25f, 0.75f, one, one, 0);
        kprintfContext(ctx, RO_0017C108, name);
    } else {
        const char *s = "";
        COLOR(ctx, one, one, one, one, 0);
        kprintfContext(ctx, RO_0017C100, s);
        COLOR(ctx, 0.25f, 0.75f, one, one, 0);
        kprintfContext(ctx, RO_0017C108, s);
    }
    if (target != 0) {
        px = 0.0f;
        py = 0.0f;
        INIT2D(ctx2, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1);
        switch (D_001798B8) {
        case 0:
            GetCharacterClass(target);
            break;
        case 1:
            DEBUG_get_2d_font_disp_position(&px, &py, 0.025f, 0.39f);
            iosSetKPrintfLocateContext(ctx2, px, py);
            debugDispCharaInfo(ctx2, target, 1, gcGlobalVar.realTime, gcGlobalVar.gameDelta);
            break;
        case 2:
            DEBUG_get_2d_font_disp_position(&px, &py, 0.025f, 0.39f);
            iosSetKPrintfLocateContext(ctx2, px, py);
            debugDispCharaInfo(ctx2, target, 0, gcGlobalVar.realTime, gcGlobalVar.gameDelta);
            break;
        case 3:
            COLOR(ctx2, 0.6f, 1.0f, 0.6f, 1.0f, 0);
            DEBUG_get_2d_font_disp_position(&px, &py, 0.635f, 0.05f);
            debugDispColAttribute(target, ctx2, px, py, DEBUG_get_2d_font_default_height_offset());
            px = 69.12f;
            py = 13.44f;
            COLOR(ctx2, 1.0f, 1.0f, 1.0f, 1.0f, 0);
            iosSetKPrintfLocateContext(ctx2, px, py);
            debugDispCharaInfo(ctx2, target, 10, gcGlobalVar.realTime, gcGlobalVar.gameDelta);
            break;
        case 4:
            COLOR(ctx2, 0.6f, 1.0f, 0.6f, 1.0f, 0);
            DEBUG_get_2d_font_disp_position(&px, &py, 0.6f, 0.05f);
            DEBUG_disp_object_info(target, ctx2, px, py, DEBUG_get_2d_font_default_height_offset());
            break;
        case 5:
            COLOR(ctx2, 0.6f, 1.0f, 0.6f, 1.0f, 0);
            DEBUG_get_2d_font_disp_position(&px, &py, 0.057f, 0.05f);
            DEBUG_disp_object_info(target, ctx2, px, py, DEBUG_get_2d_font_default_height_offset());
            DEBUG_get_2d_font_disp_position(&px, &py, 0.635f, 0.05f);
            debugDispColAttribute(target, ctx2, px, py, DEBUG_get_2d_font_default_height_offset());
            break;
        case 6:
            COLOR(ctx2, 0.6f, 1.0f, 0.6f, 1.0f, 0);
            DEBUG_get_2d_font_disp_position(&px, &py, 0.635f, 0.05f);
            py = DEBUG_disp_collision_name(target, ctx2, px, py, DEBUG_get_2d_font_default_height_offset());
            break;
        default:
#ifdef TARGET_PC
            {
                __builtin_trap();
            }
#else
            __asm__ __volatile__("break 0");
#endif
        }
    }
    user = 0;
    COLOR(ctx, 0.0f, 1.0f, 0.3f, 1.0f, 0);
    kprintfContext(ctx, RO_0017C258);
    if (checkUser(RO_0017C668) || checkUser(RO_0017C670) || checkUser(RO_0017C678) || checkUser(RO_0017C680))
        user = 1;
    if (user && (padManagerData.trg & 1) && (padManagerData.f8 & 2)) {
        void **link;
        int obj = 0;
        D_00179A50 = (D_00179A50 + 1) % 3;
        for (link = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); link != 0; link = isysGroupForNext(link, 0)) {
            obj = *(int *)link;
            ((char *)GetCharacterClass(obj))[0x2B4] = D_00179A50;
        }
        if (obj != 0)
            isysGroupForExit((void *)obj, 0);
    }
    if (padManagerData.trg & 2) {
        sel = debugSelectBoss();
        if ((padManagerData.f8 & 1) && sel != 0)
            debugMoveToObj(target, sel);
    }
    iosDlPopLayer();
}

static const float RO_0017C6B0[4] = { 0.0f, 10.0f, 0.0f, 0.0f };
static const char RO_0017C6C0[] = "st_geodebug";
static const char RO_0017C6D0[] = "tool_task_test";
static const char RO_0017C6E0[] = "\xca\xe4\xb4\xd6\xc8\xe6(\xbe\xe5\xb2\xbc): %d%%\n";
static const char RO_0017C6F8[] = "\xc4\xc9\xc8\xf8\xc8\xe6\xce\xa8: %.2f\n";
static const char RO_0017C708[] = "\xa5\xd5\xa5\xec\xa1\xbc\xa5\xe0\xb3\xb0\n";
static const char RO_0017C718[] = "TGT\xb0\xdc\xc6\xb0\xc3\xe6:%.2f\n";

/* Horse reposition debug: VU0 vadd.xyz of the root position and the target offset (one asm run), then per group object reset + position copy + geometry update. Tricks: a real do-while loop (its loop note gives the Original's alignment nop before the loop head), pos stored to both the root and +0x40 with the root pointer pinned to $a1 (it is GetCharacterClass's second argument) and the first pos copy pinned to $v1, and the charrootdyn/GetClothDynamics arguments set up through register pins (the Original sets them up last argument first). */

void DebugSetHorsePositionWithTargetOfs(int obj, s128 *ofs)
{
    s128 pos;
    int *node;
    int cur;
    ObjLayout *lay;
    ObjCharacter *chr;
    float k;
    char *iq;
    s128 *zv;

    lay = GetLayoutClass(obj);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG((s128 *)lay->worldPos);
        EeReg o1 = EE_REG(ofs);
        EeReg o2 = EE_REG(&pos);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_load(6, EE_ADDR(o1, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o2, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         :
                         : "r"((s128 *)lay->worldPos), "r"(ofs), "r"(&pos)
                         : "memory");
#endif
    cur = 0;
    node = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_HORSE], 0);
    if (node != 0) {
        iq = IdentityQuaternion;
        zv = &ZeroVector;
        do {
            cur = *node;
            ForceUnparentLayoutObj(cur);
            CallLayoutObjDebugResetFunc(cur);
            ResetCharacterObj(cur);
            lay = GetLayoutClass(cur);
            if (lay != 0) {
                {
                    register s128 *rp REGPIN("$5") = (s128 *)lay->worldPos;
                    {
                        register s128 x REGPIN("$3") = pos;
                        *rp = x;
                    }
                    *(s128 *)((ObjLayout *)lay)->x40 = pos;
                    *(s128 *)lay->vel = *zv;
                    chr = ((char *(*)(int, void *))GetCharacterClass)(cur, rp);
                }
                k = 100.0f;
                if (chr != 0) {
                    register int r2 REGPIN("$6");
                    register int r3 REGPIN("$7");

                    ((void (*)(char *, float))UpdateCharacterClassGeometry)(chr, k);
                    r2 = (int)lay->worldQuat;
                    r3 = (int)lay->worldPos;
                    charrootdyn_getRegularColFinderPosition(chr->finderPos, chr, r2, r3);
                    UpdateCharacterClassPastGeometry(chr);
                    SetCharacterObjDemoCutFinishFlag(cur, 1);
                } else {
                    register int c1 REGPIN("$4");
                    register float c5 REGPIN("$f13");

                    UpdateLayoutClassSimpleGeometry(lay, k);
                    c1 = cur;
                    c5 = 100.0f;
                    GetClothDynamics(c1, 0.01f, 1, 0, c5);
                    UpdateLayoutClassPastSimpleGeometry(lay);
                }
                SetLayoutClassRootQuaternion(lay, iq);
            }
            node = isysGroupForNext(node, 0);
        } while (node != 0);
    }
    if (cur != 0)
        isysGroupForExit(cur, 0);
}

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o0, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(pos);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
#endif
}

/* The two pointer copies are in the order the Original sets them up before the loop. The sign is tested on the float's bits. */
static inline void quatInterp(void *d, void *a, void *b, float t)
{
    V4 q;
    void *p = &q;
    void *e = a;
    union { float f; int i; } u;

    *(s128 *)&q = *(s128 *)b;
    u.f = vu0_dot4(e, p);
    if (u.i < 0)
        vu0_scale4(p, p, -1.0f);
    vu0_lerp4(d, e, p, t);
    vu0_normalize4(d);
}

/* Debug thread: while D_00179A58 is set, draws a grid of D_00179A5C-sized cells around the camera target, each point as a line strip from its place in the world through two interpolated camera frames to the camera's own frame. The two draws and the two blend factors have their own variables, as the register use of the Original shows. */
static void debugGridThread(void)
{
    for (;;) {
        char *man = get_main_cameraman();

        if (man != 0 && D_00179A58 != 0) {
            ObjLayout *lay = get_camera_obj_layout_class(get_main_cameraman_camera_obj());
            char *target = get_cur_camera_target(man);

            if (target != 0) {
                V4 full[4];
                V4 mats[2][4];
                V4 dir;
                V4 up;
                V4 q1;
                V4 dir2;
                V4 up2;
                V4 q2;
                V4 inv[4];
                V4 q;
                V4 pos;
                V4 m[4];
                int i;

                vu0_mulMatrix(full, lay->matrices, lay->lastMatrices);
                vu0_apply(&dir, lay->matrices, &ZUnitVector);
                vu0_apply(&up, lay->matrices, &YUnitVector);
                GetQuaternionByAxisDirZY(&q1, &dir, &up);
                vu0_invert((float *)inv, (float *)lay->lastMatrices);
                vu0_apply(&dir2, inv, &ZUnitVector);
                vu0_apply(&up2, inv, &YUnitVector);
                GetQuaternionByAxisDirZY(&q2, &dir2, &up2);
                for (i = 0; i < 2; i++) {
                    float t = ((float)i + 1.0f) / 3.0f;
                    float u = ((float)i + 1.0f) / 3.0f;

                    quatInterp(&q, &q1, &q2, t);
                    vu0_normalize4To(&q, &q);
                    vu0_lerp3(&pos, lay->matrices + 0x30, &inv[3], u);
                    quatToMatrix(m, &q, &pos);
                    vu0_invert((float *)m, (float *)m);
                    vu0_mulMatrix(mats[i], lay->matrices, m);
                }
                {
                    V4 base;
                    int x, y, z, n;
                    int x2, y2, z2, n2;

                    *(s128 *)&base = *(s128 *)((ObjLayout *)GetLayoutClass(target))->worldPos;
                    {
                        int step = D_00179A5C;
                        float r = 1.0f / (float)step;

                        base.x = (float)((int)(base.x * r) * step);
                        base.y = (float)((int)(base.y * r) * step);
                        base.z = (float)((int)(base.z * r) * step);
                    }
                    glEnable(3);
                    glDisable(8);
                    glZOffset(1.0f);
                    glLoadMatrixf(UnitMatrix);
                    iosDlPushLayer(0x17);
                    glBegin(8);
                    glBlendFunc(6, 1);
                    glEnd();
                    for (x = -3; x < 3; x++) {
                        for (y = -3; y < 3; y++) {
                            for (z = -3; z < 3; z++) {
                                V4 v = { x, y, z, 0.0f };
                                V4 p;
                                V4 end;
                                V4 mid;

                                vu0_scale3(&v, &v, (float)D_00179A5C);
                                vu0_add3(&p, &base, &v);
                                vu0_apply(&end, full, &p);
                                glBegin(2);
                                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                                glVertex3fv(&p);
                                for (n = 0; n < 2; n++) {
                                    vu0_apply(&mid, mats[n], &p);
                                    glVertex3fv(&mid);
                                }
                                glVertex3fv(&end);
                                glEnd();
                            }
                        }
                    }
                    glBegin(8);
                    glBlendFunc(5, 1);
                    glEnd();
                    for (x2 = -3; x2 < 3; x2++) {
                        for (y2 = -3; y2 < 3; y2++) {
                            for (z2 = -3; z2 < 3; z2++) {
                                V4 v = { x2, y2, z2, 0.0f };
                                V4 p;
                                V4 end;
                                V4 mid;

                                vu0_scale3(&v, &v, (float)D_00179A5C);
                                v.y += 0.01f;
                                vu0_add3(&p, &base, &v);
                                vu0_apply(&end, full, &p);
                                glBegin(2);
                                glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                                glVertex3fv(&p);
                                for (n2 = 0; n2 < 2; n2++) {
                                    vu0_apply(&mid, mats[n2], &p);
                                    glVertex3fv(&mid);
                                }
                                glVertex3fv(&end);
                                glEnd();
                            }
                        }
                    }
                }
                iosDlPopLayer();
            }
        }
        scrRun();
    }
}

static inline void rotate(void *v, void *q)
{
    register void *r REGPIN("$3") = q;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(v);
        EeReg o1 = EE_REG(r);
        vu0_load(8, EE_ADDR(o0, 0x0));
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(0), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 10);
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(r));
#endif
}

static inline float vlen(void *v)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(v);
        EeReg r2 = {{0}};
        vu0_load(7, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_sqrtq(VF(7).f[3]);
        r2 = vu0_cfc2q();
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
#endif
    return d;
}

static inline int clampZoom(int v)
{
    if (v < 0)
        v = 0;
    return v < 15 ? v : 14;
}

static inline float deadZone(float x, float lim, float dead)
{
    float r;

    if (!(FABS(x) < dead)) {
        float s = lim / (lim - dead);
        float sign = x < 0.0f ? -1.0f : 1.0f;

        r = sign * ((FABS(x) - dead) * s);
    } else {
        r = 0.0f;
    }
    return r;
}

static inline float absf(float x)
{
    if (x < 0.0f)
        x = -x;
    return x;
}

static void debugMoveCamera(V4 *eye, V4 *at, char *obj, float *yaw, float *pitch)
{
    V4 tmp;
    char ctx[0x40] __attribute__((aligned(16)));
    V4 pos;
    V4 v;
    V4 w;
    V4 d;
    V4 scr;
    V4 view;
    int locked = 0;
    float dx = 0.0f;
    float dy;
    float dist = 5.0f;
    float len;
    ObjCharacter *chara;
    ObjLayout *lay;
    ObjLayout *base;
    char *target;

    iosInitKPrintfContext(ctx, 0, 1, 100.0f, 0.0f, 0.5f, 1.0f, 0.5f, 1.0f);
    kprintfContext(ctx, RO_0017C6E0, D_00179AC4 * 5);
    if ((padManagerData.trg & 0x1000) != 0)
        D_00179AC4++;
    if ((padManagerData.trg & 0x4000) != 0)
        D_00179AC4--;
    D_00179AC4 = clampZoom(D_00179AC4);
    if ((padManagerData.trg & 1) == 0)
        dx = (float)padManagerData.ly / 127.5f - 1.0f;
    dy = -((float)padManagerData.lx / 127.5f - 1.0f);
    len = dy * dy + dx * dx;
    if (len < 0.15999997f) {
        dx = 0.0f;
        dy = 0.0f;
    } else {
        float m = vu0_sqrt(len);
        float s = 1.0f / m;
        float nx;
        float ny;

        ny = dy * s;
        nx = dx * s;
        if (m > 1.0f) {
            dy = ny;
            dx = nx;
        } else {
            float ly = FABS(ny);
            float lx = FABS(nx);
            float dedy = ly * 0.4f;
            float dedx = lx * 0.4f;

            dy = deadZone(dy, ly, dedy);
            dx = deadZone(dx, lx, dedx);
        }
    }
    {
        float sy = dy * FABS(dy);
        float sx = dx * FABS(dx);

        dx = sx * 1.5f;
        dy = sy * 1.5f;
    }
    if (F(((ObjLayout *)GetLayoutClass(obj))->switches, 0xC) > 0.0f)
        dist = F(((ObjLayout *)GetLayoutClass(obj))->switches, 0xC);
    {
        char *c = GetCharacterClass(obj);

        lay = GetLayoutClass(obj);
        chara = c;
        target = obj;
    }
    base = lay;
    if (lay->hasParent != 0) {
        char *c = GetCharacterClass(GetGeometryPointerObject(lay->parentPoint));

        if (c != 0)
            locked = ((ObjCharacter *)c)->type == OBJ_BOSS;
    }
    if (lay != 0) {
        vu0_lerp3(&D_00179A60, &D_00179A60, lay->vel, 0.95f);
        if (lay->hasParent != 0) {
            char *o = GetGeometryPointerObject(lay->parentPoint);
            char *c = GetCharacterClass(o);

            if (c != 0 && ((ObjCharacter *)c)->type == OBJ_HORSE) {
                chara = c;
                target = o;
                base = chara;
            }
            if (*(char**)&base->hasParent != 0) {
                V4 *p = &pos;

                GetGeometryPointerPosition(p, base->parentPoint);
                if (chara != 0) {
                    if (chara->rootDyn == MotRootDyn_XZ) {
                        memset(&w, 0, 0x10);
                        w.y = F(chara->skeleton, 0x14);
                        v = w;
                        rotate(&v, base->worldQuat);
                        vu0_add3(p, p, &v);
                    } else {
                        Q(&pos) = Q(lay->worldPos);
                    }
                }
            } else {
                Q(&pos) = Q(base->worldPos);
            }
        } else {
            Q(&pos) = Q(lay->worldPos);
        }
        {
        char *cam;
        float l;
        float x;
        float y;
        float speed;
        int out;
        int moving;

        if (vu0_distSq(&D_00179A70, &pos) > 25.0f) {
            Q(&D_00179AB0) = Q(&pos);
            D_00179AC0 = 1.0f;
            Q(&D_00179A70) = Q(&pos);
        }
        vu0_scale3(&w, &D_00179A60, gcGlobalVar.gameDelta);
        vu0_add3(&v, &D_00179A70, &w);
        vu0_sub3(&d, &v, &pos);
        l = vlen(&d);
        vu0_lerp3(&v, &pos, &v, l > 1.0f ? 0.3f : l * 0.3f);
        Q(&D_00179A70) = Q(&v);
        D_00179A70.w = 1.0f;
        cam = iosgluGetCameraContext();
        vu0_apply(&view, cam + 0x1A0, &pos);
        vu0_apply(&scr, cam + 0xC0, &view);
        x = absf(scr.x / scr.w - 2048.0f);
        y = absf(scr.y / scr.w - 2048.0f);
        x = x * x + y * y;
        x = vu0_sqrt(x);
        vu0_lerp3(&D_00179A80, &D_00179A70, &D_00179A80, D_00179AC0);
        out = 0;
        if (x > 30.0f || view.z > dist * 1.1f || view.z < dist * 0.1f)
            out = 1;
        speed = vu0_lengthSq3(&D_00179A60);
        moving = speed > 0.25f ? 1 : 0;
        iosDlPushLayer(0x17);
        kprintfContext(ctx, RO_0017C6F8, D_00179AC0);
        if (out)
            kprintfContext(ctx, RO_0017C708);
        if (moving)
            kprintfContext(ctx, RO_0017C718, vu0_sqrt(speed));
        iosDlPopLayer();
        if (out || moving) {
            D_00179AC0 += gcGlobalVar.gameDelta;
            if (D_00179AC0 > 1.0f)
                D_00179AC0 = 1.0f;
        } else {
            D_00179AC0 -= gcGlobalVar.gameDelta;
            if (D_00179AC0 < 0.0f)
                D_00179AC0 = 0.0f;
        }
        }
    }
    Q(at) = Q(&D_00179A80);
    {
        if (locked != 0) {
            GAMEUTIL_get_direction_by_yaw_pitch(&v, *yaw, *pitch);
            vu0_scale3(&v, &v, -dist);
            vu0_add3(&D_00179AA0, at, &v);
        }
        GetRayVolumeUncollisionPointForCamera(&w, &D_00179AA0, &pos, &D_00179A90, &gcGlobalVar.collisionGroups[1], target, 0.2f);
        vu0_sub3(&d, at, &w);
        *yaw = iosGetATan2fExact2(d.x, d.z);
        *pitch = iosGetATan2fExact2(d.y, vu0_sqrt(d.x * d.x + d.z * d.z));
        *yaw += dy * gcGlobalVar.realDelta;
        *pitch += dx * gcGlobalVar.realDelta;
        if (FABS(*pitch) >= 1.5550882f)
            *pitch = *pitch < 0.0f ? -1.5550882f : 1.5550882f;
        GAMEUTIL_get_direction_by_yaw_pitch(&d, *yaw, *pitch);
        vu0_normalize3(&d, &d);
        vu0_scale3(&d, &d, -dist);
        vu0_add3(&tmp, at, &d);
    }
    if (chara != 0) {
        /* The hit buffer covers v, w, d, scr and view; the hit position lands in view. */
#ifdef TARGET_PC
        char hit[0x50] __attribute__((aligned(16)));
        if (ClipCollisionDirectCallBack(hit, at, &tmp, (int)chara->finderGroups + chara->type * 4, 0, 0, 0,
                                        debugCameraColJudge, 0))
            Q(&tmp) = Q(hit + 0x40);
#else
        if (ClipCollisionDirectCallBack(&v, at, &tmp, (int)chara->finderGroups + chara->type * 4, 0, 0, 0,
                                        debugCameraColJudge, 0))
            Q(&tmp) = Q(&view);
#endif
        Q(&D_00179A90) = Q(&pos);
        Q(&D_00179AA0) = Q(&tmp);
        vu0_lerp3(&D_00179AB0, &D_00179AB0, &tmp, (float)D_00179AC4 * 0.05f);
        Q(eye) = Q(&D_00179AB0);
    }
}

typedef struct { char pad0[0x150]; signed char disabled; } CharacterClass;
void DebugControl(void *actor, void *target, int input, int ai, float unused, float interval, float weight)
{
    CharacterClass *character = GetCharacterClass(actor);
    if (character != 0 && character->disabled == 0) {
        if (ai != 0)
            CharaCtrlAIControl(actor, target, interval, weight);
        else
            CharaCtrlPlayableControl(actor, target, input, weight);
    }
}

int DebugGlobalMoveWith2ndController(float *out, float *in)
{
    float d[4];
    float s;
    int r;

    r = DebugGetGlobalDiffWith2ndController(d);
    s = gcGlobalVar.realDelta * 30.0f;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(d);
        EeReg o1 = EE_REG(s);
        vu0_load(5, EE_ADDR(o0, 0x0));
        vu0_qmtc2(6, o1);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(s) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(in);
        EeReg o2 = EE_REG(d);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(d) : "memory");
#endif
    return r;
}

void DebugDispItem(signed char *arg0, int arg1, int arg2) {
    iosSetKPrintfColorContext(arg0, 0, 1.0f, 1.0f, 1.0f, 1.0f);
    kprintfContext(arg0, RO_0017C100, arg1);
    iosSetKPrintfColorContext(arg0, 0, 0.25f, 0.75f, 1.0f, 1.0f);
    kprintfContext(arg0, RO_0017C108, arg2);
}

void DebugDispPosition(void *pos, float r)
{
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    DebugDispRadiusIndicator(pos, r, 1);
}

void DebugDispPositionColor(void *pos, float *color, float radius)
{
    glColor4f(color[0], color[1], color[2], color[3]);
    RADIUS_IF(pos, 1, radius);
}

void DebugDispTargetStatusForce(void *a, void *t)
{
    void *c = GetCharacterClass(t);
    c = 0;
}

void DebugPrintf3D_InitContext(int a, int b)
{
    iosInitKPrintfContext3D(a, b, 0, 1, 0.5f, 0.75f, 1.0f, 1.0f);
}

void DebugSetObjectGeometry(void *obj, void *quat, s128 *pos)
{
    ObjLayout *l;
    ObjCharacter *c;
    float scale;

    ForceUnparentLayoutObj(obj);
    CallLayoutObjDebugResetFunc(obj);
    scale = 100.0f;
    ResetCharacterObj(obj);
    l = GetLayoutClass(obj);

    if (l == 0)
        return;
    *(s128 *)((ObjLayout *)l)->worldPos = *pos;
    *(s128 *)((ObjLayout *)l)->x40 = *pos;
    *(s128 *)l->vel = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c->finderPos, c, l->worldQuat, (s128 *)l->worldPos);
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, scale);
        GetClothDynamics(obj, 0.01f, 1, 0, scale);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

int DebugGetMutekiMode(void)
{
    return D_001798D0;
}

void SetObjectGeo(void *obj, void *quat, s128 *pos)
{
    ObjLayout *l = GetLayoutClass(obj);
    ObjCharacter *c;

    if (l == 0)
        return;
    *(s128 *)((ObjLayout *)l)->worldPos = *pos;
    *(s128 *)((ObjLayout *)l)->x40 = *pos;
    *(s128 *)l->vel = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c->finderPos, c, l->worldQuat, (s128 *)l->worldPos);
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, 100.0f);
        GetClothDynamics(obj, 0.01f, 1, 0, 100.0f);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

void SetObjectGeoAndUnparent(void *obj, void *quat, s128 *pos)
{
    ObjLayout *l;
    ObjCharacter *c;
    float scale;

    ForceUnparentLayoutObj(obj);
    l = GetLayoutClass(obj);

    if (l == 0)
        return;
    *(s128 *)((ObjLayout *)l)->worldPos = *pos;
    *(s128 *)((ObjLayout *)l)->x40 = *pos;
    *(s128 *)l->vel = ZeroVector;
    c = GetCharacterClass(obj);
    scale = 100.0f;
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c->finderPos, c, l->worldQuat, (s128 *)l->worldPos);
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, scale);
        GetClothDynamics(obj, 0.01f, 1, 0, scale);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

int DebugIsPlayer(void *actor)
{
    ObjLayout *temp_v0;

    temp_v0 = GetLayoutClass(actor);
    if ((temp_v0 != NULL) && (strcmp(((const char *)temp_v0->name), RO_0017C110) == 0)) {
        return 1;
    }
    return 0;
}

void *DebugFindPlayer(void *group)
{
    void *found = 0;
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        if (GAMEUTIL_is_player_obj(o) == 1) {
            found = o;
            break;
        }
    }
    if (o != 0)
        isysGroupForExit(o, 0);
    return found;
}

void *getForceMemoryAllocSize(void)
{
    return &D_001798B0;
}

void forceMemoryAlloc(void)
{
    if (D_001798B0 != 0) {
        if (D_001798B4 != 0) {
            iosFree(D_001798B4);
            D_001798B4 = 0;
        }
        D_001798B4 = iosMallocAlign(rootPtn, D_001798B0 << 10, 4);
    } else {
        if (D_001798B4 != 0) {
            iosFree(D_001798B4);
            D_001798B4 = 0;
        }
    }
}

void *getStatusMode(void)
{
    return &D_001798B8;
}

void *getDispCollisionPerfFlag(void)
{
    return &D_001798BC;
}

void *getPrintfPerfWarning(void)
{
    return &D_001798C0;
}

typedef struct LayoutObj LayoutObj;

void ResetObject(LayoutObj *obj)
{
    ForceUnparentLayoutObj(obj);
    CallLayoutObjDebugResetFunc(obj);
    ResetCharacterObj(obj);
}

void *is_disp_debug_object_info(void)
{
    return &D_001798C8;
}

void *getCollisionDispMode(void)
{
    return &D_001798CC;
}

void *getGetMutekiMode(void)
{
    return &D_001798D0;
}

void *getPlayerPowerDisp(void)
{
    return &D_001798D4;
}

void *getPlayerPowerMax(void)
{
    return &D_001798D8;
}

void *getGripCalcCancelMode(void)
{
    return &D_001798DC;
}

static int debugWaterColJudge(void *col)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(col) & (0xF800ULL << 20);

    if (attr == (0xC000ULL << 18) || attr == (0xA000ULL << 19))
        return 1;
    return 0;
}

void dispgpinfo(char *name, void *gp, float r, float g, float b)
{
    V4f pos;
    KPrintfContext ctx;
    V4f p;

    GetGeometryPointerPosition(&pos, gp);
    if (PORT_iosInitKPrintfContext3D_5(r, g, b, &ctx, &pos, 0, 1, 1.0f)) {
        kprintfContextCentering(&ctx, RO_0017C108, name);
    }
    glColor4f(r, g, b, 1.0f);
    ggp(&p, gp);
    DebugDispRadiusIndicator(&p, 0.1f, 1);
    DebugDispRadiusIndicator(&p, 0.03f, 1);
}

void *getSnapShotSize(void)
{
    return &D_00179908;
}

void *getSnapShotFormat(void)
{
    return &D_0017990C;
}

void *getSnapShotNum(void)
{
    return &D_00179910;
}

void *getSnapShotRotation(void)
{
    return &D_00179914;
}

void *getSnapShotAspect(void)
{
    return &D_00179918;
}

void *getDebugSnapShotSizeX(void)
{
    return &D_0017991C;
}

void DebugDispMotionTurnRequest(ObjCharacter *obj)
{
    int idx = obj->directionMode;
    int ok = 1;
    short k;

    if (idx < 6) {
        if (idx > 0)
            goto done;
    }
    ok = 0;
done:
    if ((unsigned)(D_001798B8 - 1) < 2 && ok) {
        D_00179930[idx].font.i = (int)obj->worldPos;
        k = obj->type;
        if (k == 2 || k == 4 || k == 3) {
            createScriptObj(debugMessageThread, &D_00179930[obj->directionMode], rootPtn, 0x1000, 0, 1, 0, 0);
        }
    }
}

void *getFreezeBossFlag(void)
{
    return &D_00179A50;
}

void setFreezeBossFlag(void)
{
    int o = 0;
    int *g;

    for (g = isysGroupForFirst(&gcGlobalVar.objGroups[OBJ_BOSS], 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = *g;
        *((char *)GetCharacterClass(o) + 0x2B4) = *(unsigned char *)&D_00179A50;
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

static void debugDispColAttribute(void *obj, void *col, float x, float y, float z)
{
    void *horse = GAMEUTIL_get_riding_horse_object(obj);

    if (horse)
        obj = horse;
    DEBUG_disp_collision_attribute_info_extend(obj, col, x, y, z);
}

void camdebug_for_new_camera(void)
{
    char *g = (char *)&gcGlobalVar;
    *(EE_LONG *)(g + 0xD0) = iosGetTCountExtension();
    debugDispTargetInfo();
    *(EE_LONG *)(g + 0xD8) = iosGetTCountExtension();
}

void camdebug_for_monitortest(void)
{
    void *t = get_cur_camera_target(get_main_cameraman());
    char *pd = (char *)&padManagerData;

    if ((*(int *)(pd + 0xF98) & 2) && (*(int *)(pd + 0xFA0) & 0x40))
        DebugSetHorsePositionWithTargetOfs(t, RO_0017C6B0);
}

void *getDispGpsMarker(void)
{
    return &D_00179A58;
}

void *getGpsGridWidth(void)
{
    return &D_00179A5C;
}

void createDebugSubThreads(void)
{
    gcCreateScriptObj(debugGridThread, 0, rootPtn, 0x2000, 0, 8, RO_0017C6C0);
    gcCreateScriptObj(debugTask, 0, rootPtn, 0x1000, 0, 8, RO_0017C6D0);
    DEBUG_set_update_position_method_pointer(DebugGlobalMoveWith2ndController);
}

static int debugCameraColJudge(void *surface)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG kind = attribute & 0x7C000000ULL;

    if (flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) || flags == (0xC000ULL << 18) ||
        flags == (0xA000ULL << 19) || flags == (0xE000ULL << 18) || kind == 0x04000000 || kind == 0x34000000 ||
        kind == 0x64000000 || kind == 0x6C000000 || kind == 0x24000000 || kind == 0x68000000)
        return 0;
    return 1;
}

void DebugGetCameraWithPursue2(V4u *pos, V4u *tgt, void *obj, int a3, int t0)
{
    if (GetCharacterClass(obj) != 0) {
        EE_LONG t = iosGetTCountExtension();

        debugMoveCamera(pos, tgt, obj, a3, t0);
        if (D_00179AC8++ > 10) {
            D_00179AC8 = 0;
            D_00179ACC = 0.0f;
        }
        D_00179ACC += iosGetSecondFromTCount(iosGetTCountExtension() - t) * 60.0f * 100.0f;
    } else {
        s128 v = *(s128 *)GetLayoutClass(obj)->worldPos;

        tgt->q = v;
        pos->q = v;
        pos->f[2] += 5.0f;
    }
}

static void debugTask(void)
{
    initVuColiDispWork(&gcGlobalVar.collisionGroups[0]);
    for (;;) {
        iosDlPushLayer(0x18);
        doit_debug_utility(gcGlobalVar.realDelta);
        disp_debug_utility();
        updateVuColiDispWork();
        dispVuColiDispWork();
        drawGazeTool(gcGlobalVar.realTime);
        iosDlPopLayer();
        scrRun();
    }
}
