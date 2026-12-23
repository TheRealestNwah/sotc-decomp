#include "sdk_dma.h"

#include <string.h>

#include "gs_translate.h"
#include "lowmem.h"

/* DMA tag IDs. */
enum { TAG_REFE, TAG_CNT, TAG_NEXT, TAG_REF, TAG_REFS, TAG_CALL, TAG_RET, TAG_END };

#define MAX_TAGS (1u << 20) /* a chain longer than this is taken as a loop */
#define DMA_SPR 0x80000000u

static sceDmaChan chans[SDK_DMA_CHANNELS];
static struct sdk_dma_stats stats;

/* The VIF1 decoder's state within one send. */
struct vif {
    struct gs_translator *t;
    uint32_t direct; /* DIRECT qwords still to come */
    uint32_t skip;   /* payload words of the last code still to skip */
};

const struct sdk_dma_stats *sdk_dma_stats(void)
{
    return &stats;
}

int sceDmaReset(int mode)
{
    (void)mode;
    memset(chans, 0, sizeof(chans));
    memset(&stats, 0, sizeof(stats));
    return 0;
}

sceDmaChan *sceDmaGetChan(int id)
{
    return id >= 0 && id < SDK_DMA_CHANNELS ? &chans[id] : NULL;
}

int sceDmaSync(sceDmaChan *chan, int mode, int timeout)
{
    (void)chan;
    (void)mode;
    (void)timeout;
    return 0;
}

/* The port is linked here (sotc_low_memory), and its statics, the modules' data
 * among them, lie below the heap's RAM. */
#define PORT_IMAGE_BASE 0x400000u

/* A DMA address (bit 31: scratchpad, else physical) as a pointer to qwords
 * quadwords of game memory, or NULL. */
static const uint8_t *dma_ptr(uint32_t addr, uint32_t qwords)
{
    uint32_t size = qwords * 16, ram = lowmem_init();

    if (!ram || addr & 15)
        return NULL;
    if (addr & DMA_SPR) {
        uint32_t spr = addr & ~DMA_SPR;
        if (spr > LOWMEM_SCRATCHPAD_SIZE || size > LOWMEM_SCRATCHPAD_SIZE - spr)
            return NULL;
        addr = LOWMEM_SCRATCHPAD_BASE + spr;
    } else if (addr < PORT_IMAGE_BASE || addr >= LOWMEM_EE_RAM_END || size > LOWMEM_EE_RAM_END - addr) {
        return NULL;
    }
    return (const uint8_t *)(uintptr_t)addr;
}

static void vif_code(struct vif *v, uint32_t w, int *align)
{
    uint32_t cmd = (w >> 24) & 0x7F, num = (w >> 16) & 0xFF, imm = w & 0xFFFF;

    switch (cmd) {
    case 0x00: /* NOP */
    case 0x01: /* STCYCL */
    case 0x02: /* OFFSET */
    case 0x03: /* BASE */
    case 0x04: /* ITOP */
    case 0x05: /* STMOD */
    case 0x06: /* MSKPATH3 */
    case 0x07: /* MARK */
    case 0x10: /* FLUSHE */
    case 0x11: /* FLUSH */
    case 0x13: /* FLUSHA */
        break;
    case 0x20: /* STMASK */
        v->skip = 1;
        break;
    case 0x30: /* STROW */
    case 0x31: /* STCOL */
        v->skip = 4;
        break;
    case 0x4A: /* MPG: num doublewords of microcode */
        v->skip = (num ? num : 256) * 2;
        stats.vif_ignored++;
        break;
    case 0x50: /* DIRECT */
    case 0x51: /* DIRECTHL */
        v->direct = imm ? imm : 0x10000;
        *align = 1; /* its data starts at the next qword */
        break;
    default:
        if (cmd >= 0x60) { /* UNPACK: num vectors of (vn + 1) elements, 32 >> vl bits each */
            uint32_t vn = (cmd >> 2) & 3, vl = cmd & 3, n = num ? num : 256;
            v->skip = (n * (vn + 1) * (32u >> vl) + 31) / 32;
        }
        stats.vif_ignored++;
        break;
    }
}

