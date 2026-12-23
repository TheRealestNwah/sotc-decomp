#ifndef KERNEL_ISYSSUBMSG_H
#define KERNEL_ISYSSUBMSG_H

typedef struct {
    int size;
    char *buf;
    int n;
    int wr;
    int rd;
} SubMsg;

void _isysCreateSubMsgQueue(SubMsg *q, char *buf, int size, int n);
int _isysRecvSubMsg(SubMsg *q, void *dst, int size);
int _isysSendSubMsg(SubMsg *q, void *src, int size);

#endif /* KERNEL_ISYSSUBMSG_H */
