#ifndef GAMECORE_MEMORY_CARD_SCRIPT_H
#define GAMECORE_MEMORY_CARD_SCRIPT_H

#include "port.h"

/* One save slot of the card's main data. The long members keep it 8-byte aligned. */
typedef struct {
    char pad00[0xC];
    int state; /* 1 when the slot holds a save */
    char pad10[8];
    signed char place;
    char pad19[0x13];
    int status;
    int area;
    int loop;
    int pad38;
    int rate;
    EE_LONG time[11];
} Slot;

/* The work area of the save and load menus, shared with the card access thread. */
typedef struct {
    int busy;
    int step; /* the access thread's command */
    int status[2]; /* per port */
    int request; /* set by the access thread when the set of cards changes */
    int mask; /* bit per port with a card */
    int x18;
    int timer; /* set by the access thread when a command is done */
    int result; /* 1 after a successful load or save */
    int shift; /* port in use, -1 before one is chosen */
    int slotNo;
    union { int i; float f; } percent;
    int hasBoth;
    int x34;
    int free; /* start of the 0x6C8-byte main data buffer */
    int pad3C[0x35];
    Slot slot[10];
    signed char *scriptParam;
} McWork;

typedef struct {
    int pad0;
    int hash;
    int pad8;
    int value;
    int flags;
    int id;
} PartsParam;

typedef struct {
    PartsParam *param;
    char pad04[0x10];
    float alpha;
    unsigned int low : 30;
    unsigned int mode : 2;
} Parts;

typedef struct {
    int pad0;
    Parts *parts;
    unsigned int kind : 4;
    unsigned int num : 10;
    unsigned int rest : 18;
    char pad0C[0x2C];
    unsigned int lo : 11;
    int select : 10;
    unsigned int hi : 11;
    char pad3C[8];
} Layer;

typedef struct {
    int pad0;
    Layer *layer;
    int pad8;
    int current;
    int pad; /* trigger buttons */
    char pad14[0x14];
    void (*exec)(void *, float, int, int, int);
    void (*draw)(void *);
} SpriteMenu;

typedef struct {
    signed char area;
    signed char place;
    signed char mode;
    char pad3[5];
    float x, y, z;
    float px, py, pz; /* player */
    float pry;
    float hx, hy, hz; /* horse */
    float hry;
    char pad34[0x10];
} SavePoint;

typedef struct {
    char pad[0xC];
    int n;
    SavePoint *list;
} SavePointList;

typedef struct { char c[16]; } SpriteParam;

void memoryCardSaveScript(SpriteParam *parameters);
void memoryCardLoadScript(SpriteParam *parameters);
void bootMemoryCardLoadScriptNoBlock(void *done, int (*compare)(void));
void bootMemoryCardSaveScript(int param);
void bootMemoryCardSaveScriptNoBlock(void *param);

#endif /* GAMECORE_MEMORY_CARD_SCRIPT_H */
