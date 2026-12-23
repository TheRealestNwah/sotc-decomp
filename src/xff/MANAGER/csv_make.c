/* MANAGER CSV output (func_000DFA98 .. csvMakeCreateNewSegment): sends CSV commands to the development host through
   nicosysd. */

#ifdef TARGET_PC
#include <stdarg.h>
#else
typedef char *va_list;
#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))
#endif

typedef struct Ptn Ptn;

typedef struct {
    int id, unknown04, size;
} ReadPacket;

extern Ptn rootPtn;
extern char B_001507B8[]; /* line buffer: 0x1000 bytes and a guard byte */

extern int strlen(const char *);
extern int vsprintf(char *, const char *, va_list);
extern int iosSPrintf(char *, const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern int nicosysdRecvDataRead(int, int, int);
extern void nicosysdSendDataStart(void *, int, Ptn *, int);
extern void nicosysdSendDataWrite(void *, const void *, int);
extern void nicosysdExec(int, int, int);

/* Reads the reply. */
static void func_000DFA98(int reader, ReadPacket *packet)
{
    unsigned char buffer[packet->size];
    nicosysdRecvDataRead(reader, (int)buffer, packet->size);
}

int csvMakeOpen(const char *name)
{
    char buffer[0x20];
    int response[4];
    int command;
    int size;
    int length = strlen(name);
    char filename[length + 60];
    command = 1000;
    size = length + 60;
    length += 68;
    iosSPrintf(filename, "%s", name);
    nicosysdSendDataStart(buffer, 1001, &rootPtn, length);
    nicosysdSendDataWrite(buffer, &command, 4);
    nicosysdSendDataWrite(buffer, &size, 4);
    nicosysdSendDataWrite(buffer, filename, size);
    nicosysdExec((int)buffer, (int)response, (int)func_000DFA98);
    return response[1];
}

int csvMakeBlockWriteData(int id, const char *format, ...)
{
    char buffer[0x20];
    int response[4];
    int command = 2006;
    int size;
    va_list args;
    va_start(args, format);
    B_001507B8[0x1000] = 0;
    vsprintf(B_001507B8, format, args);
    if (B_001507B8[0x1000] != 0)
        iosJumpRecoverPoint("csvMakeBlockWriteData:buffer over\n");
    size = strlen(B_001507B8) + 1;
    nicosysdSendDataStart(buffer, 1001, &rootPtn, size + 12);
    nicosysdSendDataWrite(buffer, &command, 4);
    nicosysdSendDataWrite(buffer, &id, 4);
    nicosysdSendDataWrite(buffer, &size, 4);
    nicosysdSendDataWrite(buffer, B_001507B8, size);
    nicosysdExec((int)buffer, (int)response, (int)func_000DFA98);
    return response[1];
}

int csvMakeClose(int id)
{
    char buffer[0x20];
    int response[4];
    int command = 2000;
    nicosysdSendDataStart(buffer, 1001, &rootPtn, 8);
    nicosysdSendDataWrite(buffer, &command, 4);
    nicosysdSendDataWrite(buffer, &id, 4);
    nicosysdExec((int)buffer, (int)response, (int)func_000DFA98);
    return response[1];
}

int csvMakeDeleteSegment(int id, const char *name)
{
    char buffer[0x20];
    int response[4];
    int command;
    int size = strlen(name) + 1;
    command = 2001;
    nicosysdSendDataStart(buffer, 1001, &rootPtn, size + 12);
    nicosysdSendDataWrite(buffer, &command, 4);
    nicosysdSendDataWrite(buffer, &id, 4);
    nicosysdSendDataWrite(buffer, &size, 4);
    nicosysdSendDataWrite(buffer, name, size);
    nicosysdExec((int)buffer, (int)response, (int)func_000DFA98);
    return response[1];
}

int csvMakeCreateNewSegment(int id, const char *name)
{
    char buffer[0x20];
    int response[4];
    int command;
    int size = strlen(name) + 1;
    command = 2003;
    nicosysdSendDataStart(buffer, 1001, &rootPtn, size + 12);
    nicosysdSendDataWrite(buffer, &command, 4);
    nicosysdSendDataWrite(buffer, &id, 4);
    nicosysdSendDataWrite(buffer, &size, 4);
    nicosysdSendDataWrite(buffer, name, size);
    nicosysdExec((int)buffer, (int)response, (int)func_000DFA98);
    return response[1];
}
