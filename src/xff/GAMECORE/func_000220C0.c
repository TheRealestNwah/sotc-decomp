typedef struct {
    int kind;
    int pad4[2];
    int near;
    int extra;
} Group;

typedef struct {
    int pad0[4];
    Group *group;
    int x14;
} Chip;

typedef struct {
    int active;
    int busy;
    Chip *chips;
    char padC[0x40 - 0xC];
    float width;
    float depth;
    int columns;
    int rows;
    float originX;
    float originZ;
} StageMap;

typedef struct {
    char pad0[0x40];
    long updateTime;
    long sleepTime;
    char pad50[0x340 - 0x50];
    float cameraPos[4];
} GlobalView;

extern GlobalView gcGlobalVar;
extern StageMap D_0017A340;
extern int D_0017A31C;
extern int D_0017A320;
extern int D_0017A324;
extern int D_0017A328;
extern int D_0017A32C;
extern float D_0017A3B0;
extern int D_0017A3B4;
extern float B_0018860C;
extern void ResetCamFinalizer(void);
extern int CheckCamFinalizerReady(void);
extern void isysSleepSubThread(void);
extern long iosGetTCountExtension(void);
extern void getStageChipID(float *, int *, int *);
extern void func_00020850(int, int, int, int);
extern void func_00020DF8(int, int, int, int);
extern void func_00021020(int, int, int, int);
extern void func_000218E0(int, int, int, int);
extern void func_00021FC0(void);

static inline int getChipNo(int x, int y)
{
    if (x < 0 || x >= D_0017A340.columns || y < 0 || y >= D_0017A340.rows)
        return -1;
    return y * D_0017A340.columns + x;
}

static inline Group *getGroup(int x, int y)
{
    return D_0017A340.chips[getChipNo(x, y)].group;
}

static inline int getKind(int x, int y)
{
    Group *g = D_0017A340.chips[getChipNo(x, y)].group;

    return g != 0 ? g->kind : 0;
}

static inline void normalizePos(float *pos, float *x, float *z)
{
    *x = (-pos[0] - D_0017A340.originX) / D_0017A340.width;
    *z = (-pos[2] - D_0017A340.originZ) / D_0017A340.depth;
}

static inline void getChipPos(float *pos, int *cx, int *cz)
{
    float x;
    float z;

    normalizePos(pos, &x, &z);
    *cx = x;
    *cz = z;
}

/* Sets how many chips around the camera to keep loaded, and the fog step that goes with it. */
static inline void setRange(int near, int extra)
{
    if (D_0017A31C != near || D_0017A320 != extra) {
        float range;

        D_0017A31C = near;
        D_0017A320 = extra;
        range = (D_0017A340.width * 0.5f + D_0017A340.width * (float)(near + extra - 1) - D_0017A3B0) / 15.0f;
        D_0017A3B4 = 15;
        B_0018860C = range;
    }
}

/* 1 when the position in the chip has just come within 0.42 of either edge. */
#define CROSSED(now, before) (((now) < 0.42f && (before) >= 0.42f) || ((now) > 0.58f && (before) <= 0.58f))

/* Loads and unloads the stage's chips around the camera. */
/* The empty asm keeps the last compared distance live up to the call, as the Original's branches need. */
static inline void loadNear(int idX, int idZ, int cx, int cz, float dist)
{
    __asm__("" : "+r"(idZ) : "f"(dist));
    func_00021020(idX, idZ, cx, cz);
}

static void func_000220C0(void)
{
    float lastX = -1.0f;
    float lastZ = -1.0f;
    Group *lastGroup = 0;
    int idX;
    int idZ;

    ResetCamFinalizer();
    while (!CheckCamFinalizerReady())
        isysSleepSubThread();
    while (D_0017A340.chips != 0) {
        float x;
        float z;
        int cx;
        int cz;

        gcGlobalVar.sleepTime = iosGetTCountExtension();
        isysSleepSubThread();
        gcGlobalVar.updateTime = iosGetTCountExtension();
        if (D_0017A340.active == 0)
            continue;
        getStageChipID(gcGlobalVar.cameraPos, &idX, &idZ);
        getChipPos(gcGlobalVar.cameraPos, &cx, &cz);
        if (getChipNo(cx, cz) >= 0) {
            Group *group = getGroup(cx, cz);
            float nowX;
            float nowZ;
            float oldX;
            float oldZ;
            int kind;

            normalizePos(gcGlobalVar.cameraPos, &x, &z);
            oldX = lastX - (float)(int)x;
            nowX = x - (float)(int)x;
            oldZ = lastZ - (float)(int)z;
            nowZ = z - (float)(int)z;
            kind = getKind(cx, cz);
            switch (kind) {
            case 5:
                setRange(D_0017A324, D_0017A328);
                break;
            case 1:
            case 2:
            case 3:
            case 4:
                setRange(group->near, group->extra);
                break;
            case 0:
                setRange(D_0017A324, D_0017A328);
                break;
            }
            switch (kind) {
            case 5:
                if (D_0017A340.busy == 0) {
                    if (D_0017A32C || group != lastGroup || CROSSED(nowZ, oldZ) || CROSSED(nowX, oldX)) {
                        func_00020DF8(idX, idZ, cx, cz);
                        if (D_0017A32C) {
                            func_000218E0(idX, idZ, cx, cz);
                            D_0017A32C = 0;
                        }
                        if (D_0017A340.busy == 0)
                            loadNear(idX, idZ, cx, cz, nowX);
                    } else {
                        if (D_0017A340.busy == 0)
                            loadNear(idX, idZ, cx, cz, nowX);
                    }
                }
                break;
            case 3:
                if (D_0017A340.busy == 0) {
                    func_00021020(idX, idZ, cx, cz);
                    if (D_0017A340.busy == 0) {
                        if (D_0017A32C || group != lastGroup || CROSSED(nowX, oldX) || CROSSED(nowZ, oldZ)) {
                            func_00020850(idX, idZ, cx, cz);
                            if (D_0017A32C) {
                                func_000218E0(idX, idZ, cx, cz);
                                D_0017A32C = 0;
                            }
                        }
                    }
                }
                break;
            default:
                if (D_0017A340.busy == 0) {
                    if (D_0017A32C || group != lastGroup || CROSSED(nowX, oldX) || CROSSED(nowZ, oldZ)) {
                        func_00020850(idX, idZ, cx, cz);
                        if (D_0017A32C) {
                            func_000218E0(idX, idZ, cx, cz);
                            D_0017A32C = 0;
                        }
                    }
                    if (D_0017A340.busy == 0)
                        func_00021020(idX, idZ, cx, cz);
                }
                break;
            }
            lastX = x;
            lastZ = z;
            lastGroup = group;
        }
        func_00021FC0();
    }
}
