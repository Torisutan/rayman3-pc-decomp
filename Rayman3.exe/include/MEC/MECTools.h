#ifndef __MEC_MECTOOLS_H__
#define __MEC_MECTOOLS_H__

#include <stddef.h>
#include <math.h>

#include "AI/AIGame/ConvFild.h"
#include "COL/CollGOCo.h"
#include "HDL/GmtHandl.h"
#include "MEC/MECDef.h"
#include "MEC/hIdCard.h"
#include "MTH/MTH_fnop.h"
#include "POS/PosProto.h"
#include "SCT/Sector.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

enum {
    DNM_ObsType_Nothing = 0,
    DNM_ObsType_Scenery = 1,
    DNM_ObsType_Mobile = 2,
    DNM_ObsType_DoubleEdge = 4,
    DNM_ObsType_MobileWall = 9,
    DNM_Dummy_For_Align = 2147483647,
} ;

enum {
    DNM_eMIC_Error = -1,
    DNM_eCamera = 0,
    DNM_eBase = 1,
} ;

extern int g_NbTrameSinceLastCanFall;
extern struct MTH3D_tdstVector_ g_stPersoMoveForCollision;

float powf(float x, float y);
unsigned char MEC_fn_EdgeAnalysisForCliff(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle);
ACP_tdxBool MEC_fn_bCanCrashActor(struct DNM_stMecObstacle* p_stCollideObstacle);
ACP_tdxBool MEC_fn_bCeilObstacle(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
ACP_tdxBool MEC_fn_bDetectStep(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stMecObstacle* p_stGroundObstacle, struct MTH3D_tdstVector_* p_stMoveDirection);
int MEC_fn_bDynamicsNeedCollide(struct DNM_stDynamics* p_stDynamic);
ACP_tdxBool MEC_fn_bGroundNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);
ACP_tdxBool MEC_fn_bMainActor(struct HIE_tdstSuperObject_* hSupObj);
ACP_tdxBool MEC_fn_bNoMove(struct DNM_stDynamics* p_stDynamic);
struct HIE_tdstSuperObject_* MEC_fn_hGetFatherActor(struct HIE_tdstSuperObject_* hSupObj);
struct DNM_stMecObstacle* MEC_fn_pSelectGround(struct DNM_stDynamics* p_stDynamic, int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct MTH3D_tdstVector_* p_stTangentMove, unsigned char* bFirstGround);
void MEC_fn_vAdjustScaleVector(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vAdjustSpeed(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vComputeCollisionTranslation(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct MTH3D_tdstVector_* p_stMove);
void MEC_fn_vComputeInertiaTranslation(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vComputeSpeed(struct DNM_stDynamics* p_stDynamic, float xDT);
void MEC_fn_vComputeStream(struct MTH3D_tdstVector_* p_stStream, struct DNM_stDynamics* p_stDynamic, float xDT, ACP_tdxBool bSlide);
void MEC_fn_vCorrectMatrix(struct DNM_stDynamics* p_stDynamic, struct MAT_tdstTransformation_* hMatrix);
void MEC_fn_vDeleteBaseBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteClimbBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vDeleteGiBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vDeleteHangingObstacle(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteNoCollidedGroundFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vDeleteNullTranslationObstacle(int lObstacle, struct DNM_stMecObstacle* a_stObstacle);
void MEC_fn_vDeleteOnGroundBackFace(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector, struct DNM_stMecObstacle* p_stGroundObstacle);
void MEC_fn_vDeleteUnderGroundWall(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stGroundObstacle);
void MEC_fn_vDeleteWallEdge(int lObstacle, struct DNM_stMecObstacle* p_stObstacle, struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vInitMatrix(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vNormalMode(struct DNM_stDynamics* p_stDynamic, int lMode);
void MEC_fn_vRepeatMove(struct DNM_stDynamics* p_stDynamic);
void MEC_fn_vRoundVector(struct MTH3D_tdstVector_* p_stVector, float xEpsilon);
void MEC_fn_vSetInitialFrameTranslation(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stVector);
void MEC_fn_vSlowMode(struct DNM_stDynamics* p_stDynamic, int lMode);
void MEC_fn_vTranslateMatrixOff(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation);
void MEC_fn_vTranslateMatrixOn(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stMatrixTranslation);
float MEC_fn_xConvertScale(float xValue, unsigned char bAdjust);
float MEC_fn_xGetRebound(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
float MEC_fn_xGetSlide(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
unsigned char fn_bIsOneEdgeInCommon(int i1, int i2);
unsigned char fn_bIsTheSameCollidedEdge(int i, struct MTH3D_tdstVector_* pV1, struct MTH3D_tdstVector_* pV2, int* Ind);
ACP_tdxBool MEC_fn_bWallNormal(struct DNM_stDynamics* p_stDynamic, struct MTH3D_tdstVector_* p_stNormal);

#define C_ulDNM_RAYMAN_CUSTOM_BIT	(0x80000000)

__inline float MEC_fn_xGroundLimit(struct DNM_stDynamics* p_stDynamic)
{
    return p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope;
}

__inline float MEC_fn_xWallLimit(struct DNM_stDynamics* p_stDynamic)
{
    return MTH_M_xNeg(MEC_fn_xGroundLimit(p_stDynamic));
}

static __inline ACP_tdxBool MEC_fn_bGroundObstacle (struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *o)
{ return MEC_fn_bGroundNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

static __inline ACP_tdxBool MEC_fn_bIsBaseMechanic (struct DNM_stDynamics *p_stDynamic)
{
	void *hIdCard = DNM_M_pDynamicsGetCurrentIdCard (p_stDynamic);
	return (ACP_tdxBool)((hIdCard != 0) && (DNM_fn_eIdentityCardGetType(hIdCard) == DNM_eBase));
}

static __inline ACP_tdxBool MEC_fn_bIsCollide (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)MTH_M_bLess(DNM_M_xObstacleGetRate(o), MTH_C_ZERO); }

static __inline ACP_tdxBool MEC_fn_bIsDoubleEdge (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)((DNM_M_eObstacleGetType(o) & DNM_ObsType_DoubleEdge) == DNM_ObsType_DoubleEdge); }

static __inline ACP_tdxBool MEC_fn_bIsEdge (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)((DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xHighEdgeEntity) || (DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xLowEdgeEntity)); }

static __inline ACP_tdxBool MEC_fn_bIsHighEdge (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xHighEdgeEntity); }

static __inline ACP_tdxBool MEC_fn_bIsLowEdge (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o)==COL_C_xLowEdgeEntity); }

static __inline ACP_tdxBool MEC_fn_bIsNullVector (struct MTH3D_tdstVector_ *p_stVector)
{
    return (ACP_tdxBool)(
           MTH_M_bEqualWithEpsilon(MTH3D_M_xGetXofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3)
        && MTH_M_bEqualWithEpsilon(MTH3D_M_xGetYofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3)
        && MTH_M_bEqualWithEpsilon(MTH3D_M_xGetZofVector(p_stVector), MTH_C_ZERO, (MTH_tdxReal)1.0e-3));
}

static __inline ACP_tdxBool MEC_fn_bIsObstacleValid (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o) != COL_C_xNoEntity); }

static __inline unsigned char MEC_fn_bIsPlatform(struct DNM_stDynamics *p_stDynamic)
{
    return (unsigned char)(DNM_M_hDynamicsGetPlatformSO(p_stDynamic) != NULL);
}

static __inline ACP_tdxBool MEC_fn_bIsScale (struct DNM_stDynamics *p_stDynamic)
{
	return (ACP_tdxBool)(!MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleX(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON)
		|| !MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleY(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON)
		|| !MTH_M_bEqualWithEpsilon (DNM_M_p_stDynamicsGetScaleZ(p_stDynamic), MTH_C_ONE, C_xDNM_MTH_EPSILON));
}

static __inline ACP_tdxBool MEC_fn_bTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, GMT_tdxMask xTestMask)
{
    register struct GMT_tdstCollideMaterial_* hCollMat;
    return (ACP_tdxBool)( ((hCollMat=hGameMat->hCollideMaterial)!=(struct GMT_tdstCollideMaterial_*)GMT_C_InvalidCollideMaterial) && (hCollMat->xIdentifier&xTestMask)==xTestMask );
}

