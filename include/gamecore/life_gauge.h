#ifndef GAMECORE_LIFE_GAUGE_H
#define GAMECORE_LIFE_GAUGE_H

typedef struct {
    float timer;
    float alpha;
    float rate;
    int state;
} GaugeSlot;

typedef struct {
    char pad0[8];
    unsigned int buttons;
} GaugePad;

typedef struct {
    char pad0[0x178];
    float time;
    char pad17C[4];
    float dt;
    char pad184[0x320 - 0x184];
    int padA;
    int padB;
} GaugeGlobals;

typedef struct {
    float f[18];
    unsigned long pad : 49;
    unsigned long a : 2;
    unsigned long b : 2;
    unsigned long rest : 11;
} GaugeSprite;

typedef struct {
    char pad0[0x24];
    float sx;
    float sy;
    float u;
    float v;
    float w;
    float h;
} GaugeTexture;

typedef struct {
    GaugeTexture *tex;
    int pad4[3];
    float fade;
    int pad14[2];
} GaugePart;

typedef struct {
    int pad0;
    GaugePart *parts;
    int pad8;
    float alpha;
    char pad10[0x20];
    int f30;
} GaugeLayout;

typedef struct {
    int idx;
    int f4;
    int kind;
    /* The EE caller passes mode in a2 alongside the two float arguments. */
    void (*draw)(GaugeSprite *, float *, int, float, float);
    int f10;
    unsigned int mode;
    int pulse;
} GaugeEntry;

typedef struct {
    float cur;
    float from;
    float pos;
    float speed;
} LifeGauge;

typedef struct {
    int name;
    int flag;
    int h;
    char pad[0x10];
} GaugeWeapon;

typedef struct {
    char pad[0x10];
    GaugeWeapon *list;
} GaugeWeaponList;

typedef struct {
    int state;
    float x;
    float y;
    float scale;
    float size;
    float rot;
    int visible;
    float time;
} WeaponSprite;

typedef struct {
    int a;
    int b;
    union {
        void *p;
        float f;
    } u;
} WeaponItem;

typedef struct {
    WeaponItem **items;
    int n;
} WeaponSpriteList;

typedef struct { int pad0; int *active; int pad8[2]; } GaugeScriptParam;

typedef struct {
    char pad0[4];
    GaugeLayout *layout;
    char pad8[0x20];
    void (*exec)(unsigned char *, float, int, void (*)(void), void *);
} GaugeMenu;

typedef struct {
    int active;
    float period;
    float amp;
    float power;
    float start;
    float out;
} LifebarWave;

typedef struct {
    float cur;
    float prev;
    float target;
} GripValues;

typedef struct { float r; float a; } GripSample;
typedef struct { unsigned int u0, v0, u1, v1; } __attribute__((aligned(16))) GaugeUV;

typedef struct { GaugeEntry e[11]; } GaugeTable;
typedef struct { int a[3]; } GaugeIndices3;
typedef struct { int a[2]; } GaugeIndices2;

void spritemenudisplaytriggerpad_group(void);
void setrollup(float v);
void playerlifebar_sethp(float hp);
void playerlifebar_script(GaugeScriptParam *parameters);
void initWeaponSpriteStatus(void);
void setWeaponSpriteStatus(int cur, int next);
void bosslifebar_script(GaugeScriptParam *parameters);
void setPlayerStatusSwitch(int arg0);
void setPlayerStatusDisableFadeCompareSwitch(int arg0);
void SetPlayerStatusDispSw(int on);
void startGaugeMaxAddEffect(void);
void startAttackEffect(float power);
void setgrip(float g);
void playerlifebar_effect(int type);
void player_life_anim(int *o);
void spriteselweapon(void *arg);
int bosslifebar_display(void);
void bosslifebar_resethp(float max_hp, float hp);
void bosslifebar_sethp(float hp);

#endif
