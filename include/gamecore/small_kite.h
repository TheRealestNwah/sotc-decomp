#ifndef GAMECORE_SMALL_KITE_H
#define GAMECORE_SMALL_KITE_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    char pad0[0x190];
    float dt;
    char pad194[0x230 - 0x194];
    char collision[0x10];
    char pad240[0x2B0 - 0x240];
    char objs[4];
} GlobalVar;

typedef struct {
    int f0;
    int status;
} ScriptDef;

typedef struct {
    char pad0[0x1C];
    int f1C;
    char pad20[0x4];
    float radius;
    float scale;
    int layout;
    char pad30[0x4];
} AnimalType;

typedef struct {
    char pad0[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    char pad[0x10];
    float minRadius;
    short type;
    char pad16[0x8];
    unsigned short flags;
    float maxRadius;
} SpawnParam;

typedef struct {
    int type;
    char pad4[0x20 - 4];
    float *param;
    char pad24[0x158 - 0x24];
    float range158;
    char pad15C[0x1B0 - 0x15C];
    float f1B0;
    char pad1B4[4];
    float f1B8;
    char pad1BC[0x218 - 0x1BC];
    float range218;
    char pad21C[0x274 - 0x21C];
    int mode;
    char pad278[0x298 - 0x278];
    float f298;
    char pad29C[0x2E8 - 0x29C];
    float f2E8;
    char pad2EC[4];
    float f2F0;
    char pad2F4[0x580 - 0x2F4];
    int flag580;
    char pad584[4];
    float scale588;
    char pad58C[4];
    float posA[4] __attribute__((aligned(16)));
    char pad5A0[0x10];
    float posB[4] __attribute__((aligned(16)));
} Creature;

typedef struct {
    unsigned char *obj;
} SysGroup;

typedef struct { char pad[0xD0]; float d0; float d4; float d8; } Range;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) FVec;

typedef struct { char pad[0x40]; s128 pos; } Geo;

typedef struct { float x, y, z, w; } __attribute__((aligned(8))) V8;

typedef struct {
    char pad0[0x24];
    int id;
    char pad28[0x50 - 0x28];
    char pos[0x40];
    float f90;
    float f94;
    float f98;
    float pad9C;
    float fA0;
    char padA4[0x274 - 0xA4];
    int state;
    char pad278[0x324 - 0x278];
    float f324;
    char pad328[0x340 - 0x328];
    float f340;
    float f344;
    float f348;
} Animal;

typedef struct {
    char pad0[0xC];
    float fC;
    float f10;
    char pad14[0x30 - 0x14];
    char pos[0x10];
} Target;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    char pad0[0x40];
    s128 hit;
} Geometry;

typedef struct {
    char pad0[0x2E0];
    Vec4 vel;
} Obj;

typedef struct {
    Vec4 pos;
    char pad10[0x4C - 0x10];
    float accel;
} PlanTarget;

typedef struct {
    char pad0[0x30];
    Vec4 vel;
    Vec4 acc;
    Vec4 from;
    Vec4 to;
    Vec4 x70;
    char pad80[0x90 - 0x80];
    float time;
    float scale;
} Work;

typedef struct {
    char pad0[0x134];
    Vec4 *pos;
    char pad138[4];
    float *rot;
} Layout;

typedef struct {
    char pad0[0x150];
    float k;
    char pad154[0x2E0 - 0x154];
    Vec4 vel;
    char pad2F0[0x600 - 0x2F0];
    Vec4 a;
    char pad610[0x680 - 0x610];
    Vec4 b;
} PlanObjDir;

typedef struct {
    Vec4 pos;
    char pad10[0x20 - 0x10];
    Vec4 dir;
    char pad30[0x4C - 0x30];
    float accel;
} PlanTargetDir;

