/* Small helpers for the demo scripts. */
extern char padManagerData[];

extern void *StartLwsDemoManager(int, int, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void fsEffectManagerInit(void);

void *_SCRStartLwsDemoOrient(void *group, int a, int b, int c)
{
    void *o = StartLwsDemoManager(a, b, c);

    isysAddGroupWithLinkParam(o, group, 0, 0);
    return o;
}

int demoscrCheckDemoFinish(void)
{
    if (*(int *)(padManagerData + 0x8) & 0x800)
        return 1;
    return 0;
}

int demoscrCheckDemoCutSkip(void)
{
    return 0;
}

void setDefaultFsEffect(void)
{
    fsEffectManagerInit();
}
