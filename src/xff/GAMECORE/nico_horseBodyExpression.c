/* Tilts the horse's root and bones from the four leg expression points. _setNodeHPBIllegal takes its three angles right after the node, as in kirin_boss.c. */

typedef struct 
{
  int pad0;
  unsigned int bits;
} NodeDef;
typedef struct 
{
  int pad0[2];
  int node;
} FocusDef;
extern char *GetCharacterClass(void *);
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, void *, float, float, float, float, float, float);
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_HORSE_REAR_LEFT;
extern FocusDef *SkelFocusDef_HORSEBone_KOSI;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_A_L;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_B_L;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_A_R;
extern FocusDef *SkelFocusDef_HORSEBone_B_HIP_B_R;
extern FocusDef *SkelFocusDef_HORSEBone_MUNE;
extern FocusDef *SkelFocusDef_HORSEBone_F_KATA_L;
extern FocusDef *SkelFocusDef_HORSEBone_F_JOWAN_L;
extern FocusDef *SkelFocusDef_HORSEBone_F_KATA_R;
extern FocusDef *SkelFocusDef_HORSEBone_F_JOWAN_R;
extern FocusDef *SkelFocusDef_HORSEBone_KUBI_A;
extern FocusDef *SkelFocusDef_HORSEBone_KUBI_B;
inline static float MIN(float a, float b)
{
  return (a <= b) ? (a) : (b);
}

inline static float MAX(float a, float b)
{
  return (b <= a) ? (a) : (b);
}

void nico_horseBodyExpression(void *obj)
{
  int a1;
  int a0;
  int exp;
  char *c;
  float fr;
  float fl;
  float rr;
  float rl;
  c = GetCharacterClass(obj);
  exp = *((int *) (c + 0x338));
  a0 = *((int *) (c + 0x358));
  a1 = *((int *) (c + 0x2E8));
  fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_FRONT_RIGHT->bits >> 18) & 0xFFF);
  fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_FRONT_LEFT->bits >> 18) & 0xFFF);
  rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_REAR_RIGHT->bits >> 18) & 0xFFF);
  rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_REAR_LEFT->bits >> 18) & 0xFFF);
  _setRootXYZHPB(a0, a1, c + 0x470, c + 0x40, c + 0x90, ((fr + rr) - (fl + rl)) / 10.0f, (((MIN(fl, fr) * 4.0f) + rr) + rl) / 6.0f, ((MIN(fl, fr) - MIN(rr, rl)) * 0.25f) + (((MAX(fl, fr) * 0.5f) - MAX(rr, rl)) / 12.0f), ((fl + rr) - (fr + rl)) * 10.0f, ((fr + fl) - (rr + rl)) * 11.0f, 0.0f);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KOSI->node, 0.0f, (MIN(rr, rl) * (-40.0f)) + (MIN(fr, fl) * 40.0f), (((rl - rr) * 20.0f) - ((fl - fr) * 5.0f)) * 0.5, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_A_L->node, rr * (-5.0f), 0.0f, 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_B_L->node, 0.0f, (((rr * 30.0f) - (rl * 40.0f)) + (fr * 15.0f)) + (MIN(fl, fr) * 30.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_A_R->node, rl * 5.0f, 0.0f, 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_B_R->node, 0.0f, (((rl * 30.0f) - (rr * 40.0f)) + (fl * 15.0f)) + (MIN(fl, fr) * 30.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_MUNE->node, (fr - fl) * (-2.0f), ((fr + fl) - (rr + rl)) * 10.0f, ((fr - fl) * 10.0f) - ((rr - rl) * 5.0f), a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_KATA_L->node, (fr - fl) * 5.0f, ((fl - (fr * 0.5f)) * 20.0f) + (MIN(rr, rl) * 10.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_JOWAN_L->node, 0.0f, (((fr - (fl * 3.0f)) * 10.0f) + (rr * 10.0f)) + (rl * 7.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_KATA_R->node, (fr - fl) * 5.0f, ((fr - (fl * 0.5f)) * 20.0f) + (MIN(rr, rl) * 10.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_JOWAN_R->node, 0.0f, (((fl - (fr * 3.0f)) * 10.0f) + (rl * 10.0f)) + (rr * 7.0f), 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KUBI_A->node, (rr - rl) * 20.0f, ((rr + rl) - (fr + fl)) * 20.0f, 0.0f, a0, a1, c + 0x470);
  _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KUBI_B->node, (fl - fr) * 20.0f, (rr - rl) * 5.0f, 0.0f, a0, a1, c + 0x470);
}
