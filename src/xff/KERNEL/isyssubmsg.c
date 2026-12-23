/* KERNEL sub thread message queues: rings of fixed size messages that drop the oldest when full. */
#include "kernel/isyssubmsg.h"

extern void *memcpy(void *, const void *, unsigned int);

void _isysCreateSubMsgQueue(SubMsg *q, char *buf, int size, int n)
{
    q->buf = buf;
    q->size = size;
    q->n = n;
    q->rd = 0;
    q->wr = 0;
}

int _isysRecvSubMsg(SubMsg *q, void *dst, int size)
{
    int r;
    if (q->size != size)
        return 0;
    if (q->rd == q->wr)
        return 0;
    memcpy(dst, q->buf + q->rd * q->size, size);
    r = q->rd + 1;
    if (r >= q->n)
        r = 0;
    q->rd = r;
    return 1;
}

int _isysSendSubMsg(SubMsg *q, void *src, int size)
{
    int w;
    if (q->size != size)
        return 0;
    w = q->wr + 1 < q->n ? q->wr + 1 : 0;
    if (w == q->rd)
        q->rd = w + 1 < q->n ? w + 1 : 0;
    memcpy(q->buf + q->wr * q->size, src, size);
    q->wr = w;
    return 1;
}
