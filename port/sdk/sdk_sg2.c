#include "sdk_sg2.h"

#include "sdk_iop.h"
#include "sdk_sif.h"

#include <string.h>

static void *serve(void *user, int fno, void *data, int size)
{
    struct sdk_sg2 *s = user;
    int count = size / (int)sizeof(struct sg2_cmd);

    /* The driver serves every function number the same way. */
    (void)fno;
    memcpy(s->cmds, data, (size_t)count * sizeof(struct sg2_cmd));
    if (s->lock)
        s->lock(s->lock_user);
    sg2drv_rpc(&s->drv, s->cmds, count, s->reply);
    if (s->unlock)
        s->unlock(s->lock_user);
    return s->reply;
}

/* An IOP reboot restarts the driver from scratch. */
static void reset(void *user)
{
    struct sdk_sg2 *s = user;

    if (s->lock)
        s->lock(s->lock_user);
    sg2drv_init(&s->drv, sdk_iop_ram(), s->sd, s->sd_user);
    if (s->unlock)
        s->unlock(s->lock_user);
}

int sdk_sg2_start(struct sdk_sg2 *server, const struct sd_ops *sd, void *sd_user, void (*lock)(void *user),
                  void (*unlock)(void *user), void *lock_user)
{
    memset(server, 0, sizeof(*server));
    server->sd = sd;
    server->sd_user = sd_user;
    server->lock = lock;
    server->unlock = unlock;
    server->lock_user = lock_user;
    sg2drv_init(&server->drv, sdk_iop_ram(), sd, sd_user);
    return sdk_sif_register_server(SG2_RPC_SERVER, serve, reset, server,
                                   SG2_MAX_COMMANDS * (uint32_t)sizeof(struct sg2_cmd));
}
