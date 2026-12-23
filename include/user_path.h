#ifndef USER_PATH_H
#define USER_PATH_H

#include "common.h"

/* A character's user path work, kept by GAMECORE's path_work.c. A field named xNNN is at offset 0xNNN and its
 * meaning is unknown. */

typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    int i[4];
    s128 q;
} PathVec;

/* One entry of the passage list. */
typedef struct {
    PathVec pos;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} Passage;

/* The same 0x20 bytes where the Original copies them as four doublewords. */
typedef struct {
    union {
        long long d[2];
        float f[4];
        struct { float x, y, z, w; } v;
    } pos;
    int last;
    short point;
    short line;
    short x18;
    short x1A;
    int area;
} __attribute__((aligned(8))) Passage8;

/* The per-character user path work. */
typedef struct PathWork {
    PathVec pos;                  /* 0x000 */
    PathVec prevPos;              /* 0x010 */
    PathVec heading;              /* 0x020 */
    PathVec x30;                  /* 0x030 */
    int x40;                   /* 0x040 */
    char pad044[0xC];
    PathVec x50;                  /* 0x050 */
    PathVec goal;                 /* 0x060 */
    PathVec lastGoal;             /* 0x070 */
    int goalPoint;             /* 0x080 */
    int goalArea;              /* 0x084 */
    int startPoint;            /* 0x088 */
    int startArea;             /* 0x08C */
    int update;                /* 0x090 */
    int target;                /* 0x094 */
    char link[0xC];            /* 0x098 */
    int linked;                /* 0x0A4 */
    int hasDir;                /* 0x0A8 */
    int locked;                /* 0x0AC */
    PathVec dir;                  /* 0x0B0 */
    PathVec prevDir;              /* 0x0C0 */
    PathVec offset;               /* 0x0D0 */
    int attainMode;            /* 0x0E0 */
    float attainRad;           /* 0x0E4 */
    int stabilizeY;            /* 0x0E8 */
    int angleStabilizeY;       /* 0x0EC */
    int rayByRealCol;          /* 0x0F0 */
    int wideRay;               /* 0x0F4 */
    char pad0F8[0x8];
    union {
        Passage pass[20];      /* 0x100 */
        Passage8 pass8[20];    /* the same, copied as doublewords */
    };
    unsigned int count;        /* 0x380 */
    int execRayChk;            /* 0x384 */
    int lastExecRayChk;        /* 0x388 */
    int forceRouteAttr;        /* 0x38C */
    int routeColCheck;         /* 0x390 */
    int routeLock;             /* 0x394 */
    int playerWayColCheck;     /* 0x398 */
    int x39C;
    int mode;                  /* 0x3A0 */
    int x3A4;
    int x3A8;
    int x3AC;
    char pad3B0[0x4];
    char x3B4[0x4];
    float x3B8;
    int searchPointMax;        /* 0x3BC */
    float x3C0;
    int selfCol;               /* 0x3C4 */
    float reductionCos;        /* 0x3C8 */
    float x3CC;
    float x3D0;
    char pad3D4[0xC];
    PathVec x3E0;
    float x3F0;
    float x3F4;
    float x3F8;
    float x3FC;
    int x400;
    int x404;
    int finish;                /* 0x408 */
    int x40C;
    int useTemp;               /* 0x410 */
    int createTemp;            /* 0x414 */
    int appending;             /* 0x418 */
    int x41C;
    int x420;
    int x424;
    int x428;
    int x42C;
    int x430;
    int sortCount;             /* 0x434 */
    char pad438[0x1C00];
    int lastSortCount;         /* 0x2038 */
    char pad203C[0x1C00];
    float x3C3C;
    int x3C40;
    int callBack;              /* 0x3C44 */
    int callBackArg;           /* 0x3C48 */
    int *coliGroup;            /* 0x3C4C */
    int type;                  /* 0x3C50 */
    char x3C54[0x4];
} PathWork;

#endif /* USER_PATH_H */
