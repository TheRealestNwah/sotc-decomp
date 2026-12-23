#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "boss_status.h"
#include "vu0.h"
#include "gamecore/pause_map.h"

#ifdef TARGET_PC
#define PORT_spriteDrawSprite_1(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, float, float, float, float, float, float, int, int))spriteDrawSprite)(a0, a2, a1, a3, a4, a5, a6, a7, a8, a9)
#else
#define PORT_spriteDrawSprite_1 \
    ((void (*)(void *, float, int, float, float, float, float, float, int, int))spriteDrawSprite)
#endif
#ifdef TARGET_PC
#define PORT_spriteDrawSprite_2(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, float, float, float, float, float, float, int, int))spriteDrawSprite)(a0, a1, a4, a5, a6, a7, a8, a9, a2, a3)
#else
#define PORT_spriteDrawSprite_2 \
    ((void (*)(void *, int, int, int, float, float, float, float, float, float))spriteDrawSprite)
#endif
#ifdef TARGET_PC
#define PORT_spriteDrawSprite_3(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9) \
    ((void (*)(int, int, float, float, float, float, float, float, int, int))spriteDrawSprite)(a0, a3, a1, a2, a4, a5, a6, a7, a8, a9)
#else
#define PORT_spriteDrawSprite_3 \
    ((void (*)(void *, float, float, int, float, float, float, float, int, int))spriteDrawSprite)
#endif
#ifdef TARGET_PC
#define PORT_texAnimationOne_4(a0, a1, a2) ((float (*)(int, float, float))texAnimationOne)(a0, a1, a2)
#else
#define PORT_texAnimationOne_4 ((void (*)(int, float, float))texAnimationOne)
#endif
#ifdef TARGET_PC
#define PORT_pauseMapDrawBossIcons_5(a0, a1, a2, a3) ((void (*)(int, float))pauseMapDrawBossIcons)(a0, a3)
#else
#define PORT_pauseMapDrawBossIcons_5 ((void (*)(int, void *, void *, float))pauseMapDrawBossIcons)
#endif

typedef struct {
    char pad[0x168];
    float time;
    int pad16C;
    float frameTime;
} GcGlobal;

/* The map-log ring buffer state. */
typedef struct {
    int count;
    int next;
    int last;
} Ring;

typedef struct { short x, y, z; unsigned short flags; } Rec;

typedef union { s128 q; float f[4]; int w[4]; } V4;

typedef struct {
    char pad0[0x18]; float scale; char pad1C[0x28 - 0x1C];
    float px, py, pz; char pad34[0x40 - 0x34];
    float sx, sy, ox, oy, ox2, oy2; int layer; float anim;
} Menu;

/* Draws a marker sprite for each tree in every world layout area whose
 * fruits have not all been taken, mapped onto the menu map. */

typedef int q128 __attribute__((mode(TI)));

typedef union { q128 q; struct { float x, y, z, w; } v; } Vec4q;

typedef struct { unsigned short id; short x; short pad4; short z; char pad8[4]; short ox; short oz; } Item;

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    EE_LONG lo;
    EE_LONG hi;
} Pair;

typedef struct { float x, y, z, w; } V4h __attribute__((aligned(8)));

/* Draws the two direction-arrow sprites (ptn at +0x6C and +0x68) rotated to
 * the player's facing. 3.14159251f spells 0x40490FDA under gcc 2.96. */

typedef struct { float x, y, z, w; } Vec4s;

typedef struct {
    char pad0[4];
    char *groups;
} IconSet;

typedef struct { float f[18]; unsigned EE_LONG pad:49; unsigned EE_LONG a:2; unsigned EE_LONG b:2; unsigned EE_LONG rest:11; } Spr;

/* The init block writes f18, state, button10, button, f14 in that order so
 * the stores schedule like the Original. */
typedef struct {
    int state;
    int pad4;
    int sel;
    int done;
    int button10;
    float f14;
    float f18;
    int button;
    char pad20[0x50 - 0x20];
    float f50;
    float f54;
    char pad58[0x5C - 0x58];
    float f5C;
    int tex[6];
} PauseWork;

typedef void (*DrawFn)(void *, int, int, int, float);

typedef struct { char pad[0x20]; float f20; float f24; } Obj2;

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

typedef struct { int a, b, mode, c; } SpriteParam;

extern GcGlobal gcGlobalVar;
extern Ring D_0017B370;
extern int D_0017B37C;
extern Rec B_0019CF50[];
extern const char RO_00180BB0[];
extern const V4 RO_00180BC0;
extern float D_0017B390;
extern int DldSysUndefSymbol;
extern char rootPtn[];
extern int SH_SavePointDEFAULT[];
extern int SH_BossStatusDEFAULT[];
extern float D_0017B380[4];
extern const char RO_00180BE0[];
extern const char RO_00180BE8[];
extern Spr B_0019FC50;
extern Spr B_0019FCA0;
extern unsigned char padManagerData[];
extern int B_0019FCF0;
extern int FsEffect_PAUSE_BLUR;
extern int ScriptAnimationObjDef_PAUSE_CLOUD_END;
extern int ScrIntrDef_GAME_CANCEL;
extern int ScrIntrDef_MENU_CONTINUE;
extern char ZeroPoint[];
extern char IdentityQuaternion[];
extern const char RO_00180C18[];
extern const char RO_00180C20[];
extern const char RO_00180C30[];
extern const char RO_00180C40[];
extern const char RO_00180C58[];
extern const char RO_00180C68[];
extern float D_0017B398;
extern float D_0017B39C;
extern int D_0017B3A0;
extern int D_0017B3A4;
extern float D_0017B3A8;
extern char *D_STR_0017B3B0[];
extern unsigned char D_0017B384[];
extern unsigned char D_0017B388[];
extern unsigned char D_0017B38C[];
extern void *D_0017B394;
extern const char RO_00180BD0[];
extern int ScriptSpriteMenuObjDef_SPRITE_MAP_SMOKE_REND_LAYOUT;
extern char D_0017B3F0[];
extern int D_0017B3F8;
extern int D_0017B3F4;
extern int D_0017B3FC;
extern const char RO_00180BF0[];
extern int texSearchMopByName(const char *);
extern void iosDlPushLayer(int);
extern EE_LONG iosDlPopLayer(void);
extern void texTransRequest(int, int, int);
extern void gsRegBegin(void);
extern void gsReg(int, int);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void gsRegEnd(void);
extern void glDisable(int);
extern void glEnable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4fv(float *);
extern void glTexCoord2f(float, float);
extern void glVertex2f(float, float);
extern void *memset(void *, int, unsigned int);
extern float texAnimationOne(int, float, float);
extern float getAreaSize(void);
extern char *getWorldLayoutHead(void);
extern int stagemanager_getNbWorldLayoutDatas(void);
extern void stagemanager_getCenterFromAreaId(Vec4 *, int);
extern int nico_checkTreeAllFruitsAlreadyTaken(unsigned short);
extern void *spriteCreateObject(char *, int);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetScale(void *, float, float);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
extern void spriteDeleteObject(void *);
extern void YattsukeGetSeamlessAreaCenter(Vec4 *, int);
extern int _gameFlagChk(int);
extern void getPosOnMap(void *, float *, float *);
extern void *getSeamlessStageEnv(void);
extern ObjCharacter *GetCharacterClass(int);
extern void GetCharacterClassControlFrontDirection(Vec4 *, void *);
extern float iosGetATan2fExact(float, float);
extern void SpriteMenuSetSpriteObjectParam(void *, void *);
extern int bossStatBootChk(void);
extern BossStatus *bossStatGetActiveBoss(void);
extern void spriteSetTextureCoordinateST(void *, float, float, float, float);
extern int getGameClearCnt(void);
extern int _omakeSelectFlagChk(int);
extern void getSmallAnimalSaveTypePos(void *, void *);
extern int MakeStrHashValue(const char *);
extern char *SpriteMenuGetLayerByHash(void *, int);
extern void *SpriteMenuGetPartsParamByHashStr(void *, const char *, const char *);
extern char *SpriteMenuGetPartsDefByHashStr(void *, const char *, const char *);
extern int SpriteMenuGetProgressiveOffset(char *);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void *SCRGetFirstObj(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int SpriteMenuGetPadEvent(PS2_VOID());
extern void PauseMenuStart(int *, int *);
extern int SpriteMenuIsFadeCheckSelectLayer(void *);
extern void SpriteMenuSetDispFlagAll(void *, int);
extern int GetNumOmakeItem(void);
extern void *gcCreateScriptObj(void *, int *, void *, int, int, int, const char *);
extern int getCurWeapon(void *);
extern int chkPossessWeapon(int);
extern void SCRPlayerGetWeapon(int);
extern SpriteMenuClass *GetSpriteMenuClass(PS2_VOID());
extern void fsEffectCreateSetScript(int, void *, int);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void begin_pause_rise_game_camera(void *, void *);
extern float get_begin_interp_finish_time_camera_pause_rise(void);
extern void feedbackBlur2(int, float, float);
extern void scrRun(void);
extern void SpriteMenuSetDispFlag(void *, int, int);
extern void SetLayoutDisplayFlag(int);
extern void *_SCRSetupLWSIgnorePauseSetStackSize(int, int, void *, void *, void *, int);
extern void _SCRStartLWSIgnorePause(void *, int, int, int);
extern void request_end_pause_rise_game_camera(void *, void *);
#ifdef TARGET_PC
#define request_end_pause_rise_game_camera(a, b) ((int (*)())request_end_pause_rise_game_camera)(a, b, 0, 0)
#endif
extern int is_end_pause_rise_game_camera(void *, void *);
extern void scriptIntrSignal(int);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern float SpriteMenuGetFadeByLayer(void *, int);
extern void screenBlur(int, int, int, int, float, float, int, int, int);
#ifdef TARGET_PC
#define screenBlur(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, int, int, int, int, float, float))screenBlur)(a0, a1, a2, a3, a6, a7, a8, a4, a5)
#endif
extern int gStatSaveDataGameFlagChk(int);
extern void fadeOut(int, float, int);
#ifdef TARGET_PC
#define fadeOut(a0, a1, a2) ((void (*)(int, int, float))fadeOut)(a0, a2, a1)
#endif
extern void setNowLoadingMessageDisplayFlag(int);
#ifdef TARGET_PC
#define setNowLoadingMessageDisplayFlag(a, ...) ((int (*)())setNowLoadingMessageDisplayFlag)(a, 0, 0, 0)
#endif
extern int SpriteMenuIsFadeCheckAllLayer(int);
extern int SpriteMenuGetLayerStatus(int *, int);
extern void SpriteMenuSetDispFlagByHash(int *, int, int);
extern void SpriteMenuSetLayerPriorityAllLayer(int *, int);
extern void gStatLoadPlayerAccessories();
extern void *isysGetThisSubThread(void);
extern void ScrSpriteParamSetup(SpriteParam *, void *);
extern void PauseSeamlessStageManager(int);
extern void ScrSpriteParamEnd(SpriteParam *, int);
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int, int);

