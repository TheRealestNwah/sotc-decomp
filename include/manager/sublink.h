#ifndef MANAGER_SUBLINK_H
#define MANAGER_SUBLINK_H

typedef struct Link { struct Link *next; struct Link *prev; } Link;
typedef struct {
    Link link;
    int unk8;
    void (*callback)(unsigned char *, int);
    int arg;
} SubLink;

unsigned char *CreateSubLinkObj(void *heap, int callback, void *data, int size);
void SetSubLinkObjDeleteFuncInfo(unsigned char *p, int func, void *data, int size);
int DeleteSubLinkObjLink(unsigned char *p);
unsigned char *CreateSubLinkObjByGeometryPointer(char *geometry, int size);

#endif /* MANAGER_SUBLINK_H */
