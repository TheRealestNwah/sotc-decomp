/* Whether the ground under an object has given collision attributes. */

#include "object_class.h"

extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);

int IsColStatus(void *o, unsigned long mask, unsigned long val)
{
    if (o != 0) {
        ObjLayout *l = GetLayoutClass(o);
        ObjCharacter *c = GetCharacterClass(o);
        if (l->hasParent != 0 && ((unsigned long)c->parentAttr & mask) == val)
            return 1;
    }
    return 0;
}

int IsColStatusCUP(void *o, long m1, long m2)
{
    if (o != 0) {
        ObjLayout *lc = GetLayoutClass(o);
        ObjCharacter *cc = GetCharacterClass(o);
        if (lc->hasParent != 0 && (cc->parentAttr & m1 & m2) != 0) return 1;
    }
    return 0;
}
