/*
 * libcdvd for the Native port, over the Disc image reader (ADR 0008, ADR 0011;
 * contracts in docs/sdk-adapters.md).
 *
 * Reads are synchronous: sceCdRead and sceCdReadIOPm have read every sector
 * when they return, so sceCdSync never has anything to wait for. Errors a
 * read hits are reported afterwards by sceCdGetError, as on the PS2.
 *
 * The host attaches the owner's Disc image with sdk_cdvd_attach before Game
 * code runs. Without one the drive reports no disc.
 */
#ifndef SOTC_PORT_SDK_CDVD_H
#define SOTC_PORT_SDK_CDVD_H

#include <stdint.h>

#include "disc_image.h"

#ifdef __cplusplus
extern "C" {
#endif

/* A file found by sceCdSearchFile: the libcdvd 3.0 layout, 32 bytes. */
typedef struct sceCdlFILE {
    uint32_t lsn;
    uint32_t size;
    char name[16];
    uint8_t date[8]; /* left zero by the port */
} sceCdlFILE;

/* Read mode. The port ignores it. */
typedef struct sceCdRMode {
    uint8_t trycount;
    uint8_t spindlctrl;
    uint8_t datapattern;
    uint8_t pad;
} sceCdRMode;

/* The real-time clock: BCD fields, Japan time, year counted from 2000. */
typedef struct sceCdCLOCK {
    uint8_t stat;
    uint8_t second;
    uint8_t minute;
    uint8_t hour;
    uint8_t pad;
    uint8_t day;
    uint8_t month;
    uint8_t year;
} sceCdCLOCK;

#define SCECdNotReady 6 /* sceCdDiskReady */
#define SCECdComplete 2

#define SCECdStatStop 0x00 /* sceCdStatus */
#define SCECdStatPause 0x0A

#define SCECdErNO 0x00 /* sceCdGetError */
#define SCECdErREAD 0x30

#define SCECdCD 1 /* sceCdMmode */
#define SCECdDVD 2

/* Host side. */

/* Attaches the Disc image the drive reads (NULL takes it out). The caller
 * keeps it open while attached. Clears the last error. */
void sdk_cdvd_attach(DiscImage *disc);
DiscImage *sdk_cdvd_disc(void);

/* Sets a fixed clock for sceCdReadClock, so Reference runs replay with the
 * same time; NULL goes back to the host clock. */
void sdk_cdvd_set_clock(const sceCdCLOCK *clock);

/* Fills `clock` with the time `utc_seconds` (seconds since 1970, UTC) shows
 * on a PS2 clock: Japan time, BCD. */
void sdk_cdvd_clock_from_time(int64_t utc_seconds, sceCdCLOCK *clock);

/* The console's power button: calls the callback registered with
 * sceCdPOffCallback, if any. Returns 1 if one was called. */
int sdk_cdvd_power_button(void);

/* libcdvd */

int sceCdInit(int mode);
int sceCdMmode(int media);
int sceCdSearchFile(sceCdlFILE *file, const char *name);
int sceCdRead(uint32_t lsn, uint32_t sectors, void *buf, const sceCdRMode *mode);
int sceCdReadIOPm(uint32_t lsn, uint32_t sectors, uint32_t iop_addr, const sceCdRMode *mode);
int sceCdSync(int mode);
int sceCdGetError(void);
int sceCdStatus(void);
int sceCdDiskReady(int mode);
int sceCdReadClock(sceCdCLOCK *clock);
/* Registers the power-off callback; returns the previous one. */
typedef void (*sceCdPOffFunc)(void *arg);
sceCdPOffFunc sceCdPOffCallback(sceCdPOffFunc func, void *arg);
int sceCdPowerOff(int *status);

#ifdef __cplusplus
}
#endif

#endif
