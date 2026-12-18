#ifndef __MEC_MECTOOLS_H__
#define __MEC_MECTOOLS_H__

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
#include "GAM/GameMenu2D/SoundMenu2D.h"
#include "GAM/Micros.h"
#include "acp_base.h"
#include "AI/AIGame/Procedur.h"
#include "COL/CollGO.h"
#include "COL/CollObj.h"
#include "COL/OctreeGO.h"
#include "GAM/Actions/3dData.h"
#include "GAM/Actions/CollSet.h"
#include "GAM/Actions/Dynam.h"
#include "GAM/Actions/MSSound.h"
#include "GAM/Actions/MSWay.h"
#include "GAM/Actions/MS_Micro.h"
#include "GAM/Actions/MSlight.h"
#include "GAM/Actions/SectInfo.h"
#include "GAM/Actions/StdGame.h"
#include "GAM/TYPECAM.H"
#include "GAM/Actions/cineinfo.h"
#include "GAM/ChanList.h"
#include "GAM/CineDef.h"
#include "GAM/Family.h"
#include "GAM/GameEng.h"
#include "GAM/GameMenu2D/DisplayMenu2D.h"
#include "GAM/ObjsTbls.h"
#include "GAM/PlayAnim/Interpol/a3x_mem.h"
#include "GAM/PlayAnim/PlayAnim.h"
#include "GAM/SOL.h"
#include "GAM/STRUCTUR/Anim_s.h"
#include "GAM/STRUCTUR/Specif/Elem_3d.h"
#include "GAM/State.h"
#include "GEO/GEO_Ed/GeoObjEd.h"
#include "GEO/GeoObj.h"
#include "GMT/GmtFunc.h"
#include "IPO/IPO_RLI.h"
#include "IPT/IPT_KDef.h"
#include "IPT/IPT_Str.h"
#include "MEC/DNMCame.h"
#include "MEC/DNMMTH.h"
#include "MEC/MECBase.h"
#include "MOR/specif/morph.h"
#include "PO/Specif/PhObjs.h"
#include "SCT/Sectdraw.h"
#include "SCT/Sectmir.h"
#include "SCT/Sector.h"
#include "SPO/HieDraw.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"

struct COL_tdstCollideObject_;
struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;
struct MTH3D_tdstVector_;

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

struct DNM_stDynamics {
    struct DNM_stDynamicsBaseBlock m_tdstDynamicsBaseBlock;
    struct DNM_stDynamicsAdvancedBlock m_tdstDynamicsAdvancedBlock;
    struct DNM_stDynamicsComplexBlock m_tdstDynamicsComplexBlock;
};

struct DNM_stMecMatCharacteristics {
    float m_xSlide;
    float m_xRebound;
};

struct DNM_stMecObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
    int m_eType;
    short m_xMyEntity;
    short m_xCollidedEntity;
    struct MTH3D_tdstVector_ m_stTranslation;
    struct MTH3D_tdstVector_ m_stZoneMove;
    struct MTH3D_tdstVector_ m_stZonePosition;
    float m_xZoneRadius;
    struct DNM_stMecMatCharacteristics m_stProperties;
    struct DNM_stMecMatCharacteristics m_stMyProperties;
};

struct DNM_stObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
};

struct DNM_stReport {
    unsigned int m_ulPrevSurfaceState;
    unsigned int m_ulCurrSurfaceState;
    struct DNM_stObstacle m_stObstacle;
    struct DNM_stObstacle m_stGround;
    struct DNM_stObstacle m_stWall;
    struct DNM_stObstacle m_stCharacter;
    struct DNM_stObstacle m_stWater;
    struct DNM_stObstacle m_stCeil;
    struct MTH_stMove m_stAbsolutePrevSpeed;
    struct MTH_stMove m_stAbsoluteCurrSpeed;
    struct MTH_stMove m_stAbsolutePrevPosition;
    struct MTH_stMove m_stAbsoluteCurrPosition;
    char m_cBitField;
};

struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt {
    struct tdstCollideZdxList_* hFirstElementSLk;
    struct tdstCollideZdxList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt {
    struct tdstZdxIndexList_* hFirstElementSLk;
    struct tdstZdxIndexList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt {
    struct tdstZoneSetEncapsulation_* hFirstElementSLk;
    struct tdstZoneSetEncapsulation_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct SECT_tdstListOfSOSectorsInCollisionInteraction_ {
    struct SECT_tdstListOfSOSectorsInCollisionInteraction_* hNextBrotherSLk;
    struct HIE_tdstSuperObject_* hPointerOfSectorSO;
};

struct tdstAChannel_ {
    struct HIE_tdstSuperObject_* hSupObject;
    struct HIE_tdstSuperObject_* hZoomSupObject;
    struct tdstAChannel_* p_stNextActiveChannel;
    struct tdstAChannel_* p_stFatherChannel;
    struct stInterpolatedPosition ax_InterpolatedPositions[2];
    unsigned char ucNbInterpolatedPositions;
    unsigned char bControlledChannel;
    unsigned char bLipsChannel;
    unsigned char bActiveChannel;
};

struct tdstCollideZdxList_ {
    struct tdstCollideZdxList_* hNextBrotherSLk;
    struct COL_tdstCollideObject_* hGeoObj;
};

struct tdstCsaList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZoneSetEncapsulationOpt hZoneSetEncapsulationList;
};

struct tdstPhysicalCollSet_ {
    struct COL_tdstCollideObject_* hZdm;
    struct COL_tdstCollideObject_* hZdd;
    struct COL_tdstCollideObject_* hZde;
    struct COL_tdstCollideObject_* hZdr;
};

struct tdstZdxIndexList_ {
    struct tdstZdxIndexList_* hNextBrotherSLk;
    unsigned short uwZdxIndex;
};

struct tdstZdxList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToGeoZdxListOpt hGeoZdxList;
    unsigned short uwNumberOfZdx;
};

struct tdstZoneSetEncapsulation_ {
    struct tdstZoneSetEncapsulation_* hNextBrotherSLk;
    struct tdstZoneSetList_* p_stZoneSetList;
    unsigned short uwIndex;
};

struct tdstZoneSetList_ {
    struct LST2_tdstAnchorToZDX_tdxHandleToZdxIndexListOpt hZdxIndexList;
};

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

#define C_ulDNM_RAYMAN_CUSTOM_BIT	(0x80000000)

__inline float MEC_fn_xGroundLimit(struct DNM_stDynamics* p_stDynamic)
{
    return p_stDynamic->m_tdstDynamicsBaseBlock.m_xCosSlope;
}

__inline float MEC_fn_xWallLimit(struct DNM_stDynamics* p_stDynamic)
{
    return MTH_M_xNeg(MEC_fn_xGroundLimit(p_stDynamic));
}

#endif
