#ifndef __AI_AIGAME_CAM_TOOL_H__
#define __AI_AIGAME_CAM_TOOL_H__

#include "MTH/MTH3d.h"
#include "acp_base.h"

struct CAM_tdstUpdateCamera_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;

typedef union { struct MTH3D_tdstVector_ stVector; int aiWords[3]; } CAMUV3;

ACP_tdxBool CAM_fn_bEqualVectorWithEpsilon(struct MTH3D_tdstVector_* _p_stVector1, struct MTH3D_tdstVector_* _p_stVector2, float _xEpsilon);
ACP_tdxBool CAM_fn_bPersoIsMoving(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stMove);
ACP_tdxBool CAM_fn_bPersoIsTurning(struct HIE_tdstSuperObject_* _h_SuperObjPerso, float* _p_xAngularSpeed);
ACP_tdxBool CAM_fn_bPersoOnFace(struct HIE_tdstSuperObject_* _h_SuperObjPerso, struct MTH3D_tdstVector_* _p_stNormal);
struct HIE_tdstSuperObject_* CAM_fn_hGetFather(struct HIE_tdstSuperObject_* _h_SuperObjPerso);
void CAM_fn_vComputeAnglesBetweenTwoVectors(struct MTH3D_tdstVector_* _p_stUnusedVector, struct MTH3D_tdstVector_* _p_stOrgVector, struct MTH3D_tdstVector_* _p_stDestVector, float* _p_xHorizontalAngle, float* _p_xVerticalAngle, struct MTH3D_tdstVector_* _p_stRefAxisZ);
void CAM_fn_vComputeProjection(struct MTH3D_tdstVector_* _p_sDestVector, struct MTH3D_tdstVector_* _p_sSrcVector, struct MTH3D_tdstVector_* _p_sNormVector);
void CAM_fn_vForceBestPosition(struct HIE_tdstSuperObject_* _hCamera);
void CAM_fn_vForceCameraPos(struct HIE_tdstSuperObject_* _hSuperObjCamera, struct MTH3D_tdstVector_* _p_stPosition);
void CAM_fn_vForceCameraTgt(struct HIE_tdstSuperObject_* _hSuperObjCamera, struct MTH3D_tdstVector_* _p_stPosition, struct MTH3D_tdstVector_* _p_stRefAxisZ);
void CAM_fn_vGetPersoSightAxis(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stAxis, struct MTH3D_tdstVector_* _p_stAxisZ);
void CAM_fn_vInitCameraStructure(struct HIE_tdstSuperObject_* _hSuperObjPerso, struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vSendParametersToParsing(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vSetResetInternalFlag(struct tdstCineinfo_* _hCineInfo, unsigned short* _p_uwCurrentValue, unsigned short* _p_uwVisibilityValue, unsigned short* _p_uwWorkValue, int _lTypeOfChange, int _lChangingMode, unsigned short _uwFlag);
float CAM_fn_xComputeRotation(struct MTH3D_tdstVector_* _p_stDestVector, struct MTH3D_tdstVector_* _p_stSrcVector, struct MTH3D_tdstVector_* _p_stAxisVector);
float CAM_fn_xSetAngleInInterval02Pi(float _xAngle);
float CAM_fn_xSetAngleInIntervalPiPi(float _xAngle);
void CAM_memcpy(void* dest, void* src, int size);
void Cam_fn_vComputeMovingOnRail(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stWantedPosition, struct MTH3D_tdstVector_* _p_stWpPosition, struct MTH3D_tdstVector_* _p_stPreviousWpPosition, float _xDistWanted);
float Cam_fn_xComputeProjectionRail(struct MTH3D_tdstVector_* _p_stTargetedPersoPos, struct MTH3D_tdstVector_* _p_stWpPosition, struct MTH3D_tdstVector_* _p_stDestWpPosition);

#endif
