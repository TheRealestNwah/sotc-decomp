/* Collision attribute tracking: the attributes of what a character stands on. */

#include "object_class.h"

typedef struct {
    long status;
    float timer;
} ColCont;

typedef struct {
    long status;
    long eventStatus;
    int linked;
    char link[0xC];
    int hasLink;
    float timer;
} ColCont2;

typedef struct {
    char unk0[0x180];
    float dt;
} GcGlobalVar;

extern GcGlobalVar gcGlobalVar;

extern ObjLayout *GetLayoutClass(int);
extern ObjCharacter *GetCharacterClass(int);
extern void InitTwoWayLink(void *, void *);
extern int DeleteTwoWayLink(void *);

void ColCont_Reset(ColCont *c)
{
    *(int *)&c->timer = 0;
    c->status = 0;
}

/* Takes the parent's attributes; drops them after half a second without a parent. */
void ColCont_Update(ColCont *c, int obj, int keep)
{
    if (GetLayoutClass(obj)->hasParent == 0) {
        float dt = gcGlobalVar.dt;

        c->timer += dt;
        if (keep == 0) {
            c->timer += gcGlobalVar.dt;
            if (0.5f < c->timer) {
                *(int *)&c->timer = 0;
                c->status = 0;
            }
        }
    } else {
        c->status = *(long *)((char *)GetCharacterClass(obj) + 0x690);
    }
}

int ColCont_IsColStatus(ColCont *c, long mask, long value)
{
    if (value != -1) {
        if ((c->status & mask) == value)
            return 1;
    } else if (c->status & mask)
        return 1;
    return 0;
}

void ColCont2_Init(ColCont2 *c)
{
    c->status = 0;
    c->eventStatus = 0;
    c->linked = 0;
    c->timer = 0;
    InitTwoWayLink(c->link, &c->hasLink);
    c->hasLink = 0;
}

void ColCont2_Release(ColCont2 *c)
{
    c->eventStatus = 0;
    c->status = 0;
    c->linked = 0;
    c->timer = 0;
    if (c->hasLink != 0) {
        c->hasLink = 0;
        DeleteTwoWayLink(c->link);
    }
}

void ColCont2_EventAttrReset(ColCont2 *c)
{
    c->eventStatus = 0;
}

int ColCont2_IsColStatus(ColCont2 *c, long mask, long expected)
{
    if (expected == -1) {
        if (mask == expected)
            return 1;
    } else {
        if ((c->status & mask) == expected)
            return 1;
        goto fail;
    }
    if (c->status & mask)
        return 1;
fail:
    return 0;
}

int ColCont2_IsEventColStatus(ColCont2 *c, long mask, long expected)
{
    if (expected == -1) {
        if (mask == expected)
            return 1;
    } else {
        if ((c->eventStatus & mask) == expected)
            return 1;
        goto fail;
    }
    if (c->eventStatus & mask)
        return 1;
fail:
    return 0;
}

int ColCont2_IsParentObj(ColCont2 *c, int obj)
{
    int linked;

    if (c->hasLink != 0) {
        linked = c->linked;
        if (linked != 0)
            return obj == *(int *)((char *)GetLayoutClass(linked) + 0x1A4);
    }
    return 0;
}
