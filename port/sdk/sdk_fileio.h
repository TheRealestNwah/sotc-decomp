/*
 * The EE file I/O calls (libkernl's fileio) for the Native port
 * (docs/sdk-adapters.md).
 *
 * Retail Game code opens only `cdrom0:` files through these, read-only:
 * the IOP modules KERNEL loads by reading them into EE memory. The port
 * opens those on the Disc image attached with sdk_cdvd_attach, using the
 * same path rules as sceCdSearchFile. `host0:` (the developers' PC) and
 * every call that writes fail, since the port compiles that debug code out.
 */
#ifndef SOTC_PORT_SDK_FILEIO_H
#define SOTC_PORT_SDK_FILEIO_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define SCE_RDONLY 0x0001
#define SCE_WRONLY 0x0002
#define SCE_RDWR 0x0003

#define SCE_SEEK_SET 0
#define SCE_SEEK_CUR 1
#define SCE_SEEK_END 2

#define SCE_STM_FREG 0x0010 /* sce_stat.st_mode: a regular file */

/* Negative results. */
#define SDK_FILEIO_ENOENT (-2)
#define SDK_FILEIO_EBADF (-9)
#define SDK_FILEIO_EACCES (-13)
#define SDK_FILEIO_EINVAL (-22)
#define SDK_FILEIO_EMFILE (-24)
#define SDK_FILEIO_ENODEV (-19)

#define SDK_FILEIO_MAX_FILES 16

/* The stat block, 64 bytes; the game reads st_size at byte 8. */
struct sce_stat {
    uint32_t st_mode;
    uint32_t st_attr;
    uint32_t st_size;
    uint8_t st_ctime[8];
    uint8_t st_atime[8];
    uint8_t st_mtime[8];
    uint32_t st_hisize;
    uint32_t st_private[6];
};

/* Closes every open file, as an IOP reboot would. */
void sdk_fileio_reset(void);

/* Returns a descriptor (0 or more) or a negative error. The mode argument
 * of the SDK's variadic form is accepted and ignored. */
int sceOpen(const char *name, int flags, ...);
int sceClose(int fd);
int sceRead(int fd, void *buf, int size);
int sceWrite(int fd, const void *buf, int size);
int sceLseek(int fd, int offset, int whence);
int64_t sceLseek64(int fd, int64_t offset, int whence);
int sceGetstat(const char *name, struct sce_stat *stat);
int sceChstat(const char *name, const struct sce_stat *stat, unsigned int mask);
int sceMkdir(const char *name, int mode);
int sceRmdir(const char *name);
int sceRemove(const char *name);
int sceDevctl(const char *name, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen);
int sceFsReset(void);

#ifdef __cplusplus
}
#endif

#endif
