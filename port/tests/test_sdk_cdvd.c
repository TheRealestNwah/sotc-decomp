/* libcdvd, file I/O and IOP memory on a synthetic Disc image. */
#include "check.h"
#include "sdk_cdvd.h"
#include "sdk_fileio.h"
#include "sdk_iop.h"
#include "synthetic.h"

#include <stdlib.h>
#include <string.h>

static unsigned char nico[3 * 2048 + 100];
static unsigned char irx[700];

static DiscImage *open_sample(unsigned char **image)
{
    IsoEntry entries[] = {
        {NULL, "NICO.DAT;1", nico, sizeof nico},
        {"MODULES", "LIBSD.IRX;1", irx, sizeof irx},
    };
    DiscImage *disc = NULL;
    size_t size;

    for (size_t i = 0; i < sizeof nico; i++)
        nico[i] = (unsigned char)(i * 13 + 5);
    for (size_t i = 0; i < sizeof irx; i++)
        irx[i] = (unsigned char)(i ^ 0xA5);
    *image = iso_build(entries, 2, &size);
    CHECK_EQ(disc_open_memory(*image, size, &disc), DISC_OK);
    return disc;
}

static void test_no_disc(void)
{
    sceCdlFILE file;
    unsigned char buf[2048];

    sdk_cdvd_attach(NULL);
    CHECK_EQ(sceCdInit(0), 1);
    CHECK_EQ(sceCdDiskReady(1), SCECdNotReady);
    CHECK_EQ(sceCdStatus(), SCECdStatStop);
    CHECK_EQ(sceCdSearchFile(&file, "\\NICO.DAT;1"), 0);
    /* Not accepted: the game's retry loop waits for a disc. */
    CHECK_EQ(sceCdRead(0, 1, buf, NULL), 0);
    CHECK_EQ(sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDONLY), SDK_FILEIO_ENOENT);
}

static void test_search_and_read(DiscImage *disc)
{
    sceCdlFILE file;
    sceCdRMode mode = {0, 0, 0, 0};
    unsigned char buf[4 * 2048];

    sdk_cdvd_attach(disc);
    CHECK_EQ(sceCdInit(0), 1);
    CHECK_EQ(sceCdMmode(SCECdDVD), 1);
    CHECK_EQ(sceCdDiskReady(1), SCECdComplete);
    CHECK_EQ(sceCdDiskReady(0), SCECdComplete);
    CHECK_EQ(sceCdStatus(), SCECdStatPause);

    memset(&file, 0xEE, sizeof file);
    CHECK_EQ(sceCdSearchFile(&file, "\\NICO.DAT;1"), 1);
    CHECK_EQ(file.size, sizeof nico);
    CHECK(strcmp(file.name, "NICO.DAT;1") == 0);
    for (int i = 0; i < 8; i++)
        CHECK_EQ(file.date[i], 0);
    CHECK_EQ(sceCdSearchFile(&file, "cdrom0:\\MODULES\\LIBSD.IRX;1"), 1);
    CHECK_EQ(file.size, sizeof irx);
    CHECK(strcmp(file.name, "LIBSD.IRX;1") == 0);
    CHECK_EQ(sceCdSearchFile(&file, "\\MISSING.BIN;1"), 0);

    /* The stream read: whole sectors, then sync and error check. */
    CHECK_EQ(sceCdSearchFile(&file, "\\NICO.DAT;1"), 1);
    memset(buf, 0, sizeof buf);
    CHECK_EQ(sceCdRead(file.lsn + 1, 2, buf, &mode), 1);
    CHECK_EQ(sceCdSync(0), 0);
    CHECK_EQ(sceCdSync(1), 0);
    CHECK_EQ(sceCdGetError(), SCECdErNO);
    CHECK(memcmp(buf, nico + 2048, 2 * 2048) == 0);

    /* Past the end of the image: accepted, then reported as a read error,
     * which the next good read clears. */
    CHECK_EQ(sceCdRead(disc_sector_count(disc) - 1, 2, buf, &mode), 1);
    CHECK_EQ(sceCdGetError(), SCECdErREAD);
    CHECK_EQ(sceCdRead(file.lsn, 1, buf, &mode), 1);
    CHECK_EQ(sceCdGetError(), SCECdErNO);
    CHECK(memcmp(buf, nico, 2048) == 0);
}

