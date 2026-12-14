#ifndef GAMECORE_INITGCCHARTEST_H
#define GAMECORE_INITGCCHARTEST_H

#include "common.h"

/* GAMECORE game task setup (src/xff/GAMECORE/initgcchartest.c): initgcchartest
 * starts the script task that creates the per-frame game tasks (display, wind,
 * particles, cameraman manager, fog colour, object geometry ordering). Structs
 * are padded views: only the fields the group reads are named. */

/* The view of gcGlobalVar this file uses. The tasks store their start and end
 * times (iosGetTCountExtension) in the t* fields. */
typedef struct {
    char pad0[0x30];
    long t30;
    long t38;
    char pad40[0x10];
    long t50;
    long t58;
    long t60;
    long t68;
    long t70;
    long t78;
    char pad80[0x20];
    long tA0;
    long tA8;
    char padB0[0x170 - 0xB0];
    float f170;
    char pad174[4];
    float f178;
    char pad17C[4];
    float dt;
    float scale;
    char pad188[0x228 - 0x188];
    char v228[4];
    char v22C[4];
    char v230[0x10];
    char v240[4];
    char v244[0x270 - 0x244];
    char v270[4];
    char v274[4];
    char v278[4];
    char v27C[4];
    char v280[4];
    char v284[4];
    char v288[0x2AC - 0x288];
    char v2AC[0x308 - 0x2AC];
    void *ptn308;
} GcTaskGlobals;

/* A layout class, as testGetCamPos reads it. */
typedef struct {
    char pad0[0x134];
    s128 *pos;
    char pad138[0x20];
    void *matrix;
} GcLayoutClass;

void *testGetCamPos(s128 *pos, void *matrix);
void st_defaultAI(void);
void nico_kimurateststart(void);
void nico_clothdrive(void);
int nico_individualClothOverSurfDetectFunc(char *p, void *pos);
void *getCullingScreenSize(void);
void *getScissoringScreenSize(void);
void *getPlayerAliveInPauseFlag(void);
void nico_defaultAI(void);
void nico_volatileDefaultAI(void);
void nico_deleteMyself(void *character);
void nico_ResetScriptCtrlAI(void);
void *initgcchartest(void);

#endif /* GAMECORE_INITGCCHARTEST_H */