static void draw_map_log(Menu *menu, int flag, float r, float g, float b, float a);
static void add_map_log_point(float *pos, int arg1);
static void pauseMapSetArea(char *menu);
static void draw_small_animal_marker(float *v, char *obj);
static void pauseMapDrawSavePoints(char *map);
static void draw_player_marker(char *menu);
static void pauseMapUpdateBossIcons(IconSet *icons, char *cam);
static void pauseMapDrawBossNumbers(char *map);
static void draw_map_contents(void *unused, void *arg, char *menu);
static void pauseMapInit(void *menu, int unused, char *w);
static void update_map_scroll(void *menu, int unused, char *w);
static int pauseMapStep(void *menu, void *unused, PauseWork *w);
static void run_pause_map(int *menu);
static void pauseMapDrawBossIcons(void *menu, float alpha);
static void pauseMapUpdateSprites(void *menu);
static void pauseMapDrawParts(int menu);
static void pauseMapDraw(int arg0, void *arg1, Obj2 *arg2, int arg3);
static void pauseMapFadeIn(int arg0, void *arg1, Obj2 *arg2, int *state);
static void pauseMapThread(int *menu, PauseParam *prm);
static void map_log_thread(void);

#define W(type, o) (*(type *)(menu + (o)))
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))
#define WK(type, o) (*(type *)(w + (o)))
#define L(type, o) (*(type *)(layer + (o)))
#define G(type, o) (*(type *)((char *)&gcGlobalVar + (o)))
/* spriteDrawSprite with its first float moved before the int argument: EABI passes it in $f12 either way, and this
   argument order loads layer +0x1C ahead of +0x24 like the Original. */
#define spriteDrawSpriteXFirst PORT_spriteDrawSprite_1
#define U(p, o) (*(unsigned int *)((p) + (o)))
/* spriteDrawSprite with its ints before its floats: EABI passes them the same, and the order
 * sets the argument registers up like the Original. */
#define spriteDrawSpriteIntsFirst PORT_spriteDrawSprite_2
#define spriteDrawSpriteXYFirst PORT_spriteDrawSprite_3

static inline void itof(V4 *out, V4 *in)
{
    if (in->w[0] & 0x8000)
        in->w[0] |= 0xFFFF0000;
    if (in->w[1] & 0x8000)
        in->w[1] |= 0xFFFF0000;
    if (in->w[2] & 0x8000)
        in->w[2] |= 0xFFFF0000;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(in);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_itof(&VF(6), VU0_X | VU0_Z, VF(5), 12);
        vu0_itof(&VF(6), VU0_Y, VF(5), 4);
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
        "vitof12.xz vf6, vf5
"
        "vitof4.y vf6, vf5
"
        "sqc2 vf6, 0x0(%0)
"
        : : "r"(out), "r"(in) : "memory");
#endif
}

static inline unsigned short brk(Rec *r)
{
    return r->flags & 1;
}

static inline char *resolve2(unsigned int *h, unsigned int v)
{
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline char *resolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline void drawTreeIcon(char *menu, int ptn, int pri, float x, float y, float sc)
{
    void *spr = spriteCreateObject(rootPtn, ptn);
    spriteSetColor(spr, 0x80, 0x80, 0x80, 0x80);
    spriteSetScale(spr, sc, sc);
    spriteSetBlendMode(spr, 1, 0, 1);
    spriteSetPosition(spr, x, y);
    spriteSetRotation(spr, 0.0f);
    spriteDrawSprite(spr, 0xFFFFFF, W(float, 0x48) + W(float, 0x50), W(float, 0x4C) + W(float, 0x54), 1.0f, 1.0f, 0.0f, W(float, 0x14), pri, -1);
    spriteDeleteObject(spr);
}

static inline void drawMarker(int data, float x, float z, float scale, char *obj, int tex)
{
    if (data != 0) {
        void *sprite = spriteCreateObject(rootPtn, data);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, scale, scale);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetPosition(sprite, x, z);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0xFFFFFF, F(obj, 0x48) + F(obj, 0x50), F(obj, 0x4C) + F(obj, 0x54), 1.0f, 1.0f,
                         0.0f, F(obj, 0x14), tex, -1);
        spriteDeleteObject(sprite);
    }
}