static void vif_feed(struct vif *v, const uint8_t *data, uint32_t qwords)
{
    for (uint32_t q = 0; q < qwords; q++, data += 16) {
        int align = 0;

        if (v->direct) {
            if (v->t)
                gs_translator_gif(v->t, 2, data, 16);
            v->direct--;
            stats.vif_direct++;
            continue;
        }
        for (int i = 0; i < 4 && !align; i++) {
            uint32_t w;
            memcpy(&w, data + 4 * i, 4);
            if (v->skip) {
                v->skip--;
                continue;
            }
            vif_code(v, w, &align);
        }
    }
}

static void emit(sceDmaChan *chan, struct vif *v, const uint8_t *data, uint32_t qwords)
{
    stats.qwords += qwords;
    if (chan == &chans[SCE_DMA_GIF]) {
        if (v->t)
            gs_translator_gif(v->t, 3, data, (size_t)qwords * 16);
    } else if (chan == &chans[SCE_DMA_VIF1]) {
        vif_feed(v, data, qwords);
    }
}

int sceDmaSendN(sceDmaChan *chan, uint32_t addr, uint32_t qwc)
{
    struct vif v = { sdk_gs_translator(), 0, 0 };
    const uint8_t *data = dma_ptr(addr, qwc);

    if (!data || (chan != &chans[SCE_DMA_VIF1] && chan != &chans[SCE_DMA_GIF])) {
        stats.errors++;
        return -1;
    }
    stats.sends++;
    emit(chan, &v, data, qwc);
    return 0;
}

int sceDmaSend(sceDmaChan *chan, uint32_t addr)
{
    struct vif v = { sdk_gs_translator(), 0, 0 };
    uint32_t stack[2];
    int sp = 0, known = 0;

    for (int i = 0; i < SDK_DMA_CHANNELS; i++)
        known |= chan == &chans[i];
    if (!known)
        return -1;
    stats.sends++;
    for (uint32_t n = 0; n < MAX_TAGS; n++) {
        const uint8_t *tag = dma_ptr(addr, 1), *data;
        uint32_t lo, hi, qwc, id, next = 0, data_addr;
        int done = 0;

        if (!tag)
            break;
        memcpy(&lo, tag, 4);
        memcpy(&hi, tag + 4, 4);
        qwc = lo & 0xFFFF;
        id = (lo >> 28) & 7;
        stats.tags++;
        /* With TTE a VIF channel sends the tag's upper half first; outside
         * DIRECT data, where it would be two VIF codes. */
        if (chan == &chans[SCE_DMA_VIF1] && (chan->chcr & SDK_DMA_CHCR_TTE) && !v.direct) {
            uint8_t codes[16] = { 0 };
            memcpy(codes + 8, tag + 8, 8);
            vif_feed(&v, codes, 1);
        }
        data_addr = addr + 16;
        switch (id) {
        case TAG_REFE:
            data_addr = hi;
            done = 1;
            break;
        case TAG_CNT:
            next = addr + 16 + qwc * 16;
            break;
        case TAG_NEXT:
            next = hi;
            break;
        case TAG_REF:
        case TAG_REFS:
            data_addr = hi;
            next = addr + 16;
            break;
        case TAG_CALL:
            if (sp == 2)
                goto fail;
            stack[sp++] = addr + 16 + qwc * 16;
            next = hi;
            break;
        case TAG_RET:
            if (sp)
                next = stack[--sp];
            else
                done = 1;
            break;
        default: /* TAG_END */
            done = 1;
            break;
        }
        data = dma_ptr(data_addr, qwc);
        if (!data)
            break;
        emit(chan, &v, data, qwc);
        chan->madr = data_addr + qwc * 16;
        chan->tadr = next;
        if (done)
            return 0;
        addr = next;
    }
fail:
    stats.errors++;
    return -1;
}

