#ifndef MANAGER_SWIM_H
#define MANAGER_SWIM_H

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    s128 q0;
    s128 q10;
    s128 q20;
    s128 q30;
    s128 q40;
    char pad50[0x30];
    int x80;
    int pad84[3];
} SlideResult;

void swim(int id, s128 *last, s128 *vel, int vcol, float unused, float dt, float vt, int wind);
void motrootdyn_startswim(void *actor, char *m);

#endif /* MANAGER_SWIM_H */
