#ifndef GAMECORE_SPRITE_LIFEBAR_H
#define GAMECORE_SPRITE_LIFEBAR_H

#include "port.h"

/* Pad-hint slots (B_0019CCD0): showGauge selects a slot, updateGaugeFade ages and fades them each frame.
   One file: with showGauge defined here, reorg fills the gameMode branch like the Original. */
typedef struct {
    float timer;
    float alpha;
    float rate;
    int state;
} Slot;

typedef struct {
    char pad0[8];
    unsigned int buttons;
} PadManagerData;

typedef struct {
    char pad0[0x320];
    int padA;
    int padB;
} GcGlobal;

typedef struct 
{
  int flag;
  float a;
  float b;
  float pad;
  float c;
} RollupState;

typedef struct { int pad0; float f4; } Fade;

typedef struct { float r; float a; } Hist;

typedef struct { unsigned int u0, v0, u1, v1; } __attribute__((aligned(16))) UV;

typedef struct {
    int active;
    float period;
    float amp;
    float pad;
    float start;
    float out;
} LifebarWave;

typedef struct {
    float cur;
    float prev;
    float target;
    float speed;
} LifeBar;

typedef struct { int pad0; int *active; int pad8[2]; } SpriteParam;

typedef struct {
    char pad0[4];
    void *layout;
    char pad8[0x20];
    void (*exec)(unsigned char *, float, int, void (*)(void), void *);
} SpriteMenu;

typedef struct { char pad[0x180]; float dt; } GcGlobal_t13;

typedef struct { float a; int b; float c; int state; } DispSw;

typedef struct {
    int active;
    float x;
    float y;
    float scale;
    float size;
    float rot;
    int visible;
    float alpha;
} WeaponSprite;

/* Matched: drawWeaponSprites (536 words), func_000BF880 (152), updateWeaponIcons (166)
   and drawWeaponSpritesB (493), in Original order; one file so the tables, the
   0.0f constant and the two jump tables land where the Original has them.
   Needs -fno-strict-aliasing.

   drawWeaponSprites and drawWeaponSpritesB draw the player and boss life bars: 11
   table-driven sprites each. The two index lists and the vertex buffer share
   one stack slot (union u). The second sign of the final compare is laid out
   with gotos, and the empty asm keeps gcc from turning it into a conditional
   move. In drawWeaponSprites the table address goes through `base` early, which
   is what puts rate in $f22.

   func_000BF880 is a GNU C nested function of updateWeaponIcons: each call passes
   the static chain (sp) in v0, func_000BF880 stores it at sp+0, and gcc emits
   it before its parent as in the Original. In the nested body the three store
   blocks (animating, full, hidden) are the same statements in the same order,
   fed by the scale/c/rot variables; states 1 and 3 share one copy through
   goto. The sprite values are updated in place (+=, -=) and then read back
   into the variables, which keeps the Original's mov.s copies. */
typedef struct {
    float f[18];
    unsigned EE_LONG pad : 49;
    unsigned EE_LONG a : 2;
    unsigned EE_LONG b : 2;
    unsigned EE_LONG rest : 11;
} Spr;

typedef struct {
    char pad0[0x24];
    float sx;
    float sy;
    float u;
    float v;
    float w;
    float h;
} Tex;

typedef struct {
    Tex *tex;
    int pad4[3];
    float fade;
    int pad14[2];
} Parts;

typedef struct {
    int pad0;
    Parts *parts;
    int pad8;
    float alpha;
    char pad10[0x20];
    int f30;
} Layout;

typedef struct {
    int idx;
    int f4;
    int kind;
    void (*draw)(Spr *, float *, int, float, float);
    int f10;
    unsigned int mode;
    int f18;
} Ent;

typedef struct {
    float cur;
    float from;
    float pos;
    float speed;
} Gauge;

typedef struct { Ent e[11]; } Tbl;

typedef struct { int a[3]; } L3;

typedef struct { int a[2]; } L2;

typedef struct {
    int name;
    int flag;
    int h;
    char pad[0x10];
} Weapon;

typedef struct {
    char pad[0x10];
    Weapon *list;
} WeaponList;

typedef struct {
    int a;
    int b;
    union {
        void *p;
        float f;
    } u;
} Item;

typedef struct {
    Item **items;
    int n;
} SprList;

typedef struct { char pad[0x180]; float dt; } GcGlobal_t23;

typedef struct {
    float hp;
    float hp_shown;
    float hp_target;
    int timer;
} BossLifeBar;

typedef struct {
    int mode;
    float a;
    float b;
    int pad;
    float time;
} Effect;

typedef struct {
    int active;
    float scale_x;
    float scale_y;
    float power;
    float time;
} AttackEffect;

