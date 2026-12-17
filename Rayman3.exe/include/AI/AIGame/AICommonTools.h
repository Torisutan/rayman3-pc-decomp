#ifndef __AI_AIGAME_AICOMMONTOOLS_H__
#define __AI_AIGAME_AICOMMONTOOLS_H__

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

float acosf(float x);
void fn_CollisionRayCast(struct HIE_tdstSuperObject_* hSender, struct MTH3D_tdstVector_* p_vPoint, struct MTH3D_tdstVector_* p_vDirection, unsigned long ulMode);
void fn_GetPersoBanking(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_GetPersoHorizon(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_GetPersoNegativeSighting(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_GetPersoSighting(struct MTH3D_tdstVector_* p_stDest, struct HIE_tdstSuperObject_* hSuperObjPerso);
void fn_RotateVectorByAngle(struct MTH3D_tdstVector_* vector1, float xAngle, struct MTH3D_tdstVector_* vector2);
int fn_bCollideWithGround(struct HIE_tdstSuperObject_* hPerso);
int fn_bIsValidObject(struct HIE_tdstSuperObject_* pPerso);
float fn_xAngleVectorVertical(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);
float fn_xAngleVectorXOY(struct MTH3D_tdstVector_* stVectorU, struct MTH3D_tdstVector_* stVectorV);

#endif
