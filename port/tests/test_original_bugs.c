/* Original bugs the port must not inherit as a fault, or must reproduce though
 * its compiler wouldn't (src/xff/MANAGER, under TARGET_PC). */
#include <string.h>

#include "check.h"
#include "manager/collision_db.h"
#include "manager/globallight.h"

void ConstructorCollisionDynamics(CollisionDynamics *dynamics);

int main(void)
{
    static GlobalLightWork w, before;
    static GlobalLightDef def;
    static char update[0x10 + sizeof(GlobalLightDistantParam)];
    CollisionDynamics dynamics, zero;

    /* A distant light with no entry (#1419). */
    def.id = 7;
    CHECK_EQ(IsEnvelopeDistantLightType(&w, &def), 0);
    LIGHT_UPDATE_PARAM(GlobalLightDistantParam, update)->id = 7;
    before = w;
    UpdateGlobalLightDistant(&w, update);
    CHECK(memcmp(w.distant, before.distant, sizeof(w.distant)) == 0);
    w.distant[2].id = 7;
    w.distant[2].unk2C = GLOBAL_LIGHT_ENVELOPE;
    CHECK_EQ(IsEnvelopeDistantLightType(&w, &def), 1);

    /* The Original's record comes out as zeros (#1252). */
    memset(&zero, 0, sizeof(zero));
    memset(&dynamics, 0xAA, sizeof(dynamics));
    ConstructorCollisionDynamics(&dynamics);
    CHECK(memcmp(&dynamics, &zero, sizeof(zero)) == 0);
    return check_finish("test_original_bugs");
}
