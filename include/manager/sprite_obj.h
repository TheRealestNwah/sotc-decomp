#ifndef MANAGER_SPRITE_OBJ_H
#define MANAGER_SPRITE_OBJ_H

/* MANAGER sprite objects (src/xff/MANAGER/sprite_obj.c). Names of fields and types are descriptive; a field named xNN is
 * at offset 0xNN and its meaning is unknown. */

#define SPRITE_OBJ 0xE /* ISys object type */

struct SpriteObj;

typedef struct {
    char **sprites;
    int count;
    int maxLayer;
    float x;
    float y;
    float offsetX;
    float offsetY;
    int color;
    float x20;
    float x24;
    float x28;
    int x2C;
    float x30;
    int x34;
    int x38;
    float x3C;
    float x40;
    float x44;
    int x48;
    int visible;
    int flushed;
    void (*draw)(struct SpriteObj *);
} SpriteClass;

typedef struct SpriteObj {
    void *heap;
    int x4;
    unsigned char type;
    char pad9[0x17];
    char script[0x70];
    SpriteClass sprite;
} SpriteObj;

/* One sprite of a sprite object. */
typedef struct {
    unsigned int sym;
    int w4;
    int layer;
    float x, y;
    float sx, sy;
    float u0, v0, u1, v1;
    float r, g, b, a;
    float rotation;
    int blend;
    int b1, b2;
    int w4C;
    void *sprite;
} SpriteDef;

typedef struct {
    int x0;
    unsigned int *ref; /* the SpriteDefs */
    int count;
    float x;
    float y;
    float x14;
    float x18;
    float x1C;
    int x20;
    float x24;
    float x28;
    float x2C;
    float x30;
    int x34;
    int deleteFunc;
    int script[1];
} SpriteObjDef;

int InitSpriteObj(SpriteObj *obj, SpriteObjDef *def);
void *GetSpriteClass(SpriteObj *obj);
int FlushSpriteObj(SpriteObj *obj);
void DeleteScriptSpriteObj(SpriteObj *obj);
void *GetScriptSpriteClass(SpriteObj *obj);
int GetSpriteObjWorkSize(SpriteObjDef *def);
int GetScriptSpriteObjWorkSize(SpriteObjDef *def);
SpriteObj *CreateScriptSpriteObj(void *heap, int extra, SpriteObjDef *def);
void ExecScriptSpriteObj(void);

#endif
