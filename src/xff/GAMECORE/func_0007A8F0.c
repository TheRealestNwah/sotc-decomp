extern char *GetSCRCharaAIWorkPtr(void *);
extern void isysRequestDeleteObj(void *);
extern void *SCRSetupWeaponPlayer(void *, int);
extern void SCRPlayerLostWeapon(int);
extern void _omakeGetFlagCls(int);
extern void _omakeSelectFlagCls(int);
extern void func_0007A670(void *);
extern void checkChangeWeaponTypeSwordToOther(int, int);

typedef struct {
    void *obj0;
    void *obj1;
    int kept0;
    int kept1;
    int type;
    unsigned char own0;
    unsigned char own1;
    char pad16[2];
    void *weapon;
} WeaponSlots;

/* Weapon change for the player: deletes the two held objects at w+0x60 (unless kept and not
   owned), recreates the weapon object, handles dropping weapon 9 and checks the sword change.
   The empty asm keeps the weapon test after the delete branch, as in the Original. */
static void func_0007A8F0(void *obj, int old)
{
    char *w = GetSCRCharaAIWorkPtr(obj);
    WeaponSlots *s = (WeaponSlots *)(w + 0x60);
    void *weapon;

    if (s->obj1 != 0) {
        if (s->own1 == 0) {
            if (s->kept1 == 0)
                isysRequestDeleteObj(s->obj1);
        } else {
            isysRequestDeleteObj(s->obj1);
        }
        s->obj1 = 0;
        s->kept1 = 1;
        s->own1 = 0;
    }
    if (s->obj0 != 0) {
        if (s->own0 == 0) {
            if (s->kept0 == 0)
                isysRequestDeleteObj(s->obj0);
        } else {
            isysRequestDeleteObj(s->obj0);
        }
        s->obj0 = 0;
        s->kept0 = 1;
        s->own0 = 0;
    }
    weapon = s->weapon;
    if (weapon != 0) {
        isysRequestDeleteObj(weapon);
        s->weapon = 0;
        weapon = 0;
    }
    __asm__("" : "+r"(weapon));
    if (weapon == 0)
        s->weapon = SCRSetupWeaponPlayer(obj, s->type);
    if (old == 9) {
        SCRPlayerLostWeapon(9);
        _omakeGetFlagCls(16);
        _omakeSelectFlagCls(16);
        if (*(int *)(w + 0x150) == 0)
            func_0007A670(obj);
    }
    checkChangeWeaponTypeSwordToOther(old, *(int *)(w + 0x70));
}
