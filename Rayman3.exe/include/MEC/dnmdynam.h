#ifndef __MEC_DNMDYNAM_H__
#define __MEC_DNMDYNAM_H__

#include "HDL.h"
#include "MAT/matsprot.h"
#include "MEC/macdpid.h"

struct DNM_stReport;
struct HIE_tdstSuperObject_;

union CAM_tduVectorCopy_ {
    struct MTH3D_tdstVector_ stVector;
    unsigned int auWords[3];
};

struct DNM_stDynamicsAdvancedBlock {
    float m_xInertiaX;
    float m_xInertiaY;
    float m_xInertiaZ;
    float m_xStreamPrority;
    float m_xStreamFactor;
    float m_xSlideFactorX;
    float m_xSlideFactorY;
    float m_xSlideFactorZ;
    float m_xPreviousSlide;
    struct MTH3D_tdstVector_ m_stMaxSpeed;
    struct MTH3D_tdstVector_ m_stStreamSpeed;
    struct MTH3D_tdstVector_ m_stAddSpeed;
    struct MTH3D_tdstVector_ m_stLimit;
    struct MTH3D_tdstVector_ m_stCollisionTranslation;
    struct MTH3D_tdstVector_ m_stInertiaTranslation;
    struct MTH3D_tdstVector_ m_stGroundNormal;
    struct MTH3D_tdstVector_ m_stWallNormal;
    char m_cCollideCounter;
};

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

struct DNM_stDynamicsComplexBlock {
    float m_xTiltIntensity;
    float m_xTiltInertia;
    float m_xTiltOrigin;
    float m_xTiltAngle;
    float m_xHangingLimit;
    struct MTH3D_tdstVector_ m_stContact;
    struct MTH3D_tdstVector_ m_stFallTranslation;
    struct stMACDPID m_stExternalDatas;
    struct HIE_tdstSuperObject_* m_hPlatform;
    struct MAT_tdstTransformation_ m_stAbsolutePreviousMatrix;
    struct MAT_tdstTransformation_ m_stPrevPreviousMatrix;
};

struct DNM_stDynamics {
    struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
    struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
    struct DNM_stDynamicsComplexBlock m_tdstDynamicsComplexBlock;
};

void DNM_fn_vChangeIdCard(struct DNM_stDynamics* _p_stDynamics, DNM_tdxHandleToMecIdentityCard _hNewIdCard);
void DNM_fn_vDynamicsCopyClone(struct DNM_stDynamics* _p_stDst, struct DNM_stDynamics* _p_stSrc);
void DNM_fn_vInitBaseMechanic(struct DNM_stDynamics* p_stDynamic);
void DNM_fn_vInitDynamic(struct DNM_stDynamics* p_stDynamic, DNM_tdxHandleToMecIdentityCard hIdCard);
void DNM_fn_vDynamicsInitDefault(struct DNM_stDynamics* p_stDynamic);

