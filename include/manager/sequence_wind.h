#ifndef MANAGER_SEQUENCE_WIND_H
#define MANAGER_SEQUENCE_WIND_H

typedef struct { int emitter; void *owner; } WindInfo;

unsigned char *SequenceKickWind(void *owner, char *geometry);
unsigned char *SequenceKickWindBox(void *owner, char *geometry);
unsigned char *SequenceKickWindVolumeShape(void *owner, char *geometry);

#endif /* MANAGER_SEQUENCE_WIND_H */
