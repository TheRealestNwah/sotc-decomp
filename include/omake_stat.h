#ifndef OMAKE_STAT_H
#define OMAKE_STAT_H

#include "port.h"

typedef struct { EE_LONG d[14]; } OmakeStat;

void gstatBootMcSetLastSaveOmakeStat(OmakeStat *s);

#endif /* OMAKE_STAT_H */
