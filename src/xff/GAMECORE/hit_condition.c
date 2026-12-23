/* Whether an attack or a quake counts as a hit on an object. */

#include "port.h"
#include "object_class.h"

extern int ControlMode_PLAYER_SWIM_DASH;

extern int GAMEUTIL_get_parent_collision_attribute(EE_LONG *, void *);
extern int GAMEUTIL_is_player_obj(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern EE_LONG getPlayerLastAttrStatus(void);

int NICO_is_quake_attack_hit(void *actor)
{
    EE_LONG attr = 0;

    return GAMEUTIL_get_parent_collision_attribute(&attr, actor) == 1;
}

static inline int isQuakeHitExceptBoss(void *actor)
{
    EE_LONG attr[2];

    attr[0] = 0;
    if (GAMEUTIL_get_parent_collision_attribute(attr, actor) == 1 && !(attr[0] & 1))
        return 1;
    return 0;
}

int NICO_is_quake_attack_hit_except_boss(void *actor)
{
    EE_LONG attr[2];

    attr[0] = 0;
    if (GAMEUTIL_get_parent_collision_attribute(attr, actor) == 1 && !(attr[0] & 1))
        return 1;
    return 0;
}

int NICO_is_quake_attack_hit_only_boss(void *actor)
{
    return isQuakeHitExceptBoss(actor) ^ 1;
}

int NICO_is_hit_except_underwater(void *actor)
{
    if (GAMEUTIL_is_player_obj(actor) == 1 &&
        GetCharacterClass(actor)->controlMode == ControlMode_PLAYER_SWIM_DASH)
        return 0;
    return 1;
}

static inline int isHitExceptUnderwater(void *actor)
{
    if (GAMEUTIL_is_player_obj(actor) == 1 &&
        GetCharacterClass(actor)->controlMode == ControlMode_PLAYER_SWIM_DASH)
        return 0;
    return 1;
}

char NICO_is_hit_except_underwater_or_boss(void *actor)
{
    int hit = isHitExceptUnderwater(actor);
    int boss = 1;
    int result;

    if ((getPlayerLastAttrStatus() & 1) == 0)
        boss = 0;
    result = boss == 0;
    if (hit != 0)
        return result;
    return 0;
}
