#ifndef GAMECORE_DEATH_TENTACLE_H
#define GAMECORE_DEATH_TENTACLE_H

#include "common.h"

typedef struct { char pad[0x190]; float dt; } GcGlobal;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) TrackVec;

typedef struct {
    TrackVec points[10];
    int count;
    float rate;
    char unknownA8[8];
} Track;

typedef struct {
    Track tracks[3];
    TrackVec unknown210;
    TrackVec unknown220;
    TrackVec unknown230;
    int unknown240;
    int unknown244;
} TrackSet;

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) ActorVec;

typedef struct { ActorVec r[4]; } Mtx;

typedef struct { ActorVec pos; char pad10[0x10]; int count; char *geo; } Src;

typedef struct {
    char pad0[0x88];
    int x88, x8C, x90, x94, x98, x9C;
    ActorVec quat;
    ActorVec pos;
    ActorVec up;
    ActorVec org;
    ActorVec top;
} Actor;

typedef union {
    float f[4];
    s128 q;
} Vec4F;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef union {
    struct {
        float x, y, z, w;
    } f;
    s128 q;
} StripVec;

typedef struct {
    char *tbl[2];
    int rows;
    int cols;
    int cur;
} Mesh;

typedef struct { char c[0x40]; } Cell;

typedef struct {
    char pad0[4];
    char *model;
    char pad8[0x10 - 0x8];
    int mode;
    void *seg[8];
    void *anim;
    char pad38[0x84 - 0x38];
    int limit;
} Worm;

typedef struct {
    char pad0[8];
    int owner;
    char padC[0x38 - 0xC];
    int state;
    int state2;
    float f40;
    char pad44[4];
    float f48;
    char pad4C[4];
    s128 pos;
    Vec dir;
    float *pts;
    float *prev;
    char pad78[0x84 - 0x78];
    int count;
    char pad88[0x94 - 0x88];
    float fA;
    int iB;
    float fC;
    char pad_a0[0x1A4 - 0xA0];
    float f1A4;
    char pad1A8[0x254 - 0x1A8];
    float f254;
    char pad258[0x304 - 0x258];
    float f304;
    char pad308[0x310 - 0x308];
    s128 q310;
    char pad320[0x320 - 0x320];
    s128 q320;
    char pad330[0x340 - 0x330];
    int g340;
    char pad344[0x350 - 0x344];
    float f350;
    float f354;
} Ribbon;

typedef struct {
    float f[4];
} Color __attribute__((aligned(16)));

typedef struct 
{
    char pad0[0x10];
    int f10;
    int f14;
    char pad18[0x1C - 0x18];
    int f1C;
    char pad20[0x48 - 0x20];
    int f48;
    char pad4C[0x50 - 0x4C];
    int f50;
} Def;

typedef struct 
{
    int f0;
    Def *f4;
    int f8;
    int fC;
    int f10;
    int f14[7];
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    float f44;
    int f48;
    int f4C;
    s128 f50;
    s128 f60;
    s128 *f70;
    s128 *f74;
    int f78;
    float f7C;
    int f80;
    int f84;
    char pad88[0xB0 - 0x88];
    Vec4 fB0;
    Vec4 fC0;
    s128 fD0;
    char padE0[0xF0 - 0xE0];
    Vec4 fF0;
    char pad100[0x350 - 0x100];
    float f350;
    char pad354[0x370 - 0x354];
    s128 f370;
    char pad380[0x384 - 0x380];
    int f384;
} Trail;

typedef struct Seg {
    char pad0[0x370];
    s128 f370;
    struct Seg *f380;
    int f384;
} Seg;

typedef struct {
    char pad0[0x20];
    union { float f; int i; } uv[4];
    char pad30[0x30 - 0x30];
} Vtx;

typedef struct {
    char pad0[0x14];
    int f14;
    int f18;
    int f1C;
    char pad20[0x30 - 0x20];
    Vec4 f30;
    int f40;
    float *f44;
    Vtx *f48;
    int f4C;
    char pad50[0x54 - 0x50];
    Seg *f54;
    int f58;
} Ctl;

typedef struct {
    int f0;
} ScrObj;

typedef struct 
{
  int a;
  int b;
} Pair;

typedef struct 
{
  s128 pos;
  int target;
  int kind;
  int pad18;
  int pad1C;
  int dmg;
  void *work;
  char pad28[8];
  s128 interest;
  int cnt;
  int buf;
  int pad48;
  Pair pr;
  int pad54;
  int pad58;
  char pad5C[4];
} Tentacle;

typedef struct {
    char pad0[0x50];
    int count;
} MeshCount;

typedef struct {
    int unk0;
    MeshCount *mesh;
    char pad8[0xC];
    void *objs[1];
} MeshSet;

typedef struct {
    char pad0[0x58];
    int ready;
} BossCore;

typedef struct {
    char pad0[4];
    BossCore *core;
    char pad8[0x384 - 8];
    int state;
} BossWork;

int is_LwsOrientObj(void *arg0);
void CreateDeathTentacle(int target);
int CheckDeathTentacle(void);
int AI_GetDeathTentWorkSize(void *arg0, int arg1);
void GetMeshObjInfo(void *arg0, int arg1, int arg2);
int AI_GetBaseWorkSize(int arg0, int arg1);

#endif
