/* Fallen rock script object: while its flag is set, holds the rock at its starting position. */
#include "script_class.h"
#include "object_class.h"

typedef int qword __attribute__((mode(TI)));

typedef struct {
    qword pos;
    int flag;
} RockWork;

extern char rootPtn[];

extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScrLwsOriClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern ObjLayout *GetLayoutClass(void *);
extern void scrRunM(int);

void fallenRockMain(RockWork *w)
{
    char *l = GetLayoutClass(isysGetThisSubThread());

    for (;;) {
        if (w->flag != 0)
            *(qword *)((ObjLayout *)l)->worldPos = w->pos;
        scrRunM(1);
    }
}

void fallenRockStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x53);
    char *c;
    RockWork *w;
    char *l;

    ((ScriptDemoObject *)GetScrLwsOriClass(th))->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScrLwsOriClass(th);
    w = (RockWork *)_SCRMallocAlign(part, 0x20, 0x10);
    ((ScriptDemoObject *)c)->work = w;
    w->flag = 0;
    scrRunM(2);
    w->pos = *(qword *)GetLayoutClass(th)->worldPos;
    l = GetLayoutClass(isysGetThisSubThread());
    for (;;) {
        if (w->flag != 0)
            *(qword *)((ObjLayout *)l)->worldPos = w->pos;
        scrRunM(1);
    }
}
