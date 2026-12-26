#ifndef __MEC_MECOPT_H__
#define __MEC_MECOPT_H__

#include "acp_base.h"

struct DNM_stDynamics;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

extern int lZWaterValidity;
extern float g_xZWater;

void MEC_fn_vAddSpeed(struct DNM_stDynamics* p_stDynamic, float xDT, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vAddStream(struct DNM_stDynamics* p_stDynamic, float xDT, ACP_tdxBool bSlide);
void MEC_fn_vAddTiltSpeed(struct DNM_stDynamics* p_stDynamic, float xDt);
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