static inline void drawArrow(char *menu, int ptn, int pri, float x, float y, float ang)
{
    void *spr = spriteCreateObject(rootPtn, ptn);
    spriteSetColor(spr, 0x80, 0x80, 0x80, 0x80);
    spriteSetScale(spr, 1.0f, 1.0f);
    spriteSetBlendMode(spr, 1, 0, 1);
    spriteSetPosition(spr, x, y);
    spriteSetRotation(spr, ang);
    spriteDrawSprite(spr, 0xFFFFFF, W(float, 0x48) + W(float, 0x50), W(float, 0x4C) + W(float, 0x54), 1.0f, 1.0f, 0.0f, W(float, 0x14), pri, -1);
    spriteDeleteObject(spr);
}

static inline void drawCell(int data, float x, float z, float scale, float col, float row, char *map, int tex,
                            float size)
{
    if (data != 0) {
        void *sprite = spriteCreateObject(rootPtn, data);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, scale * size, scale * size);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetTextureCoordinateST(sprite, col * size + 0.01f, row * size + 0.01f, 0.23f, 0.23f);
        spriteSetPosition(sprite, x, z);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0xFFFFFF, F(map, 0x48) + F(map, 0x50), F(map, 0x4C) + F(map, 0x54), 1.0f, 1.0f,
                         0.0f, F(map, 0x14), tex, -1);
        spriteDeleteObject(sprite);
    }
}

static inline void drawParts(void *menu, char *layer, Spr *spr, const char *name)
{
    char *def = SpriteMenuGetPartsDefByHashStr(menu, RO_00180BE0, name);
    spriteDrawSprite(spr, L(int, 0x24), L(float, 0x1C), L(float, 0x20) + SpriteMenuGetProgressiveOffset(layer), L(float, 0x28), L(float, 0x2C), L(float, 0x30), L(float, 0xC), (L(unsigned int, 8) >> 14) & 0xF, *(int *)(def + 0x70));
}

static inline void drawParts2(void *menu, char *layer, Spr *spr, const char *name)
{
    char *def = SpriteMenuGetPartsDefByHashStr(menu, RO_00180BE0, name);
    float x = L(float, 0x1C);
    float y = L(float, 0x20) + SpriteMenuGetProgressiveOffset(layer);
    spriteDrawSprite(spr, L(int, 0x24), x, y, L(float, 0x28), L(float, 0x2C), L(float, 0x30), L(float, 0xC), (L(unsigned int, 8) >> 14) & 0xF, *(int *)(def + 0x70));
}

static inline void drawAll(void *menu)
{
    char *layer = SpriteMenuGetLayerByHash(menu, MakeStrHashValue(RO_00180BE0));
    drawParts(menu, layer, &B_0019FCA0, RO_00180BE8);
    drawParts2(menu, layer, &B_0019FC50, RO_00180BE0);
}

static inline void drawIcon(int tex, float x, float y, float fade, int layer, int prio)
{
    if (tex != 0) {
        void *sprite = spriteCreateObject(rootPtn, tex);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, D_0017B3A8, D_0017B3A8);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetPosition(sprite, x, y);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSpriteXYFirst(sprite, 0.0f, 0.0f, 0xFFFFFF, 1.0f, 1.0f, 0.0f, fade, layer, prio);
        spriteDeleteObject(sprite);
    }
}

static inline void drawIconCell(float size, int tex, float col, float row, float x, float y, float fade, int layer,
                                int prio)
{
    if (tex != 0) {
        void *sprite = spriteCreateObject(rootPtn, tex);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, D_0017B3A8 * size, D_0017B3A8 * size);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetTextureCoordinateST(sprite, col * size, row * size, 0.25f, 0.25f);
        spriteSetPosition(sprite, x, y);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSpriteXYFirst(sprite, 0.0f, 0.0f, 0xFFFFFF, 1.0f, 1.0f, 0.0f, fade, layer, prio);
        spriteDeleteObject(sprite);
    }
}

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

static void draw_map_log(Menu *menu, int flag, float r, float g, float b, float a)
{
    float col[4];
    V4 iv;
    V4 fv;
    V4 c2;
    int tex;
    int i, n;
    float u, t, px, pz, x, y, d, e, x0, y0, x2, y2;

    i = D_0017B370.next;
    tex = texSearchMopByName(RO_00180BB0);
    u = gcGlobalVar.time * 0.2f;
    if (D_0017B370.next == D_0017B370.count)
        return;
    u = u - (float)(int)u;
    iosDlPushLayer(menu->layer + 1);
    texTransRequest(tex, 0, 0);
    gsRegBegin();
    gsReg(8, 0);
    gsRegEnd();
    glDisable(9);
    glDisable(1);
    if (flag != 0 && a == 1.0f)
        glEnable(7);
    else
        glDisable(7);
    glEnable(0);
    glEnable(3);
    glBegin(2);
    col[0] = r;
    col[1] = g;
    col[2] = b;
    col[3] = a;
    n = 0;
    { register int bb REGPIN("$5") = 6; register int aa REGPIN("$4") = 5; glBlendFunc(aa, bb); }
    pz = 0.0f;
    glColor4fv(col);
    if (D_0017B37C == 0) {
        x0 = menu->scale * (menu->px * menu->sx * 0.1f);
        y0 = menu->scale * (-menu->pz * menu->sy * 0.1f + menu->py * -0.067f);
        glTexCoord2f(pz, u);
        glVertex2f(x0 + menu->ox + menu->ox2, y0 + menu->oy + menu->oy2);
    }
    i--;
    pz = -menu->pz;
    if (i < 0)
        i = 0x59F;
    px = menu->px;
    while (i != D_0017B370.count) {
        memset(&fv, 0, 0x10);
        fv.w[0] = B_0019CF50[i].x;
        fv.w[1] = B_0019CF50[i].y;
        fv.w[2] = B_0019CF50[i].z;
        iv = fv;
        e = col[3] - (D_0017B37C != 0 ? 0.00069444446f : 0.01f);
        col[3] = e;
        if (e < 0.0f)
            col[3] = 0.0f;
        glColor4fv(col);
        itof(&fv, &iv);
        x = menu->scale * (fv.f[0] * menu->sx * 0.1f);
        y = menu->scale * (fv.f[2] * menu->sy * 0.1f + fv.f[1] * -0.067f);
        d = px - fv.f[0];
        if (d < 0.0f)
            d = -d;
        e = pz - fv.f[2];
        u += (e < 0.0f) ? d - e : d + e;
        px = fv.f[0];
        pz = fv.f[2];
        glTexCoord2f(0.0f, u);
        glVertex2f(x + menu->ox + menu->ox2, y + menu->oy + menu->oy2);
        if (brk(&B_0019CF50[i])) {
            glEnd();
            glBegin(2);
        }
        i--;
        if (i < 0)
            i = 0x59F;
        if (!(++n < (D_0017B37C != 0 ? 0x5A1 : 0x65)))
            break;
        if (col[3] <= 0.0f)
            break;
    }
    glEnd();
    glDisable(7);
    glEnable(1);
    if (D_0017B37C != 0) {
        i = D_0017B370.next;
        i--;
        if (i < 0)
            i = 0x59F;
        glEnable(3);
        glBegin(7);
        memset(&fv, 0, 0x10);
        fv.w[0] = B_0019CF50[i].x;
        fv.w[1] = B_0019CF50[i].y;
        fv.w[2] = B_0019CF50[i].z;
        iv = fv;
        { const V4 *rp = &RO_00180BC0; c2 = *rp; }
        itof(&fv, &iv);
        x2 = menu->scale * (fv.f[0] * menu->sx * 0.1f);
        y2 = menu->scale * (fv.f[2] * menu->sy * 0.1f + fv.f[1] * -0.067f);
        glColor4fv(c2.f);
        glVertex2f(x2 + menu->ox + menu->ox2 - 2.0f, y2 + menu->oy + menu->oy2 - 2.0f);
        glVertex2f(x2 + menu->ox + menu->ox2 + 2.0f, y2 + menu->oy + menu->oy2 + 2.0f);
        glEnd();
    }
    iosDlPopLayer();
    PORT_texAnimationOne_4(tex, menu->anim, gcGlobalVar.frameTime);
}