typedef struct {
    char pad0[0x30];
    Vec4 vel;
    Vec4 acc;
    Vec4 from;
    Vec4 to;
    Vec4 x70;
    char pad80[0x90 - 0x80];
    float time;
    float x94;
} PlanWorkDir;

typedef struct {
    char pad0[0x260];
    int event;
    char pad264[0x26C - 0x264];
    int mode;
    char pad270[0x278 - 0x270];
    int state;
    int sub;
    int changed;
    char pad284[0x7BC - 0x284];
    int damaged;
    char pad7C0[0x7C4 - 0x7C0];
    int impact;
} Kite;

typedef struct {
    Vec4 start;
    char pad10[0x30];
    Vec4 hit;
} ColResult;

typedef struct {
    float angle;
    float f04;
    float f08;
    float f0C;
    float f10;
    char pad14[0x1C - 0x14];
    float f1C;
    float f20;
    char pad24[0x30 - 0x24];
} MoveParamA3FA8;

typedef struct {
    char pad00[0x18];
    float range;
    char pad1C[0x40 - 0x1C];
    char sub40[0x80 - 0x40];
    float angle80;
    float f84;
    float f88;
    float f8C;
    char pad90[0xEC - 0x90];
    float fEC;
    float fF0;
    char padF4[0x100 - 0xF4];
    float angle100;
} DefA3FA8;

typedef struct {
    char pad00[0x20];
    DefA3FA8 *def;
    char pad24[0x40 - 0x24];
    int mode;
    char pad44[0x110 - 0x44];
    char pos[0x1D0 - 0x110];
    char rot[0x2B8 - 0x1D0];
    char vel0[0x2C8 - 0x2B8];
    char vel1[0x310 - 0x2C8];
    float speed;
} ObjA3FA8;

typedef union {
    ObjA3FA8 s;
} ObjA3FA8U;

typedef struct {
    char pad0[0xE4];
    float pathWidth;
    float pathHeight;
    char padEC[0x118 - 0xEC];
    float reach;
} KiteParam;

typedef struct {
    char pad0[0x20];
    KiteParam *param;
    char pad24[0x40 - 0x24];
    int busy;
    char pad44[0x260 - 0x44];
    int event;
    char pad264[0x26C - 0x264];
    int mode;
    int state;
    int next;
    char pad278[0x290 - 0x278];
    float time;
    char pad294[0x590 - 0x294];
    char path[0x600 - 0x590];
    Vec4 pos;
    int eventArg;
    char pad614[0x620 - 0x614];
    Vec4 target;
    char pad630[0x6A0 - 0x630];
    char check[0x740 - 0x6A0];
    float limit;
    char pad744[0x7D8 - 0x744];
    int done;
} PathKite;

typedef struct {
    float x;
    float y;
} Pair;

typedef struct {
    float x;
    float y;
} PV __attribute__((aligned(16)));

typedef struct {
    char pad000[0xF4];
    float f0F4;
    float f0F8;
} Def;

typedef struct {
    char pad000[0x134];
    Vec4 *pos;
    char pad138[4];
    int rot;
} HoverLayout;

typedef struct {
    char pad000[0x20];
    Def *def;
    char pad024[0x274 - 0x24];
    int state;
    char pad278[0x890 - 0x278];
    Pair angle;
    char pad898[0x10];
    Pair vel;
    Pair target;
    Pair timer;
    Pair limit;
    int moving[2];
    float roll;
    char pad8D4[0x8E0 - 0x8D4];
    Vec4 ofs;
    Pair speed;
    Pair spring;
    Pair accel;
} HoverWork;

typedef struct {
    char pad00[0x40];
    Vec4 pos;
} HoverGeo;

typedef struct {
    char pad000[4];
    float f004;
    char pad008[0x11C - 8];
    float f11C;
    float f120;
    float f124;
    float f128;
    float f12C;
    float f130;
} StateDef;

typedef struct {
    char pad000[0x134];
    Vec4 *pos;
} PosLayout;

