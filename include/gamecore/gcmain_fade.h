#ifndef GAMECORE_GCMAIN_FADE_H
#define GAMECORE_GCMAIN_FADE_H

typedef union {
    struct {
        float start;
        float end;
        float from;
        float to;
        float cur;
        int kind;
    } s;
    char alias;
} FadeParam;

void initgcmaingp(void);
void setLayerFade(int value);
void setFade(float to, float time);
int getFade(void);
float getFadeValue(void);
void setFadeValue(float fparg0);
void *getDemoBarSw(void);
void setDemoBar(float a, float b);
int getDemoBar(void);
float getDemoBarFade(void);

#endif /* GAMECORE_GCMAIN_FADE_H */
