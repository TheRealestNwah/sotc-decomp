#ifndef GAMECORE_SMALL_LIZARD_H
#define GAMECORE_SMALL_LIZARD_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    int f0;
    int status;
} ScriptDef;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0x9C];
    char x230[4];
} GlobalVar;

typedef struct {
    int state;
    char pad4[0x44 - 4];
    int id;
    char pad48[0x12C - 0x48];
    float timer;
    float limit;
    char pad134[0x180 - 0x134];
    Vec4 rot;
    char pad190[0x19C - 0x190];
    int dir;
    int motion;
    float turn;
    char pad1A8[0x1D4 - 0x1A8];
    int hit;
    char pad1D8[0x1E0 - 0x1D8];
    Vec4 fallDir;
    char pad1F0[0x204 - 0x1F0];
    float speed;
} Actor;

typedef struct {
    char pad0[0x24];
    float scale;
    float size;
    int layout;
    char pad30[4];
} AnimalType;

typedef struct {
    char pad0[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    char pad0[0xC];
    int flag;
    char pad10[0x10];
    s128 pos;
    float f30;
    short type;
    char pad36[0xA];
    float f40;
    char pad44[0xC];
    short s50;
    short s52;
} SObjNode;

typedef struct { unsigned int h; float r; } Ent;

typedef struct {
    char pad0[0x44];
    void *parent;
    char pad48[0x90 - 0x48];
    float dist;
    char pad94[0x140 - 0x94];
    float range;
    char pad144[4];
    float speed;
} HorseAIWork;

typedef struct {
    char pad0[0x10];
    int *p10;
} ScriptWork;

typedef struct {
    int kind;
    char pad4[0x3C];
    float *rand40;
    char pad44[0xE0];
    float f124;
    int n128;
    int n12C;
    char pad130[4];
    int n134;
    int n138;
    char pad13C[4];
    float f140;
    char pad144[0x4C];
    int state;
    int next;
    char pad198[4];
    int n19C;
    int n1A0;
    char pad1A4[8];
    int n1AC;
    float f1B0;
    char pad1B4[0x14];
    int n1C8;
    char pad1CC[4];
    float f1D0;
    int n1D4;
    char pad1D8[8];
    Vec4 v1E0;
    Vec4 v1F0;
    float f200;
} GexWork;

typedef struct {
    char pad0[0xFF0];
    int target;
    char padFF4[0xFF8 - 0xFF4];
    int targetId;
    char padFFC[0x1000 - 0xFFC];
    Vec4 targetPos;
} CharWork;

typedef union { float *p; float f; } UF;

typedef struct {
    Vec4 pos;
    float f10;
    short type;
    char pad16[8];
    unsigned short flags;
    float height;
} KiteParam;

typedef struct {
    long long d[8];
} GeoPtr;

typedef struct {
    GeoPtr g;
    char pad40[0x10];
} ClipHit;

typedef struct {
    char pad0[0x30];
    s128 pos;
} NodeMatrix;

typedef struct {
    char pad0[0x30];
    int child;
    char pad34[4];
    int parent;
    char pad3C[4];
} NodeInfo;

typedef struct {
    char pad0[8];
    NodeInfo *nodes;
} NodeTree;

typedef struct {
    int object;
    Vec4 *local;
    NodeMatrix *matrices;
    Vec4 *global;
    NodeTree *tree;
    int node;
} LegCtrl;

typedef struct {
    int parent;
    int child;
    int contact;
    int padC;
    Vec4 root;
    Vec4 joint;
    Vec4 foot;
    Vec4 side;
    Vec4 up;
    Vec4 dir;
    Vec4 inverse;
    Vec4 quat;
} LegWork;

typedef struct {
    char pad0[0x40];
    s128 hit;
} Geometry;

/* A small lizard's work area. xNNN fields are not understood yet. */
typedef struct SmallLizard {
    int x000;
    int x004;
    int x008;
    char pad00C[0x8];
    char x014[0x4];
    float x018;
    char pad01C[0x4];
    Vec4 x20;
    float x030;
    float x034;
    char pad038[0x8];
    char *x040;
    int x044;
    char pad048[0x4];
    int x04C;
    char x050[0x40];
    float x090;
    char pad094[0x8];
    float x09C;
    char pad0A0[0x10];
    char x0B0[0x10];
    Vec4 x0C0;
    char x0D0[0x24];
    float x0F4;
    float x0F8;
    float x0FC;
    char pad100[0x10];
    Vec4 x110;
    int x120;
    float x124;
    float x128;
    float x12C;
    float x130;
    float x134;
    float x138;
    float x13C;
    float x140;
    float x144;
    float x148;
    char pad14C[0x4];
    Vec4 x150;
    Vec4 x160;
    Vec4 x170;
    char x180[0x10];
    int x190;
    int x194;
    int x198;
    int x19C;
    int x1A0;
    float x1A4;
    float x1A8;
    int x1AC;
    float x1B0;
    char x1B4[0x8];
    int x1BC;
    float x1C0;
    int x1C4;
    char pad1C8[0x4];
    int x1CC;
    float x1D0;
    int x1D4;
    int x1D8;
    float x1DC;
    Vec4 x1E0;
    Vec4 x1F0;
    float x200;
    float x204;
    int x208;
    char *x20C;
} SmallLizard;

void Kite_SucceedKitePathWork(void *arg0, void *arg1);
void *GexInitCommonFunc(s128 *pos, float *rot, GeoPtr *gp, KiteParam *p, int flag, float *dir);
void *GetInitWallFunc(s128 *pos, float *rot, GeoPtr *gp, KiteParam *p, int flag, float *dir, float ratio);
void nico_SmallKameStart(void);
void nico_SmallLizardStart(void);
void GexCutTail(void *actor);
void AI_SetQuaternionFromGP(float *q, void *gp);
/* The spawn callbacks' caller reads the geometry pointer they end with: the PS2
 * leaves the callee's result in $v0. */
#ifdef TARGET_PC
#define GEX_RESULT void *
#define GEX_RETURN return
#else
#define GEX_RESULT void
#define GEX_RETURN
#endif
GEX_RESULT GexInitFunc(void *a, void *b, void *c, void *d, void *e);
GEX_RESULT GexCeilInitFunc(void *a, void *b, void *c, void *d, void *e);
GEX_RESULT GexWallInitFunc(void *a, void *b, void *c, void *d, void *e);
void lizard_head(void);
void lizard_chest(void *obj);
void lizard_waist(void);
void lizard_tail(void *obj);

#endif