static void add_map_log_point(float *pos, int arg1)
{
    struct {
        V4 out;
        V4 in;
    } L __attribute__((aligned(16)));
    int flag = arg1 & 0xFFFF;
    float cur = *(float *)((char *)&gcGlobalVar + 0x178);
    float inv = 1.0f / getAreaSize();
    int idx;

    if (D_0017B390 == 0.0f)
        D_0017B390 = cur;
    if (flag == 0 && cur - D_0017B390 < 5.0f)
        return;
    L.in.f[0] = -pos[0] * inv;
    L.in.f[1] = pos[1];
    L.in.f[2] = pos[2] * inv;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(&L.out);
        EeReg o1 = EE_REG(&L.in);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_ftoi(&VF(6), VU0_X | VU0_Z, VF(5), 12);
        vu0_ftoi(&VF(6), VU0_Y, VF(5), 4);
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "vftoi12.xz vf6, vf5
"
                         "vftoi4.y vf6, vf5
"
                         "sqc2 vf6, 0x0(%0)
"
                         : : "r"(&L.out), "r"(&L.in) : "memory");
#endif
    L.out.w[0] = (unsigned short)L.out.w[0];
    L.out.w[1] = (unsigned short)L.out.w[1];
    L.out.w[2] = (unsigned short)L.out.w[2];
    if (B_0019CF50[D_0017B370.last].x == L.out.w[0] && B_0019CF50[D_0017B370.last].y == L.out.w[1]
        && B_0019CF50[D_0017B370.last].z == L.out.w[2] && flag == 0)
        return;
    idx = D_0017B370.next;
    { Rec *p = &B_0019CF50[idx];
    p->x = L.out.w[0];
    B_0019CF50[idx].y = L.out.w[1];
    B_0019CF50[idx].z = L.out.w[2];
    D_0017B370.last = idx;
    D_0017B370.next = idx + 1;
    p->flags = (p->flags & 0xFFFE) | (flag & 1); }
    if (D_0017B370.next >= 0x5A0)
        D_0017B370.next = 0;
    if (D_0017B370.next == D_0017B370.count)
        D_0017B370.count++;
    D_0017B390 = cur;
}

static void pauseMapSetArea(char *menu)
{
    char *lay;
    unsigned int n;
    int area;
    unsigned int *h;
    unsigned int v;
    char *t;
    int off;
    Vec4q c, p, m;
    Item *it;
    int cnt, ptn, i;
    float sc, x, z;
    int pri;
    void *spr;

    lay = getWorldLayoutHead();
    if (lay == 0)
        return;
    n = stagemanager_getNbWorldLayoutDatas();
    for (area = 0; n-- != 0; area++, lay += 0x9C) {
        h = (unsigned int *)(lay + 0x1C);
        v = *h;
        it = (Item *)resolve2(h, v);
        if (it == 0)
            continue;
        off = v & 0x3FFFF;
        t = off != 0 ? *(char **)((char *)h - off) : 0;
        cnt = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(int *)(t + 0xC) : 0;
        ptn = *(int *)(resolve((unsigned int *)((char *)it + 8)) + 0xC);
        stagemanager_getCenterFromAreaId(&c, area);
        i = cnt;
        for (; i-- != 0; it++) {
            if (nico_checkTreeAllFruitsAlreadyTaken(it->id) != 0)
                continue;
            p.q = c.q;
            p.v.x = -(p.v.x - it->x - it->ox);
            p.v.y = 0.0f;
            p.v.z = -(p.v.z - it->z - it->oz);
            sc = W(float, 0x18);
            pri = W(int, 0x58) - 0x18;
            m.q = p.q;
            m.v.x = m.v.x / 600.0f * W(float, 0x40) * 0.1f * sc;
            m.v.y = m.v.y * -0.067f;
            m.v.z = -(m.v.z / 600.0f * W(float, 0x40) * 0.1f + m.v.y) * sc * 0.85714281f;
            p.q = m.q;
            x = p.v.x;
            z = p.v.z;
            if (ptn != 0)
                drawTreeIcon(menu, ptn, pri, x, z, sc);
        }
    }
}

static void draw_small_animal_marker(float *v, char *obj)
{
    Vec4 pos;
    Vec4 p;
    float scale;
    float x;
    float height;
    float z;
    int tex;
    int data;

    p.f[0] = -v[0];
    p.f[1] = v[1];
    p.f[2] = -v[2];
    p.f[3] = 1.0f;
    *(Pair *)&pos = *(Pair *)&p;
    p.q = pos.q;
    z = p.f[2] / 600.0f;
    x = p.f[0] / 600.0f;
    height = p.f[1] * -0.067f;
    scale = F(obj, 0x18);
    tex = I(obj, 0x58) - 0x18;
    data = I(obj, 0x74);
    p.f[1] = height;
    p.f[0] = ((x * F(obj, 0x40)) * 0.1f) * scale;
    p.f[2] = (-((z * F(obj, 0x40)) * 0.1f + height) * scale) * 0.85714284f;
    pos.q = p.q;
    drawMarker(data, pos.f[0], pos.f[2], scale, obj, tex);
}

static void pauseMapDrawSavePoints(char *map)
{
    int *sh = DldSysUndefSymbol != SH_SavePointDEFAULT ? SH_SavePointDEFAULT : 0;
    char *list = (char *)sh[4];
    int count = sh[3];
    char *p;
    int i;

    if (count > 0) {
        p = list;
        i = count;
        do {
            if (p[3] != 0 && _gameFlagChk(*(int *)(p + 4)) != 0) {
                Vec4 area __attribute__((aligned(16)));
                Vec4 pos __attribute__((aligned(16)));
                float mx;
                float my;
                float scale;
                float x;
                float y;
                int tex;
                int image;
                float zero = 0.0f;

                {
                    V4h t;
                    t.x = -*(float *)(p + 8);
                    t.y = *(float *)(p + 0xC);
                    t.z = -*(float *)(p + 0x10);
                    t.w = 1.0f;
                    *(V4h *)&pos = t;
                }
                YattsukeGetSeamlessAreaCenter(&area, p[0]);
                vu0_add3(&pos, &pos, &area);
                getPosOnMap(&pos, &mx, &my);
                scale = *(float *)(map + 0x18);
                tex = *(int *)(map + 0x58) - 0x18;
                image = *(int *)(map + 0x64);
                x = mx * *(float *)(map + 0x40) * 0.1f * scale;
                y = ((-my * *(float *)(map + 0x44) * 0.1f) + (pos.f[1] * -0.067f)) * scale;
                if (image != 0) {
                    void *s = spriteCreateObject(rootPtn, image);
                    spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
                    spriteSetScale(s, scale, scale);
                    spriteSetBlendMode(s, 1, 0, 1);
                    spriteSetPosition(s, x, y);
                    spriteSetRotation(s, zero);
                    spriteDrawSprite(s, 0xFFFFFF, *(float *)(map + 0x48) + *(float *)(map + 0x50), *(float *)(map + 0x4C) + *(float *)(map + 0x54), 1.0f, 1.0f, 0.0f, *(float *)(map + 0x14), tex, -1);
                    spriteDeleteObject(s);
                }
            }
            p += 0x44;
        } while (--i);
    }
}

