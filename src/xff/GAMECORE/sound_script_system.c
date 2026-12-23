/* The sound script system: its work (the player object and layout) and the per-tick update. */

typedef struct {
    void *obj;
    void *layout;
} SScript;

extern void scrRunM(int);
extern void *SCRGetFirstObj(void *);
extern void *GetLayoutClass(void *);
extern void soundScriptTickProc(void *);
extern SScript B_001A5B60;
extern char gcGlobalVar[];

void *getSScriptWork(void)
{
    return &B_001A5B60;
}

void initSScriptSystem(void)
{
    scrRunM(1);
}

void updateSScriptSystem(void *a)
{
    SScript *s = &B_001A5B60;
    void *o = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    s->obj = o;
    if (o != 0) {
        s->layout = GetLayoutClass(o);
        soundScriptTickProc(a);
    }
}
