#ifndef MOTION_CLASS_H
#define MOTION_CLASS_H

/* A motion's definition, as GAMECORE code sees it. MANAGER character_class.h has the parts MANAGER uses. */
typedef struct {
    char pad0[0x14];
    unsigned int hangPoints; /* 0x14: dld reference, for the player's hands */
    char pad18[0x2C];
    unsigned char slowFrames; /* 0x44: how long nico_timeSlow and nico_timeResume take */
    unsigned char resumeFrames;
    char pad46[0xA];
    unsigned int resource; /* 0x50: dld reference */
    char pad54[0x8];
    int framesPerSecond; /* 0x5C */
    char pad60[0x8];
    unsigned int flags68; /* 0x68 */
    unsigned int flags6C; /* 0x6C */
    char pad70[0x4];
    int turnSpeed; /* 0x74: degrees */
    float turnTime; /* 0x78 */
    char pad7C[0x34];
    float gripRate; /* 0xB0: change of the player's grip per second */
    float hpRate; /* 0xB4: change of the health per second */
    float diveRate; /* 0xB8: gripRate under water */
    float speedParams[3]; /* 0xBC: for MotSpdCtrl */
} MotionDef;

/* GetAnimationClass: what an object plays. A character has it at anim. */
typedef struct {
    MotionDef *motion;
    MotionDef *prevMotion;
    float frame; /* 0x8 */
    float prevFrame;
    char pad10[0x8];
    float totalFrames; /* 0x18 */
    float rate; /* 0x1C */
    char pad20[0x8];
    float stretch; /* 0x28: ratio to the motion's own length */
    float inverseStretch; /* 0x2C */
} MotionState;

#endif /* MOTION_CLASS_H */