static void draw_player_marker(char *menu)
{
    char *env;
    char *cls;
    Vec4s dir;
    float ang, x, y;
    int pri;
    int k;

    env = getSeamlessStageEnv();
    if (env == 0)
        return;
    if (W(int, 0x58) == -1)
        return;
    if (*(int *)(env + 0x24) == 0)
        return;
    cls = GetCharacterClass(*(int *)(env + 0x24));
    if (cls == 0)
        return;
    GetCharacterClassControlFrontDirection(&dir, cls);
    ang = iosGetATan2fExact(-dir.x, dir.z) + 3.14159251f;
    x = W(float, 0x34) * W(float, 0x18);
    y = (W(float, 0x3C) + W(float, 0x38) * -0.067f) * W(float, 0x18);
    pri = W(int, 0x58) - 0x18;
    if (W(int, 0x6C) != 0)
        drawArrow(menu, W(int, 0x6C), pri, x, y, ang);
    pri = (k = W(int, 0x58) - 0x18);
    if (W(int, 0x68) != 0)
        drawArrow(menu, W(int, 0x68), pri, x, y, ang);
}

static void pauseMapUpdateBossIcons(IconSet *icons, char *cam)
{
    int *sh = DldSysUndefSymbol != (int)SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *bosses = (BossStatus *)sh[4];
    BossStatus *active = bossStatGetActiveBoss();
    int count = sh[3];
    int booting = 0;
    int i;
    int show[({ if (active != 0) booting = bossStatBootChk() > 0; count; })];

    {

    for (i = 0; i < count; i++) {
        int v = 0;
        if (booting == 0 || active != &bosses[i])
            v = _gameFlagChk(bosses[i].flag) != 0;
        show[i] = v;
    }
    for (i = 0; i < count; i++) {
        if (show[i] != 0) {
            char *group = icons->groups + bosses[i].number * 0x44;
            int k;
            char sprite[0x50] __attribute__((aligned(16)));

            for (k = 0; k < (int)((*(unsigned int *)(group + 8) >> 4) & 0x3FF); k++) {
                char *entry = (char *)(k * 0x1C + (int)*(char **)(group + 4));
                char *e0 = *(char **)entry;
                float s;
                int y;

                SpriteMenuSetSpriteObjectParam(sprite, entry);
                y = *(int *)(cam + 0x58) - 0x18;
                s = *(float *)(cam + 0x18);
                spriteDrawSpriteIntsFirst(sprite, *(int *)(group + 0x24), y,
                                 *(int *)(e0 + 0x70),
                                 *(float *)(cam + 0x50) / s - *(float *)(cam + 0x34),
                                 *(float *)(cam + 0x54) / s - (*(float *)(cam + 0x3C) + *(float *)(cam + 0x38) * -0.067f),
                                 s, s, *(float *)(group + 0x30), *(float *)(cam + 0x14));
            }
        }
    }
}
}

static void pauseMapDrawBossNumbers(char *map)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    int count = sh[3];
    BossStatus *list = (BossStatus *)sh[4];
    int i;

    for (i = 0; i < count; i++) {
        BossStatus *boss = &list[i];

        if (_gameFlagChk(boss->flag) == 0) {
            Vec4 pos;
            Vec4 p;
            float size = 0.25f;
            float scale;
            float x;
            float height;
            float z;
            float col;
            float row;
            int cell;
            int tex;
            int data;

            memset(&p, 0, 0x10);
            p.f[0] = boss->mapPos[0];
            p.f[1] = boss->mapPos[1];
            p.f[2] = boss->mapPos[2];
            *(Pair *)&pos = *(Pair *)&p;
            cell = boss->number - 1;
            row = cell / 4;
            col = cell % 4;
            p.q = pos.q;
            data = I(map, 0x70);
            scale = F(map, 0x18);
            tex = I(map, 0x58) - 0x18;
            z = p.f[2] / 600.0f;
            x = p.f[0] / 600.0f;
            height = p.f[1] * -0.067f;
            p.f[1] = height;
            p.f[0] = ((x * F(map, 0x40)) * 0.1f) * scale;
            p.f[2] = (-((z * F(map, 0x40)) * 0.1f + height) * scale) * 0.85714284f;
            pos.q = p.q;
            drawCell(data, pos.f[0], pos.f[2], scale, col, row, map, tex, size);
        }
    }
}

static void draw_map_contents(void *unused, void *arg, char *menu)
{
    pauseMapUpdateBossIcons(arg, menu);
    pauseMapDrawSavePoints(menu);
    pauseMapDrawBossNumbers(menu);
    if (getGameClearCnt() > 0) {
        if (_omakeSelectFlagChk(0x1A))
            pauseMapSetArea(menu);
        if (_omakeSelectFlagChk(0x1B))
            getSmallAnimalSaveTypePos(draw_small_animal_marker, menu);
    }
    draw_map_log(menu, 1, D_0017B380[0] / 255.0f, D_0017B380[1] / 255.0f, D_0017B380[2] / 255.0f,
                  W(float, 0x14) * D_0017B380[3] * 0.0078125f);
    if (D_0017B37C == 0)
        draw_player_marker(menu);
    texAnimationOne(W(int, 0x64), W(float, 0x5C), gcGlobalVar.frameTime);
    texAnimationOne(W(int, 0x6C), W(float, 0x5C), gcGlobalVar.frameTime);
    W(float, 0x5C) = texAnimationOne(W(int, 0x68), W(float, 0x5C), gcGlobalVar.frameTime);
}

static void pauseMapInit(void *menu, int unused, char *w)
{
    char *layer;
    float s, sx, sy;

    layer = SpriteMenuGetLayerByHash(menu, MakeStrHashValue(RO_00180BE0));
    SpriteMenuSetSpriteObjectParam(&B_0019FC50, SpriteMenuGetPartsParamByHashStr(menu, RO_00180BE0, RO_00180BE0));
    SpriteMenuSetSpriteObjectParam(&B_0019FCA0, SpriteMenuGetPartsParamByHashStr(menu, RO_00180BE0, RO_00180BE8));
    WK(float, 0x40) = getDrawScreenWidth();
    {
        /* Keep the screen height in f6 while the map offset uses f5. */
        register float height REGPIN("$f6") = getDrawScreenHeight() - 12;
        ASM_BARRIER("" : "+f"(height));
        WK(float, 0x44) = height;
    }
    {
        /* The pin keeps the factor in the Original's register; the offset next to it takes $f5. */
        register float scale REGPIN("$f7");

        WK(float, 0x14) = L(float, 0xC);
        WK(int, 0x58) = 0x19;
        scale = 0.1f;
        WK(float, 0x34) = WK(float, 0x28) * WK(float, 0x40) * scale;
        WK(float, 0x38) = WK(float, 0x2C);
        WK(float, 0x3C) = -WK(float, 0x30) * WK(float, 0x44) * scale;
    }
    s = WK(float, 0x18);
    WK(float, 0x48) = -WK(float, 0x34) * s;
    WK(float, 0x4C) = -(WK(float, 0x3C) + WK(float, 0x38) * -0.067f) * s;
    sx = (s - 1.0f) * 250.0f;
    if (sx - WK(float, 0x48) + 4.0f < WK(float, 0x50))
        WK(float, 0x50) = sx - WK(float, 0x48) + 4.0f;
    if (WK(float, 0x50) < -WK(float, 0x48) - sx - 4.0f)
        WK(float, 0x50) = -WK(float, 0x48) - sx - 4.0f;
    sy = (s - 1.0f) * 216.0f;
    if (sy - WK(float, 0x4C) + 4.0f < WK(float, 0x54))
        WK(float, 0x54) = sy - WK(float, 0x4C) + 4.0f;
    if (WK(float, 0x54) < -WK(float, 0x4C) - sy - 4.0f)
        WK(float, 0x54) = -WK(float, 0x4C) - sy - 4.0f;
    B_0019FC50.f[16] = s;
    B_0019FC50.f[17] = WK(float, 0x18) * 0.85714281f;
    B_0019FC50.f[12] = WK(float, 0x48) + WK(float, 0x50);
    B_0019FC50.f[13] = WK(float, 0x4C) + WK(float, 0x54);
    B_0019FCA0.a = 0;
    B_0019FCA0.b = 0;
    spriteSetTextureCoordinateST(&B_0019FCA0, 0.0f, 0.0f, 16.0f, 16.0f);
    B_0019FCA0.f[16] = WK(float, 0x18) * 16.0f;
    B_0019FCA0.f[17] = WK(float, 0x18) * 16.0f * 0.85714281f;
    B_0019FCA0.f[12] = WK(float, 0x48) + WK(float, 0x50);
    B_0019FCA0.f[13] = WK(float, 0x4C) + WK(float, 0x54);
    drawAll(menu);
}