typedef struct {
    char pad000[0x20];
    StateDef *def;
    char pad024[0x38 - 0x24];
    int f038;
    char pad03C[0x50 - 0x3C];
    Vec4 f050;
    char pad060[0x150 - 0x60];
    float f150;
    char pad154[0x1A0 - 0x154];
    Vec4 f1A0;
    char pad1B0[4];
    float f1B4;
    char pad1B8[8];
    float f1C0;
    char pad1C4[0x240 - 0x1C4];
    Vec4 f240;
    char pad250[0x270 - 0x250];
    int f270;
    int f274;
    char pad278[0x294 - 0x278];
    float f294;
    int f298;
    char pad29C[0x2B0 - 0x29C];
    Vec4 f2B0;
    Vec4 f2C0;
    float f2D0;
    char pad2D4[0x324 - 0x2D4];
    float f324;
    char pad328[0x580 - 0x328];
    int f580;
    char pad584[0x590 - 0x584];
    Vec4 f590;
    Vec4 f5A0;
    Vec4 f5B0;
    char pad5C0[0x10];
    Vec4 f5D0;
    char pad5E0[0x20];
    Vec4 f600;
    char pad610[0x70];
    Vec4 f680;
    char pad690[0x760 - 0x690];
    float f760;
    char pad764[0x780 - 0x764];
    Vec4 f780;
    float f790;
    char pad794[0x7A8 - 0x794];
    float f7A8;
    float f7AC;
    float f7B0;
    char pad7B4[0x7D0 - 0x7B4];
    int f7D0;
    int f7D4;
    int f7D8;
    int f7DC;
    int f7E0;
    char pad7E4[8];
    float f7EC;
    char pad7F0[0x830 - 0x7F0];
    Vec4 f830;
    Vec4 f840;
    Vec4 f850;
    Vec4 f860;
    char pad870[0x20];
    int f890[8];
    Pair f8B0[3];
    int f8C8;
    int f8CC;
} StateWork;

typedef struct { long long v[4]; } P32;

typedef struct {
    char p0[0xE4];
    float z;
    float x;
} Pos;

typedef struct {
    int id;
    char p4[0x1C];
    Pos *pos;
    char p24[0x360 - 0x24];
    void *path;
    char p364[0xC];
    char kite[4];
    int route;
} PathOwner;

typedef struct {
    char pad0[0x40];
    Vec4 pos;
} GroundGeo;

typedef struct {
    char pad0[0x134];
    Vec4 *pos;
    char pad138[4];
    Vec4 *quat;
} LayoutPose;

typedef struct {
    char pad0[0x750];
    int mode;
    char pad754[0xFF0 - 0x754];
    int xFF0;
    char padFF4[4];
    char xFF8[8];
} Chr;

typedef struct {
    char pad0[0x14];
    float x14;
    char pad18[0xF4 - 0x18];
    float xF4;
    float xF8;
    float xFC;
    char pad100[0xC];
    float x10C;
    float x110;
} Param;

