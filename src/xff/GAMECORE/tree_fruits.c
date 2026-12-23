/* The fruits on the trees: which ones of a tree were already taken. */
#include "script_class.h"

extern int D_0017A028; /* current tree id */
extern int D_0017A02C; /* next fruit number */

extern int fruitsFlagChk(unsigned int, int);
extern void fruitsFlagSet(unsigned int, int);
extern char *GetScrLwsOriClass(void *);
extern void isysRequestDeleteObj(void *);

void setTreeId(int tree)
{
    D_0017A028 = tree;
    D_0017A02C = 0;
}

/* Marks the rest of the current tree's fruits, then starts the given tree. */
void resetTreeId(int tree)
{
    int next;
    int i = D_0017A02C;

    if (i < 0x20) {
        next = i;
        do {
            i += 1;
            fruitsFlagSet(tree, next);
            next = i;
        } while (i < 0x20);
    }
    D_0017A02C = 0;
    D_0017A028 = tree;
}

void nico_setFruitsFlag(void *object)
{
    char *c = GetScrLwsOriClass(object);

    fruitsFlagSet(((ScriptDemoObject *)c)->fruitTree, ((ScriptDemoObject *)c)->fruit);
}

int setScriptAnimationObjChildStatus(void *object)
{
    int taken = fruitsFlagChk(D_0017A028, D_0017A02C);
    char *work = GetScrLwsOriClass(object);

    ((ScriptDemoObject *)work)->fruitTree = D_0017A028;
    *(int *)(work + 0x1220) = 0;
    *(int *)(work + 0x1224) = D_0017A02C;
    if (taken)
        isysRequestDeleteObj(object);
    ++D_0017A02C;
    return !taken;
}

int nico_checkTreeAllFruitsAlreadyTaken(unsigned int tree)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (!fruitsFlagChk(tree, i))
            return 0;
    }
    return 1;
}
