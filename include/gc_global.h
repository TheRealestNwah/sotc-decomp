#ifndef GC_GLOBAL_H
#define GC_GLOBAL_H

#include "port.h"

/* The game core's global state (gcGlobalVar, set up by GAMECORE initgc.c): clocks, object groups and shared
 * settings. Fields are named by offset where their use isn't known yet. */

/* Object types, the index of objGroups and collisionGroups (ObjCharacter's type). */
#define OBJ_PLAYER 2
#define OBJ_HORSE 3
#define OBJ_BOSS 4

typedef struct {
    EE_LONG start;
    EE_LONG end;
} GcTickPair;

/* Three clocks run side by side: real time, game time, which stops while the game is paused, and anime time, which
 * also runs at animeRatio. Ticks are TCount values, the floats are seconds. */
typedef struct {
    unsigned EE_LONG count; /* 0x0: frame counter (TCount or the dummy count) */
    EE_LONG tick8; /* 0x8 */
    GcTickPair ticks[15]; /* 0x10: task start/end times */
    EE_LONG tick100; /* 0x100 */
    EE_LONG realTicks; /* 0x108: since realStart */
    EE_LONG lastRealTicks; /* 0x110 */
    EE_LONG realStart; /* 0x118 */
    EE_LONG realBase; /* 0x120: ticks before realStart */
    EE_LONG gameTicks; /* 0x128: the same for game time */
    EE_LONG lastGameTicks; /* 0x130 */
    unsigned EE_LONG gameStart; /* 0x138 */
    EE_LONG gameBase; /* 0x140 */
    EE_LONG animeTicks; /* 0x148: the same for anime time */
    EE_LONG lastAnimeTicks; /* 0x150 */
    unsigned EE_LONG animeStart; /* 0x158 */
    EE_LONG animeBase; /* 0x160 */
    float realTime; /* 0x168 */
    float lastRealTime; /* 0x16C */
    float realDelta; /* 0x170: length of the frame */
    float realRate; /* 0x174: frames per second */
    float gameTime; /* 0x178 */
    float lastGameTime; /* 0x17C */
    float gameDelta; /* 0x180 */
    float gameRate; /* 0x184 */
    float animeTime; /* 0x188 */
    float lastAnimeTime; /* 0x18C */
    float animeDelta; /* 0x190 */
    float animeRate; /* 0x194 */
    int timeScale; /* 0x198 */
    float timeRatio; /* 0x19C */
    float animeRatio; /* 0x1A0: current anime time scale ratio */
    float animeSpeed; /* 0x1A4: change per second toward animeTarget */
    float animeTarget; /* 0x1A8 */
    int pause; /* 0x1AC: PauseGame bits */
    EE_LONG frames; /* 0x1B0 */
    char pad1B8[0x8];
    float packetUsed; /* 0x1C0 */
    int particles; /* 0x1C4 */
    char resourceInfo[0x60]; /* 0x1C8 */
    int collisionGroups[18]; /* 0x228: by object type, the collision that type hits */
    int grp270; /* 0x270: groups of objects */
    int grp274;
    int grp278;
    int grp27C;
    int grp280;
    int grp284;
    int grp288[8];
    int objGroups[17]; /* 0x2A8: the objects of each type */
    int grp2EC[4]; /* 0x2EC */
    int grp2FC;
    int grp300;
    int grp304;
    void *ptn; /* 0x308: memory partition for script objects */
    int stage; /* 0x30C */
    int aiPaused; /* 0x310 */
    int button[10]; /* 0x314: the player's control buttons, by action */
    char pad33C[0x4];
    float cameraPos[4]; /* 0x340 */
    float lastCameraPos[4]; /* 0x350 */
    float cameraDir[4]; /* 0x360 */
    float viewPos[4]; /* 0x370: of the main camera */
} __attribute__((aligned(16))) GcGlobalVar;

extern GcGlobalVar gcGlobalVar;

#endif /* GC_GLOBAL_H */
