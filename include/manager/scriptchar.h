#ifndef MANAGER_SCRIPTCHAR_H
#define MANAGER_SCRIPTCHAR_H

typedef struct {
    void (*func)(int);
    int arg;
} Callback;
typedef struct {
    char p0[0x1208];
    Callback cb;
} Work;
typedef struct {
    int p0;
    int p4;
    unsigned char type;
    char p9[0x17];
    Work work;
} Obj;

unsigned char *CreateScriptCharObj(void *heap, int extra, int *def);
char *GetScriptCharacterClass(unsigned char *p);
void FlushScriptCharObj(unsigned char *p);
void InitScriptCharObj(unsigned char *obj, int *def);
void SetScriptCharDefaultScriptFunc(int arg0);
void SetScriptCharacterObjReleaseCallBackFunc(unsigned char *p, int a, int b);

#endif /* MANAGER_SCRIPTCHAR_H */