typedef struct {
    int x0;
    char pad4[0x1C];
    Param *x20;
    void *x24;
    char pad28[0x10];
    int x38;
    int x3C;
    int x40;
    char pad44[0xC];
    char x50;
    char pad51[0x5F];
    char xB0;
    char padB1[0x5F];
    char x110;
    char pad111[0x5F];
    char x170;
    char pad171[0x5F];
    char x1D0;
    char pad1D1[0x5F];
    Vec4 x230;
    Vec4 x240;
    Vec4 x250;
    int x260;
    char pad264[0x10];
    int x274;
    char pad278[0x24];
    float x29C;
    int x2A0;
    char pad2A4[0x40];
    int x2E4;
    char pad2E8[0x3C];
    float x324;
    char pad328[0x8];
    Vec4 x330;
    Vec4 x340;
    char pad350[0x230];
    int x580;
    char pad584[0x4];
    float x588;
    float x58C;
    Vec4 x590;
    Vec4 x5A0;
    Vec4 x5B0;
    Vec4 x5C0;
    Vec4 x5D0;
    Vec4 x5E0;
    char pad5F0[0x10];
    Vec4 x600;
    char pad610[0x4];
    int x614;
    char pad618[0x28];
    Vec4 x640;
    char pad650[0x30];
    Vec4 x680;
    char pad690[0xD4];
    int x764;
    char pad768[0x8];
    Vec4 x770;
    char x780;
    char pad781[0xF];
    float x790;
    char pad794[0x8];
    float x79C;
    float x7A0;
    int x7A4;
    float x7A8;
    float x7AC;
    float x7B0;
    char pad7B4[0x1C];
    char x7D0;
    char pad7D1[0x1B];
    char x7EC;
    char pad7ED[0x53];
    Vec4 x840;
    Vec4 x850;
    Vec4 x860;
} MoveKite;

typedef struct {
    float angle;
    float f04;
    float f08;
    float f0C;
    float f10;
    char pad14[0x1C - 0x14];
    float f1C;
    float f20;
    char pad24[0x30 - 0x24];
} MoveParam;

typedef union {
    float f;
    int i;
} FloatOrInt;

typedef struct { char pad0[0x134]; s128 *pos; char pad138[4]; s128 *rot; } LayoutClass;

typedef struct { char pad0[0x53B]; char col; } CharClass;

typedef struct { int x0; int x4; char pad8[4]; float xC; char pad10[4]; float x14; float x18; } Timer7D0;

typedef struct { char pad0[0x28]; float x28; float x2C; } Timer890;

typedef struct {
    int type; char pad4[0x10]; char frame[0x10]; int obj; char pad28[0x1C]; int x44;
    char pad48[0x48]; float x90; char pad94[0x260 - 0x94];
    int x260; int x264; int x268; int x26C; int x270; int x274; int x278; int x27C;
    char pad280[0x10]; float x290; char pad294[4]; float x298; char pad29C[4]; float x2A0;
    char pad2A4[0x1C]; float x2C0; float x2C4; float x2C8; float x2CC;
    char pad2D0[0x60]; s128 x330; char pad340[0x10]; s128 x350;
    char pad360[0x7B4 - 0x360]; float x7B4; char pad7B8[4]; int x7BC; char pad7C0[0x10];
    Timer7D0 t7D0; char pad7EC[0x890 - 0x7EC]; Timer890 t890;
} KiteWork;

typedef struct {
    char pad0[0x50];
    char frames[0xC];
    int fps;
} MotionResource;

typedef struct {
    char pad0[0x2C];
    float rate;
} MotionState;

typedef struct {
    char pad0[0x44];
    float speed;
} MotionCtrl;

typedef struct {
    char pad0[0x1C0];
    MotionState motion;
    char pad1F0[0xF50];
    MotionCtrl *ctrl;
} MotionClass;

typedef struct {
    char pad0[0x14];
    float x14;
    char pad18[0xDC - 0x18];
    float xDC;
} SheetParam;

typedef struct {
    unsigned int h;
    float x4;
    float x8;
    float xC;
    float x10;
    float x14;
} LayoutSheet;

typedef struct {
    unsigned int h;
    float x4;
} BaseSheet;

typedef struct {
    int type;
    char pad4[0x14];
    float x18;
    char pad1C[4];
    SheetParam *param;
    char pad24[0x31C - 0x24];
    float x31C;
    char pad320[0x470 - 0x320];
    char kite_layout[0x5F0 - 0x470];
    s128 pos;
    char pad600[0x7C0 - 0x600];
    float x7C0;
    char pad7C4[4];
    char surprised[0x800 - 0x7C8];
    char layout[0x10];
} SheetKiteWork;

typedef struct {
    char pad0[0x48];
    unsigned int *sheet;
} ScriptClass;

