/*
 * The libsd routines the Sound driver calls, as an interface
 * (docs/sound-driver.md). The driver, whether the C port or the original
 * on the test oracle, calls the SPU2 only through this table, so tests can
 * record its calls and the port can put its SPU2 model behind it
 * (ADR 0011: replace SDK routines, not the hardware under them).
 *
 * Entries and values are libsd's: voice parameters are
 * `core | voice << 1 | param`, core parameters carry 0x80, switches are
 * `param | core`, addresses `param | core | voice << 1`.
 */
#ifndef SOTC_PORT_SOUND_SD_H
#define SOTC_PORT_SOUND_SD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Parameters (sceSdSetParam / sceSdGetParam). */
enum {
    SD_VP_VOLL = 0x0000,
    SD_VP_VOLR = 0x0100,
    SD_VP_PITCH = 0x0200,
    SD_VP_ADSR1 = 0x0300,
    SD_VP_ADSR2 = 0x0400,
    SD_VP_ENVX = 0x0500,
    SD_VP_VOLXL = 0x0600,
    SD_VP_VOLXR = 0x0700,
    SD_P_MMIX = 0x0800,
    SD_P_MVOLL = 0x0980,
    SD_P_MVOLR = 0x0A80,
    SD_P_EVOLL = 0x0B80,
    SD_P_EVOLR = 0x0C80,
    SD_P_AVOLL = 0x0D80,
    SD_P_AVOLR = 0x0E80,
    SD_P_BVOLL = 0x0F80,
    SD_P_BVOLR = 0x1080
};

/* Switches (sceSdSetSwitch): one bit per voice of a core. */
enum {
    SD_S_PMON = 0x1300,
    SD_S_NON = 0x1400,
    SD_S_KON = 0x1500,
    SD_S_KOFF = 0x1600,
    SD_S_ENDX = 0x1700,
    SD_S_VMIXL = 0x1800,
    SD_S_VMIXEL = 0x1900,
    SD_S_VMIXR = 0x1A00,
    SD_S_VMIXER = 0x1B00
};

/* Addresses (sceSdSetAddr / sceSdGetAddr), in bytes of SPU2 memory. */
enum {
    SD_A_ESA = 0x1C00,
    SD_A_EEA = 0x1D00,
    SD_A_TSA = 0x1E00,
    SD_A_IRQA = 0x1F00,
    SD_VA_SSA = 0x2000,
    SD_VA_LSAX = 0x2100,
    SD_VA_NAX = 0x2200
};

/* Core attributes (sceSdSetCoreAttr), with the core in bit 0. */
enum {
    SD_C_EFFECT_ENABLE = 0x2,
    SD_C_IRQ_ENABLE = 0x4,
    SD_C_MUTE_ENABLE = 0x6,
    SD_C_NOISE_CLK = 0x8,
    SD_C_SPDIF_MODE = 0xA
};

/* Transfer modes. */
enum {
    SD_TRANS_WRITE = 0,
    SD_TRANS_READ = 1,
    SD_TRANS_STOP = 2,
    SD_TRANS_LOOP = 0x10
};

struct sd_effect_attr {
    int32_t core;
    int32_t mode;
    int16_t depth_l, depth_r;
    int32_t delay;
    int32_t feedback;
};

/* A transfer-complete handler: libsd calls it with the DMA channel. */
typedef int (*sd_trans_handler)(int channel, void *arg);

/*
 * Pointers are host pointers to the data in IOP memory (or to the driver's
 * own buffers); a null pointer stands for an IOP address outside IOP
 * memory. Every member must be set.
 */
struct sd_ops {
    int (*init)(void *user, int flag);
    void (*set_param)(void *user, uint16_t entry, uint16_t value);
    uint16_t (*get_param)(void *user, uint16_t entry);
    void (*set_switch)(void *user, uint16_t entry, uint32_t value);
    void (*set_addr)(void *user, uint16_t entry, uint32_t value);
    uint32_t (*get_addr)(void *user, uint16_t entry);
    void (*set_core_attr)(void *user, uint16_t entry, uint16_t value);
    int (*voice_trans)(void *user, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t spu_addr, uint32_t size);
    uint32_t (*voice_trans_status)(void *user, int16_t channel, int16_t flag);
    int (*block_trans)(void *user, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t size);
    uint32_t (*block_trans_status)(void *user, int16_t channel, int16_t flag);
    int (*set_effect_attr)(void *user, int core, const struct sd_effect_attr *attr);
    /* fn null removes the handler. */
    void (*set_trans_intr_handler)(void *user, int channel, sd_trans_handler fn, void *arg);
};

#ifdef __cplusplus
}
#endif

#endif