static void test_read_iop(DiscImage *disc)
{
    sceCdlFILE file;

    sdk_cdvd_attach(disc);
    sdk_iop_clear();
    CHECK_EQ(sceCdSearchFile(&file, "\\NICO.DAT;1"), 1);
    CHECK_EQ(sceCdReadIOPm(file.lsn, 3, 0x10000, NULL), 1);
    CHECK_EQ(sceCdGetError(), SCECdErNO);
    CHECK(memcmp(sdk_iop_ram() + 0x10000, nico, 3 * 2048) == 0);
    /* A kseg mirror of the same address. */
    CHECK_EQ(sceCdReadIOPm(file.lsn + 1, 1, 0xA0020000, NULL), 1);
    CHECK(memcmp(sdk_iop_ram() + 0x20000, nico + 2048, 2048) == 0);
    /* Past the end of IOP memory: an error, nothing written. */
    CHECK_EQ(sceCdReadIOPm(file.lsn, 2, SDK_IOP_RAM_SIZE - 2048, NULL), 1);
    CHECK_EQ(sceCdGetError(), SCECdErREAD);
    CHECK_EQ(sdk_iop_ram()[SDK_IOP_RAM_SIZE - 1], 0);
    CHECK_EQ(sceCdReadIOPm(file.lsn, 0x80000000u, 0, NULL), 1);
    CHECK_EQ(sceCdGetError(), SCECdErREAD);

    CHECK(sdk_iop_ptr(0, SDK_IOP_RAM_SIZE) == sdk_iop_ram());
    CHECK(sdk_iop_ptr(0x9FFFFFFF, 1) == NULL);
    CHECK(sdk_iop_ptr(SDK_IOP_RAM_SIZE - 4, 4) == sdk_iop_ram() + SDK_IOP_RAM_SIZE - 4);
    CHECK(sdk_iop_ptr(SDK_IOP_RAM_SIZE - 4, 5) == NULL);
}

static void test_clock(void)
{
    sceCdCLOCK clock, fixed = {9, 0x56, 0x34, 0x12, 0, 0x31, 0x12, 0x05};

    /* 2005-12-31 03:04:05 UTC is 12:04:05 Japan time. */
    sdk_cdvd_clock_from_time(1135998245, &clock);
    CHECK_EQ(clock.second, 0x05);
    CHECK_EQ(clock.minute, 0x04);
    CHECK_EQ(clock.hour, 0x12);
    CHECK_EQ(clock.day, 0x31);
    CHECK_EQ(clock.month, 0x12);
    CHECK_EQ(clock.year, 0x05);
    /* 2005-12-31 20:00:00 UTC is already 2006-01-01 in Japan. */
    sdk_cdvd_clock_from_time(1136059200, &clock);
    CHECK_EQ(clock.hour, 0x05);
    CHECK_EQ(clock.day, 0x01);
    CHECK_EQ(clock.month, 0x01);
    CHECK_EQ(clock.year, 0x06);
    /* A leap day. */
    sdk_cdvd_clock_from_time(951782400, &clock); /* 2000-02-29 00:00 UTC */
    CHECK_EQ(clock.day, 0x29);
    CHECK_EQ(clock.month, 0x02);
    CHECK_EQ(clock.year, 0x00);

    sdk_cdvd_set_clock(&fixed);
    CHECK_EQ(sceCdReadClock(&clock), 1);
    CHECK_EQ(clock.stat, 0);
    CHECK_EQ(clock.second, 0x56);
    CHECK_EQ(clock.year, 0x05);
    sdk_cdvd_set_clock(NULL);
    CHECK_EQ(sceCdReadClock(&clock), 1);
    CHECK_EQ(clock.stat, 0);
    CHECK((clock.month & 0x0F) <= 9 && clock.month >= 1 && clock.month <= 0x12);
    CHECK_EQ(sceCdReadClock(NULL), 0);
}

static int poff_calls;
static void on_poff(void *arg)
{
    poff_calls += *(int *)arg;
}

static void test_power_off(void)
{
    int weight = 3, status = -1;

    CHECK_EQ(sdk_cdvd_power_button(), 0);
    CHECK(sceCdPOffCallback(on_poff, &weight) == NULL);
    CHECK_EQ(sdk_cdvd_power_button(), 1);
    CHECK_EQ(poff_calls, 3);
    CHECK(sceCdPOffCallback(NULL, NULL) == on_poff);
    CHECK_EQ(sceCdPowerOff(&status), 1);
    CHECK_EQ(status, 0);
}

