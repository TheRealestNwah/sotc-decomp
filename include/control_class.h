#ifndef CONTROL_CLASS_H
#define CONTROL_CLASS_H

#include "port.h"

/* What moves a character: the pad, a script or the AI (ObjCharacter's control). MANAGER character_control.c runs it,
 * GAMECORE scripts write to it. */

/* The stick and buttons of one frame. Each button has a pressed, held, held time, released and last
 * held time field, named by offset. */
typedef struct {
    float level;
    float y;
    float x;
    int mode;
    float dir[4];
    int trigger20;
    int on24;
    float hold28;
    int release2C;
    float last30;
    int trigger34;
    int on38;
    float hold3C;
    int release40;
    float last44;
    int trigger48;
    int on4C;
    float hold50;
    int release54;
    float last58;
    int trigger5C;
    int on60;
    float hold64;
    int release68;
    float last6C;
    int on70;
    float hold74;
    unsigned EE_LONG flags;
} CtrlInput; /* 0x80 bytes */

/* What the character is doing, in its own frame. */
typedef struct {
    int turning;
    float turn;
    char pad8[0x8];
    float x10[4];
    float x20[4];
    float x30[4];
    float x40;
    float x44;
    float x48;
    float x4C;
    float velocity[4];
    float x60[4];
    float x70;
    float x74;
    char pad78[0x8];
    float wind[4];
    float windDir[4];
    float xA0;
    int xA4;
    int xA8;
    float xAC;
    float xB0;
    char padB4[0x4];
    float xB8;
    int xBC;
} __attribute__((aligned(8))) CtrlState;

/* A script control button: its state bit and what to call. */
typedef struct {
    int w[7];
} ScriptControlButtonCallBack;

typedef struct {
    CtrlInput now;
    CtrlInput prev;
    CtrlState state;
    EE_LONG scriptBits; /* 0x1C0: script controls that are on, one bit each */
    EE_LONG outsideBits; /* 0x1C8: the same, set by CharaCtrlSetOutsideScriptCtrlStatus */
    ScriptControlButtonCallBack button;
    int x1EC;
} CharaControl;

#endif /* CONTROL_CLASS_H */
