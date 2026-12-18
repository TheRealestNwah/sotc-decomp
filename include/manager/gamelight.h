#ifndef MANAGER_GAMELIGHT_H
#define MANAGER_GAMELIGHT_H

typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));
typedef struct {
    char p0[0x2C];
    int enable;
    unsigned char mode;
    char p31[0xF];
} LightSlot;
typedef struct {
    LightSlot slots[3];
    char pC0[0x50];
    int flags;
    char *name;
    char p118[8];
    int p120;
    int p124;
    char p128[0x1C];
    int p144;
} GlobalLightWork;
typedef struct {
    int type;
    int name;
    int *res;
} GlobalLightDef;

float GameLightCalcImpact(void *arg0, float fparg0);
GlobalLightWork *AddGlLightMan(GlobalLightDef *def, int arg);

#endif /* MANAGER_GAMELIGHT_H */
