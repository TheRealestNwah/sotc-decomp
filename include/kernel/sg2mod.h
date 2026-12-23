#ifndef KERNEL_SG2MOD_H
#define KERNEL_SG2MOD_H

#include "port.h"

typedef struct {
    int command;
    int args[2];
} StreamCommand;

typedef struct {
    int left, right;
} VolumePercent;

typedef struct {
    int state; /* 0x00 */
    int unknown04;
    unsigned int flags; /* 0x08 */
    char unknown0C[0x20];
    int format;              /* 0x2C */
    int pitch;               /* 0x30 */
    int loop;                /* 0x34 */
    int loopSec;             /* 0x38 */
    int loopNum;             /* 0x3C */
    int left[8];             /* 0x40 */
    int right[8];            /* 0x60 */
    int dsp[8];              /* 0x80 */
    unsigned EE_LONG channels;  /* 0xA0 */
    StreamCommand queue[32]; /* 0xA8 */
    int read;                /* 0x228 */
    int write;               /* 0x22C */
    int buffer;              /* 0x230 */
    int bufferSize;          /* 0x234 */
    int unknown238;
    int unknown23C;
    int start;                /* 0x240 */
    int end;                  /* 0x244 */
    int position;             /* 0x248 */
    VolumePercent percent[8]; /* 0x24C */
    VolumePercent backup[8];  /* 0x28C */
    int volume;               /* 0x2CC */
    int volume_backup;        /* 0x2D0 */
    int readAddress;          /* 0x2D4 */
    int unknown2D8;
    int userParam; /* 0x2DC */
} Stream;

typedef int (*StreamSignal)(Stream *, int, int, int);

typedef struct {
    int word;
    char pad[0x9AC];
} ModWord;

typedef struct {
    unsigned char buf[0x200];
    int wp;
    char pad[0x7AC];
} MidiOut;

typedef struct {
    unsigned char buf[0x200];
    int wp;
    int rp;
    unsigned char msg[0x40];
    int len;
} MidiIn;

/* VAB program chunk and its 16-byte split records. In a split, x0/x1 are the note range
 * for BGM programs; SE programs use them as key-off group and priority. */
typedef struct {
    unsigned char count; /* 0xFF: one split per note; bit 7: splits can layer */
    unsigned char vol;
    unsigned char x2[2];
    unsigned char bendRange;
    unsigned char lfo;
    unsigned char baseNote;
} ModProg;

typedef struct {
    unsigned char x0;
    unsigned char x1;
    unsigned char baseNote;
    signed char fine;
    unsigned short ssa;
    unsigned short adsr1;
    unsigned short adsr2;
    unsigned char xA;
    unsigned char vol;
    unsigned char pan;
    unsigned char bendRange;
    unsigned char lfo;
    unsigned char flags;
} ModSplit;

/* One MIDI channel of a module player. */
typedef struct {
    int owner; /* module index */
    int x4;
    int program;
    int pan;
    int mute;
    int vol;
    int velo;
    int note;
    int expr;
    int reverb;
    int drum;
    int tuneOn; /* apply the module's note shift */
    int dumper;
    int bend;
    int porta;
    float portaTime;
    int seProg;
    short phase[2];
    int x48;
    int lfoPitchSpeed;
    int lfoPitchDepth;
    int lfoVolSpeed;
    int lfoVolDepth;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    signed char nrpn[3];
    char x67;
    ModProg *progchunk;
    ModSplit *splitchunk;
} ModCh;

typedef struct {
    int vab;
    int slotClass;
    int ssaShift;
    int ssaBase;
    int active;
    int type; /* 1 BGM, 2 SE, 3 ADPCM stream */
    int searchClass; /* class passed to the slot allocator */
    int tgt0;
    int tgt1;
    int step0;
    int step1;
    int fading;
    int x30;
    int masVolL;
    int masVolR;
    int masPan;
    int noteShift;
    int masTune;
    char pad48[4];
    int velSize;
    unsigned char *velTbl;
    int lfoCount;
    int lfoBase;
    unsigned short *lfoTbl;
    int x60;
    MidiIn in;
    ModCh ch[16];
} Mod;

typedef struct {
    void (*func)(void);
    int len;
} EvEntry;

typedef struct {
    char unknown00[0x1C];
    int format;
    char unknown20[0x10];
    int left[8];
    int right[8];
} Volume;

typedef struct {
    int unknown00;
    Volume volume;
    char unknown74[0x1CC];
    int percent[8][2];
} Track;

typedef struct {
    int state;
    char unknown04[8];
    Track track;
} StreamTrack;

typedef struct {
    char pad30[0x30];
    int maxL[8];
    int maxR[8];
} Sg2Max;

typedef struct {
    char pad240[0x240];
    VolumePercent vol[8];
} Sg2VolTab;

int Sg2ExStAdpcmGetUserParam(Stream *stream);
int Sg2ExStAdpcmVolumePercent(Stream *stream, int percent);
int Sg2ExStAdpcmTrkVolumeDirect(Stream *st, int trk, int l, int r);
int Sg2ExStAdpcmTrkVolumePercent(Stream *stream0, int trk, int left, int right);
int Sg2ExStAdpcmTrkDspSw(Stream *stream, int track, int enabled);
void ____VolPerBackup(Stream *stream, int restore);
int Sg2ExStAdpcmPitchPercent(Stream *s, int pct);
int Sg2ExStAdpcmPlay(Stream *s);
int Sg2ExStAdpcmPause(Stream *p);
int Sg2ExStAdpcmCont(Stream *p);
int Sg2ExStAdpcmStop(Stream *stream);
int Sg2ExStAdpcmIopReadAdr(Stream *stream, int track);
void Sg2ExStAdpcmSetOutputMode(Stream *st, int mode);
int Sg2ExStAdpcmLoopSecNum(Stream *stream, int *sec, int *num);
int Sg2ExStAdpcmGetBuffer(Stream *st, int *a, int *b, int *c, int *d);
void Sg2ExStAdpcmSetSignal(StreamSignal signal);
int Sg2ExStAdpcmPreLoad(Stream *stream);
int Sg2ExStAdpcmClose(Stream *stream);
void Sg2ExStAdpcmTickProc(Stream *stream);
void all_keyoff(int port);
void all_soundoff(int port);
void all_soundpause(int mod, int pause);
void all_soundmute(int mod, int mute);
void Sg2ModMidiout1(int port, unsigned char data);
void Sg2ModMidiout1Exclusive(int port, unsigned char *data);
void Sg2ModMidiout(int port, int size, unsigned char *data);
void Sg2ModTickProc(void);
int Sg2ModOpenBgm(int vab, int arg);
int Sg2ModOpenSe(int vab, int arg);
int Sg2ModCheckSndOn(int i);
int Sg2ModClose(int id);
int Sg2ModSetParam(int port, int type, int a, int b);
int Sg2ModGetParam(int port, int type, int *a, int *b);
int Sg2ModSetOutputMode(int mode);
int Sg2ModInit(int reserved);
void debug_mod_config(int i, char *out, int sel);

#endif /* KERNEL_SG2MOD_H */
