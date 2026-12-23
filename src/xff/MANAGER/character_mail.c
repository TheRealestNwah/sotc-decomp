/* Messages between MANAGER character objects: sent into a character's queue, and carried out when the
 * character next runs. */
#include "manager/character_class.h"

enum {
    CHARA_MAIL_CONTROL = 1,        /* start controlling another object */
    CHARA_MAIL_CONTROLLED = 2,     /* be controlled by another object */
    CHARA_MAIL_MOTION_SYNC = 3,    /* follow another character's motion */
    CHARA_MAIL_PARENT = 4,         /* be attached to a point of another object */
    CHARA_MAIL_ADD_MOTION_SYNC = 5 /* follow another character's motion as an addition */
};

typedef struct {
    union {
        void *object;
        char geometry[0x40];
    } to;
    void *from;
    int option;
    char x48[0x8];
    int type;
    char x54[0xC];
} CharaMail;

extern void *GetLayoutClass(void *);
extern int *GetDamageClass(void *);
extern void *GetGeometryPointerObject(void *);
extern void CopyGeometryPointer(void *, void *);
extern int _isysRecvSubMsg(void *, void *, int);
extern void _isysSendSubMsg(void *, void *, int);
extern void DecreaseDamageLockTime(void *, float);
extern void SendDirectDamageLetter(void *, void *, void *, float, void *);
#ifdef TARGET_PC
#define SendDirectDamageLetter(a0, a1, a2, a3, a4) \
    ((void (*)(int, int, int, int, float))SendDirectDamageLetter)(a0, a1, a2, a4, a3)
#endif
extern void ChangeCharacterObjControlTarget(void *, void *);
extern void ChangeCharacterObjControlledTarget(void *, void *, void *, int);
extern int ForceParentLayoutObj(void *, void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, Vec4 *, Vec4 *);
extern Vec4 ZeroPoint, IdentityQuaternion;

void ResetCharacterClassMailRelationalTriggerFlags(CharacterClass *c, float dt)
{
    DecreaseDamageLockTime(c->damage, dt);
}

void RecvCharacterObjMail(void *object)
{
    CharaMail mail;
    CharacterClass *c = GetCharacterClass(object);

    while (_isysRecvSubMsg(c->messageQueue, &mail, sizeof(mail)) != 0) {
        switch (mail.type) {
        case 0:
            break;
        case CHARA_MAIL_CONTROL:
            ChangeCharacterObjControlTarget(object, mail.to.object);
            break;
        case CHARA_MAIL_CONTROLLED:
            ChangeCharacterObjControlledTarget(object, mail.from, &mail, mail.option);
            break;
        case CHARA_MAIL_MOTION_SYNC:
            SetCharacterClassMotionNormalSyncMode(c, mail.to.object);
            break;
        case CHARA_MAIL_ADD_MOTION_SYNC:
            SetCharacterClassMotionAddSyncMode(c, mail.to.object);
            break;
        case CHARA_MAIL_PARENT: {
            CharacterClass *layout;

            ForceParentLayoutObj(object, &mail);
            layout = GetLayoutClass(object);
            layout->x70.q = ZeroPoint.q;
            layout->x60.q = IdentityQuaternion.q;
            break;
        }
        }
    }
}

/* Damages an object and, when it is attached to others, the objects it is attached to. */
int SendCharaAttackMsg(void *from, unsigned char *to, void *a2, void *a3, float damage)
{
    CharacterClass *layout;
    unsigned char *parent;

retry:
    layout = GetLayoutClass(to);
    if (GetDamageClass(to))
        SendDirectDamageLetter(from, to, a2, damage, a3);
    if (layout && layout->geometry) {
        parent = GetGeometryPointerObject(layout->ground);
        if (parent) {
            switch (to[8]) {
            case 0xA:
            case 0xB:
            case 0xD:
            case 0x16:
                to = parent;
                goto retry;
            }
        }
    }
    return 0;
}

int SendCharaControlChangeMsg(void *object, void *target)
{
    CharaMail mail;
    CharacterClass *c = GetCharacterClass(object);

    if (c == 0)
        return 0;
    mail.to.object = target;
    mail.type = CHARA_MAIL_CONTROL;
    _isysSendSubMsg(c->messageQueue, &mail, sizeof(mail));
    return 1;
}

int SendCharaControlledChangeMsg(void *object, void *from, void *geometry)
{
    CharacterClass *c = GetCharacterClass(object);
    CharacterClass *sender = GetCharacterClass(from);
    CharaMail mail;

    if (c == 0)
        return 0;
    mail.from = from;
    mail.type = CHARA_MAIL_CONTROLLED;
    CopyGeometryPointer(&mail, geometry);
    mail.option = sender->x754;
    _isysSendSubMsg(c->messageQueue, &mail, sizeof(mail));
    return 1;
}

int SendCharaMotionSyncStartMsg(void *object, void *target)
{
    CharaMail mail;
    CharacterClass *c = GetCharacterClass(object);

    if (c == 0)
        return 0;
    mail.to.object = target;
    mail.type = CHARA_MAIL_MOTION_SYNC;
    _isysSendSubMsg(c->messageQueue, &mail, sizeof(mail));
    return 1;
}

int SendCharaAddMotionSyncStartMsg(void *object, void *target)
{
    CharaMail mail;
    CharacterClass *c = GetCharacterClass(object);

    if (c == 0)
        return 0;
    mail.to.object = target;
    mail.type = CHARA_MAIL_ADD_MOTION_SYNC;
    _isysSendSubMsg(c->messageQueue, &mail, sizeof(mail));
    return 1;
}

/* Attaches the character to a node of another object at once, without going through its queue. */
int SendCharaNodeParentSetMsg(void *object, void *parent, int node)
{
    CharaMail mail;

    if (GetCharacterClass(object)) {
        CharacterClass *layout;

        mail.type = CHARA_MAIL_PARENT;
        SetGeometryPointerNodePosState(&mail, parent, node, &IdentityQuaternion, &ZeroPoint);
        ForceParentLayoutObj(object, &mail);
        layout = GetLayoutClass(object);
        layout->x70.q = ZeroPoint.q;
        layout->x60.q = IdentityQuaternion.q;
        return 1;
    }
    return 0;
}
