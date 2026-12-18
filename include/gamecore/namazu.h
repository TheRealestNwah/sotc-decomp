#ifndef GAMECORE_NAMAZU_H
#define GAMECORE_NAMAZU_H

typedef struct {
    char pad[0x24];
    float radius;
    float scale;
    char pad2C[0x8];
} AnimalType;

typedef struct {
    char pad[0x10];
    AnimalType *types;
} AnimalTypeTable;

typedef struct {
    char pad[0x10];
    float minRadius;
    short type;
    char pad16[0x8];
    unsigned short flags;
    float maxRadius;
} SpawnParam;

typedef struct {
    char pad0[4];
    int ctrl;
}
ScriptCtrlDef;

typedef struct {
    char pad0[0x1AC];
    int mode;
} LayoutClass;

typedef struct {
    char pad0[0x409C];
    int status;
} SCRWork;

int NamazuInitFunc(float *pos, void *a1, void *a2, SpawnParam *p, int force);
void nico_snakeCBossStart(void);

#endif /* GAMECORE_NAMAZU_H */
