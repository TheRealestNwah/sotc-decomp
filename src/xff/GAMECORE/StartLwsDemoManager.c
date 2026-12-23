typedef struct Ptn Ptn;
extern Ptn rootPtn;
typedef struct { void *func; int a; int stack; int prio; void *arg; char pad[0x10]; int x, y; } LwsParam;
extern void *memset(void *, int, unsigned int);
extern void *CreateLwsDemoOrientManagerObj(Ptn *, int, LwsParam *);
extern void scrRun(void);

static void lwsDemoManagerThread(void);

void *StartLwsDemoManager(int x, int y, void *arg)
{
    LwsParam p;
    memset(&p, 0, 0x24);
    p.arg = arg;
    p.x = x;
    p.y = y;
    p.func = lwsDemoManagerThread;
    p.stack = 0x1000;
    p.prio = 4;
    return CreateLwsDemoOrientManagerObj(&rootPtn, 0, &p);
}

static void lwsDemoManagerThread(void)
{
    for (;;)
        scrRun();
}