#define DNM_C_ActorMove					0x01000000
#define DNM_C_AdvancedSize				0x00000002
#define DNM_C_Always					0x00040000
#define DNM_C_BaseSize					0x00000001
#define DNM_C_Climb						0x00000040
#define DNM_C_CollisionReport			0x00004000
#define DNM_C_ComplexSize				0x00000004
#define DNM_C_Crash						0x00080000
#define DNM_C_Gi						0x00000010
#define DNM_C_Init						0x00000080
#define DNM_C_LockPlatform				0x40000000
#define DNM_M_DynamicsSetReport(_p_stDynamics,_p_stReport) (DNM_M_pstGetBaseBlock(_p_stDynamics)->m_pstReport=_p_stReport)
#define DNM_M_bDynamicsIsAdvancedSize(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags & DNM_C_AdvancedSize ? TRUE: FALSE)
#define DNM_M_bDynamicsIsBaseSize(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags & DNM_C_BaseSize ? TRUE: FALSE)
#define DNM_M_bDynamicsIsClimb(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulFlags & DNM_C_Climb ? TRUE: FALSE)
#define DNM_M_bDynamicsIsCollisionReport(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags & DNM_C_CollisionReport ? TRUE: FALSE)
#define DNM_M_bDynamicsIsComplexSize(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags & DNM_C_ComplexSize ? TRUE: FALSE)
#define DNM_M_bDynamicsIsGi(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulFlags & DNM_C_Gi ? TRUE: FALSE)
#define DNM_M_bDynamicsIsLockPlatform(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulFlags & DNM_C_LockPlatform ? TRUE: FALSE)
#define DNM_M_cDynamicsGetNbFrame(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->m_ucNbFrame)
#define DNM_M_hDynamicsGetPlatformSO(_p_stDynamics) ( DNM_M_pstGetComplexBlock(_p_stDynamics)->m_hPlatform )
#define DNM_M_pDynamicsGetAddTranslation(_p_stDynamics) ( &DNM_M_pstGetBaseBlock(_p_stDynamics)->m_stAddTranslation )
#define DNM_M_pDynamicsGetCurrentIdCard(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->m_pCurrentIdCard)
#define DNM_M_pDynamicsGetGroundNormal(_p_stDynamics) ( &(DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_stGroundNormal) )
#define DNM_M_pDynamicsGetInertiaTranslation(_p_stDynamics) ( &DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_stInertiaTranslation )
#define DNM_M_pDynamicsGetPreviousSpeed(_p_stDynamics) ( &DNM_M_pstGetBaseBlock(_p_stDynamics)->m_stPreviousSpeed )
#define DNM_M_pDynamicsGetStreamSpeed(_p_stDynamics) (&DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_stStreamSpeed)
#define DNM_M_p_stDynamicsGetAbsolutePreviousMatrix(_p_stDynamics) (&DNM_M_pstGetComplexBlock(_p_stDynamics)->m_stAbsolutePreviousMatrix)
#define DNM_M_p_stDynamicsGetCurrentMatrix(_p_stDynamics) (&DNM_M_pstGetBaseBlock(_p_stDynamics)->m_stCurrentMatrix)
#define DNM_M_p_stDynamicsGetExternalDatas(_p_stDynamics) (&DNM_M_pstGetComplexBlock(_p_stDynamics)->m_stExternalDatas)
#define DNM_M_p_stDynamicsGetPrevPreviousMatrix(_p_stDynamics) (&DNM_M_pstGetComplexBlock(_p_stDynamics)->m_stPrevPreviousMatrix)
#define DNM_M_p_stDynamicsGetPreviousMatrix(_p_stDynamics) (&DNM_M_pstGetBaseBlock(_p_stDynamics)->m_stPreviousMatrix)
#define DNM_M_p_stDynamicsGetReport(_p_stDynamics) (DNM_M_pstGetBaseBlock(_p_stDynamics)->m_pstReport)
#define DNM_M_pstGetAdvancedBlock(_p_stDynamics) (&((_p_stDynamics)->m_tdstDynamicsAdvancedBlock))
#define DNM_M_pstGetBaseBlock(_p_stDynamics) (&((_p_stDynamics)->m_tdstDynamicsBaseBlock))
#define DNM_M_pstGetComplexBlock(_p_stDynamics) (&((_p_stDynamics)->m_tdstDynamicsComplexBlock))
#define DNM_M_vDynamicsSetActorMove(_p_stDynamics,_bValue) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags = ((_bValue) ? (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_ActorMove) : (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~DNM_C_ActorMove)))
#define DNM_M_vDynamicsSetAdvancedSize(_p_stDynamics)												\
{																									\
	DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~(DNM_C_BaseSize|DNM_C_AdvancedSize|DNM_C_ComplexSize);			\
	DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= (DNM_C_AdvancedSize|DNM_C_BaseSize);												\
}
#define DNM_M_vDynamicsSetAlways(_p_stDynamics,_bValue) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags = ((_bValue) ? (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_Always) : (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~DNM_C_Always)))
#define DNM_M_vDynamicsSetBaseSize(_p_stDynamics)													\
{																									\
	DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~(DNM_C_BaseSize|DNM_C_AdvancedSize|DNM_C_ComplexSize);			\
	DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_BaseSize;													\
}
#define DNM_M_vDynamicsSetCollisionReport(_p_stDynamics,_bValue) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags = ((_bValue) ? (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_CollisionReport) : (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~DNM_C_CollisionReport)))
#define DNM_M_vDynamicsSetComplexSize(_p_stDynamics)												\
{																									\
	DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= (DNM_C_ComplexSize|DNM_C_AdvancedSize|DNM_C_BaseSize);												\
}
#define DNM_M_vDynamicsSetCrash(_p_stDynamics,_bValue) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags = ((_bValue) ? (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_Crash) : (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~DNM_C_Crash)))
#define DNM_M_vDynamicsSetHangingLimit(_p_stDynamics,xHangingLimit) (DNM_M_xDynamicsGetHangingLimit(_p_stDynamics) = xHangingLimit)
#define DNM_M_vDynamicsSetInertiaTranslation(_p_stDynamics,p_stInertiaTranslation) MTH3D_M_vCopyVector ( DNM_M_pDynamicsGetInertiaTranslation(_p_stDynamics), p_stInertiaTranslation )
#define DNM_M_vDynamicsSetInit(_p_stDynamics,_bValue) (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags = ((_bValue) ? (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags |= DNM_C_Init) : (DNM_M_pstGetBaseBlock(_p_stDynamics)->ulEndFlags &= ~DNM_C_Init)))
#define DNM_M_vDynamicsSetNbFrame(_p_stDynamics,_ucNbFrame) (DNM_M_cDynamicsGetNbFrame(_p_stDynamics)=_ucNbFrame)
#define DNM_M_vDynamicsSetPlatformSO(_p_stDynamics,hPlatform) (DNM_M_hDynamicsGetPlatformSO(_p_stDynamics) = hPlatform)
#define DNM_M_vDynamicsSetPreviousSpeed(_p_stDynamics,p_stSpeed) MTH3D_M_vCopyVector ( DNM_M_pDynamicsGetPreviousSpeed(_p_stDynamics), p_stSpeed)
#define DNM_M_vDynamicsSetStreamFactor(_p_stDynamics,xStreamFactor) (DNM_M_xDynamicsGetStreamFactor(_p_stDynamics)=xStreamFactor)
#define DNM_M_xDynamicsGetHangingLimit(_p_stDynamics) ( DNM_M_pstGetComplexBlock(_p_stDynamics)->m_xHangingLimit )
#define DNM_M_xDynamicsGetPreviousSlide(_p_stDynamics) ( DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_xPreviousSlide )
#define DNM_M_xDynamicsGetStreamFactor(_p_stDynamics) (DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_xStreamFactor)
#define DNM_M_xDynamicsGetStreamPriority(_p_stDynamics) (DNM_M_pstGetAdvancedBlock(_p_stDynamics)->m_xStreamPrority)

#endif
