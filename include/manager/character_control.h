#ifndef MANAGER_CHARACTER_CONTROL_H
#define MANAGER_CHARACTER_CONTROL_H

/* MANAGER character control (src/xff/MANAGER/character_control.c): turns the pad, a script or the
 * AI into a character's control data, and runs the motion rules that read it. */

#include "common.h"

typedef union {
    struct {
        float x, y, z, w;
    } v;
    float f[4];
    s128 q;
} Vec4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec;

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
    unsigned long flags;
} CtrlInput;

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
    long scriptBits;
    long outsideBits;
    ScriptControlButtonCallBack button;
    int x1EC;
} Ctrl;

typedef struct {
    float x0[4];
    char pad10[0x20];
    float x30[4];
    float x40[4];
    char pad50[0x20];
    float x70[4];
    char pad80[8];
    float x88;
} CtrlBody;

typedef struct {
    int type;
    char pad4[0xC];
    char ground[0x50];
    int kind;
} CtrlDamage;

typedef struct {
    int x0;
    float x4;
    float x8;
} CharFD0;

/* A character object's class data (GetCharacterClass), as far as this file uses it. */
typedef struct {
    char pad0[0x124];
    int x124;
    char pad128[0xC];
    void *position;
    char pad138[0x4];
    Vec4 *rotation;
    char pad140[0x5C];
    CtrlBody *body;
    char pad1A0[0x20];
    void *x1C0;
    char pad1C4[0x18];
    float x1DC;
    char pad1E0[0x20];
    CtrlDamage damage;
    char pad264[0xF8];
    signed char x35C;
    signed char x35D;
    signed char x35E;
    signed char x35F;
    char pad360[0x1];
    signed char x361;
    signed char x362;
    char pad363[0xD];
    short x370;
    char pad372[0xA2];
    int x414;
    char pad418[0x20];
    void *x438;
    char pad43C[0x74];
    float x4B0[4];
    char pad4C0[0x58];
    float x518;
    float x51C;
    float x520;
    char pad524[0x5];
    signed char x529;
    signed char x52A;
    char pad52B[0x5];
    signed char x530;
    signed char x531;
    char pad532[0x3];
    signed char x535;
    char pad536[0x1];
    signed char x537;
    char pad538[0x1];
    signed char x539;
    char pad53A[0x6];
    float x540[4];
    char pad550[0x74];
    float x5C4;
    float x5C8;
    char pad5CC[0xC];
    float x5D8;
    float x5DC;
    signed char x5E0;
    signed char x5E1;
    signed char x5E2;
    char pad5E3[0x2D];
    int x610;
    char pad614[0x10];
    float x624;
    char pad628[0x48];
    int x670;
    char pad674[0x8];
    float x67C;
    long x680;
    char pad688[0x4];
    int x68C;
    long x690;
    long x698;
    char pad6A0[0x14];
    float x6B4;
    float x6B8;
    float x6BC;
    float x6C0;
    char pad6C4[0x8C];
    unsigned int *orients;
    unsigned int *prevOrients;
    char pad758[0x8];
    Ctrl ctrl;
    int target;
    char pad954[0xC];
    int controller;
    char pad964[0xC];
    char ground[0x34];
    char pad9A4[0xC];
    int x9B0;
    char pad9B4[0xC];
    float deadZone;
    signed char x9C4;
    signed char x9C5;
    char pad9C6[0x2];
    void (*x9C8)(int);
    void (*x9CC)(int, Ctrl *);
    char pad9D0[0x54];
    signed char xA24;
    char padA25[0x6F];
    signed char xA94;
    signed char xA95;
    char padA96[0x195];
    signed char xC2B;
    char padC2C[0x6C];
    ScriptControlButtonCallBack pendingButton;
    char padCB4[0x138];
    int xDEC;
    char padDF0[0x80];
    int xE70;
    char padE74[0x14];
    float xE88;
    char padE8C[0x44];
    int xED0;
    char padED4[0x8];
    float xEDC;
    char padEE0[0x8];
    float xEE8;
    char padEEC[0x4];
    char xEF0[0x10];
    char padF00[0x3C];
    int xF3C;
    long xF40;
    float xF48;
    float xF4C;
    float xF50;
    char padF54[0x1C];
    char xF70[0x10];
    char padF80[0x3C];
    int xFBC;
    char padFC0[0x10];
    CharFD0 xFD0;
    char padFDC[0x94];
    int x1070;
    char pad1074[0x32];
    signed char x10A6;
    char pad10A7[0x1D];
    float x10C4;
    char pad10C8[0x4];
    float x10CC;
    char pad10D0[0x14];
    int x10E4;
    char pad10E8[0x34];
    void *x111C[1];
} CtrlCharacter;

void InitGazeAddChannelDef(int *g, int res);
int PredictMotionOrientByScriptCtrl(int chr, int state);
void ChangeCharacterObjControlTarget(int obj, int target);
void ChangeCharacterObjControlledTarget(int obj, int controller, void *ground, int arg3);
int CheckControlDef(int obj, CtrlCharacter *c, Ctrl *ctrl, unsigned int *reference);
int CheckControlDefByStatus(void *status, unsigned int *reference);
void CharaCtrlResetCtrlStatus(int obj);
void CharaCtrlResetAllScriptCtrlStatus(int obj);
void CharaCtrlSetScriptCtrlStatus(int obj, int bit);
void CharaCtrlResetScriptCtrlStatus(int obj, int bit);
void CharaCtrlResetPlayableCtrlStatus(int obj);
void CharaCtrlSetOutsideScriptCtrlStatus(int obj, int bit);
int CheckParentCharOrLwsOrient(int self, int obj);
void *IsParentCharOrLwsOrient(int obj);
int checkScriptControlDef(long flags, void *def, int val);

#endif
