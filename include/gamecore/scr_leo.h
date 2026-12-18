#ifndef GAMECORE_SCR_LEO_H
#define GAMECORE_SCR_LEO_H

typedef struct {
    char unknown000[0x168];
    float animT;
    char unknown16C[0x170 - 0x16C];
    float animX;
    float animY;
    char unknown178[0x1AC - 0x178];
    int animOn;
} GlobalVar;

typedef struct {
    char pad0[0x28];
    void (*draw)(void *, int, int, int, float);
    void (*flush)(void *);
} SpriteMenu;

void SCRLeoTorch0_Disp(void *character);
void SCRLeoTorch1_Disp(void *character);
void SCRLeoTorch2_Disp(void *character);
void SCRLeoTorch3_Disp(void *character);
int SCRConditionLeoCheckArmorBroken(void *actor);
void SCRLeoArmorBroken(void *character);
void SCRLeoFall(void *character);
void SCRLeoDamage(void *character);
void SCRLeoDashAttackEnd(void *character);
void SCRLeoDashAttack(void *character);
int setNowLoadingMessageDisplayFlag(int a, int b, int c, int d);
void nowLoadingScript(void);
int inInNowLoadingEffect(void);
void setNowLoadingEffectDisplayFlagHokoraBack(int flag, int arg, int wait);

#endif /* GAMECORE_SCR_LEO_H */
