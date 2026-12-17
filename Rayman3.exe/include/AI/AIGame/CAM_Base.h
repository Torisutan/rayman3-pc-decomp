#ifndef __AI_AIGAME_CAM_BASE_H__
#define __AI_AIGAME_CAM_BASE_H__

#include "MTH/MTH3d.h"

struct DNM_stDynamics;
struct DNM_stReport;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;
struct tdstInternalStructurCineinfo_;

typedef union { struct MTH3D_tdstVector_ v; int i[3]; } tduCamWordVector;

struct CAM_tdstComputedPosition_ {
    struct MTH3D_tdstVector_ stTarget;
    struct MTH3D_tdstVector_ stMovePos;
    struct MTH3D_tdstVector_ stRefAxisZ;
    float xLinearSpeed;
    float xAngularSpeed;
    float xTargetSpeed;
};

struct CAM_tdstUpdateCamera_ {
    struct DNM_stReport* p_stReport;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstCineinfo_* hCineinfo;
    struct tdstInternalStructurCineinfo_* hCineinfoWork;
    struct tdstInternalStructurCineinfo_* hCineinfoCurrent;
    struct tdstInternalStructurCineinfo_* hCineinfoInit;
    struct tdstInternalStructurCineinfo_* hCineinfoVisibility;
    struct HIE_tdstSuperObject_* hSuperObjCamera;
    struct MTH3D_tdstVector_ stCurrentCameraPos;
    struct MTH3D_tdstVector_ stWantedCameraPos;
    struct MTH3D_tdstVector_ stRealWantedCameraPos;
    struct MTH3D_tdstVector_ stTargetedPersoRealPos;
    struct MTH3D_tdstVector_ stTargetedPersoPos;
    struct MTH3D_tdstVector_ stSecondTargetedPersoRealPos;
    struct MTH3D_tdstVector_ stSecondTargetedPersoPos;
    char cHasCutAlpha;
    float xAngleAlphaCut;
    float xAngleDeltaAlphaCut;
    char cTgtPersoIsMovingAbsolute;
    struct MTH3D_tdstVector_ stTgtPersoMoveAbsolute;
    char cTgtPersoIsMovingRelative;
    struct MTH3D_tdstVector_ stTgtPersoMoveRelative;
    struct CAM_tdstComputedPosition_ stCptPos;
};

extern char cJustBetterPos;
extern char cNoDynChangeTheta;
extern char cRefAxisIsAlreadyComputed;

char CAM_fn_cConstraintMoveCutTestAngle(struct CAM_tdstUpdateCamera_* _p_stStruct, float _xAngle);
char CAM_fn_cDynChangeTheta(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stTestedPos);
void CAM_fn_vBoundAngleWithTolerance(struct CAM_tdstUpdateCamera_* _p_stStruct, float* _p_xAngleToBound, float* _p_xCutAngle, float* _p_xDeltaAngle, float _xRequestAngle, float _xTolerance);
void CAM_fn_vComputeCameraAxisAngles(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stCameraAxis, struct MTH3D_tdstVector_* _p_stCamTargetAxis, float* _p_xHorAngle, float* _p_xVerAngle);
void CAM_fn_vComputeMovePos(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeMovePosWithDynTheta(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeRealWantedPos(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeRefAxis(struct CAM_tdstUpdateCamera_* _p_stStruct, struct MTH3D_tdstVector_* _p_stRefAxis);
void CAM_fn_vComputeReferencePoint(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeSpeed(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeTarget(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vComputeTargetedPersoPos(struct CAM_tdstUpdateCamera_* _p_stStruct, struct HIE_tdstSuperObject_* _hPerso, struct MTH3D_tdstVector_* _p_stTargetedPersoPos, struct MTH3D_tdstVector_* _p_stTargetedPersoRealPos);
void CAM_fn_vConstraintMove(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vConstraintMoveAfterVisFailure(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vConstraintMoveCutAngles(struct CAM_tdstUpdateCamera_* _p_stStruct);
void CAM_fn_vRotateCameraAxis(struct MTH3D_tdstVector_* _p_stCameraAxis, float _xHorAngle, float _xVerAngle, struct MTH3D_tdstVector_* _p_stRefAxisZ);
void CAM_fn_vUpdateGeneralCamera(struct CAM_tdstUpdateCamera_* _p_stStruct);

__inline float CAM_xNorm3(float _x, float _y, float _z)
{
    float _s, _r;
    CAM_MTH_SQR3_TO(_s, _x, _y, _z);
    CAM_MTH_SQRT_TO(_r, _s);
    return _r;
}

#endif
