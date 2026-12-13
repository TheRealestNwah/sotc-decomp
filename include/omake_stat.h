#ifndef OMAKE_STAT_H
#define OMAKE_STAT_H

typedef struct { long d[14]; } OmakeStat;

void gstatBootMcSetLastSaveOmakeStat(OmakeStat *s);

#endif /* OMAKE_STAT_H */
