/* The GAMECORE stage boundary Source group (st_stageboundary .. CreateStageBoundaryManager). */

#include "camera_class.h"
#include "object_class.h"
#include "gamecore/stageboundary.h"

extern int D_0017A890;
extern BoundaryCB D_0017A898[2];
extern StageContext D_0017A8A0;
extern StageContext D_0017A8E0;
extern StageContext RO_0017CE40;
extern char RO_0017CE80[];
extern char rootPtn[];
extern void *get_main_cameraman(void);
extern void *get_cur_camera_target(void *);
extern CameraContext *iosgluGetCameraContext(void);
extern int GetStageContextByPos(StageContext *, void *);
extern ObjLayout *GetLayoutClass(void *);
extern void scrRun(void);
extern SheetSegHeader *GetWorldLayoutSheetSegHeader(void);
extern void *memset(void *, int, unsigned int);
extern void SetInitFogColClassFromStageData(FogInit *data);
extern void SeemlessInitFogTargetParamWorldLayout(void *src);
extern void setLightParam(WorldLayout *);
extern void *gcCreateScriptObj(void *, int, void *, int, int, int, char *);

void st_stageboundary(void)
{
    StageContext ctx;
    StageContext old;
    void *target;
    unsigned int i;

    while (1) {
        if (D_0017A890 == 0) {
            target = get_cur_camera_target(get_main_cameraman());
            if (GetStageContextByPos(&ctx, &iosgluGetCameraContext()->pos) != -1 && ctx.id != D_0017A8A0.id) {
                old = D_0017A8A0;
                D_0017A8A0 = ctx;
                if (D_0017A8A0.id != -1) {
                    for (i = 0; i < 2; i++) {
                        if (D_0017A898[i] != 0)
                            D_0017A898[i](&D_0017A8A0, &old);
                    }
                }
            }
            if (target != 0) {
                if (GetStageContextByPos(&ctx, (void *)GetLayoutClass(target)->worldPos) != -1 &&
                    ctx.id != D_0017A8E0.id) {
                    old = D_0017A8E0;
                    D_0017A8E0 = ctx;
                }
            }
        }
        scrRun();
    }
}

static int func_0002D948(StageContext *context)
{
    FogInit copy;
    FogInit fog;
    SheetSegHeader *hdr = GetWorldLayoutSheetSegHeader();
    WorldLayout *layout;

    if (hdr != 0) {
        layout = &hdr->layouts[context->id];
        memset(&fog, 0, sizeof(fog));
        fog.near = layout->fogNear;
        fog.far = layout->fogFar;
        fog.density = layout->fogDensity;
        fog.min = layout->fogMin;
        fog.max = 1.0f;
        fog.r = layout->fogR;
        fog.g = layout->fogG;
        fog.b = layout->fogB;
        fog.a = layout->fogA;
        copy = fog;
        SetInitFogColClassFromStageData(&copy);
        SeemlessInitFogTargetParamWorldLayout(layout);
    }
    return 0;
}

static int func_0002DA60(StageContext *context)
{
    SheetSegHeader *h = GetWorldLayoutSheetSegHeader();

    if (h != 0)
        setLightParam(&h->layouts[context->id]);
    return 0;
}

void PauseStageBoundaryManager(int pause)
{
    D_0017A890 = pause;
    if (pause == 0) {
        D_0017A8A0 = RO_0017CE40;
        D_0017A8E0 = RO_0017CE40;
    }
}

void *CreateStageBoundaryManager(int arg)
{
    return gcCreateScriptObj(st_stageboundary, 0, rootPtn, 0x2000, 0, arg, RO_0017CE80);
}
