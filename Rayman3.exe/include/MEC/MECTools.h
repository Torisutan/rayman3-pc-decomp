#ifndef __MEC_MECTOOLS_H__
#define __MEC_MECTOOLS_H__

#include <stddef.h>
#include <math.h>

#include "AI/AIBase/AI_Struc.h"
#include "MTH/MTH3d.h"
#include "AI/AIBase/GSParam.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/ActTable.h"
#include "AI/AIGame/EnumVar.h"
#include "MAT/matsp.h"
#include "MAT/matsprot.h"
#include "GAM/Objinit.h"
#include "AI/AIBase/DsgMem.h"
#include "AI/AIGame/EnumAct.h"
#include "AI/AIGame/EnumCond.h"
#include "AI/AIGame/EnumFild.h"
#include "AI/AIGame/EnumFunc.h"
#include "AI/AIGame/EnumKey.h"
#include "AI/AIGame/EnumOper.h"
#include "AI/AIGame/EnumProc.h"
#include "AI/AIBase/StrIntel.h"
#include "AI/AIBase/WParc.h"
#include "AI/AIBase/WPgraphe.h"
#include "AI/AIGame/ConvFild.h"
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "acp_base.h"
#include "AI/AIGame/Procedur.h"
#include "COL/CollGO.h"
#include "COL/CollGOCo.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtFunc.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_KDef.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMDynam.h"
#include "MEC/DNMMTH.h"
#include "MEC/DNMObsta.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "SCT/Sector.h"

struct DNM_stDynamics;
struct DNM_stMecObstacle;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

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
ACP_tdxBool MEC_fn_vBasePlatformManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj);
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
void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousReferenceMatrix, struct MAT_tdstTransformation_* hInvPreviousReferenceMatrix);
float MEC_fn_xConvertScale(float xValue, unsigned char bAdjust);
float MEC_fn_xGetRebound(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
float MEC_fn_xGetSlide(struct DNM_stDynamics* p_stDynamic, struct DNM_stMecObstacle* p_stObstacle);
unsigned char fn_bIsOneEdgeInCommon(int i1, int i2);
unsigned char fn_bIsTheSameCollidedEdge(int i, struct MTH3D_tdstVector_* pV1, struct MTH3D_tdstVector_* pV2, int* Ind);

#define C_ulDNM_RAYMAN_CUSTOM_BIT	(0x80000000)

__inline float MEC_fn_xGroundLimit(struct DNM_stDynamics* p_stDynamic)
{
    return p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope;
}

__inline float MEC_fn_xWallLimit(struct DNM_stDynamics* p_stDynamic)
{
    return MTH_M_xNeg(MEC_fn_xGroundLimit(p_stDynamic));
}

static __inline ACP_tdxBool MEC_fn_bIsBaseMechanic (struct DNM_stDynamics *p_stDynamic)
{
	void *hIdCard = DNM_M_pDynamicsGetCurrentIdCard (p_stDynamic);
	return (ACP_tdxBool)((hIdCard != 0) && (DNM_fn_eIdentityCardGetType(hIdCard) == DNM_eBase));
}

static __inline ACP_tdxBool MEC_fn_bIsObstacleValid (struct DNM_stMecObstacle *o)
{ return (ACP_tdxBool)(DNM_M_xObstacleGetCollidedEntity(o) != COL_C_xNoEntity); }

static __inline unsigned char MEC_fn_bIsPlatform(struct DNM_stDynamics *p_stDynamic)
{
    return (unsigned char)(DNM_M_hDynamicsGetPlatformSO(p_stDynamic) != NULL);
}

static __inline void MEC_fn_vInvalidateObstacle (struct DNM_stMecObstacle *o)
{ DNM_M_xObstacleSetCollidedEntity(o, COL_C_xNoEntity); }

__inline float MTH_xAbs(float xValue)
{
    float xResult;
    xResult = (float)fabs((double)(xValue));
    return xResult;
}

__inline float MTH_xSqr3(float _x, float _y, float _z) { float _r; _r = _x * _x + _y * _y + _z * _z; return _r; }

__inline float MTH_xDot3(float _x1, float _x2, float _y1, float _y2, float _z1, float _z2) { float _r; _r = _x1 * _x2 + _y1 * _y2 + _z1 * _z2; return _r; }

__inline unsigned char MEC_fn_bMaterialHasType(struct GMT_tdstGameMaterial_* hMaterial, unsigned short uwType)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial = hMaterial->hCollideMaterial;
    return (hCollideMaterial != GMT_C_InvalidCollideMaterial) && ((hCollideMaterial->xIdentifier & uwType) == uwType);
}

__inline float MTH_xSqr2(float _x, float _y) { float _r; _r = _x * _x + _y * _y; return _r; }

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
