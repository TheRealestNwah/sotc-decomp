#ifndef MANAGER_ANIMATIONDEF_H
#define MANAGER_ANIMATIONDEF_H

/* AnimationDef objects (MANAGER animationdef.c, SetAnimationClassLastInfoDirectResource
 * .. InitAnimationDefObj): an object per animation definition, with one entry per
 * source resolved by name and type. */

typedef struct {
    const char *name;
    char rest[112];
} AnimationDefinition;

typedef union {
    struct {
        int f0;
        int f4;
        float f8;
        float fC;
        char pad10[8];
        int f18;
        float f1C;
        int f20;
        int f24;
        float f28;
        float f2C;
        char table[1];
    } s;
    char alias;
} AnimationClass;

typedef struct {
    int pad;
    short frames;
} AnimResource;

/* What GetAnimationDefClass returns. */
typedef struct AnimationDefWork {
    int entryCount;
    short frames;
    short x06;
    int x08;
    char *x0C;
    char *x10;
    char *resource;
    void *entries;
} AnimationDefWork;

int SetAnimationClassLastInfoDirectResource(AnimationClass *anim, AnimResource *res);
int GetAnimationDefObjLeaveType(int arg0);
char *GetAnimationDefClass(unsigned char *p);
AnimationDefinition *getAnimationDefByName(unsigned int *reference, const char *name);
void *CreateAnimationDefObj(void *grp, int size, int **res);
void InitAnimationDefObj(int arg0, int arg1, int arg2);

#endif /* MANAGER_ANIMATIONDEF_H */
