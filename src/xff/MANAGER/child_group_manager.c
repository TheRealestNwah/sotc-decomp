/* Child group manager: the objects a script animation or LWS orient object owns. */
#include "common.h"

typedef struct {
    char pending; /* the group has objects to go through */
    char pad1;
    char group[1]; /* 0x02 */
} ChildGroupManager;

extern char *GetScriptAnimationClass(u8 *);
extern char *GetScrLwsOriClass(u8 *);
extern void ScanAllTwoWayLink(void *, void *, void *);
extern void isysInitGroup(void *);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysDeleteGroupAllObj(void *);

static inline ChildGroupManager *managerOf(u8 *object)
{
    ChildGroupManager *manager;

    switch (object[8]) {
    case 0xD:
        manager = (ChildGroupManager *)(GetScriptAnimationClass(object) + 0x320);
        break;
    case 0x16:
        manager = (ChildGroupManager *)(GetScrLwsOriClass(object) + 0x11F0);
        break;
    default:
        manager = 0;
        break;
    }
    return manager;
}

ChildGroupManager *GetChildGroupManagerClass(u8 *object)
{
    switch (object[8]) {
    case 0xD:
        return (ChildGroupManager *)(GetScriptAnimationClass(object) + 0x320);
    case 0x16:
        return (ChildGroupManager *)(GetScrLwsOriClass(object) + 0x11F0);
    default:
        return 0;
    }
}

void InitChildGroupManagerObj(u8 *object)
{
    ChildGroupManager *manager = managerOf(object);

    manager->pending = 0;
    isysInitGroup(manager->group);
}

void EntryChildGroupManagerObj(u8 *object, void *a, void *b)
{
    ChildGroupManager *manager = managerOf(object);

    manager->pending = 1;
    ScanAllTwoWayLink(a, b, manager->group);
}

void FlushChildGroupManagerObj(u8 *object)
{
    ChildGroupManager *manager = managerOf(object);

    isysDeleteGroupAllObj(manager->group);
    manager->pending = 0;
}

/* Calls func for each object of the group once, and empties the group. */
void ExecChildGroupManagerObj(u8 *object, void (*func)(void *))
{
    ChildGroupManager *manager = managerOf(object);
    void **node;
    void *child;

    if (manager->pending != 0) {
        child = 0;
        for (node = isysGroupForFirst(manager->group, 0); node != 0;
             node = isysGroupForNext(node, 0)) {
            child = *node;
            func(child);
        }
        if (child != 0)
            isysGroupForExit(child, 0);
        isysDeleteGroupAllObj(manager->group);
        manager->pending = 0;
    }
}
