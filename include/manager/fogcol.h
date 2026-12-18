#ifndef MANAGER_FOGCOL_H
#define MANAGER_FOGCOL_H

typedef struct FogColMan {
    char pad0[0x98];
    char free[8];
} FogColMan;
typedef union {
    float f;
    int i;
} Word;
typedef struct {
    char pad0[0x4E];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    char pad51[7];
    float near;
    float far;
    float density;
    float min;
    float max;
} FogColClass;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    float r, g, b;
    float pad0C;
    float near0, far0, max0;
    float pad1C;
    float near1, far1, max1;
} FogParam;
typedef struct {
    char pad00[0x4E];
    unsigned char r, g, b;
    char pad51[0x58 - 0x51];
    float near0, far0, max0;
    float near1, far1, max1;
} FogObj;
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

void CreateFogColMan(void *heap);
void SetInitFogColClassFromStageData(Word *data);
void UpdateFogAnim(char *output, char *animation);
void UpdateFogCol(FogObj *o, FogParam *p);
void SetFogColAvailableFlag(void *arg0, int arg1);
int IsEnvelopeFogType(char *p);
void *GetFogColMan(void);
char *GetFogColClass(unsigned char *p);
void ForceFogColFlagEnvelope(void *arg0);
float getOutSideVectorXYZSquare(char *p);

#endif /* MANAGER_FOGCOL_H */