static __inline ACP_tdxBool MEC_fn_bIsWater (struct DNM_stMecObstacle *o)
{
    return (ACP_tdxBool)(
           MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(o), C_xDNM_WATER_TYPE_GAME_MATERIAL)
        && MEC_fn_bTypeOfGameMaterial(DNM_M_hObstacleGetMyMaterial(o), C_xDNM_WATER_TYPE_GAME_MATERIAL));
}

static __inline ACP_tdxBool MEC_fn_bTestMaskGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, GMT_tdxMask xTestMask)
{
    struct GMT_tdstCollideMaterial_* hCollMat;
    return (ACP_tdxBool)( ((hCollMat=hGameMat->hCollideMaterial)!=(struct GMT_tdstCollideMaterial_*)GMT_C_InvalidCollideMaterial) && (hCollMat->xIdentifier&xTestMask)!=MTH_C_ZERO );
}

static __inline ACP_tdxBool MEC_fn_bWallObstacle (struct DNM_stDynamics *p_stDynamic, struct DNM_stMecObstacle *o)
{ return MEC_fn_bWallNormal(p_stDynamic, DNM_M_p_stObstacleGetNorm(o)); }

static __inline
void MEC_fn_vComputeSlopeLimit (struct DNM_stDynamics *p_stDynamic)
{
	register MTH_tdxReal xSlopeLimit = MTH_M_xSqrt (MTH_M_xDiv (MTH_C_ONE,MTH_M_xAdd(MTH_C_ONE,MTH_M_xSqr(DNM_M_xDynamicsGetSlopeLimit(p_stDynamic)))));
	DNM_M_vDynamicsSetCosSlope ( p_stDynamic, xSlopeLimit );
}