typedef struct {
    float cur;
    float prev;
    float target;
} Grip;

typedef struct { float cur, prev, last, step; } Bar;

extern volatile int D_0017AFDC;
extern void scrRun(void);
extern Slot B_0019CCD0[4];
extern int D_0017AFEC;
extern float getDemoBarFade(void);
extern float getFadeValue(void);
extern int __gameMode;
extern GcGlobal gcGlobalVar;
extern PadManagerData padManagerData;
extern float B_0019CD3C;
extern float D_0017B018[];
extern float D_0017AFF0;
#define gcGlobalVar_v1 (*(char (*)[])&gcGlobalVar)
extern RollupState B_0019CD10;
extern float D_0017AFFC;
#define B_0019CCD0_v2 (*(Fade *)&B_0019CCD0)
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern int getDrawScreenHeight(void);
extern void iosFTOI4Vector(int *, float *);
#ifdef TARGET_PC
extern void gsReg(EE_LONG, EE_LONG);
#else
extern void gsReg(int, EE_LONG);
#endif
extern float D_0017B000;
extern struct { float f0; float f4; float f8; } D_0017B008;
#define B_0019CCD0_v3 (*(struct { int pad0; float f4; } *)&B_0019CCD0)
extern float D_0017B010;
extern Hist B_0019CC50[16];
#define D_0017B018_v7 (*(struct { int pad0; int pad4; float f8; } *)&D_0017B018)
extern float D_0017B004;
extern int D_0017B028;
extern int D_0017B02C;
extern UV RO_00180230;
extern float B_0019CCD4;
#define B_0019CD10_v11 (*(LifebarWave *)&B_0019CD10)
extern LifebarWave B_0019CD28;
#define gcGlobalVar_v12 (*(unsigned char (*)[])&gcGlobalVar)
extern LifeBar D_0017B030;
extern int D_0017B040;
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void SpriteMenuSetDispFlag(unsigned char *, int, int);
#define gcGlobalVar_v37 (*(GcGlobal_t13 *)&gcGlobalVar)
#define B_0019CCD0_v16 (*(DispSw (*)[])&B_0019CCD0)
#define B_0019CD28_v17 (*(int *)&B_0019CD28)
#define B_0019CD10_v18 (*(int *)&B_0019CD10)
extern int B_0019CD40;
extern int B_0019CD44;
extern int D_0017AFE8;
extern WeaponSprite B_0019CD48[9];
extern int D_0017B044;
extern int D_0017B048;
extern char rootPtn[];
extern float D_0017B064;
extern Gauge D_0017B050;
#define D_0017B030_v19 (*(Gauge *)&D_0017B030)
#define B_0019CD44_v20 (*(float *)&B_0019CD44)
#define B_0019CCD0_v21 (*(struct { char pad[0x14]; float f14; char pad18[0x1C]; float f34; } *)&B_0019CCD0)
extern float getPlayerMaxHp(void);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void SpriteMenuSetSpriteObjectParam(void *, void *);
extern void spriteSetFade(void *, float);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetTextureCoordinateSTFromUV(void *, float, float, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);
extern void spriteDrawSpriteUV2(Spr *, float *, int, float, float);
extern void spriteDrawSpriteST2(Spr *, float *, int, float, float);
extern int DldSysUndefSymbol;
extern WeaponList SH_WeaponListDEFAULT;
extern int _omakeSelectFlagChk(int);
extern void playerWeaponChangeIconMax(int);
extern int bossStatBootChk(void);
#define gcGlobalVar_v38 (*(GcGlobal_t23 *)&gcGlobalVar)
#define D_0017B050_v27 (*(BossLifeBar *)&D_0017B050)
extern int D_0017B060;
#define B_0019CD10_v29 (*(Effect *)&B_0019CD10)
#define B_0019CD28_v30 (*(AttackEffect *)&B_0019CD28)
#define D_0017B008_v33 (*(Grip *)&D_0017B008)
extern int D_0017AFF4;
extern float D_0017AFF8;
#define D_0017B040_v34 (*(unsigned int *)&D_0017B040)
extern void SpriteMenuSetAnimParam(int, int, int, int, float);
extern float D_0017B058;
extern float D_0017B068;
#define D_0017B050_v36 (*(Bar *)&D_0017B050)

extern SpriteMenu *GetSpriteMenuClass(void *);
extern void *isysGetThisSubThread(void);
void setWeaponSpriteStatus(int cur, int next);
void SetPlayerStatusDispSw(int on);
void spriteselweapon(void *arg);

#endif /* GAMECORE_SPRITE_LIFEBAR_H */
