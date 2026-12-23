#ifndef __GAM_COLLISIO_H__
#define __GAM_COLLISIO_H__

#include <math.h>

struct COL_tdstCollideObject_;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

void COL_fn_vNewStaticCollisionForCharacter(struct HIE_tdstSuperObject_* _hCharacter, struct HIE_tdstSuperObject_* _hSector, struct MAT_tdstTransformation_* _p_stStartMatrix, struct MAT_tdstTransformation_* _p_stEndMatrix);
void COL_fn_vStaticCollisionWithPartOfTreeForSector(struct HIE_tdstSuperObject_* _p_stEngineObj, struct HIE_tdstSuperObject_* _p_stSuperObj, struct COL_tdstCollideObject_* _p_stDynamicGeoColl, struct MAT_tdstTransformation_* _p_stStartMatrix, struct MAT_tdstTransformation_* _p_stEndMatrix);
void fn_vNewTestStaticCollideFor2Characters(struct HIE_tdstSuperObject_* hCharacter, struct COL_tdstCollideObject_* _hDynamicZdm, struct HIE_tdstSuperObject_* hStaticCharacter, struct MAT_tdstTransformation_* p_stStartMatrix, struct MAT_tdstTransformation_* p_stEndMatrix);
int COL_lHaveITakeSThgIntoTheMug(struct DNM_stMecObstacle* _a_stResultObstacle, struct HIE_tdstSuperObject_* _p_stSupObj, struct MAT_tdstTransformation_* _p_stStartPosition, struct MAT_tdstTransformation_* _p_stEndPosition);

__inline float MTH3D_M_xNorm3(float xX, float xY, float xZ)
{
    float xResult;
    xResult = xX * xX + xY * xY + xZ * xZ; xResult = (float)sqrt((double)(xResult));
    return xResult;
}

#endif
