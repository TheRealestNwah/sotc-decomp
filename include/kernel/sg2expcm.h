#ifndef KERNEL_SG2EXPCM_H
#define KERNEL_SG2EXPCM_H
#include "kernel/ps2_v0.h"

/* Sg2 extended PCM streams (KERNEL). Shared layouts of the output stream
 * (B_000E2360), the four input streams (B_000E2518, stride 0x1D4) and the
 * DSP block both embed. */

typedef struct {
    int time;
    int x4;
    int type;
    float x;
    float y;
} Node;

/* Auto filter sequence state in a Chan (offsets 0x1C..0x2C). */
typedef struct {
    int a;
    int b;
    int left;
    union { Node *p; int i; float f; } node;
} Filter;

/* One auto filter channel (0xC4): ramp state, sequence cursor and two IIRs. */
typedef struct {
    int active;
    int flags;
    int type;
    float tx;
    float ty;
    float dx;
    float dy;
    Filter filter;
    Node *loop;
    int count;
    int iir0[(0x60 - 0x34) / 4];
    float cy;
    float cx;
    char pad68[0x7C - 0x68];
    char iir1[0xC4 - 0x7C];
} Chan;

/* PCM buffer plus float mix buffer and two auto filter channels (0x19C). */
typedef struct {
    short *buf;
    float *out;
    int len;
    int pad;
    int pos;
    Chan ch[2];
} Dsp;

/* Input stream (0x1D4). */
typedef struct {
    int flags;
    Dsp dsp;
    int opt;
    int mode;
    int loop;
    int vol;
    int volL;
    int volR;
    int outL;
    int outR;
    int pan;
    unsigned int period;
    int c;
    int d;
    unsigned int phase;
} Input;

/* Same table seen from the DSP block (B_000E251C = B_000E2518 + 4). */
typedef struct {
    Dsp dsp;
    char pad[0x1D4 - sizeof(Dsp)];
} InputDsp;

/* One int at the start of a 0x1D4 slot (B_000E252C and friends). */
typedef struct {
    int v;
    char pad[0x1D0];
} IntSlot;

/* Output stream (B_000E2360, 0x1B4). */
typedef struct {
    int outMode;
    int mode;
    Dsp dsp;
    short *buf2;
    int size;
    int unk1AC;
    int halfIndex;
} Output;

typedef struct {
    char pad[0xC];
    int option;
    int size;
    int format;
    int flags;
} PcmInputConfig;

int Sg2ExPcmInputOpenDoubleBuffer(int a, int size, int c);
int Sg2ExPcmInputOpen(int channel, PcmInputConfig *config);
void Sg2ExPcmInputClose(unsigned int ch);
void Sg2ExPcmInputCtrl(unsigned int ch, unsigned int mode);
int Sg2ExPcmInputGetLipFrame(unsigned int ch);
int Sg2ExPcmInputGetRealPlayFrameCount(unsigned int ch);
void Sg2ExPcmInputSetVol(unsigned int i, int v);
void Sg2ExPcmInputSetPan(unsigned int i, int v);
void Sg2ExPcmInputSetPhase(unsigned int i, int a, int b);
void Sg2ExPcmInputSetOutputMode(unsigned int ch, int mode);
void Sg2ExPcmInputAutoFilterInit(unsigned int i, int filter);
void Sg2ExPcmInputSetAutoFilterDirect(unsigned int port, int ch, int arg1, int arg2, float f0, float f1);
int Sg2ExPcmInputSetAutoFilter(unsigned int channel, int filter, int index);
void Sg2ExPcmInputAutoFilterCtrl(unsigned int ch, int band, int on);
int Sg2ExPcmOutputOpen(int arg0, int arg1, int size);
int Sg2ExPcmOutputClose(void);
int Sg2ExPcmOutputBufferClear(void);
int Sg2ExPcmOutputSetVol(int channel, int volume);
int Sg2ExPcmOutputSetEffect(int effect);
void Sg2ExPcmOutputSetOutputMode(int arg0);
void Sg2ExPcmOutputCtrl(int mode);
int Sg2ExPcmOutputGetLipFrame(void);
void Sg2ExPcmOutputAutoFilterInit(int a);
void Sg2ExPcmOutputSetAutoFilterDirect(int ch, int arg1, int arg2, float f0, float f1);
int Sg2ExPcmOutputSetAutoFilter(int a, int b);
void Sg2ExPcmOutputAutoFilterCtrl(int ch, int on);
#ifdef TARGET_PC
int Sg2ExPcmCheckAutoFilterSeq(unsigned char *p);
#else
void Sg2ExPcmCheckAutoFilterSeq(void);
#endif
void Sg2ExPcmTickProc(void);
void Sg2ExPcmSetSignal(int arg0);
int Sg2ExPcmInit(int reserved);

#endif
