/*
 * libdma and libpkt for the Native port (ADR 0011; contracts in
 * docs/sdk-adapters.md).
 *
 * sceDmaSend walks a source chain in game memory (ADR 0022) as the DMA
 * controller would and hands its data to the Render translator the libgraph
 * adapter has attached (sdk_gs_init): the GIF channel's data goes to PATH 3,
 * and the VIF1 channel's data through a VIF1 decoder whose DIRECT payloads
 * go to PATH 2. The transfer is finished when sceDmaSend returns, so
 * sceDmaSync returns 0.
 *
 * The libpkt VIF1 packet builders only write memory and are plain C.
 */
#ifndef SOTC_PORT_SDK_DMA_H
#define SOTC_PORT_SDK_DMA_H

#include <stdint.h>

#include "sdk_graph.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SCE_DMA_VIF0 0
#define SCE_DMA_VIF1 1
#define SCE_DMA_GIF 2
#define SDK_DMA_CHANNELS 10

/* CHCR.TTE: a VIF channel also sends each tag's upper half (two VIF codes). */
#define SDK_DMA_CHCR_TTE 0x40

/* A channel's registers, at their hardware spacing (16 bytes each). */
typedef struct sceDmaChan {
    uint32_t chcr, pad0[3];
    uint32_t madr, pad1[3];
    uint32_t qwc, pad2[3];
    uint32_t tadr, pad3[3];
    uint32_t as0, pad4[3];
    uint32_t as1, pad5[3];
    uint32_t pad6[8];
    uint32_t sadr, pad7[3];
} sceDmaChan;

/* What the transfers did, for tests and diagnostics. */
struct sdk_dma_stats {
    uint64_t sends, tags, qwords;
    uint64_t errors;      /* a chain that left game memory, or ran too long */
    uint64_t vif_direct;  /* qwords sent to PATH 2 */
    uint64_t vif_ignored; /* VIF codes the port doesn't model (UNPACK, MPG, MSCAL...) */
};

const struct sdk_dma_stats *sdk_dma_stats(void);

/* libdma */

/* Zeroes every channel (and the stats). */
int sceDmaReset(int mode);
/* Returns channel id's registers, or NULL. */
sceDmaChan *sceDmaGetChan(int id);
/* Sends the source chain whose first tag is at DMA address addr (bit 31
 * set: scratchpad). Returns 0, or -1 for a bad channel or chain. */
int sceDmaSend(sceDmaChan *chan, uint32_t addr);
/* Sends qwc quadwords from addr (normal mode, no tags). */
int sceDmaSendN(sceDmaChan *chan, uint32_t addr, uint32_t qwc);
int sceDmaSync(sceDmaChan *chan, int mode, int timeout);

/* libpkt: a VIF1 DMA packet built in place. The buffer must be 16-byte
 * aligned. */
typedef struct sceVif1Packet {
    uint32_t *pCurrent;
    uint32_t *pBase;
    uint32_t *pDmaTag;  /* the open DMA tag, whose QWC the next tag or Terminate sets */
    uint32_t *pVifCode; /* the open DIRECT code */
    uint32_t *pGifTag;  /* the open GIF tag */
} sceVif1Packet;

void sceVif1PkInit(sceVif1Packet *p, void *buffer);
void sceVif1PkReset(sceVif1Packet *p);
/* Starts a cnt tag (data follows it, then the next tag). opt is ignored:
 * the game passes 0. */
void sceVif1PkCnt(sceVif1Packet *p, uint32_t opt);
/* Starts an end tag (data follows it, then the chain stops). */
void sceVif1PkEnd(sceVif1Packet *p, uint32_t opt);
/* DIRECT (hl 0) or DIRECTHL: GIF data for PATH 2 up to the close. */
void sceVif1PkOpenDirectCode(sceVif1Packet *p, int hl);
void sceVif1PkCloseDirectCode(sceVif1Packet *p);
/* Opens a GIF tag; the close sets its NLOOP from the data added. */
void sceVif1PkOpenGifTag(sceVif1Packet *p, sceGifTag tag);
void sceVif1PkAddGsData(sceVif1Packet *p, uint64_t data);
void sceVif1PkCloseGifTag(sceVif1Packet *p);
/* Closes the open DMA tag; returns the end of the packet. */
void *sceVif1PkTerminate(sceVif1Packet *p);

#ifdef __cplusplus
}
#endif

#endif
