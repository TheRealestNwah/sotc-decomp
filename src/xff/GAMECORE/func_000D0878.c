typedef struct { char pad[0x168]; float time; int pad16C; float dt; } GcGlobal;
typedef struct { char pad[0x20]; float f20; float f24; } Obj2;
extern GcGlobal gcGlobalVar;
extern float D_0017B3A8;
extern char RO_00180BE0[];

extern int MakeStrHashValue(char *);
extern int SpriteMenuGetLayerNoByHash(int, int);
extern float SpriteMenuGetFadeByLayer(int, int);
extern void func_000CFFA0(int, void *, void *, float);
extern void func_000D0490();
extern void func_000D05F8(int, void *, void *);
extern void iosDlPopLayer(void);
extern void iosDlPushLayer(int);
extern void scrRun(void);
extern void screenBlur(int, int, int, int, float, float, int, int, int);

static void func_000D0878(int arg0, void *arg1, Obj2 *arg2, int arg3)
{
    float t;
    float zero = 0.0f;
    float fade;
    int n;

    func_000D0490();
    (*(void (**)(int, int, int, int, float))((char *)arg1 + 0x28))(arg0, 0, 0, 0, gcGlobalVar.dt);
    func_000D05F8(arg0, arg1, arg2);
    iosDlPushLayer(0x1A);
    t = (1.1f - D_0017B3A8) * 10.0f;
    if (t > zero) {
        func_000CFFA0(arg0, arg1, arg2, t);
    }
    iosDlPopLayer();
    D_0017B3A8 += D_0017B3A8 * arg2->f20 * 30.0f * gcGlobalVar.dt;
    arg2->f20 = arg2->f20 * arg2->f24;
    if (D_0017B3A8 > 4.0f) {
        D_0017B3A8 = 4.0f;
    }
    if (arg3 != 0) {
        n = (int)(D_0017B3A8 * 5.0f);
        fade = SpriteMenuGetFadeByLayer(arg0, SpriteMenuGetLayerNoByHash(arg0, MakeStrHashValue(RO_00180BE0)));
        fade = fade * 128.0f;
        screenBlur(0x1C, 0x200, 0x200, (n < 0x11) ? n : 0x10, zero, ((D_0017B3A8 - 1.0f) * 0.15f) + 1.0f, 0, 0, (int)(fade * 64.0f / 128.0f));
    }
    scrRun();
}

extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern int gStatSaveDataGameFlagChk(int);
extern void fadeOut(int, float, int);
extern void setNowLoadingMessageDisplayFlag(int);
extern void SetLayoutDisplayFlag(int);
extern void begin_pause_rise_game_camera(void *, void *);
extern float get_begin_interp_finish_time_camera_pause_rise(void);
extern void SpriteMenuSetDispFlagAll(int, int);
extern void request_end_pause_rise_game_camera(void *, void *);
extern void feedbackBlur2(int, float, float);
extern int SpriteMenuIsFadeCheckAllLayer(int);
extern int is_end_pause_rise_game_camera(void *, void *);

static void func_000D0A78(int arg0, void *arg1, Obj2 *arg2, int *state)
{
    void *cm = get_main_cameraman();
    void *cam = get_game_camera(cm);
    float start;
    float t;

    while (*state != 2) {
        func_000D0878(arg0, arg1, arg2, 1);
    }
    if (gStatSaveDataGameFlagChk(0x1B)) {
        t = 1.0f;
        start = gcGlobalVar.time;
        fadeOut(0, t, 0);
        while (gcGlobalVar.time - start < t) {
            func_000D0878(arg0, arg1, arg2, 1);
        }
        setNowLoadingMessageDisplayFlag(1);
        SetLayoutDisplayFlag(1);
        return;
    }
    arg2->f24 = 1.2f;
    begin_pause_rise_game_camera(cam, cm);
    t = get_begin_interp_finish_time_camera_pause_rise();
    start = gcGlobalVar.time;
    while (gcGlobalVar.time - start < t * 0.5f) {
        func_000D0878(arg0, arg1, arg2, 1);
    }
    SetLayoutDisplayFlag(1);
    SpriteMenuSetDispFlagAll(arg0, 0);
    request_end_pause_rise_game_camera(cam, cm);
    while (SpriteMenuIsFadeCheckAllLayer(arg0) || !is_end_pause_rise_game_camera(cam, cm)) {
        func_000D0878(arg0, arg1, arg2, 1);
        feedbackBlur2(0x50, 1.1f, 0.0f);
    }
}

