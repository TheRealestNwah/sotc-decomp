#ifndef GAMECORE_STAGEBOUNDARY_H
#define GAMECORE_STAGEBOUNDARY_H

typedef struct {
    long a[4];
    int id;
    int pad;
    long b[3];
} StageContext;

typedef void (*BoundaryCB)(StageContext *, StageContext *);

typedef struct {
    int kind;
    float near;
    float far;
    float density;
    float min;
    float max;
    int r;
    int g;
    int b;
    int a;
} FogInit;

typedef struct {
    char pad0[0x9C];
} LightParam;

typedef struct {
    char pad0[0x10];
    LightParam *lights;
} SheetSegHeader;

typedef struct {
    char pad0[0x20];
    int light;
} LightRef;

void st_stageboundary(void);
void PauseStageBoundaryManager(int pause);
void *CreateStageBoundaryManager(int arg);

#endif /* GAMECORE_STAGEBOUNDARY_H */
