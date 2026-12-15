#include "sdk_fileio.h"

#include "sdk_cdvd.h"

#include <string.h>

static struct {
    int used;
    DiscFile file;
    uint64_t pos;
} files[SDK_FILEIO_MAX_FILES];

/* Finds a cdrom0: file. Returns 0 or a negative error. */
static int find(const char *name, DiscFile *out)
{
    DiscImage *disc = sdk_cdvd_disc();

    if (!name)
        return SDK_FILEIO_EINVAL;
    if (strncmp(name, "cdrom0:", 7) != 0 && strncmp(name, "cdrom:", 6) != 0)
        return SDK_FILEIO_ENODEV;
    if (!disc)
        return SDK_FILEIO_ENOENT;
    name = strchr(name, ':') + 1;
    return disc_find_file(disc, name, out) == DISC_OK ? 0 : SDK_FILEIO_ENOENT;
}

static int fd_ok(int fd)
{
    return fd >= 0 && fd < SDK_FILEIO_MAX_FILES && files[fd].used;
}

void sdk_fileio_reset(void)
{
    memset(files, 0, sizeof(files));
}

int sceOpen(const char *name, int flags, ...)
{
    DiscFile file;
    int r;

    if ((flags & SCE_RDWR) != SCE_RDONLY)
        return SDK_FILEIO_EACCES;
    r = find(name, &file);
    if (r < 0)
        return r;
    for (int fd = 0; fd < SDK_FILEIO_MAX_FILES; fd++) {
        if (!files[fd].used) {
            files[fd].used = 1;
            files[fd].file = file;
            files[fd].pos = 0;
            return fd;
        }
    }
    return SDK_FILEIO_EMFILE;
}

int sceClose(int fd)
{
    if (!fd_ok(fd))
        return SDK_FILEIO_EBADF;
    files[fd].used = 0;
    return 0;
}

int sceRead(int fd, void *buf, int size)
{
    DiscImage *disc = sdk_cdvd_disc();
    uint64_t left;
    uint32_t n;

    if (!fd_ok(fd) || !disc)
        return SDK_FILEIO_EBADF;
    if (size < 0 || (!buf && size))
        return SDK_FILEIO_EINVAL;
    left = files[fd].pos < files[fd].file.size ? files[fd].file.size - files[fd].pos : 0;
    n = (uint32_t)size < left ? (uint32_t)size : (uint32_t)left;
    if (n && disc_read(disc, (uint64_t)files[fd].file.lsn * DISC_SECTOR_SIZE + files[fd].pos, buf, n) != DISC_OK)
        return SDK_FILEIO_EINVAL;
    files[fd].pos += n;
    return (int)n;
}

int sceWrite(int fd, const void *buf, int size)
{
    (void)buf;
    (void)size;
    return fd_ok(fd) ? SDK_FILEIO_EACCES : SDK_FILEIO_EBADF;
}

int64_t sceLseek64(int fd, int64_t offset, int whence)
{
    int64_t base;

    if (!fd_ok(fd))
        return SDK_FILEIO_EBADF;
    switch (whence) {
    case SCE_SEEK_SET:
        base = 0;
        break;
    case SCE_SEEK_CUR:
        base = (int64_t)files[fd].pos;
        break;
    case SCE_SEEK_END:
        base = files[fd].file.size;
        break;
    default:
        return SDK_FILEIO_EINVAL;
    }
    if (offset < -base)
        return SDK_FILEIO_EINVAL;
    files[fd].pos = (uint64_t)(base + offset);
    return base + offset;
}

int sceLseek(int fd, int offset, int whence)
{
    int64_t r = sceLseek64(fd, offset, whence);
    return r > INT32_MAX ? SDK_FILEIO_EINVAL : (int)r;
}

int sceGetstat(const char *name, struct sce_stat *stat)
{
    DiscFile file;
    int r = find(name, &file);

    if (r < 0)
        return r;
    if (stat) {
        memset(stat, 0, sizeof(*stat));
        stat->st_mode = SCE_STM_FREG;
        stat->st_size = file.size;
    }
    return 0;
}

int sceChstat(const char *name, const struct sce_stat *stat, unsigned int mask)
{
    (void)name;
    (void)stat;
    (void)mask;
    return SDK_FILEIO_EACCES;
}

int sceMkdir(const char *name, int mode)
{
    (void)name;
    (void)mode;
    return SDK_FILEIO_EACCES;
}

int sceRmdir(const char *name)
{
    (void)name;
    return SDK_FILEIO_EACCES;
}

int sceRemove(const char *name)
{
    (void)name;
    return SDK_FILEIO_EACCES;
}

int sceDevctl(const char *name, int cmd, void *arg, unsigned int arglen, void *buf, unsigned int buflen)
{
    (void)name;
    (void)cmd;
    (void)arg;
    (void)arglen;
    (void)buf;
    (void)buflen;
    return 0;
}

int sceFsReset(void)
{
    return 0;
}
