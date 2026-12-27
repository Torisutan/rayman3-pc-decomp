#ifndef __GAM_ACTIONS_CINEINFO_H__
#define __GAM_ACTIONS_CINEINFO_H__

#include <stddef.h>
#include <string.h>

#include "GAM/InitEnum.h"
#include "GAM/TYPECAM.H"
#include "MTH/MTH3d.h"

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct MTH_stMove;
struct tdstEngineObject_;

struct CAM_tdstCameraConstants_ {
    float xRayCameraSphereToGo1;
    float xRayCameraSphereToGo2;
    float xRayCameraSphereToSee1;
    float xRayCameraSphereToSee2;
    float xBaseAngleComputePosNormal;
    float xBaseAngleComputePosFailure;
    float xAverageForComputePos;
    float xAverageForComputeLinearSpeed;
    float xMinLinearSpeedCamera;
    float xMinLinearSpeedTgtPerso;
    float xMinAngularSpeedTgtPerso;
    float xEpsilonDynTgtAngle;
    float xEpsilonDynTgtFocalAngle;
    float xEpsilonForEqualVectors;
    float xOffsetMinDistPerso;
    float xDistanceForNoCut;
    short xNumRayCameraCanGo;
    short xNumRayCameraCanSee;
    short xTickTestVisibility;
    short xTickFindBetterPos;
    short xTickFindBetterPosIfNoMove;
    short xTickFailureCantSee;
    float xDynSpeed_LinearFactNorm;
    float xDynSpeed_LinearMax;
    float xDynSpeed_LinearMulPerso;
    float xDynSpeed_AngularFactNorm;
    float xDynSpeed_AngularMax;
    float xDynSpeed_AngularMulPerso;
    float xDynSpeed_TargetFactNorm;
    float xDynSpeed_TargetMax;
    float xDynSpeed_TargetMulPerso;
    float xBaseCutAngle;
    float xCutAngleFactorPos;
    float xCutAngleFactorTgt;
    short wFlags;
    short wAlign;
};

struct tdstAveragePosition_ {
    struct MTH3D_tdstVector_ a_CheckedSpeed[8];
    struct MTH3D_tdstVector_ a_CheckedPos[8];
    float a_CheckedTime[8];
};

struct tdstSightAxisSystem_ {
    struct MTH3D_tdstVector_ SightAxis;
    struct MTH3D_tdstVector_ FirstComplementaryAxis;
    struct MTH3D_tdstVector_ SecondComplementaryAxis;
};

struct tdstTransparentSuperObjectForCamera_ {
    struct HIE_tdstSuperObject_* hSuperObject;
    int lInitialDrawMask;
    float fInitialTransparenceLevel;
    float fCurrentTransparencyLevel;
    unsigned char bIncrease;
};

struct tdstCineinfo_ {
    struct tdstInternalStructurCineinfo_* hInit;
    struct tdstInternalStructurCineinfo_* hCurrent;
    struct tdstInternalStructurCineinfo_* hVisibility;
    struct tdstInternalStructurCineinfo_* hWork;
    struct MTH3D_tdstVector_ stLastFailedOrigin;
    struct MTH3D_tdstVector_ stLastFailedWanted;
    struct MTH3D_tdstVector_ stForceTarget;
    struct MTH3D_tdstVector_ stForcePosition;
    struct MTH3D_tdstVector_ stForceRefAxisY;
    struct MTH3D_tdstVector_ stForceRefAxisZ;
    float xApexRatio;
    float xLastDeltaCut;
    enum e_ucCameraStates_ eState;
    float xCounter1;
    float xCounter2;
    float xCounter3;
    float xCounter4;
    unsigned char ucVolIAFlags;
    unsigned char ucPerIAFlags;
    char cLastCutAngleSens;
    struct tdstAveragePosition_ AveragePosition;
    struct tdstSightAxisSystem_ stSightAxisSystem;
    unsigned char bCanDoBestPos;
    struct tdstTransparentSuperObjectForCamera_ a10_stTransparentSuperObjectForCamera[10];
    short xNumberOfTransparentSuperObjectForCamera;
    float fTransparency;
    float fTransparencySpeed;
    unsigned char ucTransparencyFlag;
    unsigned char bCameraIsMirrored;
    unsigned char bLightComputation;
};

