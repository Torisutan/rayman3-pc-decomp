#ifndef __MEC_MECOPT_H__
#define __MEC_MECOPT_H__

#include "acp_base.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

extern int lZWaterValidity;
extern float g_xZWater;

ACP_tdxBool MEC_fn_bCollision(int* p_lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* p_stSupObj, struct MAT_tdstTransformation_* p_stStartPosition, struct MAT_tdstTransformation_* p_stEndPosition, ACP_tdxBool bBackFace);
void MEC_fn_vAddSpeed(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vAddStream(struct DNM_stDynamics* p_stDynamic, int xDT, ACP_tdxBool bSlide);
void MEC_fn_vAddTiltSpeed(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vAdditionnalTranslation(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vAdjustScaleData(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vCancelTilt(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vGravitySpeed(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vImposeRotation(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vImposeSpeed(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vInertia(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vPositionLimit(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stSafePreviousPosition);
void MEC_fn_vProposeSpeed(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vSpeedLimit(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);

#endif
