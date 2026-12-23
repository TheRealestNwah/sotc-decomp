/* Keep the caption functions in their own translation unit. The camera code
 * calls DisplayCaptionTableChild by name and uses -fno-strict-aliasing. */
#include "port.h"
#include "camera_class.h"
#include "gc_global.h"
#include "gamecore/demo_camera.h"

extern s128 ZeroPoint;
extern CamFinBase D_00179FB0;
extern int D_00179FA0;
extern int D_00179FE0;
extern CameraContext *iosgluGetCameraContext(void);
extern char InitialGeometryPointer[];
extern int GetMotionResourceFrames(void *);
extern int end_camera_lws_animation(int);
extern void fsEffectManagerSetDemoParam(void *);
extern int boot_camera_lws_animation(void *, void *, int, int, int, float);
extern void *isysGetThisSubThread(void);
extern unsigned int *SetDemoMotionOrientInfo(void *, int, void *);
extern unsigned int *GetDemoOrientNext(void *);
extern void setVIntrBaseTime(void *);
extern float getVIntrDiffTime(void *);
extern void addVIntrTime(void *, float);
extern int IsForwardTime__DemoMan(int, float);
extern void ForwardTime__DemoMan(int, float);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern void SetLwoDemoOrientManagerObjCutFinishFlag(void *, int);
extern unsigned char RO_0017CA08[];
extern void isysInitGroup(void *);
extern void setScriptObjArgument(void *, void *);
extern void isysRequestDeleteObj(void *);
extern unsigned char D_00179FE4[];
extern void isysDeleteGroupAllObj(void *);

static void demoCameraDelete(void *, int *);

extern int get_main_cameraman(void);
extern int get_game_camera(int);
extern void reset_game_camera_standby_flag(void *);

/* Returns whether the camera finalizer is ready. */
int CheckCamFinalizerReady(void)
{
    return D_00179FA0;
}

/* Marks the camera finalizer ready. */
void SetCamFinalizerReady(int arg0)
{
    D_00179FA0 = arg0;
}

/* Resets the camera finalizer and the game camera standby state. */
void ResetCamFinalizer(void)
{
    reset_game_camera_standby_flag((void *)get_game_camera(get_main_cameraman()));
}

/* Sets the camera finalizer's pause state. */
void PauseCamFinalizer(int arg0)
{
    D_00179FE0 = arg0;
}

/* Copies the two camera geometry quadwords into the global work. */
void SetCamFinalizerGeometry(s128 *a, s128 *b)
{
    s128 *dst = (s128 *)(gcGlobalVar.cameraPos);
    dst[0] = *a;
    dst[2] = *b;
}

void st_camfinalizer(void)
{
    char *a;
    char *b;

    *(CamFinBase *)gcGlobalVar.cameraPos = D_00179FB0;
    *(s128 *)gcGlobalVar.viewPos = ZeroPoint;
    D_00179FA0 = 0;
    while (1) {
        *(s128 *)gcGlobalVar.lastCameraPos = *(s128 *)gcGlobalVar.cameraPos;
        if (D_00179FE0 == 0) {
            a = iosgluGetCameraContext();
            b = iosgluGetCameraContext();
            *(s128 *)gcGlobalVar.cameraPos = *(s128 *)(a + 0x140);
            *(s128 *)gcGlobalVar.cameraDir = *(s128 *)(b + 0x150);
        }
        *(s128 *)gcGlobalVar.viewPos = iosgluGetCameraContext()->pos;
        scrRun();
    }
}

static int startDemoCameraCut(int *anim, DemoCameraRes *res, char *obj, void *caption)
{
    float *pos = (float *)(obj + 0x10);
    char *lws = dldResolve(&res->lws);
    int frames = GetMotionResourceFrames(lws + 4);
    int i;
    DemoCallback *cb;

    ((Vec3U *)(lws + 0xBC))->f[0] = pos[0];
    ((Vec3U *)(lws + 0xBC))->f[1] = pos[1];
    ((Vec3U *)(lws + 0xBC))->f[2] = pos[2];
    if (*anim >= 0) {
        end_camera_lws_animation(*anim);
        *anim = -1;
    }
    if (dldResolve(&res->caption) != 0)
        DisplayCaptionTableChild((int)&res->caption, (int)caption, 2);
    fsEffectManagerSetDemoParam(dldResolve(&res->effect));
    *anim = boot_camera_lws_animation(lws, InitialGeometryPointer, 0, 0, 0, 0.0f);
    cb = res->callbacks;
    for (i = 1; i != -1; i--, cb++) {
        if (cb->func != 0)
            cb->func(cb->arg);
    }
    return frames;
}

/* Demo-camera script thread started by PlayDemoCameraOrient: resolves the first orient
 * resource, starts its LWS animation through startDemoCameraCut and then, every frame, advances
 * the camera time from the VInt clock (scaled by the object's speed), fast-forwards the
 * demo manager on request, fires each cut's finish callback once, and at a cut's end moves
 * to the next orient, flags the group's characters (9) and orient managers (29) as cut
 * finished and starts the next animation. When the orients run out it ends the animation
 * and keeps feeding the effect manager forever. */
/* ee-gcc truncates this literal to the original double 0x403D6D83D625AAE6. */
#define DEMO_FRAME_RATE 29.427792915531336

static inline void fireCut(DemoCutCallback *cb, float arg, int flag)
{
    void (*f)(float) = cb->func;
    if (cb->done == 0 && f != 0) {
        f(arg);
        cb->done = flag;
    }
}