static __inline void MEC_fn_vGetCollisionTranslation (struct DNM_stDynamics *p_stDynamic, struct MAT_tdstTransformation_* hMatrix)
{
	if (hMatrix->eType == MAT_eTransform_Identity)
		hMatrix->eType = MAT_eTransform_Translation;
	MTH4D_fn_vCopy3DTo4DVector (&hMatrix->stTransformMatrix.stCol_3, DNM_M_pDynamicsGetCollisionTranslation(p_stDynamic));
}

static __inline void MEC_fn_vInvalidateObstacle (struct DNM_stMecObstacle *o)
{ DNM_M_xObstacleSetCollidedEntity(o, COL_C_xNoEntity); }

static __inline void MEC_fn_vInvertMatrix (struct DNM_stDynamics *p_stDynamic,
                                           struct MAT_tdstTransformation_* hInvMatrix,
                                           struct MAT_tdstTransformation_* hMatrix)
{
    if (DNM_M_bDynamicsIsComputeInvertMatrix(p_stDynamic))
    {
        POS_fn_vInvertMatrix ( hInvMatrix, hMatrix );
        DNM_M_vDynamicsSetComputeInvertMatrix ( p_stDynamic, FALSE );
    }
}

static __inline
void MEC_fn_vRegisterCollisionTranslation (struct DNM_stDynamics *p_stDynamic, struct MAT_tdstTransformation_* hMatrix)
{
	DNM_M_vDynamicsSetCollisionTranslation ( p_stDynamic, POS_fn_p_stGetTranslationVector ( hMatrix ) );
}

static __inline MTH_tdxReal MEC_fn_xMaxSlope (struct DNM_stDynamics *p_stDynamic)
{ return DNM_M_xDynamicsGetSlopeLimit(p_stDynamic); }

static __inline MTH_tdxReal MEC_fn_xMinSlope (struct DNM_stDynamics *p_stDynamic)
{ return MTH_M_xNeg(DNM_M_xDynamicsGetSlopeLimit(p_stDynamic)); }

__inline float MTH_xAbs(float xValue)
{
    float xResult;
    xResult = (float)fabs((double)(xValue));
    return xResult;
}

__inline float MTH_xSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

__inline float MTH_xSqr2(float _x, float _y) { float _r; _r = _x * _x + _y * _y; return _r; }

__inline float MTH_xDot3(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2) { float _r; _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2; return _r; }

__inline unsigned char MEC_fn_bMaterialHasType(struct GMT_tdstGameMaterial_* hMaterial, unsigned short uwType)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & uwType) == uwType);
}

__inline unsigned char MEC_fn_bIsEntity7or8(short xEntity)
{
    int bResult = 1;
    if ((unsigned int)(xEntity - 7) > 1)
        bResult = 0;
    return bResult;
}

__inline unsigned char MEC_fn_bMaterialsHaveType(struct DNM_stMecObstacle* p_stObstacle, unsigned short uwType)
{
    int bResult = MEC_fn_bMaterialHasType(p_stObstacle->hCollidedMaterial, uwType) != 0;
    if (bResult)
        bResult = MEC_fn_bMaterialHasType(p_stObstacle->hMyMaterial, uwType) != 0;
    return bResult;
}

#endif
