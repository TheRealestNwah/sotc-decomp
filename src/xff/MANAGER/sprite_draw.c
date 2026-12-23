/* Draws screen rectangles straight through GS registers, one pixel per unit. */

#include "port.h"

typedef unsigned EE_LONG u64;

#define SPRITE 6
#define TEXTURED (1 << 4)
#define BLENDED (1 << 6)
#define UV_COORDINATES (1 << 8)
#define SET_RGBA(r, g, b, a) \
    gsReg(1, (u64)(r) | ((u64)(g) << 8) | ((u64)(b) << 16) | ((u64)(a) << 24) | ((u64)0x3F800000 << 32))
#define SET_XYZ(x, y, z)                                                                                  \
    gsReg(4, (u64)(((x) << 4) + 0x8000) | ((u64)(((y) << 4) + 0x8000) << 16) | ((u64)(z) << 32) | \
                 ((u64)0xFF00 << 48))
#define SET_UV(u, v) gsReg(3, (u64)(u) | ((u64)(v) << 16))

extern void gsReg(int, u64);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif

void spriteDraw(int x, int y, int w, int h, int z, int u0, int v0, int u1, int v1, int r, int g, int b, int a)
{
    gsReg(0, SPRITE | TEXTURED | BLENDED | UV_COORDINATES);
    SET_RGBA(r, g, b, a);
    SET_UV(u0 << 4, v0 << 4);
    SET_XYZ(x, y, z);
    SET_UV(u1 << 4, v1 << 4);
    SET_XYZ(x + w, y + h, z);
}

/* The same with texture coordinates in sixteenths of a texel. */
void spriteDrawUVSensitive(int x, int y, int w, int h, int z, int u0, int v0, int u1, int v1, int r, int g, int b,
                           int a)
{
    gsReg(0, SPRITE | TEXTURED | BLENDED | UV_COORDINATES);
    SET_RGBA(r, g, b, a);
    SET_UV(u0, v0);
    SET_XYZ(x, y, z);
    SET_UV(u1, v1);
    SET_XYZ(x + w, y + h, z);
}

void spriteDrawNoTex(int x, int y, int w, int h, int z, int r, int g, int b, int a)
{
    gsReg(0, SPRITE | BLENDED | UV_COORDINATES);
    SET_RGBA(r, g, b, a);
    SET_XYZ(x, y, z);
    SET_XYZ(x + w, y + h, z);
}
