typedef struct {
    int pad0;
    unsigned int bits;
    int node;
} NodeDef;

extern char *GetCharacterClass(void *);
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, float, float, float, float, float, float, void *);
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_LEFT;
extern NodeDef *SkelFocusDef_LEOBone_B_HIP_B_L;
extern NodeDef *SkelFocusDef_LEOBone_B_HIP_B_R;
extern NodeDef *SkelFocusDef_LEOBone_F_JOWAN_L;
extern NodeDef *SkelFocusDef_LEOBone_F_JOWAN_R;

void nico_leoBodyExpression(void *obj)
{
    char *c = GetCharacterClass(obj);
    void *pp = c + 0x470;
    int exp = *(int *)(c + 0x338);
    int a0 = *(int *)(c + 0x358);
    int a1 = *(int *)(c + 0x2E8);
    float k = 12.0f;
    float fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT->bits >> 18) & 0xFFF);
    float fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT->bits >> 18) & 0xFFF);
    float rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT->bits >> 18) & 0xFFF);
    float rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_LEFT->bits >> 18) & 0xFFF);
    float front = fr + fl;
    float hip = front * k;

    _setRootXYZHPB(a0, a1, pp, c + 0x40, ((fl + rl) - fr - rr) * -0.1f, ((fl + rl) + fr + rr) * 0.2f, (front - rr - rl) * 0.4f, 0.0f, (front - rr - rl) * k, ((fl + rl) - fr - rr) * -3.0f, c + 0x90);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_L->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_R->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_L->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_R->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
}