typedef union {
    s128 q;
    float f[4];
} VecQ;

typedef struct {
    char pad[0x20];
    s128 pos;
    float f30;
    short type;
    char pad36[0xA];
    float f40;
    char pad44[0xC];
    short s50;
    short s52;
} SObjNode;

typedef union { int i; short s; } IS;

typedef struct {
    char pad0[0x14];
    short type;
    char pad16[8];
    unsigned short flags;
    float height;
} GroundParam;

typedef struct {
    int a;
    float b;
    int c;
    int d;
} GeomArg;

typedef struct {
    char pad0[0x250];
    int state;
    char pad254[8];
    int kind;
    int mode;
    char pad264[4];
    int ready;
} MotionWork;

typedef struct {
    char pad0[0x258];
    int prevKind;
    int kind;
    char pad260[0x10];
    float timer;
    char pad274[4];
    int x278;
    int x27C;
    int x280;
    char pad284[4];
    int x288;
    int x28C;
    char pad290[0x4C];
    int x2DC;
    int x2E0;
    char pad2E4[0x38];
    int x31C;
    int x320;
} EnterWork;

typedef struct {
    char pad0[8];
    float x8;
    char padC[0x10];
    float x1C, x20, x24, x28, x2C;
    char pad30[0x10];
    float x40, x44, x48;
} SteerParam;

typedef struct {
    char pad0[0xC];
    float speedScale;
    char pad10[0x1C - 0x10];
    float x;
    float x0;
    float x1;
    float y0;
    float y1;
    float yFixed;
    float yFixed2;
    char pad38[0x4C - 0x38];
    float accel;
    char pad50[0x58 - 0x50];
    float turnMax;
    float turnAccel;
    float turnMax2;
    float turnAccel2;
} RunParam;

typedef struct {
    char pad0[0x2C];
    int interp;
    char pad30[0x34 - 0x30];
    RunParam *param;
    char pad38[0x274 - 0x38];
    float flag274;
    char pad278[0x27C - 0x278];
    float flag27C;
    char pad280[0x28C - 0x280];
    float flag28C;
    char pad290[0x2C4 - 0x290];
    float blend;
    float blendTarget;
    float ratio;
    float yScale;
    char pad2D4[0x2DC - 0x2D4];
    float lean;
    float turn;
    char pad2E4[0x2F0 - 0x2E4];
    union { float f; int i; } roll;
    float leanVel;
    float speed;
    char pad2FC[0x314 - 0x2FC];
    float side;
    float sideVel;
    float flag31C;
    char pad320[0x330 - 0x320];
    Vec4 vel;
    float maxSpeed;
} Runner;

typedef struct {
    char pad0[0x10];
    float dir;
    char pad14[0x50 - 0x14];
    float dot;
} RunInput;

typedef struct {
    char pad0[0x2C];
    int interp;
    char pad30[0x34 - 0x30];
    RunParam *param;
    char pad38[0x274 - 0x38];
    float flag274;
    char pad278[0x27C - 0x278];
    float flag27C;
    char pad280[0x28C - 0x280];
    float flag28C;
    char pad290[0x2C4 - 0x290];
    float blend;
    float blendTarget;
    float ratio;
    float yScale;
    char pad2D4[0x2DC - 0x2D4];
    float lean;
    float turn;
    char pad2E4[0x2F0 - 0x2E4];
    float roll;
    float leanVel;
    float speed;
    char pad2FC[0x314 - 0x2FC];
    float side;
    float sideVel;
    float flag31C;
    char pad320[0x330 - 0x320];
    Vec4 vel;
    float maxSpeed;
} Runner2;

typedef struct {
    char pad0[0x70];
    Vec4 base;
    Vec4 a;
    Vec4 b;
    Vec4 c;
} KiteTgt;

