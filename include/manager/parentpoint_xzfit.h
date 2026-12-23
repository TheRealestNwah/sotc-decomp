#ifndef MANAGER_PARENTPOINT_XZFIT_H
#define MANAGER_PARENTPOINT_XZFIT_H

#include "manager/rootfitting.h"

/* MANAGER root dynamics following a parent point, parentpointxzfit (src/xff/MANAGER/parentpoint_xzfit.c). */

/* A geometry pointer as far as this file reads it. */
typedef struct FitGeometry {
    char x0[0x4C];
    int x4C;
} FitGeometry;

/* The parent node a character follows. attr is a DLD handle to its flags word. */
typedef struct ParentNode {
    char x0[0xC];
    unsigned int attr;
} ParentNode;

/* A character object's class data (GetCharacterClass), as far as this file uses it. */
typedef struct FitCharacter {
    char x0[0x30];
    Vec4 velocity;
    char x40[0x80];
    char ground[0x64];
    int x124;
    char x128[0xC];
    Vec4 *rootPos;
    Vec4 *prevPos;
    Vec4 *rootQuat;
    char x140[0x80];
    ParentNode *x1C0;
    char x1C4[0x1AC];
    short x370;
    char x372[0x6A];
    float x3DC;
    char x3E0[0x4];
    float x3E4;
    char x3E8[0x24];
    float x40C;
    char x410[0xB0];
    char finder[0x10];
    char x4D0[0x61];
    signed char x531;
    char x532[0x19E];
    Vec4 x6D0;
    char x6E0[0x20];
    char x700[0x38C];
    int (*xA8C)(void *, FitGeometry *);
    signed char xA90;
    char xA91[0x2F];
    char xAC0[0x4C];
    int xB0C;
    char xB10[0x20];
    Vec4 xB30;
    Vec4 xB40;
    char xB50[0xC0];
    char xC10[0x20];
    int (*xC30)(FitGeometry *);
    char xC34[0x1CC];
    Vec4 xE00;
    char xE10[0x10];
    char colDB[0x14];
    float xE34;
    char *xE38;
    char xE3C[0xB4];
    FitGeometry xEF0;
    char xF40[0x30];
    FitGeometry xF70;
} FitCharacter;

void parentpointxzfit(int id, float *vel, float t, float unused, float dt);
void motrootdyn_startparentpointxzfit_from_pendulum(void *a, FitCharacter *c, void *keep);
void motrootdyn_startparentpointxzfit(void *a, FitCharacter *c, Vec4 *target);
void motrootdyn_startparentpointxzfit_from_falldown(void *actor, FitCharacter *c, Vec4 *target);
void motrootdyn_startparentpointxzfit_from_xzfit(void *a, FitCharacter *c, Vec4 *target);
void motrootdyn_startparentpointxzfit_from_xz(void *m, FitCharacter *c, Vec4 *target);

#endif /* MANAGER_PARENTPOINT_XZFIT_H */