/* libpkt */

static void pk_align(sceVif1Packet *p)
{
    while ((p->pCurrent - p->pBase) & 3)
        *p->pCurrent++ = 0;
}

static void pk_close_dma(sceVif1Packet *p)
{
    if (p->pDmaTag) {
        uint32_t qwc = (uint32_t)(p->pCurrent - (p->pDmaTag + 4)) / 4;
        p->pDmaTag[0] = (p->pDmaTag[0] & ~0xFFFFu) | (qwc & 0xFFFF);
        p->pDmaTag = NULL;
    }
}

static void pk_open_dma(sceVif1Packet *p, uint32_t id)
{
    uint32_t *tag;

    pk_align(p);
    pk_close_dma(p);
    tag = p->pCurrent;
    tag[0] = id << 28;
    tag[1] = tag[2] = tag[3] = 0;
    p->pDmaTag = tag;
    p->pCurrent = tag + 2; /* the VIF code slots */
}

void sceVif1PkInit(sceVif1Packet *p, void *buffer)
{
    p->pBase = buffer;
    sceVif1PkReset(p);
}

void sceVif1PkReset(sceVif1Packet *p)
{
    p->pCurrent = p->pBase;
    p->pDmaTag = p->pVifCode = p->pGifTag = NULL;
}

void sceVif1PkCnt(sceVif1Packet *p, uint32_t opt)
{
    (void)opt;
    pk_open_dma(p, TAG_CNT);
}

void sceVif1PkEnd(sceVif1Packet *p, uint32_t opt)
{
    (void)opt;
    pk_open_dma(p, TAG_END);
}

void sceVif1PkOpenDirectCode(sceVif1Packet *p, int hl)
{
    /* The code goes in a qword's last word, so the data starts aligned. */
    while (((p->pCurrent - p->pBase) & 3) != 3)
        *p->pCurrent++ = 0;
    *p->pCurrent = (hl ? 0x51u : 0x50u) << 24;
    p->pVifCode = p->pCurrent++;
}

void sceVif1PkCloseDirectCode(sceVif1Packet *p)
{
    if (!p->pVifCode)
        return;
    pk_align(p);
    *p->pVifCode |= ((uint32_t)(p->pCurrent - (p->pVifCode + 1)) / 4) & 0xFFFF;
    p->pVifCode = NULL;
}

void sceVif1PkOpenGifTag(sceVif1Packet *p, sceGifTag tag)
{
    pk_align(p);
    memcpy(p->pCurrent, tag.tag, 16);
    p->pGifTag = p->pCurrent;
    p->pCurrent += 4;
}

void sceVif1PkAddGsData(sceVif1Packet *p, uint64_t data)
{
    memcpy(p->pCurrent, &data, 8);
    p->pCurrent += 2;
}

void sceVif1PkCloseGifTag(sceVif1Packet *p)
{
    uint64_t tag;
    uint32_t n, nreg, nloop;

    if (!p->pGifTag)
        return;
    memcpy(&tag, p->pGifTag, 8);
    n = (uint32_t)(p->pCurrent - (p->pGifTag + 4)) / 2; /* doublewords */
    nreg = (uint32_t)(tag >> 60) & 0xF;
    if (nreg == 0)
        nreg = 16;
    switch ((tag >> 58) & 3) {
    case 0: /* PACKED: a qword per register */
        nloop = n / 2 / nreg;
        break;
    case 1: /* REGLIST: a doubleword per register */
        nloop = n / nreg;
        break;
    default: /* IMAGE */
        nloop = (n + 1) / 2;
        break;
    }
    if (n & 1)
        sceVif1PkAddGsData(p, 0);
    tag = (tag & ~0x7FFFull) | (nloop & 0x7FFF);
    memcpy(p->pGifTag, &tag, 8);
    p->pGifTag = NULL;
}

void *sceVif1PkTerminate(sceVif1Packet *p)
{
    pk_align(p);
    pk_close_dma(p);
    return p->pCurrent;
}
