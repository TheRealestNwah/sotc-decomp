#ifndef MANAGER_SCRLWSORI_H
#define MANAGER_SCRLWSORI_H

/* MANAGER script LWS orient objects (src/xff/MANAGER/scrlwsori.c): object
 * type 0x16 (script LWS orient) and its definition object, type 0x17. */

typedef struct ScrLwsOriSubRes {
    int p0;
    int type;
    int p8;
} ScrLwsOriSubRes;

typedef struct ScrLwsOriSubDef {
    char p0[0x30];
    int count;
    char p34[0x20];
    ScrLwsOriSubRes *res;
} ScrLwsOriSubDef;

typedef struct ScrLwsOriSubObj {
    void *obj;
    void *res;
    char p8[0x48];
} ScrLwsOriSubObj;

typedef struct ScrLwsOriCallback {
    void (*func)(int);
    int arg;
} ScrLwsOriCallback;

/* The class at object+0x20. */
typedef struct ScrLwsOriWork {
    char p0[0x11F8];
    ScrLwsOriSubDef *def;   /* 0x11F8 */
    int p11FC;
    ScrLwsOriSubObj *subs;  /* 0x1200 */
    void *buf;              /* 0x1204 */
    int p1208;
    ScrLwsOriCallback cb;   /* 0x120C, run when the object is flushed */
} ScrLwsOriWork;

typedef struct ScrLwsOriObj {
    int p0;
    int p4;
    unsigned char type;
    char p9[0x17];
    ScrLwsOriWork work;
} ScrLwsOriObj;

int InitAliasScriptLayoutObj(unsigned char *obj, int *def, unsigned char *parent);
unsigned char *CreateScriptLwsOri(void *heap, int extra, int *def);
char *GetScrLwsOriClass(unsigned char *p);
void FlushScriptLwsOri(unsigned char *o);
void SetScrLwsOriObjReleaseCallBackFunc(unsigned char *p, int a, int b);
void InitScriptLwsOrientObj(unsigned char *obj, int *def);
int GetScriptLwsOrientObjWorkSize(unsigned char *def);
void SetScriptLwsOrientObjDefaultScriptFunc(int arg0);
void *CreateScriptLwsOrientDefObj(void *grp, int size, int **res);
char *GetScriptLwsOrientDefinfo(unsigned char *p);
void DeleteScriptLwsOrientObjSubObjects(ScrLwsOriObj *o);

#endif
