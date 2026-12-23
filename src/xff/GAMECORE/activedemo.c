#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The GAMECORE active demo Source group (updateVuColiDispWork .. activeDemoStart). */

#include "object_class.h"
#include "gamecore/activedemo.h"
#ifdef TARGET_PC
extern char *GetLayoutClass(void *);
#endif

typedef union { int __attribute__((mode(TI))) q; float f[4]; } Vec4;
extern void *get_cur_camera_target(void *);
extern void glColor4f(float, float, float, float);
extern void DebugDispRadiusIndicator(void *, float, int);
extern void GetCollisionDB(void *, int *, int, void *, void *, float);
#ifdef TARGET_PC
#define GetCollisionDB(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, float, int, int, int))GetCollisionDB)(a0, a1, a5, a2, a3, a4)
#endif

extern VuColiDisp B_00183B30;
extern char rootPtn[];
extern void InitCollisionFinder(void *, void *, int);
extern DemoInfo activedemoInfo;
extern int B_00183B50;
extern int AdpcmSeq_F8_HORSE_DOWN;
extern StageEnt *gcGetStageData(int);
extern int GetStageAreaNumber(void);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void stagemanager_unloadstagecore(int);
extern int bgmStandby(int, int, int, int);
extern void bgmStop(int, int, float);
extern void active_demo_end(void);
extern void scrRun(void);
extern void *memset(void *, int, unsigned int);
extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void PauseCamFinalizer(int);
extern void setDefaultFsEffect(void);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void end_stream_lws_movie_playing_game_camera(void *);
extern void *createScriptObj(void *, void *, Ptn *, int, int, int, int, int);
extern int ScrIntrDef_START_ACTIVE_DEMO;
extern void bgmPlay(int, float);
extern void scriptIntrSignal(int);

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4f;
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern char *ptclDisplayListGet(int);
extern void ptclDisplayListPut(int);
extern void dispVuCollisionDB(ColiEntry *, char *);
extern void iosUnitMatrix(float *);
extern void transMicroCode(int);
extern void ptclmanBegin(void);
extern void ptclmanBuildMatPacket(int, float, float);
extern void ptclmanBuildEnvPacket(void *, float, int, void *, int, int);
#ifdef TARGET_PC
#define ptclmanBuildEnvPacket(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, int, int, int, int))ptclmanBuildEnvPacket)(a0, a2, a3, a4, a5)
#endif
extern void ptclmanBuildVtxPacket(char *, int);
extern void ptclmanEnd(void);

void updateVuColiDispWork(void)
{
    void *cameraman = get_main_cameraman();
    Vec4 pos;

    if (B_00183B30.c == 0)
        return;
    if (get_cur_camera_target(cameraman) != 0)
        pos.q = ((Vec4 *)((ObjLayout *)GetLayoutClass(get_cur_camera_target(cameraman)))->worldPos)->q;
    else
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(&pos);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&pos) : "memory");
#endif
    glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
    DebugDispRadiusIndicator(&pos, 10.0f, 5);
    GetCollisionDB(&B_00183B30.finder, (int *)B_00183B30.a + B_00183B30.b, 0, &pos, &pos, 10.0f);
}

/* Draws the collision entries found by the VU collision display finder. */
void dispVuColiDispWork(void)
{
    CollisionFinder *f;
    int n;
    int cnt;
    int i;
    char *dl;
    char *p;

    if (B_00183B30.c == 0)
        return;
    iosDlPushLayer(0x17);
    cnt = 0;
    f = &B_00183B30.finder;
    n = f->num;
    if (f->max < n)
        n = f->max;
    for (i = 0; i < n; i++) {
        if (B_00183B30.finder.list[i].entry != 0)
            cnt++;
    }
    if (cnt > 0) {
        dl = ptclDisplayListGet(cnt);
        if (dl != 0) {
            p = dl;
            for (i = 0; i < n; i++) {
                if (B_00183B30.finder.list[i].entry != 0) {
                    dispVuCollisionDB(&B_00183B30.finder.list[i], p);
                    p += 0x30;
                }
            }
            {
            float v[4] __attribute__((aligned(16)));
            memset(v, 0, 0x10);
            v[3] = 1.0f;
            {
            Vec4f col = {1.0f, 0.6f, 1.2f, 0.5f};
            float mat[4][4] __attribute__((aligned(16)));
            iosUnitMatrix(mat[0]);
            ptclDisplayListPut(cnt);
            transMicroCode(7);
            ptclmanBegin();
            ptclmanBuildMatPacket(2, 1.0f, 1.0f);
            ptclmanBuildEnvPacket(&col, 1.0f, 8, mat, 0, 0);
            ptclmanBuildVtxPacket(dl, cnt);
            ptclmanEnd();
            }
            }
        }
    }
    iosDlPopLayer();
}


