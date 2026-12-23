/* Boot and start requests to the demo manager, and their checks. */
extern char *GetScriptLayoutClass(void *);
extern void SetDisplayModelNearClippingSwitch(int);

void demoManBootRequest(void *actor)
{
    char *d = *(char **)(GetScriptLayoutClass(actor) + 0x2D8);
    SetDisplayModelNearClippingSwitch(0);
    *(int *)(d + 4) = 1;
}

int demoManBootChk(void *actor)
{
    return (*(int *)((char *)((*(void **)((char *)(((void *)GetScriptLayoutClass(actor))) + 0x2D8))) + 8));
}

void demoManStart(void *actor, int value)
{
    char *d=*(char **)(GetScriptLayoutClass(actor) + 0x2D8);
    *(int *)(d + 0x48)=value;
    *(int *)(d + 0xC)=1;
    *(int *)(d + 0x38)=0;
    *(int *)(d + 0x3C)=0;
    *(int *)(d + 0x44)=0;
    *(int *)(d + 0x34)=0;
}

int demoManChkStart(void *actor)
{
    return (*(int *)((char *)((*(void **)((char *)(((void *)GetScriptLayoutClass(actor))) + 0x2D8))) + 0x44)) != 0;
}