static void test_fileio(DiscImage *disc)
{
    struct sce_stat st;
    unsigned char buf[1000];
    int fd, fds[SDK_FILEIO_MAX_FILES];

    sdk_cdvd_attach(disc);
    sdk_fileio_reset();
    CHECK_EQ(sizeof(struct sce_stat), 64u);

    /* What iosLoadIopModule does: open, size from getstat, read whole. */
    fd = sceOpen("cdrom0:\\MODULES\\LIBSD.IRX;1", SCE_RDONLY, 0);
    CHECK(fd >= 0);
    memset(&st, 0xEE, sizeof st);
    CHECK_EQ(sceGetstat("cdrom0:\\MODULES\\LIBSD.IRX;1", &st), 0);
    CHECK_EQ(((const uint32_t *)&st)[2], sizeof irx);
    CHECK_EQ(st.st_mode, SCE_STM_FREG);
    CHECK_EQ(sceRead(fd, buf, sizeof buf), (int)sizeof irx);
    CHECK(memcmp(buf, irx, sizeof irx) == 0);
    CHECK_EQ(sceRead(fd, buf, sizeof buf), 0);

    /* Seeks. */
    CHECK_EQ(sceLseek(fd, 10, SCE_SEEK_SET), 10);
    CHECK_EQ(sceLseek(fd, 5, SCE_SEEK_CUR), 15);
    CHECK_EQ(sceRead(fd, buf, 4), 4);
    CHECK(memcmp(buf, irx + 15, 4) == 0);
    CHECK_EQ(sceLseek(fd, -100, SCE_SEEK_END), (int)sizeof irx - 100);
    CHECK_EQ(sceRead(fd, buf, 1000), 100);
    CHECK(memcmp(buf, irx + sizeof irx - 100, 100) == 0);
    CHECK_EQ(sceLseek(fd, -1, SCE_SEEK_SET), SDK_FILEIO_EINVAL);
    CHECK_EQ(sceLseek(fd, 0, 7), SDK_FILEIO_EINVAL);
    CHECK_EQ(sceLseek(fd, 5000, SCE_SEEK_SET), 5000);
    CHECK_EQ(sceRead(fd, buf, 10), 0);
    CHECK_EQ(sceWrite(fd, buf, 10), SDK_FILEIO_EACCES);
    CHECK_EQ(sceClose(fd), 0);
    CHECK_EQ(sceClose(fd), SDK_FILEIO_EBADF);
    CHECK_EQ(sceRead(fd, buf, 1), SDK_FILEIO_EBADF);

    /* The 64-bit seek. */
    fd = sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDONLY);
    CHECK(fd >= 0);
    CHECK_EQ(sceLseek64(fd, 2048, SCE_SEEK_SET), 2048);
    CHECK_EQ(sceRead(fd, buf, 1000), 1000);
    CHECK(memcmp(buf, nico + 2048, 1000) == 0);
    CHECK_EQ(sceClose(fd), 0);

    /* Not on the disc, not cdrom0:, or for writing. */
    CHECK_EQ(sceOpen("cdrom0:\\MISSING.IRX;1", SCE_RDONLY), SDK_FILEIO_ENOENT);
    CHECK_EQ(sceOpen("host0:CDIMAGE/MODULES/SOCKOND2.IRX", SCE_RDONLY), SDK_FILEIO_ENODEV);
    CHECK_EQ(sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDWR), SDK_FILEIO_EACCES);
    CHECK_EQ(sceOpen("cdrom0:\\NICO.DAT;1", SCE_WRONLY), SDK_FILEIO_EACCES);
    CHECK_EQ(sceGetstat("host0:x", &st), SDK_FILEIO_ENODEV);
    CHECK_EQ(sceMkdir("host0:x", 0777), SDK_FILEIO_EACCES);
    CHECK_EQ(sceRemove("host0:x"), SDK_FILEIO_EACCES);
    CHECK_EQ(sceRmdir("host0:x"), SDK_FILEIO_EACCES);
    CHECK_EQ(sceChstat("host0:x", &st, 0), SDK_FILEIO_EACCES);
    CHECK_EQ(sceDevctl("pfs:", 0x5003, NULL, 0, NULL, 0), 0);
    CHECK_EQ(sceFsReset(), 0);

    /* Running out of descriptors. */
    for (int i = 0; i < SDK_FILEIO_MAX_FILES; i++) {
        fds[i] = sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDONLY);
        CHECK_EQ(fds[i], i);
    }
    CHECK_EQ(sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDONLY), SDK_FILEIO_EMFILE);
    CHECK_EQ(sceClose(fds[3]), 0);
    CHECK_EQ(sceOpen("cdrom0:\\NICO.DAT;1", SCE_RDONLY), 3);
    sdk_fileio_reset();
    CHECK_EQ(sceRead(0, buf, 1), SDK_FILEIO_EBADF);
}

int main(void)
{
    unsigned char *image;
    DiscImage *disc;

    test_no_disc();
    disc = open_sample(&image);
    test_search_and_read(disc);
    test_read_iop(disc);
    test_clock();
    test_power_off();
    test_fileio(disc);
    sdk_cdvd_attach(NULL);
    disc_close(disc);
    free(image);
    return check_finish("test_sdk_cdvd");
}