void initVuColiDispWork(int a)
{
    B_00183B30.a = a;
    B_00183B30.b = 2;
    B_00183B30.c = 0;
    InitCollisionFinder(&B_00183B30.finder, rootPtn, 0x400);
}

static void activeDemoLoadThread(void)
{
    DemoInfo *d = &activedemoInfo;

    while (1) {
        if (!d->loaded) {
            int idx = (StageEnt *)d->arg - gcGetStageData(0);
            stagemanager_loadstagecore(&(*(int *)&rootPtn), idx, GetStageAreaNumber(), 0);
            while ((B_00183B50 = bgmStandby(AdpcmSeq_F8_HORSE_DOWN, 0, 0, 0)) == 0)
                scrRun();
            d->loaded = 1;
        } else if (d->end) {
            int idx = (StageEnt *)d->arg - gcGetStageData(0);
            d->loaded = 0;
            bgmStop(B_00183B50, 0, 3.0f);
            active_demo_end();
            stagemanager_unloadstagecore(idx);
            break;
        } else {
            scrRun();
        }
    }
    memset(d, 0, 0x10);
}

void activedemoflowDemoEnd(void)
{
    (*(int *)&activedemoInfo) |= 2;
}

int getActivedemoStage(void)
{
    return (*(int *)((char *)(((unsigned char *)&activedemoInfo)) + 8));
}

int chkActiveDemoStart(void)
{
    return (*(int *)&activedemoInfo) & 1;
}

void st_activedemoflow(void)
{
    scrInit(isysGetThisSubThread());
    gameModeSet(1);
    PauseCamFinalizer(1);
    while (!(*(DemoInfo_st_activedemoflow *)&activedemoInfo).ready)
        scrRun();
    (*(DemoInfo_st_activedemoflow *)&activedemoInfo).active = 1;
    while (!(*(DemoInfo_st_activedemoflow *)&activedemoInfo).end)
        scrRun();
    ((void (*)(int))activeDemoCancel)((*(DemoInfo_st_activedemoflow *)&activedemoInfo).arg);
    setDefaultFsEffect();
    end_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    PauseCamFinalizer(0);
    gameModeCls(1);
}

void activeDemoAbort(void)
{
    if (activedemoInfo.obj != 0)
        ((void (*)(int))activeDemoCancel)((int)activedemoInfo.arg);
}

void activeDemoStandby(void *a)
{
    if (activedemoInfo.obj == 0) {
        activedemoInfo.arg = a;
        activedemoInfo.obj = createScriptObj(activeDemoLoadThread, 0, (Ptn *)&rootPtn, 0x1000, 0, 1, 0, 0);
    }
}

void activeDemoCancel(int id)
{
    int *d = ((int *)&activedemoInfo);

    if (d[3] != 0 && d[2] == id) {
        d[0] |= 4;
    }
}

void activeDemoStart(int arg)
{
    bgmPlay(B_00183B50, 100.0f);
    if (activedemoInfo.obj == 0) {
        activedemoInfo.arg = (char *)arg;
        activedemoInfo.obj = (void *)createScriptObj(activeDemoLoadThread, 0, &(*(int *)&rootPtn), 0x1000, 0, 1, 0, 0);
    }
    scriptIntrSignal(ScrIntrDef_START_ACTIVE_DEMO);
}
