/* Whether the ground under an object has given collision attributes. */

#include "port.h"
#include "object_class.h"

extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);

int IsColStatus(void *o, unsigned EE_LONG mask, unsigned EE_LONG val)
{
    if (o != 0) {
        ObjLayout *l = GetLayoutClass(o);
        ObjCharacter *c = GetCharacterClass(o);
        if (l->hasParent != 0 && ((unsigned EE_LONG)c->parentAttr & mask) == val)
            return 1;
    }
    return 0;
}

int IsColStatusCUP(void *o, EE_LONG m1, EE_LONG m2)
{
    if (o != 0) {
        ObjLayout *lc = GetLayoutClass(o);
        ObjCharacter *cc = GetCharacterClass(o);
        if (lc->hasParent != 0 && (cc->parentAttr & m1 & m2) != 0) return 1;
    }
    return 0;
}
