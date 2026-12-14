/* Memory card save steps: runs each McStep callback in turn and advances the progress value. Needs -fno-strict-aliasing. */
typedef struct McStep {
    int arg;
    int (*fn)(void *);
} McStep;

typedef struct McReq {
    char name[0x20];
    int port;
    int slot;
    int unk28;
    int size;
    int unk30;
} McReq;

extern McStep *B_0014DB3C;
extern McReq B_0014CAD0;
extern float D_00137708;
extern char D_00140D30[];
extern char D_00140D58[];
extern int iosMcChDir(int, int, char *);
extern char *strcpy(char *, const char *);

typedef struct McWork {
    int unk0;
    int port;
    int slot;
    int unkC;
    int unk10;
    int count;
    char pad18[0x14];
    int result;
} McWork;

static void func_000CDAA8(McWork *w_)
{
    register McWork *w asm("$19") = w_;
    McStep *s = B_0014DB3C;
    int port = w->port;
    int slot = w->slot;
    int n = 0;
    float step;
    int scaled;
    McReq *req;

    while (s->fn != 0) {
        s++;
        n++;
    }
    step = 0.8f / n;
    if ((w->result = iosMcChDir(port, slot, D_00140D30)) != 0)
        return;
    D_00137708 = 0.1f;
    scaled = w->count * 0x5800;
    B_0014CAD0.port = port;
    B_0014CAD0.slot = slot;
    {
        int sz = scaled + 0xC00;
        int k = 0x5400;
        strcpy(B_0014CAD0.name, D_00140D58);
        B_0014CAD0.unk28 = k;
        B_0014CAD0.unk30 = 0;
        B_0014CAD0.size = sz;
    }
    req = &B_0014CAD0;
    for (s = B_0014DB3C; s->fn != 0; s++) {
        if ((w->result = s->fn(req)) != 0)
            return;
        D_00137708 += step;
    }
    w->result = 0;
    D_00137708 = 1.0f;
}
