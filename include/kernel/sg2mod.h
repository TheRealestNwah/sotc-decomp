#ifndef KERNEL_SG2MOD_H
#define KERNEL_SG2MOD_H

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
    unsigned long channels;  /* 0xA0 */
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

typedef struct {
    int owner;
    int unk4;
    int unk8;
    int pan;
    int mute;
    int vol;
    char pad18[8];
    int unk20;
    int reverb;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    short phase[2];
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    short unk5C;
    short unk5E;
    short unk60;
    short unk62;
    char unk64;
    char unk65;
    char unk66;
    char unk67;
    int on;
    int unk6C;
} ModCh;

typedef struct {
    int vab;
    int slotClass;
    char info8[4];
    int infoC;
    int active;
    int type;
    int x18;
    int tgt0;
    int tgt1;
    int step0;
    int step1;
    int fading;
    int x30;
    int cur0;
    int cur1;
    int x3C;
    int x40;
    int x44;
    char pad48[4];
    int unk4C;
    int unk50;
    int unk54;
    void *unk58;
    void *unk5C;
    int unk60;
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
