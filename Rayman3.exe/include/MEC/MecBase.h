#ifndef __MEC_MECBASE_H__
#define __MEC_MECBASE_H__

#include "HDL.h"
#include "MTH/MTH3d.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;

struct DNM_stParsingDatas {
    struct MTH3D_tdstVector_ stPosition;
    float xOutAlpha;
    struct MTH3D_tdstVector_ stVector;
};

extern float MEC_g_xClimbSpeedLimit;
extern int g_iNewMecaTribe;

void DNM_fn_vSetHangingLimit(struct DNM_stDynamics* p_stDynamic, float xValue);
void MEC_fn_vImposeActorMatrix(struct HIE_tdstSuperObject_* hSupObj);
void MEC_fn_vUpdateSpeed(struct HIE_tdstSuperObject_* hSupObj);
struct DNM_stDynamics* MEC_p_stDynamicsBaseMechanics(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct DNM_stParsingDatas* p_stParsingDatas, DNM_tdxHandleToMecIdentityCard h_MecIdCard, float xDT);
void MEC_vImposeRelativeRotation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstMatrix_* p_stRotationMatrix);
void MEC_vImposeRotationMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hRotationMatrix);
void MEC_vImposeRotationVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stX, struct MTH3D_tdstVector_* p_stY, struct MTH3D_tdstVector_* p_stZ);
void MEC_vImposeTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_vInitTranslation(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MTH3D_tdstVector_* p_stVector);
void MEC_vTurnAbsolute(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_vTurnAroundZAxis(struct DNM_stDynamics* p_stDynamic, float xAngle);
void MEC_fn_vSwimObstacleManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT);

#endif
