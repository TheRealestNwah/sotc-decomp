#ifndef GAMECORE_GUARD_DAMAGE_H
#define GAMECORE_GUARD_DAMAGE_H

typedef float Vec4[4] __attribute__((aligned(16)));

void guardDamageMain(void *obj, int *front, int *back);
void nico_guardCStart(void);
void nico_guardEStart(void);

#endif /* GAMECORE_GUARD_DAMAGE_H */
