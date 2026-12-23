#ifndef MANAGER_CHARACTER_MOTION_H
#define MANAGER_CHARACTER_MOTION_H

/* MANAGER character motion change and animation (src/xff/MANAGER/character_motion.c). */

#include "manager/character_class.h"


void *ForceAcceptMotion(CharacterClass *c, Motion *motion, float frame);
void ResetCharacterClassAnimeFrameTableInfo(CharacterClass *c);
void character_motchange_adjustrootrot(CharacterClass *c, Motion *next, Motion *def, Vec4 *base,
                                       float frame);
void OptimizeMotionOrient(unsigned int *handle);
int SearchSubAnimation(CharacterClass *c, Motion *motion);
void RequestCharacterClassSlip(CharacterClass *c);
void RequestCharacterClassNoClimbableSlip(CharacterClass *c);
void RequestCharacterClassMotionChange(CharacterClass *c, void *kind, void *orient);
void RequestCharacterClassAdditionMotionChange(CharacterClass *c, void *kind);
void RequestCharacterClassMotionChangeWithParam(CharacterClass *c, void *kind, void *orient, float param);
void RequestCharacterClassMotionDirection(CharacterClass *c, Vec4 *direction);
void RequestCharacterClassMotionDirectionByGPTop(CharacterClass *c);
void RequestCharacterClassMotionDirectionByGPTail(CharacterClass *c);
void RequestCharacterClassMotionDirectionByGPAirBalanceDir(CharacterClass *c);
void RequestCharacterClassMotionTurnLevel(CharacterClass *c, float level);
void RequestCharacterClassRootOffset(CharacterClass *c, Vec4 *offset);
void RequestCharacterClassMotionPlaySpeedUp(CharacterClass *c);
void RequestCharacterClassMotionPlaySpeedDown(CharacterClass *c);
void RequestCharacterClassMotionPlaySpeedDown2(CharacterClass *c);
void RequestCharacterClassWindForceMove(CharacterClass *c);
void ResetCharacterClassMotionShiftInfo(CharacterClass *c, Motion *motion, float frame);
int DebugCallCharacterObjMotionLeaveFunc(void *object);
void SetCharacterObjDemoCutFinishFlag(void *object, int flag);
void CancelCharacterClassMotionChange(CharacterClass *c);
float getTurnLimitInterp(float from, float to, float time, float elapsed);
float getRatioFromInterp(float duration, float time);
void PredictMotionChangeState(MotionPrediction *out, void *object, void *kind);
void FinishCharacterObjAllAdditionMotion(void *object);
void *getMotionInterpMode(void);
void *getJumpSpeedLimitEnableFlag(void);
int callEntryFunc(CharacterClass *c, void *object, Motion *motion);
void entrySyncAnim(void *group, void *object, Motion *motion, int slot, float speed);
void SetMotionMinimumSpeed(void *object);
void SetMotionMaximumSpeed(void *object);
void ContinueMotionCurrentSpeed(void *object);
int checkShift(MotionChange *change, MotionPrediction *out, CharacterClass *c, CharAnim *anim);
void SetCharacterObjMotionJumpSpeedLimit(void *object, int limit);
int GetMainAnimation(void *object, float dt);
int GetSubAnimation(void *object, float dt);

#endif /* MANAGER_CHARACTER_MOTION_H */
