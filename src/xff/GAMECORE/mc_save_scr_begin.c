#include "dld.h"
#include "object_class.h"

extern ObjLayout *GetLayoutClass(void *);
extern void bootMemoryCardSaveScriptNoBlock(void *);

void mc_save_scr_begin(void *obj)
{
    char *g = obj != 0 ? (char *)GetLayoutClass(obj)->releaseArg : 0;
    char *p = 0;

    if (g != 0)
        p = dldResolveReload((unsigned int *)dldResolve((unsigned int *)(g + 0x10)));
    bootMemoryCardSaveScriptNoBlock(p);
}
