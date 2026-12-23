/* AI_CheckHorseParent and the AI debug entry points, empty or returning 0 in this build. */
extern char *GetLayoutClass(void *);
extern void *SCRGetFirstObj(void *);
extern void *GetGeometryPointerObject(char *);
extern char gcGlobalVar[];

int AI_CheckHorseParent(void *o)
{
    char *l = GetLayoutClass(o);
    void *h = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    if (h == 0)
        return 0;
    return GetGeometryPointerObject(l + 0xC0) == h;
}

void AI_DebugDir(void)
{
}

void AI_DebugArrow(void)
{
}

void AI_DebugCylinder(void)
{
}

int AIDebug_GetFirstObjOfMyGroup(void)
{
    return 0;
}

int AIDebug_GetAnimalMode(void)
{
    return 0;
}

int AIDebug_CheckPlayerParent(void)
{
    return 0;
}

int AIDebug_SetID(void)
{
    return 0;
}

int AIDebug_GetAnimalDispType(void)
{
    return 0;
}

int AIDebug_GetAnimalDispID(void)
{
    return 0;
}

int AIDebug_GetAdvertiseLoopFlag(void)
{
    return 0;
}

int AIDebug_GetAdvertisePauseFlag(void)
{
    return 0;
}

void AIDebug_SetAdvertisePauseFlag(void)
{
}

int getDebugAdvertiseLoopFlag(void)
{
    return 0;
}

int getDebugAnimalMode(void)
{
    return 0;
}

int getDebugAnimalDispType(void)
{
    return 0;
}

int getDebugAnimalDispID(void)
{
    return 0;
}

void AIDebug_AdvertisePauseKey(void)
{
}
