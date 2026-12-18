#ifndef GAMECORE_KIRIN_FALLROCK_H
#define GAMECORE_KIRIN_FALLROCK_H

void SCRKirinFallRockEnd(void *character);
void SCRFuncSetFallRockTimerAndSetGroundDestFlag(void);
void SCRFuncSetFallRockTimer(void);
void SCRFuncKirinFallRockMain(void *actor);
int SCRConditionFallRockChack(void *actor);
void SCRFuncKirinFallRockTimerSetFlagOn(void *actor);
void SCRFuncKirinFallRockTimerSetFlagOff(void *actor);
int SCRConditionKirinIntervalOfMovement(void *actor, int n, int lim);

#endif /* GAMECORE_KIRIN_FALLROCK_H */
