#ifndef KERNEL_ISYS_OBJECT_H
#define KERNEL_ISYS_OBJECT_H

typedef struct Object {
    int partition;
    int pc;
    union {
        unsigned int word;
        struct {
            unsigned char type;
            unsigned char refs;
            short flags;
        } bytes;
    } header;
    unsigned short groups;
    unsigned short last;
    struct Object *next;
    void (*entry)(struct Object *);
    void (*immediateDelete)(struct Object *);
} Object;

typedef struct {
    unsigned short first;
    unsigned short last;
} GroupHead;

typedef struct {
    Object *obj;
    GroupHead *head;
    int arg;
    unsigned char removed;
    char padD;
    unsigned short next;
    unsigned short prev;
    unsigned short objNext;
    unsigned short objPrev;
    unsigned short freeNext;
} SysGroup;

void isysDeleteObjManager(void);
int isysAddGroupWithLinkParam(Object *obj, GroupHead *group, int unused, int param);
int isysAddGroupRelativeWithLinkParam(Object *obj, GroupHead *group, SysGroup *rel, int mode, int unused, int param);
void _isysDeleteGroup(Object *obj, GroupHead *group, int noError);
void isysDeleteGroupWithLinkParam(Object *obj, GroupHead *group, int param, int noError);
void isysDeleteGroupAllObj(GroupHead *head);
void isysDeleteAllGroup(Object *obj, int (*filter)(int));
SysGroup *isysGroupForFirst(GroupHead *head, int reserved);
SysGroup *isysGroupForFirstForce(GroupHead *head);
int isysGroupGetObjNumForce(GroupHead *head);
void *_isysCreateObj(void *heap, int type, int size, int extra, int entry, int alignment);
void isysSetObjImmediateDeleteFunc(Object *object, void (*func)(Object *));
void isysRequestDeleteObj(Object *object);
void isysInitGroup(GroupHead *head);
void isysAddGroupWithLinkParamNoWait(Object *object, GroupHead *group, int unused, int data);
void isysObjDeleteLock(Object *object);
void isysObjDeleteUnLock(Object *object);
SysGroup *isysGroupForNext(SysGroup *group, int reserved);
SysGroup *isysGroupForNextForce(SysGroup *group);
void isysGroupForExit(Object *object, int reserved);
void isysInitObjSystem(void);
int isysGetLinkNum(void);
int isysGetLinkMax(void);
int isysGetObjIdentifierByObj(Object *object);
SysGroup *isysGetGroupSrhNext(SysGroup *group);
void isysObjWaitSema(void);

#endif /* KERNEL_ISYS_OBJECT_H */