static void update_map_scroll(void *menu, int unused, char *w)
{
    char *base = (char *)&gcGlobalVar + 0x2B0;
    ObjLayout *cls;
    int obj;
    float s;
    float zoom, sx, sy, d;

    obj = (int)SCRGetFirstObj(base);
    s = WK(float, 0x18);
    if (obj == 0)
        return;
    cls = GetLayoutClass((void *)obj);
    if (cls == 0)
        return;
    getPosOnMap((void *)cls->worldPos, &WK(float, 0x28), &WK(float, 0x30));
    WK(float, 0x2C) = *(float *)((char *)cls->worldPos + 4);
    if (WK(int, 0x1C) == 3) {
        if (s > 1.3f)
            s += (1.3f - s) * *(float *)(base - 0x140) * 30.0f * 0.3f;
        if (s <= 1.3009999f) {
            s = 1.3f;
            WK(int, 0x1C) = 0;
        }
    } else if (WK(int, 0x1C) == 2) {
        if (s > 1.3f)
            s += (1.3f - s) * *(float *)(base - 0x140) * 30.0f * 0.6f;
        if (s <= 1.3009999f) {
            s = 1.3f;
            WK(int, 0x1C) = 0;
        }
    } else if (WK(int, 0x1C) == 1) {
        if (s < 2.25f)
            s += (2.25f - s) * *(float *)(base - 0x140) * 30.0f * 0.6f;
        if (s >= 2.249f) {
            s = 2.25f;
            WK(int, 0x1C) = 0;
        }
    } else {
        if (WK(int, 0) == 3 || WK(int, 0) == 4) {
            zoom = 0.0f;
            d = padManagerData[0x57] / 127.5f - 1.0f;
            sx = 2.0f * (padManagerData[0x54] / 127.5f - 1.0f);
            sy = 2.0f * (padManagerData[0x55] / 127.5f - 1.0f);
            if (d < 0.0f ? d < -0.6f : d > 0.6f)
                zoom -= d;
            if (sx < 0.0f ? sx < -0.6f : sx > 0.6f)
                WK(float, 0x50) -= sx;
            if (sy < 0.0f ? sy < -0.6f : sy > 0.6f)
                WK(float, 0x54) -= sy;
            if (zoom > 0.1f) {
                if (s < 2.25f)
                    s += (2.25f - s) * zoom * 0.1f;
            } else if (zoom < -0.1f) {
                if (s > 1.3f)
                    s -= (1.3f - s) * zoom * 0.1f;
            }
            if (s < 1.3f)
                s = 1.3f;
            if (s > 2.25f)
                s = 2.25f;
        }
    }
    WK(float, 0x18) = s;
}

static int pauseMapStep(void *menu, void *unused, PauseWork *w)
{
    int ret = 0;
    int pad = SpriteMenuGetPadEvent(PS2_IMPLICIT(menu));

    switch (w->state) {
    case 0:
        break;
    case 1:
        PauseMenuStart(&w->done, &w->sel);
        w->state = 2;
        break;
    case 2:
        if (SpriteMenuIsFadeCheckSelectLayer(menu))
            break;
        w->state = 3;
        break;
    case 3:
        if (pad & 0x80)
            w->button = 1;
        else if (pad & 0x100)
            w->button = 2;
        if (w->done == 0)
            break;
        SpriteMenuSetDispFlagAll(menu, 0);
        if (getGameClearCnt() > 0 && GetNumOmakeItem() > 0) {
            B_0019FCF0 = 0;
            gcCreateScriptObj(st_pausemenu_load_omake_chara, &B_0019FCF0, rootPtn, 0x1000, 0, 8,
                              RO_00180BF0);
            w->state = 4;
        } else {
            w->state = 5;
        }
        break;
    case 4:
        if (B_0019FCF0 == 0)
            break;
        if (!chkPossessWeapon(getCurWeapon(SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0))))
            SCRPlayerGetWeapon(1);
    case 5:
        w->state = 0;
        ret = 1;
        break;
    }
    return ret;
}

static void run_pause_map(int *menu)
{
    PauseWork w;
    char *cls;
    float start, t;
    void *cam, *gcam, *cam0;

    cls = (char *)GetSpriteMenuClass(PS2_IMPLICIT(menu));
    start = gcGlobalVar.time;
    fsEffectCreateSetScript(menu[0], menu, FsEffect_PAUSE_BLUR);
    cam0 = get_main_cameraman();
    begin_pause_rise_game_camera(get_game_camera(cam0), cam0);
    t = get_begin_interp_finish_time_camera_pause_rise();
    while (gcGlobalVar.time - start < t * 0.5f) {
        feedbackBlur2((gcGlobalVar.time - start) * 64.0f / (t * 0.5f), 1.0f, 0.0f);
        scrRun();
    }
    w.f18 = 2.25f;
    w.state = 1;
    w.button10 = 1;
    w.button = 3;
    w.f14 = 1.0f;
    w.pad4 = 0;
    w.done = 0;
    w.sel = 0;
    w.tex[0] = texSearchMopByName(RO_00180C18);
    w.tex[1] = texSearchMopByName(RO_00180C20);
    w.tex[2] = texSearchMopByName(RO_00180C30);
    w.tex[3] = texSearchMopByName(RO_00180C40);
    w.tex[4] = texSearchMopByName(RO_00180C58);
    w.tex[5] = texSearchMopByName(RO_00180C68);
    w.f50 = w.f54 = 0.0f;
    w.f5C = gcGlobalVar.time;
    SpriteMenuSetDispFlag(menu, 0, 1);
    while (gcGlobalVar.time - start < t + 0.1f) {
        update_map_scroll(menu, (int)cls, (char *)&w);
        PS2_CALL((*(DrawFn *)(cls + 0x28)), menu, 0, 0, 0, gcGlobalVar.frameTime);
        pauseMapInit(menu, (int)cls, (char *)&w);
        draw_map_contents(menu, cls, (char *)&w);
        feedbackBlur2((t + 0.1f - (gcGlobalVar.time - start)) * 64.0f / (t + 0.1f), 1.0f, 0.0f);
        scrRun();
    }
    SetLayoutDisplayFlag(0);
    for (;;) {
        update_map_scroll(menu, (int)cls, (char *)&w);
        if (pauseMapStep(menu, cls, &w) != 0)
            break;
        PS2_CALL((*(DrawFn *)(cls + 0x28)), menu, w.button10 != 0, 0, 0, gcGlobalVar.frameTime);
        pauseMapInit(menu, (int)cls, (char *)&w);
        draw_map_contents(menu, cls, (char *)&w);
        scrRun();
    }
    SetLayoutDisplayFlag(1);
    update_map_scroll(menu, (int)cls, (char *)&w);
    pauseMapStep(menu, cls, &w);
    PS2_CALL((*(DrawFn *)(cls + 0x28)), menu, 0, 0, 0, gcGlobalVar.frameTime);
    pauseMapInit(menu, (int)cls, (char *)&w);
    draw_map_contents(menu, cls, (char *)&w);
    feedbackBlur2(0x40, 1.0f, 0.0f);
    scrRun();
    _SCRStartLWSIgnorePause(_SCRSetupLWSIgnorePauseSetStackSize(ScriptAnimationObjDef_PAUSE_CLOUD_END, 0, ZeroPoint, IdentityQuaternion, menu, 0x1000), -1, 3, 0);
    cam = get_main_cameraman();
    gcam = get_game_camera(cam);
    request_end_pause_rise_game_camera(gcam, cam);
    while (SpriteMenuIsFadeCheckSelectLayer(menu) != 0) {
        update_map_scroll(menu, (int)cls, (char *)&w);
        pauseMapStep(menu, cls, &w);
        PS2_CALL((*(DrawFn *)(cls + 0x28)), menu, 0, 0, 0, gcGlobalVar.frameTime);
        pauseMapInit(menu, (int)cls, (char *)&w);
        draw_map_contents(menu, cls, (char *)&w);
        feedbackBlur2(0x40, 1.0f, 0.0f);
        scrRun();
    }
    while (is_end_pause_rise_game_camera(gcam, cam) == 0) {
        feedbackBlur2(0x3C, 1.0f, 0.0f);
        scrRun();
    }
    if (w.sel != 0)
        scriptIntrSignal(ScrIntrDef_GAME_CANCEL);
    else
        scriptIntrSignal(ScrIntrDef_MENU_CONTINUE);
}

