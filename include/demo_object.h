#ifndef DEMO_OBJECT_H
#define DEMO_OBJECT_H

/* A demo being played, which PlayDemoCameraOrient returns. */
typedef struct {
    char pad0[0x10];
    int dir __attribute__((mode(TI))); /* 0x10 */
    int f20;
    int f24;
    int *obj;
    int anim;
    int forward;
    int demo;
    int finished;
    float time; /* 0x3C */
    int cut; /* 0x40: camera cut being played */
    float speed;
} DemoCamObj;

#endif /* DEMO_OBJECT_H */
