#include "omake_stat.h"

extern OmakeStat B_00188550;

void gstatBootMcSetLastSaveOmakeStat(OmakeStat *s)
{
    B_00188550 = *s;
}
