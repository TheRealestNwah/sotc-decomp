#ifndef GAMECORE_DEBUG_CONTROL_H
#define GAMECORE_DEBUG_CONTROL_H

#include "common.h"

/* Quadword vector views; which one a function uses changes its code. */
typedef union { s128 q; float f[4]; } V4u;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { float f[4]; } __attribute__((aligned(16))) V4f;
typedef float V4arr[4] __attribute__((aligned(16)));

typedef struct { int pad[16]; } KPrintfContext;
typedef struct {
    float x;
    float y;
    float z;
    char pad0C[0x40 - 0xC];
} KPrintfContext3D;

/* A queued on-screen message; font doubles as the motion turn request's kind. */
typedef struct {
    float x;
    float y;
    float z;
    float alpha;
    char text[0x10];
    union { int i; short s; } font;
    char pad24[0x30 - 0x24];
} __attribute__((aligned(8))) Message;

typedef struct {
    char pad000[0xD0];
    long startTime;
    long endTime;
    char pad0E0[0x168 - 0xE0];
    float time;
    char pad16C[0x170 - 0x16C];
    float dt; /* also the game speed */
    char pad174[0x180 - 0x174];
    float frame;
    char pad184[0x22C - 0x184];
    int x22C;
    char pad230[0x2B8 - 0x230];
    char group[0x54];
    int stage;
} GcGlobal;

typedef struct {
    unsigned int trg;
    int f4;
    int f8;
    char pad00C[0x54 - 0xC];
    unsigned char rx;
    unsigned char ry;
    unsigned char lx;
    unsigned char ly;
    char pad058[0xF98 - 0x58];
    int trig;
    int f9C;
    int fA0;
    char padFA4[0xFEE - 0xFA4];
    unsigned char rx2;
    unsigned char ry2;
} PadData;

extern GcGlobal gcGlobalVar;
extern PadData padManagerData;
extern char rootPtn[];

typedef char *va_list;
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))

#endif
