#ifndef __GAM_EFFECT_H__
#define __GAM_EFFECT_H__

struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

extern unsigned char g_ucIsEdInGhostMode;

int COL_lHaveITakeSThgIntoTheMug(struct DNM_stMecObstacle* _a_stResultObstacle, struct HIE_tdstSuperObject_* _p_stSupObj, struct MAT_tdstTransformation_* _p_stStartPosition, struct MAT_tdstTransformation_* _p_stEndPosition);
void VU0_fn_vLoadPrgCollision(void);

#endif
