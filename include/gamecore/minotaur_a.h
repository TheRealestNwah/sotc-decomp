#ifndef GAMECORE_MINOTAUR_A_H
#define GAMECORE_MINOTAUR_A_H

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef int s128 __attribute__((mode(TI)));

void nico_BossMinotaurAStart(void);
void SCRFuncMinoASetTemporaryTarget(void *obj, float a, float b);
void nico_BossMinotaurCStart(void);

#endif /* GAMECORE_MINOTAUR_A_H */
