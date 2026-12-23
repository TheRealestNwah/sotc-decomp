#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "gc_global.h"
#include "object_class.h"

typedef struct {
    long long lo, hi;
} V128;

typedef struct {
    long long attr;
    long long prevAttr;
    int linked;
    char link[0xC];
    int hasLink;
    float timer;
} ColCont2;

extern V128 RO_0017D530;
extern int nico_GetPlayerCharacterRidingHorseObject(int);
extern ObjLayout *GetLayoutClass(int);
extern ObjCharacter *GetCharacterClass(int);
extern long long GetGeometryPointerCharColAttr(void *);
extern int GetGeometryPointerObject(void *);
extern int SCRGetFirstObj(void *);
extern int ClipCollisionDirect(void *, void *, void *, void *);
extern void DeleteTwoWayLink(void *);
extern void AddTwoWayLinkNext(void *, void *);

void ColCont2_Update(ColCont2 *c, int obj0)
{
    float pos[4] __attribute__((aligned(16)));
    float hit[0x14] __attribute__((aligned(16)));
    int horse = nico_GetPlayerCharacterRidingHorseObject(obj0);
    int obj = obj0;
    ObjLayout *lay;
    char *chr;

    if (horse)
        obj = horse;
    lay = GetLayoutClass(obj);
    chr = GetCharacterClass(obj);

    if (lay->hasParent != 0) {
        long long a = GetGeometryPointerCharColAttr(lay->parentPoint);
        int o = GetGeometryPointerObject(lay->parentPoint);

        if (obj == horse || o != SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_HORSE])) {
            c->attr = a;
            c->prevAttr = a;
            if (c->hasLink) {
                c->linked = 0;
                c->hasLink = 0;
                DeleteTwoWayLink(c->link);
            }
            c->linked = GetGeometryPointerObject(GetLayoutClass(obj)->parentPoint);
            if (c->linked) {
                AddTwoWayLinkNext((char *)GetLayoutClass(c->linked) + 0x118, c->link);
                {
                    register int one REGPIN("$3") = 1;
                    c->hasLink = one;
                }
            }
        }
    } else {
        if (chr[0x362] != 0) {
            register V128 *ro REGPIN("$2") = &RO_0017D530;
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(ro);
                EeReg o1 = EE_REG(pos);
                EeReg o2 = EE_REG(lay);
                EeReg r3 = {{0}};
                EeReg r4 = {{0}};
                ee_load(&r3, EE_ADDR(o0, 0x8), 8);
                ee_load(&r4, EE_ADDR(o0, 0x0), 8);
                ee_store(EE_ADDR(o1, 0x8), r3, 8);
                ee_store(EE_ADDR(o1, 0x0), r4, 8);
                ee_load(&o0, EE_ADDR(o2, 0x134), 4);
                vu0_load(5, EE_ADDR(o1, 0x0));
                vu0_load(6, EE_ADDR(o0, 0x0));
                vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
                vu0_store(EE_ADDR(o1, 0x0), 5);
                EE_OUT(ro, o0);
            }
#else
            __asm__ __volatile__("ld $3, 0x8(%0)
"
                                 "ld $4, 0x0(%0)
"
                                 "sd $3, 0x8(%1)
"
                                 "sd $4, 0x0(%1)
"
                                 "lw %0, 0x134(%2)
"
                                 "lqc2 vf5, 0x0(%1)
"
                                 "lqc2 vf6, 0x0(%0)
"
                                 "vadd.xyz vf5, vf5, vf6
"
                                 "sqc2 vf5, 0x0(%1)
"
                                 : "+r"(ro) : "r"(pos), "r"(lay) : "$3", "$4", "memory");
#endif
            if (ClipCollisionDirect(hit, (char *)lay->worldPos, pos, &gcGlobalVar.collisionGroups[OBJ_PLAYER]) != 0)
                c->attr = GetGeometryPointerCharColAttr(hit);
            else
                c->attr = 0;
            c->prevAttr = c->attr;
            c->linked = 0;
            if (c->hasLink) {
                c->hasLink = 0;
                DeleteTwoWayLink(c->link);
            }
        }
    }
    if ((int)(c->attr & 1) != 0)
        c->timer = c->timer + gcGlobalVar.gameDelta;
    else
        c->timer = 0.0f;
}