#ifdef NONMATCHING /* 3 diffs, same word count. The Original builds the constant 1 for ctx.unk0/unk10 in $v1 (ours $v0) and stores unk10 before unk0. */
typedef struct {
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    float unk14;
    float unk18;
    int unk1C;
    float unk20;
    float unk24;
    char pad28[0x50 - 0x28];
    float unk50;
    float unk54;
    float unk58;
    float unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    char pad74[0x80 - 0x74];
} PauseCtx;

typedef struct {
    int a;
    int *b;
    int *mode;
    int c;
} PauseParam;

typedef struct {
    char pad[0x28];
    void (*draw)(int *, int, int, int, float);
} SpriteMenuClass;

extern SpriteMenuClass *GetSpriteMenuClass(void);
extern void fsEffectCreateSetScript(int, int *, int);
extern int FsEffect_PAUSE_BLUR;
extern int texSearchMopByName(char *);
extern char RO_00180C18[];
extern char RO_00180C20[];
extern char RO_00180C58[];
extern int D_0017B3A4;
extern char *D_STR_0017B3B0[];
extern void SpriteMenuSetDispFlag(int *, int, int);
extern int SpriteMenuGetLayerStatus(int *, int);
extern void SpriteMenuSetDispFlagByHash(int *, int, int);
extern void SpriteMenuSetLayerPriorityAllLayer(int *, int);

static inline void setFlags(int *menu)
{
    unsigned int i;
    for (i = 0; i < 16; i++) {
        if ((int)i < D_0017B3A4) {
            SpriteMenuSetDispFlagByHash(menu, MakeStrHashValue(D_STR_0017B3B0[i]), 0);
        } else {
            SpriteMenuSetDispFlagByHash(menu, MakeStrHashValue(D_STR_0017B3B0[i]), 1);
        }
    }
}

void func_000D0CC0(int *menu, PauseParam *prm)
{
    SpriteMenuClass *cls;
    PauseCtx ctx;

    cls = GetSpriteMenuClass();
    fsEffectCreateSetScript(*menu, menu, FsEffect_PAUSE_BLUR);
    ctx.unk10 = 1;
    ctx.unk18 = 2.25f;
    ctx.unk0 = 1;
    ctx.unk4 = 0;
    ctx.unkC = 0;
    ctx.unk1C = 0;
    ctx.unk14 = 1.0f;
    ctx.unk60 = texSearchMopByName(RO_00180C18);
    ctx.unk64 = texSearchMopByName(RO_00180C20);
    ctx.unk70 = texSearchMopByName(RO_00180C58);
    ctx.unk20 = ctx.unk50 = ctx.unk54 = 0.0f;
    D_0017B3A8 = 1.0f;
    ctx.unk5C = gcGlobalVar.time;
    SpriteMenuSetDispFlag(menu, 0, 1);
    while (SpriteMenuGetLayerStatus(menu, 0) != 3) {
        setFlags(menu);
        func_000D0490(menu, cls, &ctx);
        cls->draw(menu, 0, 0, 0, gcGlobalVar.dt);
        func_000D05F8((int)menu, cls, &ctx);
        scrRun();
    }
    SetLayoutDisplayFlag(0);
    while (*prm->b != 0) {
        setFlags(menu);
        func_000D0878((int)menu, cls, (Obj2 *)&ctx, 0);
    }
    ctx.unk20 = 0.001f;
    ctx.unk24 = 1.003f;
    __asm__ __volatile__("" ::: "memory");
    if (*prm->mode == 0) {
        SetLayoutDisplayFlag(1);
        SpriteMenuSetDispFlagAll((int)menu, 0);
        while (SpriteMenuIsFadeCheckAllLayer((int)menu) != 0) {
            func_000D0878((int)menu, cls, (Obj2 *)&ctx, 0);
        }
    } else {
        SpriteMenuSetLayerPriorityAllLayer(menu, 2);
        func_000D0A78((int)menu, cls, (Obj2 *)&ctx, prm->mode);
    }
}
#endif
