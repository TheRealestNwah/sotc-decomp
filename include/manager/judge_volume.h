#ifndef MANAGER_JUDGE_VOLUME_H
#define MANAGER_JUDGE_VOLUME_H

#include "common.h"

/* Judge volumes: shapes a point is tested against. */

typedef union {
    s128 q;
    float f[4];
} JudgeVec __attribute__((aligned(16)));

/* One volume. type 0 is an elliptical cylinder, 1 an elliptical sphere, 2 a box. */
typedef struct {
    JudgeVec pos;
    JudgeVec quat;
    JudgeVec x20;
    JudgeVec x30;
    JudgeVec scale; /* 0x40 */
    int type;       /* 0x50 */
    float angle;    /* 0x54 */
    float ratio;    /* 0x58 */
    float x5C;
} JudgeVolume;

/* The volumes an object holds: one object group per volume. */
typedef struct {
    int count;
    int *groups;
    int *labels; /* one word per volume; its address is the volume's label */
} JudgeVolumeClass;

/* The judge volumes inside a character class and a script animation class. */
typedef struct {
    char x0[0x2A0];
    JudgeVolumeClass volumes;
} JudgeVolumeCharacter;

typedef struct {
    char x0[0x33C];
    JudgeVolumeClass *volumes;
} JudgeVolumeScript;

/* A resource reference's low 18 bits are the distance back to the pointer to its module; the next 12 the index. */
typedef struct {
    int x0[3];
    int size; /* 0xC */
} JudgeVolumeResourceDef;

typedef struct {
    int x0[2];
    JudgeVolumeResourceDef *def; /* 0x8 */
    int count;                   /* 0xC */
    char *data;                  /* 0x10 */
} JudgeVolumeResourceModule;

int CheckPositionInsideOfJudgeVolumeInfo(JudgeVolume *info, void *pos);
float ClipJudgeVolumeInfo(s128 *out, JudgeVolume *info, s128 *pos);
JudgeVolumeClass *GetJudgeVolumeClass(unsigned char *object);
void InitJudgeVolumeClass(JudgeVolumeClass *w, unsigned int *resource, void *heap);
void FlushJudgeVolumeClassImmediate(JudgeVolumeClass *w);
void FlushJudgeVolumeObjImmediate(unsigned char *object);
void FlushJudgeVolumeClass(void);
void FlushJudgeVolumeObj(unsigned char *object);
int GetJudgeVolumeClassWorkSize(unsigned int *resource);
int EntryJudgeVolumeClassObjectGroup(JudgeVolumeClass *w, int index, void *object);
int *GetJudgeVolumeClassObjectGroup(JudgeVolumeClass *w, unsigned int *attr);
int *GetJudgeVolumeClassObjectGroupById(JudgeVolumeClass *w, int index);
int CheckPositionInsideOfJudgeVolumeObject(void *pos, unsigned char *actor, unsigned int *attr, void *arg);
int CheckPositionInsideOfJudgeVolumeObjectByLabel(void *pos, unsigned char *actor, int *label, void *arg);
void GetCenterPositionOfJudgeVolumeInfo(JudgeVec *out, JudgeVolume *info);
void SetJudgeVolumeInfo(JudgeVolume *volume, int type, JudgeVec *pos, JudgeVec *quat, JudgeVec *scale,
                        JudgeVec *x20, JudgeVec *x30, float angle, float ratio, float x5C);
int SearchJudgeVolumeByName(unsigned int *resource, const char *name);

#endif
