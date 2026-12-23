/* Start the MANAGER XZ root dynamics of a character that leaves a pendulum, an edge, a parent point or
 * a wall. */
#include "manager/character_class.h"

extern Vec4 ZeroPoint, ZeroVector, YUnitVector;
extern void charrootdyn_updateCharacterClassParentGeometry(void *, void *, void *);
extern void charrootdyn_parentpointxzfitstab(void *, int, int);
extern void charrootdyn_getCompleteFittingYQFromYDir(void *, void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern int charrootdyn_getLandingSurface(void *, void *, void *, void *, float);
extern int ParentLayoutObj(void *, void *);
extern void ForceUnparentLayoutObj(void *);
extern void charrootdyn_getLocalOffsetFromParentGP(void *, void *, void *, void *);

/* Stands the character up and puts it on the surface below, if there is one. */
static inline void startXZ(void *object, CharacterClass *c, float *offset)
{
    char surface[0x50];
    Vec4 *q;

    q = c->rootQuat;
    charrootdyn_getCompleteFittingYQFromYDir(q, &YUnitVector, q);
    SetLayoutClassRootQuaternion(c, c->rootQuat);
    if (charrootdyn_getLandingSurface(surface, c->finder, c->rootPos, c->rootPos, -offset[1] - c->x3D8)) {
        ParentLayoutObj(object, surface);
        charrootdyn_getLocalOffsetFromParentGP(&c->x6D0, c->rootQuat, c->rootPos, c->ground);
    } else {
        ForceUnparentLayoutObj(object);
    }
    c->slide.q = ZeroVector.q;
    c->xB54 = 0;
}

void motrootdyn_startxz_from_pendulum(void *object, CharacterClass *c, float *offset)
{
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, &c->xC10);
    startXZ(object, c, offset);
}

void motrootdyn_startxz_from_edgepoint(void *object, CharacterClass *c, float *offset)
{
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, &c->x6D0);
    startXZ(object, c, offset);
}

void motrootdyn_startxz_from_parentpoint(void *object, CharacterClass *c, float *offset)
{
    charrootdyn_parentpointxzfitstab(c, (int)c->anim.prevMotion, 0);
    startXZ(object, c, offset);
}

void motrootdyn_startxz_from_xzfit(void *object, CharacterClass *c, float *offset)
{
    charrootdyn_updateCharacterClassParentGeometry(c, &ZeroPoint, &c->x6D0);
    startXZ(object, c, offset);
}
