#ifndef MANAGER_KPRINTF_H
#define MANAGER_KPRINTF_H

#include "common.h"

#ifdef TARGET_PC
#include <stdarg.h>
#else
typedef char *va_list;
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
#endif

/* Debug text state (D_001359F0). The two CLUTs are uploaded to VRAM by the
 * font loader; kColor writes the color and mode. */
typedef struct KPrintState {
    int enabled;
    int font;               /* 0x04 */
    int box;                /* 0x08: draw a background box behind the text */
    int padC;
    unsigned int clut0[16]; /* 0x10 */
    unsigned int clut1[16]; /* 0x50 */
    float r;                /* 0x90 */
    float g;
    float b;
    float a;
    int param0;             /* 0xA0 */
} KPrintState;

/* Cursor and clip rectangle of one print call; read as float[16] by the glyph code. */
typedef struct KPrintContext {
    float x;
    float y;
    float base_x;
    float base_y;
    float min_x;
    float min_y;
    float max_x;
    float max_y;
    float r;
    float g;
    float b;
    float a;
    int param0;
    int param1;
    int layer; /* 0x38 */
    float scale;
} KPrintContext;

typedef struct FontInfo {
    int unk0[4];
    int w;   /* 0x10 */
    int h;
    int adv; /* 0x18 */
    int f1C;
} FontInfo;

typedef union { u64 d; float f[2]; int i[2]; void *p[2]; } PKT;

extern KPrintState D_001359F0;

void graphInitAllLayer(void);
void kPrintf(int x, int y, const char *fmt, ...);
void kPrintfScale(int x, int y, float scale, const char *fmt, ...);
void kPrintfAsSprite(int x, int y, const char *fmt, ...);
void kprintfSJIS(int x, int y, const char *fmt, ...);
void kprintfContext(KPrintContext *ctx, const char *fmt, ...);
void kprintfContextCentering(KPrintContext *ctx, const char *fmt, ...);
void kprintfContextSJIS(KPrintContext *ctx, const char *fmt, ...);
void kInit(void);
void kSetTex(int tex);
void kColor(int mode, float r, float g, float b, float a);
void iosInitKPrintfContext(KPrintContext *ctx, int param0, int param1, float x, float y, float r, float g, float b,
                           float a);
int iosInitKPrintfContext3D(KPrintContext *ctx, float *pos, int param0, int param1, float r, float g, float b, float a);
void iosSetKPrintfColorContext(KPrintContext *ctx, int param0, float r, float g, float b, float a);
void iosSetKPrintfLocateContext(KPrintContext *ctx, float x, float y);
void iosSetKPrintfLocateContextRelativePosition(KPrintContext *ctx, float x, float y);
void iosSetKPrintfDynamicsContext(KPrintContext *ctx, int param1);
void iosSetKPrintfDlContext(KPrintContext *ctx, int layer);
void iosSetKPrintfScaleContext(KPrintContext *ctx, float scale);

#endif
