/* Sprites started from scripts: the timed display, fades, animation starts and the sprite parameters. */
typedef struct {
    char pad0[0x168];
    float time;
} GlobalVar;

typedef struct {
    char pad0[0x30];
    float alpha;
    float start;
    char pad38[4];
    float fadeIn;
    float hold;
    float fadeOut;
    char pad48[0xC];
    void (*draw)(int);
} SpriteClass;

typedef struct {
    int *done;
    int pad4;
    float *delay;
} SpriteTrigger;

typedef struct { char c[16]; } SpriteParam;

typedef struct { int *done; int a; int b; void (*cb)(void *); } SpriteParamEnd;

extern int isysGetThisSubThread(void);
extern char *GetSpriteClass(void *);
extern void scrRun(void);
extern void iosFree(void *);
extern int *iosMallocAlign(void *, int, int);
extern void initScriptSpriteObj(void *, int, int *, int, int, int);
extern void initScriptSpriteMenuObj(void *, int, int *, int, int, int);
extern GlobalVar gcGlobalVar;
extern char rootPtn[];

void spritedisplaytrigger(SpriteTrigger *arg)
{
    int th = isysGetThisSubThread();
    SpriteClass *sp = ((SpriteClass *)GetSpriteClass(th));
    float t0 = gcGlobalVar.time;
    float t;

    do {
        scrRun();
    } while (!(gcGlobalVar.time - t0 >= *arg->delay));
    sp->start = gcGlobalVar.time;
    while (1) {
        t = gcGlobalVar.time - sp->start;
        if (t <= sp->fadeIn)
            sp->alpha = 1.0f - (sp->fadeIn - t) / sp->fadeIn;
        else if (t <= sp->hold)
            sp->alpha = 1.0f;
        else if (t <= sp->fadeOut)
            sp->alpha = (sp->fadeOut - t) / (sp->fadeOut - sp->hold);
        else
            break;
        sp->draw(th);
        scrRun();
    }
    if (arg->done != 0)
        *arg->done = 1;
    iosFree(arg);
}

void spritedisplay(void *spr, int on)
{
    char *c = GetSpriteClass(spr);
    float now = *(float *)((char *)&gcGlobalVar + 0x168);
    float t = *(float *)(c + 0x34);
    float v = *(float *)(c + 0x30);

    if (t != 0.0f) {
        float d = now - t;

        if (on) {
            v = v + d / *(float *)(c + 0x3C);
            v = v < 1.0f ? v : 1.0f;
        } else {
            v = v - d / (*(float *)(c + 0x44) - *(float *)(c + 0x40));
            v = 0.0f < v ? v : 0.0f;
        }
    }
    if ((0.0f < v && v < 1.0f) || (v == 0.0f && on) || (v == 1.0f && !on))
        *(float *)(c + 0x34) = now;
    else
        *(float *)(c + 0x34) = 0.0f;
    *(float *)(c + 0x30) = v;
    if (v != 0.0f)
        (*(void (**)(void *))(c + 0x54))(spr);
}

void _SCRStartSpriteAnim(int def, int b, int c, int d, int e, int f)
{
    int *p = iosMallocAlign(rootPtn, 16, 16);

    p[3] = c;
    p[0] = d;
    p[1] = e;
    p[2] = f;
    initScriptSpriteObj(rootPtn, def, p, b, 9, 0);
}

void _SCRStartSpriteMenuAnim(int def, int b, int c, int d, int e, int f)
{
    int *p = iosMallocAlign(rootPtn, 16, 16);

    p[3] = c;
    p[0] = d;
    p[1] = e;
    p[2] = f;
    initScriptSpriteMenuObj(rootPtn, def, p, b, 9, 0);
}

void ScrSpriteParamSetup(SpriteParam *dst, SpriteParam *src)
{
    *dst = *src;
    iosFree(src);
}

void ScrSpriteParamEnd(SpriteParamEnd *p, void *arg)
{
    if (p->done != 0)
        *p->done = 1;
    if (p->cb != 0)
        p->cb(arg);
}