static void demoCameraThread(DemoCamObj *self)
{
    DemoCamObj *obj;
    OrientInfo info;
    struct { int a, b, c, d; } vt;
    void *thread;
    int *anim;
    int *animp;
    unsigned int *h;
    unsigned int *h0;
    DemoCameraRes *res;
    DemoCameraRes *r;
    DemoCameraRes *first;
    float rate;
    float cur;
    float t;
    float frames;
    float end;
    float start;
    float zero;
    int forwarded;
    void **it;
    unsigned char *o;
    DemoCutCallback *cb;
    float arg;
    int on;

    thread = isysGetThisSubThread();
    cur = 0.0f;
    h0 = SetDemoMotionOrientInfo(&info, self->f24, &self->dir);
    setVIntrBaseTime(&vt);
    if (h0 == 0)
        return;
    first = (DemoCameraRes *)dldResolve(h0);
    first->cut.done = 0;
    obj = self;
    frames = startDemoCameraCut(&obj->anim, first, (char *)obj, thread);
    obj->cut = 0;
    start = zero = 0.0f;
    end = frames + start;
    animp = &obj->anim;
    for (;;) {
        if (gcGlobalVar.pause != 0)
            addVIntrTime(&vt, cur * (1.0 / (obj->speed * DEMO_FRAME_RATE)));
        forwarded = 0;
        t = getVIntrDiffTime(&vt) * (obj->speed * DEMO_FRAME_RATE);
        cur = end * 0.033333335f;
        if (obj->forward != 0 && IsForwardTime__DemoMan(obj->demo, cur)) {
            forwarded = 1;
            ForwardTime__DemoMan(obj->demo, cur);
            obj->forward = 0;
        }
        r = (DemoCameraRes *)dldResolve(info.handle);
        res = r;
        cb = &res->cut;
        on = 1;
        rate = 30.0f;
        /* Keep the callback argument load in the first range test's delay slot. */
        ASM_BARRIER("" : "+f"(rate));
        arg = cb->arg;
        if (t - start < zero || frames - arg * rate < t - start)
            fireCut(cb, arg, on);
        if (end <= t || forwarded) {
            cb = &r->cut;
            fireCut(cb, cb->arg, 1);
            h = GetDemoOrientNext(&info);
            if (h == 0) {
                {
                    int *ap = &obj->anim;
                    end_camera_lws_animation(*ap);
                    *ap = -1;
                }
                obj->finished = 1;
                for (;;) {
                    fsEffectManagerSetDemoParam(dldResolve(&r->effect));
                    scrRun();
                }
            }
            o = 0;
            for (it = isysGroupForFirst(obj, 0); it != 0; it = isysGroupForNext(it, 0)) {
                o = *it;
                switch (o[8]) {
                case 9:
                    SetCharacterObjDemoCutFinishFlag(o, 1);
                    break;
                case 29:
                    SetLwoDemoOrientManagerObjCutFinishFlag(o, 1);
                    break;
                }
            }
            if (o != 0)
                isysGroupForExit(o, 0);
            start = end;
            if (forwarded) {
                addVIntrTime(&vt, end * (1.0 / (obj->speed * DEMO_FRAME_RATE)));
                t = end;
            }
            res = (DemoCameraRes *)dldResolve(h);
            res->cut.done = 0;
            frames = startDemoCameraCut(animp, res, (char *)obj, thread);
            obj->cut++;
            end += frames;
        }
        fsEffectManagerSetDemoParam(dldResolve(&res->effect));
        cur = t;
        obj->time = cur;
        scrRun();
    }
}

DemoCamObj *PlayDemoCameraOrient(int a, int b, s128 *dir, void *parent, int e, float f)
{
    int *obj = _gcCreateChildScriptObj(demoCameraThread, 0, &rootPtn, 0x1800, 0x50, 1, RO_0017CA08, (int)parent);
    DemoCamObj *w = iosMallocAlign((void *)*obj, sizeof(DemoCamObj), 0x10);

    w->obj = obj;
    w->dir = *dir;
    w->f20 = a;
    w->f24 = b;
    isysInitGroup(w);
    SetScriptObjDeleteCallBackFunc(obj, demoCameraDelete, w);
    setScriptObjArgument(obj, w);
    w->anim = -1;
    w->demo = e;
    w->cut = -1;
    w->speed = f;
    w->forward = 0;
    w->finished = 0;
    w->time = 0;
    return w;
}

void FinishDemoCameraOrient(DemoCamObj *d)
{
    void *last = 0;
    void **e;
    for (e = isysGroupForFirst(d, 0); e != 0; e = isysGroupForNext(e, 0))
        last = *e;
    if (last != 0)
        isysGroupForExit(last, 0);
    isysRequestDeleteObj(d->obj);
}

void SkipCutDemoCameraOrient(DemoCamObj *obj)
{
    obj->forward = 1;
}

int CheckDemoCameraOrientFinished(DemoCamObj *obj)
{
    return obj->finished;
}

void *getDemoEnableFlag(void)
{
    return D_00179FE4;
}

static void demoCameraDelete(void *unused, int *w)
{
    int anim;
    int *p;

    w[13] = 0;
    anim = w[11];
    p = &w[11];
    if (anim >= 0) {
        end_camera_lws_animation(w[11]);
        *p = -1;
    }
    isysDeleteGroupAllObj(w);
}
