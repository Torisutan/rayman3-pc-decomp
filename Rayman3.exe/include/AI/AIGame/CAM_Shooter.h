#ifndef __AI_AIGAME_CAM_SHOOTER_H__
#define __AI_AIGAME_CAM_SHOOTER_H__

#include "AI/AIGame/EnumProc.h"
#include "MTH/MTH3d.h"

struct GMT_tdstCollideMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstCineinfo_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

#define MTH_VECTOR_NORM_TO(_result, _vector)           \
    do {                                                   \
        float _mthX = (_vector).xX;                        \
        float _mthY = (_vector).xY;                        \
        float _mthZ = (_vector).xZ;                        \
        float _mthSquared;                                 \
        MTH_SQR3_TO(_mthSquared, _mthX, _mthY, _mthZ);    \
        MTH_SQRT_TO(_result, _mthSquared);                 \
    } while (0)
#define MTH_SQR3_TO(_result, _x, _y, _z) \
    _result = _x * _x + _y * _y + _z * _z;
#define MTH_SQRT_TO(_result, _value) \
    _result = (float)sqrt((double)(_value));

extern struct MTH3D_tdstVector_ vVectorZ;
extern int bGCubeVersion;
extern int bMovedCameraX;
extern int bMovedCameraY;
extern int bMovedX;
extern int bMovedY;
extern struct MTH3D_tdstVector_ g_stCollideResultPoint;
extern struct MTH3D_tdstVector_ g_stCollideResultVector;
extern struct tdstCineinfo_* hCineInfo;
extern int lInputAxisV;
extern int lInputAxisX;
extern int lInputAxisY;
extern int lInputAxisZ;
extern float xCameraDelayAlign;
extern float xMouseSensitivityFactor[4];
extern struct GMT_tdstCollideMaterial_* g_hColMatHit;

float fabsf(float x);
unsigned char fn_BackMode(struct CAM_Shooter_* pcs);
void fn_ChangeCameraRealParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, float xValue);
void fn_ChangeCameraVectorParameter(struct tdstCineinfo_* hCineInfo, enum tdeProcedureId_ eProcedureId, int lTypeOfChange, int lChangingMode, struct MTH3D_tdstVector_* p_stValue);
void fn_CreateRaycastDirection(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* vRayCastDirection, struct MTH3D_tdstVector_* vCentralSegment, struct MTH3D_tdstVector_* p_vShift);
void fn_GetTheoreticalPosition_UsingRealPosition(struct MTH3D_tdstVector_* vTPosition, struct CAM_Shooter_* pcs, unsigned int iMode);
void fn_InitBackMode(struct CAM_Shooter_* pcs);
void fn_InitCSH_Common(void);
void fn_InitMarioMode(struct CAM_Shooter_* pcs);
void fn_InitStrafeLockMode(struct CAM_Shooter_* pcs);
unsigned char fn_MarioMode(struct CAM_Shooter_* pcs);
void fn_PutCameraAgainstWall(struct CAM_Shooter_* pcs, struct MTH3D_tdstVector_* p_vOrigin, float xDistanceToTarget);
unsigned char fn_StrafeLockMode(struct CAM_Shooter_* pcs);
struct tdstNodeInterpret_* fn_p_AddMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_BackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_GetMainActorComports(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_GetViewFinderDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_GetViewFinderVMT(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitBackMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitCamShooter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitMarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_InitStrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_MarioMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_RegisterDesignVar(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_RemoveMainActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_SetGCubeVersion(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_SetSkin(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_StrafeLockMode(struct HIE_tdstSuperObject_* hCamera, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
float sqrtf(float x);

#endif
