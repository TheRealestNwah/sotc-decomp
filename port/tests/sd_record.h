/*
 * An sd_ops implementation for tests (sound/sd.h): records every libsd call
 * the Sound driver makes and answers reads deterministically, so two
 * drivers given the same commands can be compared call for call.
 *
 * Reads: a parameter reads back its last written value (ENVX and never
 * written entries give a value derived from the entry and a seed), NAX
 * comes from `nax[]`, transfer status from `block_status` (voice transfers
 * always report done).
 *
 * Pointers are recorded as IOP offsets when they point into `iop_ram` below
 * `iop_limit` (data the EE placed there), and otherwise by a hash of the
 * bytes transferred (a driver's own buffer, whose address differs between
 * the C driver and the oracle).
 */
#ifndef SOTC_PORT_TESTS_SD_RECORD_H
#define SOTC_PORT_TESTS_SD_RECORD_H

#include "sd.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum sd_call_op {
    SDC_INIT, SDC_SET_PARAM, SDC_GET_PARAM, SDC_SET_SWITCH, SDC_SET_ADDR, SDC_GET_ADDR, SDC_SET_CORE_ATTR,
    SDC_VOICE_TRANS, SDC_VOICE_TRANS_STATUS, SDC_BLOCK_TRANS, SDC_BLOCK_TRANS_STATUS, SDC_SET_EFFECT_ATTR,
    SDC_SET_TRANS_INTR_HANDLER
};

struct sd_call {
    int op;
    uint32_t a, b, c, d, e, f; /* arguments in order; pointers as below */
    int ptr;                   /* 0 none, 1 IOP offset in c, 2 hash in c, 3 null */
};

struct sd_record {
    struct sd_call *calls;
    int count, cap;
    uint8_t *iop_ram;
    uint32_t iop_limit;
    uint32_t seed;
    uint16_t param[0x2000]; /* last written value per parameter entry (entry >> 0 & 0x1FFF) */
    uint8_t param_set[0x2000];
    uint32_t nax[48];
    uint32_t block_status;
    uint8_t *block_buffer[2]; /* the last block transfer's buffer per channel */
    sd_trans_handler handler[2];
    void *handler_arg[2];
};

static uint32_t sdr_hash(const uint8_t *p, uint32_t n)
{
    uint32_t h = 2166136261u;
    for (uint32_t i = 0; i < n; i++)
        h = (h ^ p[i]) * 16777619u;
    return h;
}

static struct sd_call *sdr_add(struct sd_record *r, int op)
{
    if (r->count == r->cap) {
        int cap = r->cap ? r->cap * 2 : 1024;
        struct sd_call *c = realloc(r->calls, (size_t)cap * sizeof *c);
        if (!c) {
            fprintf(stderr, "sd_record: out of memory\n");
            exit(1);
        }
        r->calls = c;
        r->cap = cap;
    }
    struct sd_call *c = &r->calls[r->count++];
    memset(c, 0, sizeof *c);
    c->op = op;
    return c;
}

static void sdr_pointer(struct sd_record *r, struct sd_call *c, const uint8_t *p, uint32_t size, int hash_data)
{
    if (!p)
        c->ptr = 3;
    else if (p >= r->iop_ram && p < r->iop_ram + r->iop_limit) {
        c->ptr = 1;
        c->c = (uint32_t)(p - r->iop_ram);
    } else {
        c->ptr = 2;
        c->c = hash_data ? sdr_hash(p, size) : 0;
    }
}

static int sdr_init(void *u, int flag)
{
    struct sd_record *r = u;
    sdr_add(r, SDC_INIT)->a = (uint32_t)flag;
    return 0;
}

static void sdr_set_param(void *u, uint16_t entry, uint16_t value)
{
    struct sd_record *r = u;
    struct sd_call *c = sdr_add(r, SDC_SET_PARAM);
    c->a = entry;
    c->b = value;
    r->param[entry & 0x1FFF] = value;
    r->param_set[entry & 0x1FFF] = 1;
}

static uint16_t sdr_get_param(void *u, uint16_t entry)
{
    struct sd_record *r = u;
    sdr_add(r, SDC_GET_PARAM)->a = entry;
    if ((entry & 0xFF00) != SD_VP_ENVX && r->param_set[entry & 0x1FFF])
        return r->param[entry & 0x1FFF];
    return (uint16_t)((entry * 2654435761u + r->seed) >> 16);
}

static void sdr_set_switch(void *u, uint16_t entry, uint32_t value)
{
    struct sd_call *c = sdr_add(u, SDC_SET_SWITCH);
    c->a = entry;
    c->b = value;
}

static void sdr_set_addr(void *u, uint16_t entry, uint32_t value)
{
    struct sd_call *c = sdr_add(u, SDC_SET_ADDR);
    c->a = entry;
    c->b = value;
}

static uint32_t sdr_get_addr(void *u, uint16_t entry)
{
    struct sd_record *r = u;
    sdr_add(r, SDC_GET_ADDR)->a = entry;
    if ((entry & 0xFF00) == SD_VA_NAX)
        return r->nax[(entry & 1) * 24 + ((entry >> 1) & 31) % 24];
    return 0;
}

