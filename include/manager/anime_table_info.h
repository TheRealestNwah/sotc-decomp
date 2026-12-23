#ifndef MANAGER_ANIME_TABLE_INFO_H
#define MANAGER_ANIME_TABLE_INFO_H

#include "common.h"
#include "manager/geometry_pointer.h"

/* MANAGER animation table effects and conditions (src/xff/MANAGER/anime_table_info.c). A field named xNN is at
 * offset 0xNN and its meaning is unknown. */

/* A DLD symbol reference: low 18 bits are the distance back to the table pointer, the next 12 the entry index. */
typedef unsigned int DldRef;

/* The type a DLD table's entries have (_SeList, _EffKind, ...). */
typedef struct {
    char x0[0xC];
    int size; /* 0x0C: bytes per entry */
} DldDefinition;

typedef struct {
    char x0[8];
    DldDefinition *definition; /* 0x08 */
    int xC;
    char *data;                /* 0x10 */
} DldTable;

/* Entry of a RandomSE / RandomEffKind list. */
typedef struct {
    DldRef ref;
    float weight; /* percent; negative entries share what is left */
} RandomEntry;

/* Entry of a SECondKind / EffCondKind list. */
typedef struct {
    DldRef condition;
    DldRef kick;
} CondEntry;

/* What an EffKind reference resolves to. */
typedef struct {
    char x0[4];
    DldRef target;          /* 0x04: what is kicked */
    DldRef node;            /* 0x08: node definition; the node id is at its 0x8 */
    float x, y, z;          /* 0x0C */
    float rotY, rotX, rotZ; /* 0x18: degrees */
    int global;             /* 0x24: rotation is global */
    DldRef condition;       /* 0x28 */
} EffKindDef;

typedef struct {
    char x0[8];
    int id; /* 0x08 */
} EffNode;

typedef struct {
    float time;
    DldRef ref;
} AnimeEntry;

typedef struct {
    int flag0;
    AnimeEntry *entries0; /* next entry to run */
    int flag1;
    AnimeEntry *entries1;
} AnimeTableInfo;

typedef struct {
    DldRef *frames;
    void *frameData;
    DldRef *entries;
    void *entryData;
} AnimeFrameTable;

/* The parts of a character class (GetCharacterClass) used here. */
typedef struct {
    char x0[0x370];
    short x370; /* 0x370: index into xE38 */
    char x372[0x760 - 0x372];
    char x760[0xE20 - 0x760];
    char xE20[0x18];
    int *xE38;
} AnimeCharacter;

void ExecAnimeTableInfo(AnimeTableInfo *info, unsigned char *object, float time);
void ResetAnimeFrameTableInfo(AnimeFrameTable *table, DldRef *frames, DldRef *entries);
void ExecEff(DldRef *ref, unsigned char *object, int arg, void *group, GeometryPointer *geom);
void *getSETriggerTestMode(void);
void AnimeTableInfoDebugMode(int mode);

#endif /* MANAGER_ANIME_TABLE_INFO_H */
