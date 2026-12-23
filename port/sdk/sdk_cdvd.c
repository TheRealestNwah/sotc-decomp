#include "sdk_cdvd.h"

#include "ee_kernel.h"
#include <stdio.h>

#include "sdk_iop.h"

#include <string.h>
#include <time.h>

static struct {
    DiscImage *disc;
    int error;
    int media;
    int fixed_clock;
    sceCdCLOCK clock;
    sceCdPOffFunc poff;
    void *poff_arg;
} cd;

void sdk_cdvd_attach(DiscImage *disc)
{
    cd.disc = disc;
    cd.error = SCECdErNO;
}

DiscImage *sdk_cdvd_disc(void)
{
    return cd.disc;
}

void sdk_cdvd_set_clock(const sceCdCLOCK *clock)
{
    cd.fixed_clock = clock != NULL;
    if (clock)
        cd.clock = *clock;
}

static uint8_t bcd(int value)
{
    return (uint8_t)(((value / 10) << 4) | (value % 10));
}

void sdk_cdvd_clock_from_time(int64_t utc_seconds, sceCdCLOCK *clock)
{
    /* Japan time is UTC+9 all year. Days to a civil date: Howard Hinnant's
     * days_from_civil inverse, valid for any day count. */
    int64_t t = utc_seconds + 9 * 3600;
    int64_t days = t / 86400, secs = t % 86400;
    int64_t z, era, doe, yoe, doy, mp, y;
    int d, m;

    if (secs < 0) {
        secs += 86400;
        days--;
    }
    z = days + 719468;
    era = (z >= 0 ? z : z - 146096) / 146097;
    doe = z - era * 146097;
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    y = yoe + era * 400;
    doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    mp = (5 * doy + 2) / 153;
    d = (int)(doy - (153 * mp + 2) / 5 + 1);
    m = (int)(mp < 10 ? mp + 3 : mp - 9);
    if (m <= 2)
        y++;

    memset(clock, 0, sizeof(*clock));
    clock->second = bcd((int)(secs % 60));
    clock->minute = bcd((int)(secs / 60 % 60));
    clock->hour = bcd((int)(secs / 3600));
    clock->day = bcd(d);
    clock->month = bcd(m);
    /* The clock holds two digits of the year from 2000. */
    clock->year = bcd((int)(((y - 2000) % 100 + 100) % 100));
}

int sdk_cdvd_power_button(void)
{
    if (!cd.poff)
        return 0;
    cd.poff(cd.poff_arg);
    return 1;
}

int sceCdInit(int mode)
{
    (void)mode;
    cd.error = SCECdErNO;
    return 1;
}

int sceCdMmode(int media)
{
    cd.media = media;
    return 1;
}

int sceCdSearchFile(sceCdlFILE *file, const char *name)
{
    DiscFile found;
    const char *path = name, *base;
    size_t n;

    if (!cd.disc || !file || !name)
        return 0;
    /* libcdvd takes disc paths; a device prefix is tolerated. */
    if (strncmp(path, "cdrom0:", 7) == 0)
        path += 7;
    if (disc_find_file(cd.disc, path, &found) != DISC_OK)
        return 0;
    memset(file, 0, sizeof(*file));
    file->lsn = found.lsn;
    file->size = found.size;
    base = path;
    for (const char *p = path; *p; p++)
        if (*p == '\\' || *p == '/')
            base = p + 1;
    n = strlen(base);
    if (n > sizeof(file->name) - 1)
        n = sizeof(file->name) - 1;
    memcpy(file->name, base, n);
    return 1;
}

/* Reads into `dst`, or records a read error. A read of 0 sectors succeeds. */
static int read_sectors(uint32_t lsn, uint32_t sectors, void *dst)
{
    if (!cd.disc)
        return 0;
    if (!dst || disc_read_sectors(cd.disc, lsn, sectors, dst) != DISC_OK)
        cd.error = SCECdErREAD;
    else
        cd.error = SCECdErNO;
    { extern unsigned long long ee_kernel_time(void); fprintf(stderr, "DBG cd %llu lsn %u n %u err %d\n", ee_kernel_time() / 16683, lsn, sectors, cd.error); }
    return 1;
}

int sceCdRead(uint32_t lsn, uint32_t sectors, void *buf, const sceCdRMode *mode)
{
    (void)mode;
    return read_sectors(lsn, sectors, buf);
}

int sceCdReadIOPm(uint32_t lsn, uint32_t sectors, uint32_t iop_addr, const sceCdRMode *mode)
{
    uint8_t *dst = NULL;

    (void)mode;
    if (sectors <= SDK_IOP_RAM_SIZE / DISC_SECTOR_SIZE)
        dst = sdk_iop_ptr(iop_addr, sectors * DISC_SECTOR_SIZE);
    return read_sectors(lsn, sectors, dst);
}

int sceCdSync(int mode)
{
    /* The reads are done, but the drive's time still passes: a blocking wait
     * takes one field, so the frame threads run while the game loads. Outside a
     * thread this does nothing. */
    if (mode == 0)
        ee_DelayThread(16683);
    return 0;
}

int sceCdGetError(void)
{
    return cd.error;
}

int sceCdStatus(void)
{
    return cd.disc ? SCECdStatPause : SCECdStatStop;
}

int sceCdDiskReady(int mode)
{
    (void)mode;
    return cd.disc ? SCECdComplete : SCECdNotReady;
}

int sceCdReadClock(sceCdCLOCK *clock)
{
    if (!clock)
        return 0;
    if (cd.fixed_clock)
        *clock = cd.clock;
    else
        sdk_cdvd_clock_from_time((int64_t)time(NULL), clock);
    clock->stat = 0;
    return 1;
}

sceCdPOffFunc sceCdPOffCallback(sceCdPOffFunc func, void *arg)
{
    sceCdPOffFunc old = cd.poff;

    cd.poff = func;
    cd.poff_arg = arg;
    return old;
}

int sceCdPowerOff(int *status)
{
    if (status)
        *status = 0;
    return 1;
}
