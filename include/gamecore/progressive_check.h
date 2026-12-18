#ifndef GAMECORE_PROGRESSIVE_CHECK_H
#define GAMECORE_PROGRESSIVE_CHECK_H

typedef struct { char pad[0x168]; float x168; } GV;

typedef struct { char c[16]; } SpriteParam;

typedef struct {
    char pad0[0x28];
    void (*exec)(unsigned char *, float, int, void (*)(void), void *);
    void (*draw)(unsigned char *);
} SpriteMenu;

typedef struct { char pad[0x168]; float time; int pad16C; float speed; } GcGlobal;

typedef struct {
    int active;
    int mode;
    float t8;
    float start;
} ProgressiveCheck;

void SCRFuncPoseidonToothMiRTexAnimEnd(void *a);
void progressive_check_script(SpriteParam *parameters);

#endif /* GAMECORE_PROGRESSIVE_CHECK_H */
