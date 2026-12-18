#ifndef MANAGER_SCRIPTLAYOUT_H
#define MANAGER_SCRIPTLAYOUT_H

typedef struct {
    char pad0[0x2D4];
    void *buf;
} ScriptLayoutClass;

unsigned char *CreateScriptLayoutObj(void *heap, int extra, int *def);
unsigned char *CreateAliasScriptLayoutObj(void *heap, int extra, int *def, unsigned char *parent);
void FlushScriptLayoutObj(unsigned char *object);
void *GetScriptLayoutClass(unsigned char *o);
void SetScriptLayoutObjLetterProcMode(unsigned char *p, int mode);
void ExecScriptLayoutObj(void *object);
int InitScriptLayoutObj(unsigned char *obj, int *def);
int GetScriptLayoutObjWorkSize(int arg0);
void FlushScriptLayoutObjImmediate(void *obj);

#endif /* MANAGER_SCRIPTLAYOUT_H */
