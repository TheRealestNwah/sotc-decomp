#include "sdk_pad.h"

#include <string.h>

static struct {
    int connected[SDK_PAD_PORTS];
    Ps2PadState state[SDK_PAD_PORTS];
    uint8_t small[SDK_PAD_PORTS], big[SDK_PAD_PORTS];
    int socket_port[SDK_PAD_MAX_SOCKETS]; /* port + 1, 0 when free */
} pads;

void sdk_pad_set(int port, const Ps2PadState *state)
{
    if (port < 0 || port >= SDK_PAD_PORTS)
        return;
    pads.connected[port] = state != NULL;
    if (state)
        pads.state[port] = *state;
    else
        pads.small[port] = pads.big[port] = 0;
}

int sdk_pad_motors(int port, uint8_t *small, uint8_t *big)
{
    if (port < 0 || port >= SDK_PAD_PORTS)
        return -1;
    if (small)
        *small = pads.small[port];
    if (big)
        *big = pads.big[port];
    return 0;
}

void sdk_pad_reset(void)
{
    memset(&pads, 0, sizeof(pads));
}

/* The port a socket reads, or -1. */
static int socket_port(int socket)
{
    if (socket < 0 || socket >= SDK_PAD_MAX_SOCKETS || !pads.socket_port[socket])
        return -1;
    return pads.socket_port[socket] - 1;
}

int scePad2Init(int mode)
{
    (void)mode;
    return 1;
}

int scePad2End(void)
{
    memset(pads.socket_port, 0, sizeof(pads.socket_port));
    return 1;
}

int scePad2CreateSocket(const scePad2SocketParam *param, void *buffer)
{
    (void)buffer;
    if (!param || param->port < 0 || param->port >= SDK_PAD_PORTS)
        return -1;
    for (int s = 0; s < SDK_PAD_MAX_SOCKETS; s++) {
        if (!pads.socket_port[s]) {
            pads.socket_port[s] = param->port + 1;
            return s;
        }
    }
    return -1;
}

int scePad2DeleteSocket(int socket)
{
    if (socket_port(socket) < 0)
        return -1;
    pads.socket_port[socket] = 0;
    return 1;
}

int scePad2GetState(int socket)
{
    int port = socket_port(socket);

    return port >= 0 && pads.connected[port] ? scePad2StateStable : scePad2StateNoLink;
}

int scePad2GetButtonProfile(int socket, uint8_t *profile)
{
    int port = socket_port(socket);

    if (port < 0 || !pads.connected[port] || !profile)
        return 0;
    /* A DualShock 2: every digital button (bytes 0 and 1), then one bit per
     * analog byte that follows the buttons in a read: the four stick axes
     * and the twelve pressures. */
    memset(profile, 0xFF, SDK_PAD_PROFILE_SIZE);
    return SDK_PAD_PROFILE_SIZE;
}

int scePad2Read(int socket, uint8_t *data)
{
    uint8_t report[PAD_REPORT_SIZE];
    int port = socket_port(socket);

    if (port < 0 || !pads.connected[port] || !data)
        return -1;
    pad_report(&pads.state[port], report);
    memcpy(data, report + 2, SDK_PAD_READ_SIZE);
    return SDK_PAD_READ_SIZE;
}

static unsigned bits(const uint8_t *data, int pos, int count)
{
    unsigned v = 0;

    for (int i = 0; i < count; i++)
        v |= (unsigned)((data[(pos + i) / 8] >> ((pos + i) % 8)) & 1) << i;
    return v;
}

int sceVibSetActParam(int socket, int profile_size, const uint8_t *profile, int data_size, const uint8_t *data)
{
    int port = socket_port(socket), pos = 0, need;
    uint8_t p;

    if (port < 0 || !pads.connected[port] || profile_size < 1 || !profile || data_size < 0)
        return -1;
    p = profile[0];
    need = ((p & 1) ? 1 : 0) + ((p & 2) ? 8 : 0);
    if (need > data_size * 8 || (need && !data))
        return -1;
    if (p & 1) {
        pads.small[port] = (uint8_t)bits(data, pos, 1);
        pos += 1;
    }
    if (p & 2)
        pads.big[port] = (uint8_t)bits(data, pos, 8);
    return 1;
}

int sceDbcInit(void)
{
    return 1;
}
