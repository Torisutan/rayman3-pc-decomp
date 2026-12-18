#ifndef __MEC_MECBASE_H__
#define __MEC_MECBASE_H__

#include "HDL.h"
#include "MAT/matsprot.h"
#include "MTH/MTH3d.h"
#include "MEC/DNMCame.h"

struct DNM_stDynamics;
struct DNM_stReport;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;

struct DNM_stDynamicsBaseBlock {
    int m_lObjectType;
    int m_pCurrentIdCard;
    unsigned int ulFlags;
    unsigned int ulEndFlags;
    float m_xGravity;
    float m_xSlopeLimit;
    float m_xCosSlope;
    float m_xSlide;
    float m_xRebound;
    struct MTH3D_tdstVector_ m_stImposeSpeed;
    struct MTH3D_tdstVector_ m_stProposeSpeed;
    struct MTH3D_tdstVector_ m_stPreviousSpeed;
    struct MTH3D_tdstVector_ m_stScale;
    struct MTH3D_tdstVector_ m_stSpeedAnim;
    struct MTH3D_tdstVector_ m_stSafeTranslation;
    struct MTH3D_tdstVector_ m_stAddTranslation;
    struct MAT_tdstTransformation_ m_stPreviousMatrix;
    struct MAT_tdstTransformation_ m_stCurrentMatrix;
    struct MTH3D_tdstMatrix_ m_stImposeRotationMatrix;
    unsigned char m_ucNbFrame;
    struct DNM_stReport* m_pstReport;
};

struct MTH_stMove {
    struct MTH3D_tdstVector_ m_stLinear;
    struct MTH_stRotation m_stAngular;
};

extern float MEC_g_xClimbSpeedLimit;
extern int g_iNewMecaTribe;

int DNM_fn_eIdentityCardGetType(DNM_tdxHandleToMecIdentityCard _hCurrent);
void DNM_fn_vSetHangingLimit(struct DNM_stDynamics* p_stDynamic, float xValue);
void MEC_fn_vImposeActorMatrix(struct HIE_tdstSuperObject_* hSupObj);
void MEC_fn_vUpdateSpeed(struct HIE_tdstSuperObject_* hSupObj);
struct DNM_stDynamics* MEC_p_stDynamicsBaseMechanics(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT);
void MEC_vImposeRelativeRotation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstMatrix_* p_stRotationMatrix);
void MEC_vImposeRotationMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hRotationMatrix);
void MEC_vImposeRotationVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stX, struct MTH3D_tdstVector_* p_stY, struct MTH3D_tdstVector_* p_stZ);
void MEC_vImposeTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_vInitTranslation(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MTH3D_tdstVector_* p_stVector);
void MEC_vTurnAbsolute(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_vTurnAroundZAxis(struct DNM_stDynamics* p_stDynamic, float xAngle);
void MEC_fn_vClimbObstacleManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT);
void MEC_fn_vSwimObstacleManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, float xDT);

#endif
