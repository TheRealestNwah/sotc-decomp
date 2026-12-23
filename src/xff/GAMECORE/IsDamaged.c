#include "damage_class.h"

extern DamageClass *GetDamageClass(void *);
extern int GetDamagerClassDamageSheetType(DamageClass *);

int IsDamaged(void *actor, int type)
{
    DamageClass *d = GetDamageClass(actor);

    if (d->state == 1 && (type < 0 || GetDamagerClassDamageSheetType(d) == type) && d->damage > 0.0f) {
        return 1;
    }
    return 0;
}