static void sdr_set_core_attr(void *u, uint16_t entry, uint16_t value)
{
    struct sd_call *c = sdr_add(u, SDC_SET_CORE_ATTR);
    c->a = entry;
    c->b = value;
}

static int sdr_voice_trans(void *u, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t spu_addr, uint32_t size)
{
    struct sd_record *r = u;
    struct sd_call *c = sdr_add(r, SDC_VOICE_TRANS);
    c->a = (uint32_t)(uint16_t)channel;
    c->b = mode;
    c->d = spu_addr;
    c->e = size;
    sdr_pointer(r, c, iop, size, (mode & 3) == SD_TRANS_WRITE);
    return 0;
}

static uint32_t sdr_voice_trans_status(void *u, int16_t channel, int16_t flag)
{
    struct sd_call *c = sdr_add(u, SDC_VOICE_TRANS_STATUS);
    c->a = (uint32_t)(uint16_t)channel;
    c->b = (uint32_t)(uint16_t)flag;
    return 1;
}

static int sdr_block_trans(void *u, int16_t channel, uint16_t mode, uint8_t *iop, uint32_t size)
{
    struct sd_record *r = u;
    struct sd_call *c = sdr_add(r, SDC_BLOCK_TRANS);
    c->a = (uint32_t)(uint16_t)channel;
    c->b = mode;
    c->e = size;
    sdr_pointer(r, c, iop, size, (mode & 3) == SD_TRANS_WRITE && iop);
    if (channel >= 0 && channel < 2 && iop)
        r->block_buffer[channel] = iop;
    return 0;
}

static uint32_t sdr_block_trans_status(void *u, int16_t channel, int16_t flag)
{
    struct sd_record *r = u;
    struct sd_call *c = sdr_add(r, SDC_BLOCK_TRANS_STATUS);
    c->a = (uint32_t)(uint16_t)channel;
    c->b = (uint32_t)(uint16_t)flag;
    return r->block_status;
}

static int sdr_set_effect_attr(void *u, int core, const struct sd_effect_attr *attr)
{
    struct sd_call *c = sdr_add(u, SDC_SET_EFFECT_ATTR);
    c->a = (uint32_t)core;
    c->b = (uint32_t)attr->mode;
    c->c = (uint32_t)attr->core;
    c->d = (uint32_t)(uint16_t)attr->depth_l << 16 | (uint16_t)attr->depth_r;
    c->e = (uint32_t)attr->delay;
    c->f = (uint32_t)attr->feedback;
    return 0;
}

static void sdr_set_trans_intr_handler(void *u, int channel, sd_trans_handler fn, void *arg)
{
    struct sd_record *r = u;
    struct sd_call *c = sdr_add(r, SDC_SET_TRANS_INTR_HANDLER);
    c->a = (uint32_t)channel;
    c->b = fn != 0;
    if (channel >= 0 && channel < 2) {
        r->handler[channel] = fn;
        r->handler_arg[channel] = arg;
    }
}

static const struct sd_ops sd_record_ops = {
    sdr_init, sdr_set_param, sdr_get_param, sdr_set_switch, sdr_set_addr, sdr_get_addr, sdr_set_core_attr,
    sdr_voice_trans, sdr_voice_trans_status, sdr_block_trans, sdr_block_trans_status, sdr_set_effect_attr,
    sdr_set_trans_intr_handler,
};

static inline void sd_record_init(struct sd_record *r, uint8_t *iop_ram, uint32_t iop_limit, uint32_t seed)
{
    memset(r, 0, sizeof *r);
    r->iop_ram = iop_ram;
    r->iop_limit = iop_limit;
    r->seed = seed;
}

static inline void sd_record_free(struct sd_record *r)
{
    free(r->calls);
    r->calls = 0;
    r->count = r->cap = 0;
}

/* Fires the transfer-complete handler of `channel`, as libsd would. */
static inline int sd_record_fire(struct sd_record *r, int channel)
{
    return r->handler[channel] ? r->handler[channel](channel, r->handler_arg[channel]) : -1;
}

static inline const char *sd_call_name(int op)
{
    static const char *const names[] = {
        "init", "set_param", "get_param", "set_switch", "set_addr", "get_addr", "set_core_attr", "voice_trans",
        "voice_trans_status", "block_trans", "block_trans_status", "set_effect_attr", "set_trans_intr_handler"
    };
    return op >= 0 && op < (int)(sizeof names / sizeof names[0]) ? names[op] : "?";
}

static inline void sd_call_print(FILE *f, const struct sd_call *c)
{
    fprintf(f, "%s(%X, %X, %X, %X, %X, %X) ptr=%d\n", sd_call_name(c->op), (unsigned)c->a, (unsigned)c->b,
            (unsigned)c->c, (unsigned)c->d, (unsigned)c->e, (unsigned)c->f, c->ptr);
}

static inline int sd_call_equal(const struct sd_call *x, const struct sd_call *y)
{
    return x->op == y->op && x->a == y->a && x->b == y->b && x->c == y->c && x->d == y->d && x->e == y->e &&
           x->f == y->f && x->ptr == y->ptr;
}

#endif
