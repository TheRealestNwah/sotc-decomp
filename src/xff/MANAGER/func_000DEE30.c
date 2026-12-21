/* The two inlined receive loops allocate differently: the first keeps the
   pin-free copy, the refill one pins got to $s0, and the refill size is the
   opaque copy of rest unless it is 2 or more. */
extern int LoaderSysCheckCDBootMode(void);
extern int dsysRead(int fd, void *buffer, int size);
extern void iosJumpRecoverPoint(const char *, ...);
extern char B_001507A8[];
extern int B_001507AC;
extern int B_001507B0;

static inline int recvAll(int fd, char *buf, int size)
{
    register int got asm("$16");
    int r;

    got = 0;
    if (LoaderSysCheckCDBootMode() == 1) {
        dsysRead(fd, buf + got, size);
        return 0;
    }
    while (size > 0) {
        r = dsysRead(fd, buf + got, size);
        if (r < 0) {
            return -1;
        }
        size -= r;
        got += r;
    }
    return 0;
}

static inline int recvAll2(int fd, char *buf, int size)
{
    int got;
    int r;

    got = 0;
    if (LoaderSysCheckCDBootMode() == 1) {
        dsysRead(fd, buf + got, size);
        return 0;
    }
    while (size > 0) {
        r = dsysRead(fd, buf + got, size);
        if (r < 0) {
            return -1;
        }
        size -= r;
        got += r;
    }
    return 0;
}

extern void *memcpy(void *, const void *, unsigned int);

static int func_000DEE30(int fd, char *buf, int size)
{
    int done = 0;
    int n;
    register int rest asm("$6");
    int ac;

    if (B_001507B0 < size) {
        iosJumpRecoverPoint("readRecvBuff:recv size over %d < %d\n", B_001507B0, size);
    }
    while (size != 0) {
        n = 1 - B_001507AC;
        n = n < size ? n : size;
        if (n != 0) {
            memcpy(buf + done, B_001507A8 + B_001507AC, n);
            size -= n;
            done += n;
            B_001507AC += n;
            B_001507B0 -= n;
        }
        if (size > 0) {
            recvAll2(fd, buf + done, size);
            B_001507B0 -= size;
            size = 0;
        }
        rest = B_001507B0;
        if (rest != 0) {
            ac = B_001507AC;
            if (ac == 1) {
                register int m asm("$16");
                int z;

                m = rest;
                __asm__("" : "+r"(m));
                z = m;
                if (m >= 2)
                    z = ac;
                B_001507AC = 0;
                recvAll(fd, B_001507A8, z);
            }
        }
    }
    return 0;
}
