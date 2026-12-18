#ifndef GAMECORE_DEMOMAN_H
#define GAMECORE_DEMOMAN_H

void demoManEnd(void *o);
int demoManChkLoadFinish(void *actor);
void demoManSkip(void *a, void *b);
int IsForwardTime__DemoMan(void *context, float time);
int ForwardTime__DemoMan(void *actor, float fparg0);

#endif /* GAMECORE_DEMOMAN_H */