struct tdstInternalStructurCineinfo_ {
    struct MTH3D_tdstVector_ stShiftTarget;
    struct MTH3D_tdstVector_ stShiftPos;
    float xDistMin;
    float xDistMax;
    float xBoundDistMin;
    float xBoundDistMax;
    float xAngleAlpha;
    float xAngleShiftAlpha;
    float xAngleTheta;
    float xAngleShiftTheta;
    float xLinearSpeed;
    float xLinearIncreaseSpeed;
    float xLinearDecreaseSpeed;
    float xAngularSpeed;
    float xAngularIncreaseSpeed;
    float xAngularDecreaseSpeed;
    float xTargetSpeed;
    float xTargetIncreaseSpeed;
    float xTargetDecreaseSpeed;
    float xFocal;
    float xZMin;
    float xZMax;
    struct HIE_tdstSuperObject_* hSuperObjectTargeted;
    struct HIE_tdstSuperObject_* hSecondSuperObjectTargeted;
    unsigned short uwDNMFlags;
    unsigned short uwIAFlags;
    enum e_ucListViewport_ eTypeOfViewport;
    char cChannel;
    unsigned char bIsActive;
    unsigned char bDebugCamera;
};

extern struct CAM_tdstCameraConstants_ CAM_g_stCameraConstants;
extern struct CAM_tdstCameraConstants_ CAM_g_stCopyCameraConstants;

