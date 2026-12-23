#ifndef MANAGER_FOG_PARAM_H
#define MANAGER_FOG_PARAM_H

typedef struct {
    int flag;
    float near;
    float far;
    float c;
    float d;
    float e;
    int f;
    int r;
    int g;
    int b;
} FogState;

/* A world layout's fog; the fields are FogState's. */
typedef struct {
    char pad0[0x20];
    float near;
    float far;
    float c;
    float d;
    unsigned char f;
    unsigned char r;
    unsigned char g;
    unsigned char b;
} WorldLayoutFog;

void setFogImmediate(void);
int GetNowFogColorR(void);
int GetNowFogColorG(void);
int GetNowFogColorB(void);
void *getFogMode(void);
void *getFogNearDist(void);
void *getFogFarDist(void);
void *getFogNearRate(void);
void *getFogFarRate(void);
void *getFogRate(void);
void *getFogOffset(void);
void *getFogUnderWater(void);
void *getFogColorR(void);
void *getFogColorG(void);
void *getFogColorB(void);
void changeFogParam(void);
void SetAndLockBgColor(int r, int g, int b);
void UnlockBgColor(void);
void SeemlessInitFogTargetParamWorldLayout(WorldLayoutFog *src);
void setFogParamDefault(void);
void fogSetFogColorMulRatio(float ratio);
float getFogFactor0(void);
float getFogFactor1(void);

#endif /* MANAGER_FOG_PARAM_H */
