#ifndef GAMECORE_MOTSPDCTRL_H
#define GAMECORE_MOTSPDCTRL_H

typedef struct {
    float rot;
    float start;
    float end;
    float spd;
    unsigned char active;
    unsigned char dir;
    char pad[2];
    float *rate;
} MotSpd;

void MotSpdCtrl_Init(char *p, int a);
int MotSpdCtrl_Start(int a, int b, int c, int d);
int MotSpdCtrl_StartExt(MotSpd *m, void *obj, float spd);
void MotSpdCtrl_Reset(char *p);

#endif /* GAMECORE_MOTSPDCTRL_H */
