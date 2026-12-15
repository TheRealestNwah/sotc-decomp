/* Horse riding status and bridle type script calls. They belong to the same Original source file as horse_bridle.c,
   but the Original calls nico_setHorseBridleTerminalParentPoint(Indep), nico_resetHorseBridleTerminalParentPoint and
   nico_setHorseBridleType (all defined later in that file) by name, which a merged file can't reproduce: ee-as
   resolves those forward calls section-relative. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; struct { float x, y, z, w; } v; } Vec4;

extern char *GetSCRCharaAIWorkPtr(void *);
extern void nico_resetHorseBridleTerminalParentPoint(void *obj);
extern void nico_setHorseBridleType(void *obj, int type);
extern void nico_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs);
extern void nico_setHorseBridleTerminalParentPointIndep(void *obj, void *target, int node0, void *pos0, int node1,
                                                        void *pos1);

void nico_setHorseRidingStatusForHorse(void *actor, void *parent, int node, Vec4 *point, float span)
{
    void *horse;

    horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);
    if (horse != 0) {
        nico_setHorseBridleTerminalParentPoint(horse, parent, node, point, span);
    }
}

void nico_setHorseRidingStatusForHorseIndep(void *actor, void *parent, int firstNode, void *firstPoint,
                                            int secondNode, void *secondPoint)
{
    void *horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);
    if (horse)
        nico_setHorseBridleTerminalParentPointIndep(horse, parent, secondNode, secondPoint, firstNode, firstPoint);
}

void nico_resetHorseRidingStatusForHorse(void *actor)
{
    void *h = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);

    if (h != 0) {
        nico_resetHorseBridleTerminalParentPoint(h);
    }
}

void nico_setHorseBridleDoubleShort(void *actor)
{
    void *horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);

    if (horse != 0) {
        nico_setHorseBridleType(horse, 0);
    }
}

void nico_setHorseBridleLeftLong(void *actor)
{
    void *horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);

    if (horse != 0) {
        nico_setHorseBridleType(horse, 1);
    }
}

void nico_setHorseBridleRightLong(void *actor)
{
    void *horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);

    if (horse != 0) {
        nico_setHorseBridleType(horse, 2);
    }
}

void nico_setHorseBridleDoubleLong(void *actor)
{
    void *horse = *(void **)(GetSCRCharaAIWorkPtr(actor) + 0x4248);

    if (horse != 0) {
        nico_setHorseBridleType(horse, 3);
    }
}
