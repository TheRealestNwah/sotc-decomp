#ifndef MANAGER_TEXTURE_H
#define MANAGER_TEXTURE_H

#include "common.h"
#include "manager/vram.h"

typedef struct Rgba {
    unsigned char r, g, b, a;
} Rgba;

typedef struct TexObj TexObj;
typedef struct TexWork TexWork;

/* The registers that select a texture, as a GS packet. */
typedef struct TexPkt {
    u64 tag;
    u32 vif[4];
    u32 row[4];
    u32 vif2[2];
    u64 giftag[2];
    u64 texflush;
    u64 texflushAddr;
    u64 tex0;
    u64 tex0Addr;
    u64 tex1;
    u64 tex1Addr;
    u64 miptbp1;
    u64 miptbp1Addr;
    u64 miptbp2;
    u64 miptbp2Addr;
    u64 test;
    u64 testAddr;
    u32 vif3[2];
    u64 giftag2[2];
    u64 tex0b;
    u64 tex0bAddr;
    u32 pad[2];
} TexPkt;

/* Links the work block of every initialized texture. */
typedef struct TexNode {
    int used;
    TexWork *work;
    struct TexNode *prev;
    struct TexNode *next;
} TexNode;

/* A texture's state while it is loaded. */
struct TexWork {
    u16 u;
    u16 du;
    u16 v;
    u16 dv;
    s16 clutScroll;
    u16 clutTimer;
    Rgba *clut; /* the CLUT to transfer: clutSrc or one of clutBuf */
    TexPkt *pkt[2];
    VramBlock *texBlock;
    VramBlock *clutBlock;
    int pad20;
    int ref; /* transfer requests still to resolve */
    TexObj *obj;
    int pad2C;
    TexNode node;
    Rgba *clutSrc;
    Rgba *clutBuf[2];
};

typedef struct TexClutScroll {
    u32 start;
    u32 end;
    int period;
    int step;
    int interpolate;
} TexClutScroll;

/* How a texture scrolls, and the GS settings it is drawn with. */
typedef struct TexParam {
    float start;
    float rate;
    int uSpeed;
    int vSpeed;
    int uBase;
    int vBase;
    int uAmp;
    int vAmp;
    float uAmpPeriod;
    float vAmpPeriod;
    float uPeriod;
    float vPeriod;
    float uPeriodAmp;
    float vPeriodAmp;
    float uPeriodPeriod;
    float vPeriodPeriod;
    TexClutScroll clut;
    int mmag;
    int mmin;
    u32 tfx;
    u32 atst;
    u32 aref;
    u32 afail;
    int ztst;
    int k;
    int l;
    int pad78;
    float frame;
} TexParam;

/* A texture file ("NTO2"). Its CLUT is followed by its name. */
typedef struct TexHdr {
    int magic;
    int pad4;
    int pad8;
    TexWork *work;
    int pad10;
    int dataOffset;
    int clutOffset;
    u32 psm : 6;
    u32 cpsm : 6;
    u32 mip : 4;
    u32 tw : 4;
    u32 th : 4;
    u32 flags : 8;
    TexParam param;
} TexHdr;

struct TexObj {
    int heap;
    char pad4[0x1C];
    TexHdr *tex;
};

/* Two DMA tag quadwords. */
typedef union TexTransDma {
    s64 dword[4];
    int word[8];
} TexTransDma;

enum { TEX_REQ_TRANS, TEX_REQ_RESET_VRAM };

typedef struct TexTransReq {
    int type;
    int arg;
    int param;
    int padC;
    TexObj *obj[2];
    TexTransDma *dma;
    struct TexTransReq *next;
} TexTransReq;

/* What an object was loaded for: receives the texture and counts it. */
typedef struct TexLoadReq {
    char pad0[0xC];
    TexObj *obj;
    int count;
} TexLoadReq;

void texTransResolve(void);
int texClutScrollOne(void *unused, TexHdr *tex, TexParam *prm, TexWork *work, int speed, int once);
float texAnimationOne(TexObj *obj, float frame, float speed);
void texInit(int layers);
void texScaleClutAlphaByName(const char *name, float scale);
void texScaleClut(TexObj *obj, float *scale);
char *texName(TexObj *obj);
char *texNameRes(TexHdr *tex);
int texGetCSM1Idx(int index);
int texGetTexByteSize(int width, int height, int psm);
int texGetTexTBPSize(int width, int height, int psm);
void texGetSize(TexObj *obj, int *width, int *height);
void texTransRequest(TexObj *obj, int param, int slot);
void texTransRequestMulti(TexObj *obj0, TexObj *obj1, int param);
void texResetVRAMRequest(int arg);
void *texGetTextureModuleGroup(void);
int texGetWorkSize(TexHdr *tex);
void texInitialize(TexObj *obj, TexLoadReq *req);
void texDelete(TexObj *obj);
void texClutReset(TexObj *obj);
void texReset(int animate, float speed);
TexObj *texSearchMopByName(const char *name);
void texScaleClutAlpha(TexObj *obj, float scale);
void texScaleClutByName(const char *name, float *scale);
char *texNameResErrorCheck(TexHdr *tex);
void *getTexTransEnableFlag(void);

#endif /* MANAGER_TEXTURE_H */
