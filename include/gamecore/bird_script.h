#ifndef GAMECORE_BIRD_SCRIPT_H
#define GAMECORE_BIRD_SCRIPT_H

typedef struct 
{
  int unk0;
  int pts;
  int lines;
} PathInfo;

void nico_birdBossStart(void);
void SCRFuncBirdSetAttainPosForPathData(int obj, int ev0, int ev1);

#endif /* GAMECORE_BIRD_SCRIPT_H */
