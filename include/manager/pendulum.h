#ifndef MANAGER_PENDULUM_H
#define MANAGER_PENDULUM_H

/* Swinging from a grip (pendulum.c). */
void pendulum(void *obj, float *vel, float rate, float dt, float dt2);
void motrootdyn_startpendulum_nochange_parent(void *object, char *character, void *params);
void motrootdyn_startpendulum(void *object, char *character, void *params);
void motrootdyn_startchainhang(void *object, char *character, void *params);
void motrootdyn_startpendulum_with_VCOL(void *object, char *character, void *params);

#endif /* MANAGER_PENDULUM_H */