extern void* memcpy(void*, const void*, size_t);
void CAM_fn_vLoadCameraConstants(void);
unsigned char CAM_fn_bCineInfoGetIsDebugCamera(struct tdstInternalStructurCineinfo_* _hIntCineinfo);
unsigned char CAM_fn_bGetLightComputation(struct tdstCineinfo_* _hCineinfo);
unsigned char CAM_fn_bGetMirrorFlag(struct tdstCineinfo_* _hCineinfo);
char CAM_fn_cCineInfoGetChannel(struct tdstInternalStructurCineinfo_* _hIntCineinfo);
struct HIE_tdstSuperObject_* CAM_fn_hCineInfoGetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo);
unsigned char CAM_fn_ucGetTransparencyFlag(struct tdstCineinfo_* _hCineinfo);
unsigned int CAM_fn_ulCineinfoSizeOf(void);
void CAM_fn_vApplyTransparencyOnSuperObject(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vAveragePosition(struct tdstCineinfo_* _hCineinfo, float xTimeWindow, struct MTH3D_tdstVector_* p_result);
void CAM_fn_vAverageSpeed(struct tdstCineinfo_* _hCineinfo, float xTimeWindow, struct MTH3D_tdstVector_* p_result);
void CAM_fn_vCineInfoSetSuperObjectTargeted(struct tdstInternalStructurCineinfo_* _hIntCineinfo, struct HIE_tdstSuperObject_* _hSuperObject);
void CAM_fn_vCineinfoAlloc(struct tdstEngineObject_* _p_stObject);
void CAM_fn_vCineinfoCopyClone(struct tdstEngineObject_* _p_stObjectDest, struct tdstEngineObject_* _p_stObjectSrc);
void CAM_fn_vCineinfoDesinit(struct tdstEngineObject_* _p_stObject);
void CAM_fn_vCineinfoFree(struct tdstEngineObject_* _p_stObject);
void CAM_fn_vCineinfoInit(struct tdstEngineObject_* _p_stObject, enum tdeObjectTreeInit_ eObjectInit);
void CAM_fn_vInitCompleteCineinfo(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vRemindPos(struct tdstCineinfo_* _hCineinfo, struct MTH_stMove* _p_Pos);
void CAM_fn_vRemindSpeed(struct tdstCineinfo_* _hCineinfo, struct MTH_stMove* _p_Speed);
void CAM_fn_vRemindTime(struct tdstCineinfo_* _hCineinfo, float _dt);
void CAM_fn_vResetArrayOfTransparentSuperObject(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vRestoreTransparencyOnSuperObject(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vSetCameraInList(struct HIE_tdstSuperObject_* _hSupObjectCamera);
void CAM_fn_vSetCineinfoCurrentFromVisibility(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vSetCineinfoVisibilityFromCurrent(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vSetCineinfoWorkFromCurrent(struct tdstCineinfo_* _hCineinfo);
void CAM_fn_vSetCineinfoWorkFromVisibility(struct tdstCineinfo_* param0);
void CAM_fn_vSetLightComputation(struct tdstCineinfo_* _hCineinfo, unsigned char _bLightComputation);
void CAM_fn_vSetMirrorFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _bFlag);
void CAM_fn_vSetTransparencyFlag(struct tdstCineinfo_* _hCineinfo, unsigned char _ucValue);
void CAM_fn_vUpdateTargetPosition(struct tdstCineinfo_* _hCineinfo);
void fn_vGetPersoSightAxisSystem(struct tdstCineinfo_* _hCineinfo, struct MTH3D_tdstVector_* _p_stSightAxis, struct MTH3D_tdstVector_* _p_stFirstComplementaryAxis, struct MTH3D_tdstVector_* _p_stSecondComplementaryAxis);
void fn_vInitAveragePositionDatasIfNecessary(struct tdstCineinfo_* _hCineinfo);

typedef struct tdstCineinfo_ *MS_tdxHandleToCineinfo;
#define CAM_C_xAverageForComputePos							(CAM_g_stCameraConstants.xAverageForComputePos)
#define CAM_C_xBaseAngleComputePosFailure					(CAM_g_stCameraConstants.xBaseAngleComputePosFailure)
#define CAM_C_xBaseAngleComputePosNormal					(CAM_g_stCameraConstants.xBaseAngleComputePosNormal)
#define CAM_C_xBaseCutAngle									(CAM_g_stCameraConstants.xBaseCutAngle)
#define CAM_C_xCutAngleFactorPos							(CAM_g_stCameraConstants.xCutAngleFactorPos)
#define CAM_C_xCutAngleFactorTgt							(CAM_g_stCameraConstants.xCutAngleFactorTgt)
#define CAM_C_xDynSpeed_AngularFactNorm						(CAM_g_stCameraConstants.xDynSpeed_AngularFactNorm)
#define CAM_C_xDynSpeed_AngularMax							(CAM_g_stCameraConstants.xDynSpeed_AngularMax)
#define CAM_C_xDynSpeed_AngularMulPerso						(CAM_g_stCameraConstants.xDynSpeed_AngularMulPerso)
#define CAM_C_xDynSpeed_LinearFactNorm						(CAM_g_stCameraConstants.xDynSpeed_LinearFactNorm)
#define CAM_C_xDynSpeed_LinearMax							(CAM_g_stCameraConstants.xDynSpeed_LinearMax)
#define CAM_C_xDynSpeed_LinearMulPerso						(CAM_g_stCameraConstants.xDynSpeed_LinearMulPerso)
#define CAM_C_xDynSpeed_TargetFactNorm						(CAM_g_stCameraConstants.xDynSpeed_TargetFactNorm)
#define CAM_C_xDynSpeed_TargetMax							(CAM_g_stCameraConstants.xDynSpeed_TargetMax)
#define CAM_C_xDynSpeed_TargetMulPerso						(CAM_g_stCameraConstants.xDynSpeed_TargetMulPerso)
#define CAM_C_xEpsilonForEqualVectors						(CAM_g_stCameraConstants.xEpsilonForEqualVectors)
#define CAM_C_xMinDistPerso									(_p_stStruct->hCineinfoWork->xBoundDistMin)
#define CAM_C_xMinDistPersoToComputePos						(MTH_M_xAdd(CAM_C_xMinDistPerso, CAM_g_stCameraConstants.xOffsetMinDistPerso))
#define CAM_C_xMinLinearSpeedCamera							(CAM_g_stCameraConstants.xMinLinearSpeedCamera)
#define CAM_C_xMinLinearSpeedTgtPerso 						(CAM_g_stCameraConstants.xMinLinearSpeedTgtPerso)
#define CAM_C_xNumRayCameraCanGo							(CAM_g_stCameraConstants.xNumRayCameraCanGo)
#define CAM_C_xRayCameraSphereToGo1							(CAM_g_stCameraConstants.xRayCameraSphereToGo1)
#define CAM_C_xRayCameraSphereToGo2							(CAM_g_stCameraConstants.xRayCameraSphereToGo2)
#define CAM_C_xTickFindBetterPos							(CAM_g_stCameraConstants.xTickFindBetterPos)
#define CAM_C_xTickFindBetterPosIfNoMove					(CAM_g_stCameraConstants.xTickFindBetterPosIfNoMove)
#define		CAM_C_xTickTimeFailureCantSee    					(MTH_M_xMul(MTH_M_xMul(MTH_M_xLongToReal(CAM_g_stCameraConstants.xTickFailureCantSee),MTH_M_xConstFloatToReal(1000)),g_stEngineStructure.stEngineTimer.xFrameLength))
#define CAM_C_xTickTimeFindBetterPos						(MTH_M_xMul(MTH_M_xMul(MTH_M_xLongToReal(CAM_g_stCameraConstants.xTickFindBetterPos),MTH_M_xConstFloatToReal(1000)),g_stEngineStructure.stEngineTimer.xFrameLength))
#define CAM_C_xTickTimeFindBetterPosIfNoMove				(MTH_M_xMul(MTH_M_xMul(MTH_M_xLongToReal(CAM_g_stCameraConstants.xTickFindBetterPosIfNoMove),MTH_M_xConstFloatToReal(1000)),g_stEngineStructure.stEngineTimer.xFrameLength))
#define		CAM_C_xTickTimeTestVisibility						(MTH_M_xMul(MTH_M_xMul(MTH_M_xLongToReal(CAM_g_stCameraConstants.xTickTestVisibility),MTH_M_xConstFloatToReal(1000)),g_stEngineStructure.stEngineTimer.xFrameLength))
#define C_IAFlags_NoAverageMoveTgtPerso          0x0002
#define C_IAFlags_NoDynChangeTheta               0x0020
#define C_IAFlags_NoDynSpeed                     0x0080
#define C_IAFlags_NoDynamicTarget                0x0001
#define C_IAFlags_NoShiftUntilPosReached         0x0040
#define C_IAFlags_NoVisibility                   0x0008
#define C_IAFlags_NoVisibilityWithDynHie         0x0010
#define C_IAFlags_PositionIsAlreadyComputed      0x2000
#define C_IAFlags_RefAxisIsAlreadyComputed       0x4000
#define C_IAFlags_TargetIsAlreadyComputed        0x1000
#define C_PerIAFlags_ConstraintMoveVisFailure    0x08
#define C_PerIAFlags_NoShift                     0x04
#define C_PerIAFlags_VisibilityCopied            0x02
#define C_VolIAFlags_CameraNotMove               0x04
#define C_VolIAFlags_CurrentAlreadyCopiedInWork  0x01
#define C_VolIAFlags_InitJustCopiedInCurrent     0x02
#define C_ucNbOfCheckedSpeeds 8
#define M_GetCineinfo(_p_stSuperObject_, _Name_)\
(\
	(struct tdstInternalStructurCineinfo_*)\
		(\
			(\
				M_GetMSHandle(_p_stSuperObject_,Cineinfo)\
			)\
			->h##_Name_\
		)\
)

#endif
