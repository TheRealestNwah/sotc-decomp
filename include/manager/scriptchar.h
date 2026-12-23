#ifndef MANAGER_SCRIPTCHAR_H
#define MANAGER_SCRIPTCHAR_H

typedef struct {
    void (*func)(int);
    int arg;
} Callback;
/* The class of a script character: a character class with the script's part at the end. */
typedef struct {
    char character[0x11F0];
    int x11F0;
    int x11F4;
    int x11F8;
    void *memory; /* 0x11FC: freed with the object */
    void *work; /* 0x1200: the script's own work area */
    int x1204;
    Callback cb; /* 0x1208: called when the object is released */
} ScriptCharacterClass;
typedef struct {
    int p0;
    int p4;
    unsigned char type;
    char p9[0x17];
    ScriptCharacterClass work;
} Obj;

unsigned char *CreateScriptCharObj(void *heap, int extra, int *def);
char *GetScriptCharacterClass(unsigned char *p);
void FlushScriptCharObj(unsigned char *p);
void InitScriptCharObj(unsigned char *obj, int *def);
void SetScriptCharDefaultScriptFunc(int arg0);
void SetScriptCharacterObjReleaseCallBackFunc(unsigned char *p, int a, int b);

#endif /* MANAGER_SCRIPTCHAR_H */