static void pauseMapDrawBossIcons(void *menu, float alpha)
{
    int icon = texSearchMopByName(RO_00180C58);
    int *bs = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    BossStatus *bosses = (BossStatus *)bs[4];
    float fade =
        SpriteMenuGetFadeByLayer(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180BE0))) * alpha;
    int i;
    int j;

    if (D_0017B3A0 != 0x63 && D_0017B3A0 != 0 && D_0017B3A0 != 0x17) {
        int *sh = DldSysUndefSymbol != SH_SavePointDEFAULT ? SH_SavePointDEFAULT : 0;
        int count = sh[3];
        char *list = (char *)sh[4];

        for (i = 0; i < count; i++) {
            char *p = list + i * 0x44;

            if (p[1] == D_0017B3A0) {
                Vec4 area;
                Vec4 pos;
                V4h t;
                float mx;
                float my;
                float v;

                v = F(p, 8);
                t.x = -v;
                t.y = F(p, 0xC);
                v = F(p, 0x10);
                t.z = -v;
                t.w = 1.0f;
                *(V4h *)&pos = t;
                YattsukeGetSeamlessAreaCenter(&area, p[0]);
                vu0_add3(&pos, &pos, &area);
                ASM_BARRIER(""); /* one more instruction, or gcc moves rootPtn's address out of the loop */
                getPosOnMap(&pos, &mx, &my);
                mx = (D_0017B398 + mx * 512.0f * 0.1f) * D_0017B3A8;
                my = (D_0017B39C - my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
                {
                    int tex = texSearchMopByName(RO_00180C20);

                    drawIcon(tex, mx, my, fade, 4, -1);
                }
                break;
            }
        }
    }
    for (j = 0; j < D_0017B3A4; j++) {
        BossStatus *boss = &bosses[j];
        Vec4 pos;
        V4h t;
        float mx;
        float my;
        float col;
        float row;
        int cell;

        memset(&t, 0, 0x10);
        t.x = boss->mapPos[0];
        t.y = boss->mapPos[1];
        t.z = boss->mapPos[2];
        *(V4h *)&pos = t;
        cell = boss->number - 1;
        getPosOnMap(&pos, &mx, &my);
        mx = (D_0017B398 - mx * 512.0f * 0.1f) * D_0017B3A8;
        my = (D_0017B39C + my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
        row = cell / 4;
        col = cell % 4;
        drawIconCell(0.25f, icon, col, row, mx, my, fade, 3, -1);
    }
}

static void pauseMapUpdateSprites(void *menu)
{
    char *layer;

    layer = SpriteMenuGetLayerByHash(menu, MakeStrHashValue(RO_00180BE0));
    SpriteMenuSetSpriteObjectParam((&B_0019FC50), SpriteMenuGetPartsParamByHashStr(menu, RO_00180BE0, RO_00180BE0));
    SpriteMenuSetSpriteObjectParam(&B_0019FCA0, SpriteMenuGetPartsParamByHashStr(menu, RO_00180BE0, RO_00180BE8));
    spriteSetPosition((&B_0019FC50), D_0017B398, D_0017B39C);
    spriteSetPosition(&B_0019FCA0, 0.0f, 0.0f);
    *(float *)(layer + 0x1C) = 0.0f;
    *(float *)(layer + 0x20) = 32.0f / D_0017B3A8;
    *(float *)(layer + 0x28) = D_0017B3A8;
    *(float *)(layer + 0x2C) = D_0017B3A8;
    B_0019FCA0.a = 0;
    B_0019FCA0.b = 0;
    spriteSetTextureCoordinateST(&B_0019FCA0, 0.0f, 0.0f, 16.0f, 16.0f);
}

static void pauseMapDrawParts(int menu)
{
    char *layer;
    char *def;
    char *obj;
    char **item;
    unsigned int i;
    int j;
    int k;
    char spr[0x50];

    layer = SpriteMenuGetLayerByHash((void *)menu, MakeStrHashValue(RO_00180BE0));
    def = SpriteMenuGetPartsDefByHashStr((void *)menu, RO_00180BE0, RO_00180BE8);
    spriteDrawSprite(&B_0019FCA0, I(layer, 0x24), F(layer, 0x1C), F(layer, 0x20) + (float)SpriteMenuGetProgressiveOffset(layer), F(layer, 0x28), F(layer, 0x2C), F(layer, 0x30), F(layer, 0xC), (U(layer, 0x8) >> 14) & 0xF, I(def, 0x70));
    def = SpriteMenuGetPartsDefByHashStr((void *)menu, RO_00180BE0, RO_00180BE0);
    spriteDrawSpriteXFirst(&B_0019FC50, F(layer, 0x1C), I(layer, 0x24), F(layer, 0x20) + (float)SpriteMenuGetProgressiveOffset(layer), F(layer, 0x28), F(layer, 0x2C), F(layer, 0x30), F(layer, 0xC), (U(layer, 0x8) >> 14) & 0xF, I(def, 0x70));
    item = D_STR_0017B3B0;
    for (i = 0; i < 16; i++) {
        layer = SpriteMenuGetLayerByHash((void *)menu, MakeStrHashValue(*item));
        F(layer, 0x1C) = D_0017B398;
        F(layer, 0x20) = D_0017B39C + 32.0f / D_0017B3A8;
        F(layer, 0x28) = D_0017B3A8;
        F(layer, 0x2C) = D_0017B3A8;
        for (j = 0; j < (int)((U(layer, 0x8) >> 4) & 0x3FF); j++) {
            void **p = (void **)(*(char **)(layer + 4) + j * 0x1C);
            obj = *p;
            SpriteMenuSetSpriteObjectParam(spr, p);
            spriteSetPosition(spr, F(obj, 0x1C), F(obj, 0x20) * 1.1666667f);
            spriteDrawSpriteXFirst(spr, F(layer, 0x1C), I(layer, 0x24), F(layer, 0x20) + (float)SpriteMenuGetProgressiveOffset(layer), F(layer, 0x28), F(layer, 0x2C), F(layer, 0x30), F(layer, 0xC), (U(layer, 0x8) >> 14) & 0xF, I(obj, 0x70));
        }
        item++;
    }
}

static void pauseMapDraw(int arg0, void *arg1, Obj2 *arg2, int arg3)
{
    float t;
    float zero = 0.0f;
    float fade;
    int n;

    ((void (*)(PS2_VOID()))pauseMapUpdateSprites)(PS2_IMPLICIT(arg0));
    PS2_CALL((*(void (**)(int, int, int, int, float))((char *)arg1 + 0x28)), arg0, 0, 0, 0, gcGlobalVar.frameTime);
    ((void (*)(int, void *, void *))pauseMapDrawParts)(arg0, arg1, arg2);
    iosDlPushLayer(0x1A);
    t = (1.1f - D_0017B3A8) * 10.0f;
    if (t > zero) {
        PORT_pauseMapDrawBossIcons_5(arg0, arg1, arg2, t);
    }
    iosDlPopLayer();
    D_0017B3A8 += D_0017B3A8 * arg2->f20 * 30.0f * gcGlobalVar.frameTime;
    arg2->f20 = arg2->f20 * arg2->f24;
    if (D_0017B3A8 > 4.0f) {
        D_0017B3A8 = 4.0f;
    }
    if (arg3 != 0) {
        n = (int)(D_0017B3A8 * 5.0f);
        fade = SpriteMenuGetFadeByLayer((void *)arg0, SpriteMenuGetLayerNoByHash((void *)arg0, MakeStrHashValue(RO_00180BE0)));
        fade = fade * 128.0f;
        screenBlur(0x1C, 0x200, 0x200, (n < 0x11) ? n : 0x10, zero, ((D_0017B3A8 - 1.0f) * 0.15f) + 1.0f, 0, 0, (int)(fade * 64.0f / 128.0f));
    }
    scrRun();
}

static void pauseMapFadeIn(int arg0, void *arg1, Obj2 *arg2, int *state)
{
    void *cm = get_main_cameraman();
    void *cam = get_game_camera(cm);
    float start;
    float t;

    while (*state != 2) {
        pauseMapDraw(arg0, arg1, arg2, 1);
    }
    if (gStatSaveDataGameFlagChk(0x1B)) {
        t = 1.0f;
        start = gcGlobalVar.time;
        fadeOut(0, t, 0);
        while (gcGlobalVar.time - start < t) {
            pauseMapDraw(arg0, arg1, arg2, 1);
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
        pauseMapDraw(arg0, arg1, arg2, 1);
    }
    SetLayoutDisplayFlag(1);
    SpriteMenuSetDispFlagAll((void *)arg0, 0);
    request_end_pause_rise_game_camera(cam, cm);
    while (SpriteMenuIsFadeCheckAllLayer(arg0) || !is_end_pause_rise_game_camera(cam, cm)) {
        pauseMapDraw(arg0, arg1, arg2, 1);
        feedbackBlur2(0x50, 1.1f, 0.0f);
    }
}

static void pauseMapThread(int *menu, PauseParam *prm)
{
    SpriteMenuClass *cls;
    PauseCtx ctx;

    cls = GetSpriteMenuClass(PS2_IMPLICIT(menu));
    fsEffectCreateSetScript(*menu, menu, FsEffect_PAUSE_BLUR);
    {
        register int one REGPIN("$3") = 1;

        ctx.unk0 = one;
        ctx.unk18 = 2.25f;
        ctx.unk10 = one;
    }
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
        ((void (*)(void *, void *, void *))pauseMapUpdateSprites)(menu, cls, &ctx);
        PS2_CALL(cls->draw, menu, 0, 0, 0, gcGlobalVar.frameTime);
        ((void (*)(int, void *, void *))pauseMapDrawParts)((int)menu, cls, &ctx);
        scrRun();
    }
    SetLayoutDisplayFlag(0);
    while (*prm->b != 0) {
        setFlags(menu);
        pauseMapDraw((int)menu, cls, (Obj2 *)&ctx, 0);
    }
    ctx.unk20 = 0.001f;
    ctx.unk24 = 1.003f;
    ASM_BARRIER_VOLATILE("" ::: "memory");
    if (*prm->mode == 0) {
        SetLayoutDisplayFlag(1);
        SpriteMenuSetDispFlagAll(menu, 0);
        while (SpriteMenuIsFadeCheckAllLayer((int)menu) != 0) {
            pauseMapDraw((int)menu, cls, (Obj2 *)&ctx, 0);
        }
    } else {
        SpriteMenuSetLayerPriorityAllLayer(menu, 2);
        pauseMapFadeIn((int)menu, cls, (Obj2 *)&ctx, prm->mode);
    }
}

void initSavePoint(void)
{

}

void deleteSavePoint(void)
{

}

void SetMapLogDispMode(int arg0)
{
    D_0017B37C = arg0;
}

int getSprLogWorkSize(void)
{
    return 0x2D00;
}

void *getSprLogWorkAddress(void)
{
    return B_0019CF50;
}

int getSprLogStatusSize(void)
{
    return 0xC;
}

void *getSprLogStatusAddress(void)
{
    return &D_0017B370;
}

void *getLogLineColorR(void)
{
    return D_0017B380;
}

void *getLogLineColorG(void)
{
    return D_0017B384;
}

void *getLogLineColorB(void)
{
    return D_0017B388;
}

void *getLogLineColorA(void)
{
    return D_0017B38C;
}

void mapLogReset(void)
{
    void *o = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0);
    ObjLayout *l;
    if (o == 0)
        return;
    l = GetLayoutClass(o);
    if (l == 0)
        return;
    add_map_log_point((void *)l->worldPos, 1);
}