typedef struct {
    char pad0[0x20];
    void *obj;
    void *first;
    void *found;
    int self;
    int hasFirst;
    KiteTgt *tgt;
    char pad38[0x40 - 0x38];
    char p40[0xC0];
    char p100[0x60];
    char p160[0x60];
    char p1C0[0x60];
    void *cur;
    char pad224[0x230 - 0x224];
    Vec4 dir;
    Vec4 flat;
    int mode;
    char pad254[0x258 - 0x254];
    int kind;
    char pad25C[0x2A0 - 0x25C];
    Vec4 quat;
    Vec4 iquat;
    char pad2C0[0x320 - 0x2C0];
    int sel;
} AimWork;

typedef struct {
    char pad0[0x134];
    Vec4 *pos;
} AimLayout;

/* A small kite's parameters. xNNN fields are not understood yet. */
typedef struct SmallKiteParam {
    float x000;
    char pad004[0x4];
    float x008;
    float x00C;
    float x010;
    float x014;
    char pad018[0x4];
    float x01C;
    float x020;
    float x024;
    float x028;
    char pad02C[0x4];
    char x030[0x10];
    Vec4 x040;
    Vec4 x050;
    float x060;
    char pad064[0xC];
    float x070;
    char pad074[0xC];
    float x080;
    float x084;
    float x088;
    char pad08C[0x4];
    float x090;
    float x094;
    float x098;
    float x09C;
    float x0A0;
    float x0A4;
    float x0A8;
    float x0AC;
    float x0B0;
    float x0B4;
    float x0B8;
    char pad0BC[0x4];
    Vec4 x0C0;
    float x0D0;
    float x0D4;
    float x0D8;
    char pad0DC[0x4];
    float x0E0;
    float x0E4;
    float x0E8;
    float x0EC;
    float x0F0;
    float x0F4;
    float x0F8;
    float x0FC;
    float x100;
    float x104;
    int x108;
    char pad10C[0x8];
    float x114;
    float x118;
    char pad11C[0x8];
    float x124;
    float x128;
    float x12C;
    float x130;
    char pad134[0xC];
} SmallKiteParam;

