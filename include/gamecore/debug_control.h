#ifndef GAMECORE_DEBUG_CONTROL_H
#define GAMECORE_DEBUG_CONTROL_H

#include "gc_global.h"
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

extern PadData padManagerData;
extern char rootPtn[];

#ifdef TARGET_PC
#include <stdarg.h>
#else
typedef char *va_list;
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
#endif

#endif