void createPauseMenuMap(void)
{
    D_0017B370.count = 0;
    D_0017B370.next = 0;
    D_0017B370.last = 0;
    if (D_0017B394 == 0)
        D_0017B394 = gcCreateScriptObj(map_log_thread, 0, rootPtn, 0x1000, 0, 8, RO_00180BD0);
}

void initPauseMenuMap(void)
{
    Ring *m = &D_0017B370;

    m->count = 0;
    m->next = 0;
    m->last = 0;
}

void st_pausemenu_load_omake_chara(int *p)
{
    gStatLoadPlayerAccessories();
    *p = 1;
}

void setLoadMapOffset(int arg0, int arg1, float fparg0, float fparg1)
{
    D_0017B398 = fparg0;
    D_0017B39C = fparg1;
    D_0017B3A0 = arg0;
    D_0017B3A4 = arg1;
}

void mapScript(void *a)
{
    SpriteParam p;
    void *t = isysGetThisSubThread();
    ScrSpriteParamSetup(&p, a);
    if (p.mode == 0) {
        PauseSeamlessStageManager(1);
        run_pause_map(t);
        PauseSeamlessStageManager(0);
    } else {
        pauseMapThread(t, (PauseParam *)&p);
    }
    ScrSpriteParamEnd(&p, 1);
}

void PauseMapStart(int a)
{
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_MAP_SMOKE_REND_LAYOUT, 0, 0, a, 0, 0);
}

void execPause(void)
{
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_MAP_SMOKE_REND_LAYOUT, 0, 0, (int)D_0017B3F0, 0, 0);
}

int isInLoadWait(void)
{
    return D_0017B3F8 == 0;
}

void LoadWaitCancel(int arg0)
{
    D_0017B3FC = arg0;
    D_0017B3F4 = 0;
}

void LoadWaitScript(void)
{
    D_0017B3F4 = 1;
    D_0017B3F8 = 0;
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_MAP_SMOKE_REND_LAYOUT, 0, 0, (int)&D_0017B3F8, (int)&D_0017B3F4, (int)&D_0017B3FC);
    while (D_0017B3F8 == 0)
        scrRun();
}

static void map_log_thread(void)
{
    void *obj;
    ObjLayout *l;

    for (;;) {
        obj = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0);
        if (obj != 0) {
            l = GetLayoutClass(obj);
            if (l != 0) {
                add_map_log_point((void *)l->worldPos, 0);
            }
        }
        scrRun();
    }
}