/* A small kite's work area. xNNN fields are not understood yet. */
typedef struct SmallKite {
    int type;
    int x004;
    int x008;
    char pad00C[0x8];
    char x014[0xC];
    SmallKiteParam *param;
    int x024;
    int x028;
    char *x02C;
    char pad030[0x4];
    char *x034;
    int x038;
    int x03C;
    int x040;
    int x044;
    int x048;
    char pad04C[0x4];
    Vec4 x050;
    char pad060[0x30];
    float x090;
    char pad094[0xC];
    float x0A0;
    char pad0A4[0xC];
    char x0B0[0x60];
    char x110[0x40];
    float x150;
    char pad154[0x4];
    float x158;
    char pad15C[0x14];
    char x170[0x40];
    float x1B0;
    char pad1B4[0x4];
    float x1B8;
    float x1BC;
    char pad1C0[0x10];
    char x1D0[0x48];
    float x218;
    char pad21C[0x14];
    Vec4 x230;
    Vec4 x240;
    char x250[0x10];
    int x260;
    char pad264[0x4];
    int x268;
    int x26C;
    int x270;
    int x274;
    int x278;
    int x27C;
    char pad280[0x4];
    int x284;
    int x288;
    float x28C;
    float x290;
    float x294;
    float x298;
    int x29C;
    Vec4 x2A0;
    char x2B0[0x4];
    char x2B4[0x4];
    int x2B8;
    float x2BC;
    char x2C0[0x4];
    char x2C4[0x4];
    int x2C8;
    float x2CC;
    Vec4 x2D0;
    Vec4 x2E0;
    float x2F0;
    float x2F4;
    float x2F8;
    int x2FC;
    float x300;
    float x304;
    float x308;
    float x30C;
    float x310;
    float x314;
    float x318;
    float x31C;
    int x320;
    float x324;
    char pad328[0x8];
    Vec4 x330;
    Vec4 x340;
    Vec4 x350;
    void *x360;
    char pad364[0xC];
    char x370[0x4];
    int x374;
    char pad378[0x8];
    char x380[0x20];
    char x3A0[0x60];
    long long x400;
    long long x408;
    long long x410;
    long long x418;
    char x420[0x3C];
    int x45C;
    char pad460[0x10];
    char x470[0xB8];
    int x528;
    char pad52C[0x34];
    char x560[0x20];
    int x580;
    int x584;
    float x588;
    float x58C;
    Vec4 x590;
    Vec4 x5A0;
    Vec4 x5B0;
    char pad5C0[0x10];
    Vec4 x5D0;
    Vec4 x5E0;
    Vec4 x5F0;
    Vec4 x600;
    int x610;
    int x614;
    long long x618;
    Vec4 x620;
    long long x630;
    long long x638;
    char x640[0x8];
    long long x648;
    long long x650;
    long long x658;
    Vec4 x660;
    long long x670;
    long long x678;
    Vec4 x680;
    char pad690[0x10];
    char x6A0[0x10];
    char x6B0[0x10];
    char x6C0[0x10];
    char x6D0[0x10];
    char x6E0[0x20];
    char x700[0x30];
    Vec4 x730;
    float x740;
    char pad744[0x4];
    float x748;
    float x74C;
    float x750;
    char pad754[0xC];
    float x760;
    int x764;
    char pad768[0x8];
    char x770[0x10];
    Vec4 x780;
    int x790;
    int x794;
    int x798;
    float x79C;
    float x7A0;
    int x7A4;
    int x7A8;
    char pad7AC[0x4];
    int x7B0;
    int x7B4;
    int x7B8;
    int x7BC;
    float x7C0;
    int x7C4;
    char x7C8[0x8];
    char x7D0[0x18];
    float x7E8;
    char pad7EC[0x14];
    char x800[0x20];
    char x820[0x70];
    char x890[0x40];
    float x8D0;
    float x8D4;
    char pad8D8[0x8];
    char x8E0[0x30];
} SmallKite;

/* The work area of the small kite in the minotaur fight. xNNN fields are not understood yet. */
typedef struct MinoKite {
    char pad000[0x14];
    int x014;
    char pad018[0x8];
    void *x020;
    char *x024;
    int x028;
    int x02C;
    int x030;
    char *x034;
    char pad038[0x8];
    char x040[0x120];
    char x160[0x30];
    char x190[0x14];
    float x1A4;
    char pad1A8[0x8];
    float x1B0;
    char pad1B4[0x6C];
    char *x220;
    char pad224[0xC];
    char x230[0x20];
    int x250;
    int x254;
    int x258;
    int x25C;
    int x260;
    int x264;
    char pad268[0x4];
    int x26C;
    float x270;
    float x274;
    int x278;
    float x27C;
    float x280;
    float x284;
    float x288;
    float x28C;
    float x290;
    char pad294[0xC];
    char x2A0[0x10];
    char x2B0[0x10];
    Vec4 x2C0;
    float x2D0;
    float x2D4;
    float x2D8;
    float x2DC;
    Vec4 x2E0;
    Vec4 x2F0;
    Vec4 x300;
    Vec4 x310;
    int x320;
    char pad324[0xC];
    Vec4 x330;
    float x340;
    char pad344[0xC];
} MinoKite;

int BatInitFunc(float *pos, void *a1, void *a2, SpawnParam *p, int force);
void nico_SmallKiteStart(void);
void nico_SmallKiteSpecialStart(void);
void nico_SmallKiteAdvertiseStart(void);
void *KiteGroundInitFunc(s128 *pos, float *rot, void *layout, GroundParam *p, int flag);
int KiteInitFunc(float *pos, void *a1, void *a2, SpawnParam *p, int force);
void nico_SmallKiteMinoStart(void);

#endif
