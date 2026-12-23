#ifndef MANAGER_DAMAGE_LETTER_H
#define MANAGER_DAMAGE_LETTER_H

/* Damage letters and the damage class (src/xff/MANAGER/damage_letter.c). A field named xNN is at offset 0xNN and its
 * meaning is unknown. geometry_pointer.h supplies s128. */

#include "manager/geometry_pointer.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) DamageVec;

/* 16 bytes copied as two doublewords. */
typedef struct {
    int a[4];
} __attribute__((aligned(8))) DamageQuad;

typedef union {
    s128 q;
    struct {
        float x, y, z, w;
    } f;
} DamageVector;

typedef struct {
    DamageVec m[4];
} DamageMatrix;

/* Damage definition: what a damage letter carries. */
typedef struct {
    const char *name;
    int (*check)(void *); /* 0x04: optional receiver filter */
    union {
        unsigned int flags; /* bit 16: the hit needs a clear line of sight */
        short priority;
    } u;                  /* 0x08 */
    float lockFrames;     /* 0x0C */
    struct {
        int sheetType;
        float damage;
    } table[1];           /* 0x10: indexed by the damage table type */
} DamageDef;

/* The damage class of an object that can be hit. */
typedef struct {
    int state;          /* 0x00 */
    char x04[0xC];
    GeometryPointer geom; /* 0x10 */
    DamageDef *def;     /* 0x50 */
    int lockPriority;
    float lockTime;
    float directDamage; /* 0x5C */
    int directPower;    /* 0x60 */
    float damage;       /* 0x64: added this frame */
    float lastDamage;   /* 0x68 */
    int node;           /* 0x6C: joint of the hit point, or -1 */
    int useOffset;      /* 0x70 */
    s128 offset;        /* 0x80 */
    float radius;       /* 0x90 */
    int judgeFunc;      /* 0x94 */
} DamageClass;

/* The model that gets hit: a character class, or a script layout class from 0x70. */
typedef struct {
    char x0[0x134];
    DamageVec *pos;         /* 0x134 */
    int x138;
    DamageVec *quat;        /* 0x13C */
    char x140[0x18];
    DamageMatrix *matrices; /* 0x158 */
} DamageModel;

typedef struct {
    char x0[0x38];
    unsigned int flags;
} DamageCharTuning;

typedef struct {
    DamageModel model;
    char x15C[0x200 - 0x15C];
    DamageClass damage; /* 0x200 */
    char x2A0[0x370 - 0x2A0];
    short x370;         /* index into xE38 */
    char x372[0x532 - 0x372];
    signed char x532;   /* set: the model can be hit */
    char x533[0xE38 - 0x533];
    int *xE38;
    char xE3C[0x1140 - 0xE3C];
    DamageCharTuning *tuning; /* 0x1140 */
} DamageCharacter;

typedef struct {
    char x0[0x70];
    DamageModel model; /* 0x70 */
    char x1CC[0x230 - 0x70 - sizeof(DamageModel)];
    DamageClass damage; /* 0x230 */
    int x2D0;           /* set: the model can be hit */
} DamageScriptLayout;

typedef struct {
    char x0[0x230];
    DamageClass damage;
} DamageScriptAnimation;

/* A game object; kind picks the class that holds its damage class. */
typedef struct {
    char x0[8];
    unsigned char kind;
    char x9[0x13];
    void *post; /* 0x1C: letter post */
    char x20[0x290 - 0x20];
    DamageClass damage; /* 0x290, kind 0x16 */
} DamageObject;

/* Hit areas, the payload of the letter head. */
typedef struct {
    void *sender;
    float pos[3];
    float radius;
    DamageDef *def;
} DamageSphereArea;

typedef struct {
    void *sender;
    float pos[3];
    float quat[4];
    float size[2];
    DamageDef *def;
} DamageCylinderArea;

typedef struct {
    void *sender;
    float pos[3];
    float quat[4];
    float size[3];
    DamageDef *def;
} DamageBoxArea;

typedef struct {
    void *sender;
    float pos[3];
    float quat[4];
    float scale[3];
    float ext[2];
    DamageDef *def;
    int type;
} DamageVolumeArea;

/* Argument of CheckPositionInsideOfJudgeVolumeInfo. */
typedef struct {
    float pos[4];
    float quat[4];
    float v20[4];
    float v30[4];
    float scale[4];
    int type;
    float e0, e1;
    int x5C;
} DamageJudgeVolume;

/* Letter head: the receiver callback and its argument. */
typedef struct {
    void (*func)(void);
    int x04[3];
    char data[1]; /* 0x10 */
} DamageLetterHead;

/* Letter body of type 0 (area hit). */
typedef struct {
    void *sender;
    DamageDef *def;
    int x8[2];
    GeometryPointer geom; /* 0x10 */
} DamageHit;

typedef struct {
    int type;
    int x04[3];
    DamageHit hit; /* 0x10 */
} DamageMsg;

/* Letter body of type 1 (direct hit). */
typedef struct {
    void *sender;
    float damage;
    float power;
    int xC;
    GeometryPointer geom; /* 0x10 */
} DirectDamageHit;

typedef struct {
    int type;
    int x04[3];
    DirectDamageHit hit; /* 0x10 */
} DirectDamageMsg;

void SendDamageLetter(void *sender, int dest, DamageDef *def, DamageVector *pos);
void SendDamageCylinderLetter(void *sender, int dest, DamageDef *def, float *pos, float *quat, float *size);
void SendDamageBoxLetter(void *sender, int dest, DamageDef *def, float *pos, float *quat, float *size);
void SendDirectDamageLetter(void *sender, int dest, void *geom, int power, float damage);
void SendVolumeShapeDamageLetter(void *sender, int dest, DamageDef *def, int type, float *pos, float *quat,
                                 float *size, float *range);
void CheckLetter(DamageObject *obj, void (*cb)(DamageObject *, void *));
DamageClass *GetDamageClass(DamageObject *obj);
int CheckDamageLetter(DamageObject *obj, DirectDamageMsg *letter);
void InitDamageClass(DamageClass *d);
void ResetDamageClass(DamageClass *d);
int SetDamageOffsetStatus(DamageClass *d, int node, s128 *offset, float radius);
int SetDamageClassJudgeExternalFunc(DamageClass *d, int func);
void DecreaseDamageLockTime(DamageClass *d, float dt);
int GetDamagerClassDamageSheetType(DamageClass *d);
int SetDamageClassDamageTableType(int type);
void InitDamageLetter(void);
void _SetMultiCastLetterReceiverInfo(DamageLetterHead *head, int func, void *src, unsigned int n);
void _SetLetterKindVariable(void *dst, const void *src, unsigned int n);
int GetLetterKindVariableData(int data);
DamageModel *getDamageEnableTargetLayoutClass(DamageObject *obj);

#endif
