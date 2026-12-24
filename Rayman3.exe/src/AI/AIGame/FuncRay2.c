#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "MEC.h"
#include "PCS.h"
#include "SCT.h"
#include "GLI.h"
#include "PO.h"
#include "SHW.h"
#include "SPO.h"
#include "SVG.h"
#include "TMR.h"
#include "AI/AIBase/AIMacros.h"
#include "DataRay2.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

void fn_vInternGetZDxCenter( struct HIE_tdstSuperObject_ *_hCharacter, GMT_tdxMask _xMask, unsigned char _ucZoneType, ACP_tdxBool _bInGlobalCoordinates, struct MTH3D_tdstVector_ *_p_stReturnVector );
ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);

static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

typedef struct tdst3dData_* MS_tdxHandleTo3dData;
INLINE void MTH3D_M_vMulVectorASM(struct MTH3D_tdstVector_ *VectDest,struct MTH3D_tdstVector_ *VectA, struct MTH3D_tdstVector_ *VectB)
{
	__asm
	{
		mov eax,VectA
		mov ebx,VectB
		mov ecx,VectDest
		fld  dword ptr [eax]
		fmul dword ptr [ebx]
		fld  dword ptr [eax+4]
		fmul dword ptr [ebx+4]
		fld  dword ptr [eax+8]
		fmul dword ptr [ebx+8]
		fxch st(2)
		fstp dword ptr [ecx]
		fstp dword ptr [ecx+4]
		fstp dword ptr [ecx+8]
	}
}

__inline float MTH_M_xSqrNorm3(float _x, float _y, float _z) { return _x * _x + _y * _y + _z * _z; }

__inline float MTH_xCross(float _a, float _b, float _c, float _d) { float _r; _r = _a * _b - _c * _d; return _r; }

__inline unsigned char fn_ucIsMaskedMiscFlag(struct tdstStandardGame_* _hStdGame) { return (unsigned char)((_hStdGame->ucMiscFlags & 1) ? 1 : 0); }

void fn_vInitDistanceAct(void)
{
    g_DistanceActMin = 0.0f;
    g_DistanceActMax = 0.0f;
}

void fn_vInitRecherchePerso(void)
{
    g_hCharacterMaskedForResearch = NULL;
}

void fn_vSetCharacterMaskedForResearch(struct HIE_tdstSuperObject_* hCharacter)
{
    g_hCharacterMaskedForResearch = hCharacter;
}

struct tdstNodeInterpret_* fn_p_stGraphFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct WP_tdstGraph_* hGraph;
    struct WP_tdstWayPoint_* hWayPoint1;
    struct WP_tdstWayPoint_* hWayPoint2;
    unsigned int ulNewCaps;
    int lWeight;
    int lValue;
    unsigned int ulCaps;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWayPoint2 = p_stValue->uDummy.uParam.m_hWayPoint;
    if (hGraph == NULL) {
        if (eFuncId == eFunc_ReseauLitCapaciteLiaisonDansGraph) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Caps;
        } else {
            p_stValue->uDummy.uParam.lValue = -1;
            p_stValue->eType = E_vt_Integer;
        }
        return p_stTree;
    }
    switch (eFuncId) {
    case eFunc_ReseauLitCapaciteLiaisonDansGraph:
        if (WPG_fn_lGetLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, &ulCaps) == -1) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Caps;
        } else {
            p_stValue->uDummy.uParam.lValue = ulCaps;
            p_stValue->eType = E_vt_Caps;
        }
        return p_stTree;
    case eFunc_ReseauChangeCapaciteLiaisonDansGraph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulCaps = p_stValue->uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulNewCaps = p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.lValue = WPG_fn_lChangeLinkCapabilities(hGraph, hWayPoint1, hWayPoint2, ulCaps, ulNewCaps);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_ReseauLitPoidsLiaisonDansGraph:
        if (WPG_fn_lGetLinkWeight(hGraph, hWayPoint1, hWayPoint2, &lWeight) == -1) {
            p_stValue->uDummy.uParam.lValue = -1;
            p_stValue->eType = E_vt_Integer;
        } else {
            p_stValue->uDummy.uParam.lValue = lWeight;
            p_stValue->eType = E_vt_Integer;
        }
        return p_stTree;
    case eFunc_ReseauChangePoidsLiaisonDansGraph:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lWeight = p_stValue->uDummy.uParam.lValue;
        p_stValue->uDummy.uParam.lValue = WPG_fn_lChangeLinkWeight(hGraph, hWayPoint1, hWayPoint2, lWeight);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGraphToWayFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct tdstMSWay_* h_MSWay;
    struct WP_tdstGraph_* hGraph;
    int lValue;
    char bIsCircular;
    struct WP_tdstGraph_* hPath;
    struct WP_tdstWayPoint_* hWayPoint1;
    struct WP_tdstWayPoint_* hWayPoint2;
    struct WP_tdstGraphNode_* hCurrentNode;
    unsigned int ulPersoCapability;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_MSWay = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_MSWay;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    bIsCircular = 0;
    switch (eFuncId) {
    case eFunc_ReseauCheminLePlusCourt:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint2 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        ulPersoCapability = fn_ulGetCapabilities(hNewSuperObjPerso->ulTypeOfLinkedObject != 2 ? NULL : hNewSuperObjPerso->hLinkedObject.p_stCharacter);
        hPath = WPG_fn_lShortestPath(hGraph, hWayPoint1, hWayPoint2, ulPersoCapability);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, 0);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkBuildOrderedPathCircular:
        bIsCircular = 1;
    case eFunc_NetworkBuildOrderedPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hPath = WPG_fn_lBuildOrderedPath(hGraph, hWayPoint1, bIsCircular, 0);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkBuildRandomCircularPath:
        bIsCircular = 1;
    case eFunc_NetworkBuildRandomPath:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        hWayPoint1 = p_stValue->uDummy.uParam.m_hWayPoint;
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hPath = WPG_fn_lBuildRandomPath(hGraph, hWayPoint1, bIsCircular);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_NetworkAllocateGraphToMSWayCircular:
        bIsCircular = 1;
    case eFunc_NetworkAllocateGraphToMSWay:
        if (h_MSWay == NULL || hGraph == NULL) {
            p_stValue->uDummy.uParam.lValue = 0;
            p_stValue->eType = E_vt_Integer;
            return p_stTree;
        }
        hCurrentNode = hGraph->m_hListOfNode.hFirstElementDyn;
        hPath = WPG_fn_lBuildOrderedPath(hGraph, hCurrentNode->m_hWayPoint, bIsCircular, 0);
        if (hPath != NULL) {
            MSWay_fn_vSetPath(h_MSWay, hPath, bIsCircular);
            lValue = WPG_fn_lNumberOfWaypointOfGraph(hPath);
        } else {
            MSWay_fn_vDesinitPath(h_MSWay);
            lValue = 0;
        }
        p_stValue->uDummy.uParam.lValue = lValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetCloserNetwork(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct WP_tdstGraph_* hGraph;
    enum tdeFuncId_ eFuncId;
    struct MTH3D_tdstVector_ stPos;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stPos = p_stValue->uDummy.uParam.stVectorValue;
    switch (eFuncId) {
    case eFunc_GetCloserNetwork:
        hGraph = WPG_fn_hGetNearestGraph(&stPos);
        p_stValue->uDummy.uParam.lValue = hGraph; p_stValue->eType = E_vt_Graph;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMiscFuncOnTypeOfWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct WP_tdstWayPoint_* param0;
    struct WP_tdstGraphNode_* hCurrentNode;
    struct WP_tdstGraphNode_* hTheNode;
    struct WP_tdstGraph_* hGraph;
    int lTypeOfWP;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hGraph = p_stValue->uDummy.uParam.hGraph;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    param0 = p_stValue->uDummy.uParam.m_hWayPoint;
    hTheNode = NULL;
    hCurrentNode = hGraph->m_hListOfNode.hFirstElementDyn;
    if (hCurrentNode != NULL) {
        do {
            if (hCurrentNode->m_hWayPoint == param0) {
                hTheNode = hCurrentNode;
                break;
            }
            hCurrentNode = hCurrentNode->hNextBrotherDyn;
        } while (hCurrentNode != NULL);
    }
    lTypeOfWP = 0;
    if (hTheNode != NULL) lTypeOfWP = hTheNode->m_lTypeOfWP;
    p_stValue->uDummy.uParam.lValue = lTypeOfWP; p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stPersoCapabilityFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  unsigned long ubf32Capabilities = 0;

  struct tdstEngineObject_ * hEngineObj;

  struct HIE_tdstSuperObject_* hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

  ubf32Capabilities = fn_ulGetCapabilities(hEngineObj);

  M_Full_GetSetParam_Caps(p_stValue, ubf32Capabilities);

	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stCapabilityFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stValue->uDummy.uParam.lValue = 1 << p_stValue->uDummy.uParam.ucValue;
    p_stValue->eType = E_vt_Caps;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stVector;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (eFuncId == eFunc_GetScrollSpeed) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vGetScrollSpeedMatCollided(hNewSuperObjPerso, &stVector, stParam.uDummy.uParam.ulValue, -1);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVector); p_stValue->eType = E_vt_Vector;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMTGetScrollSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned int ulObstacleType;

    struct MTH3D_tdstVector_ stVector;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_MTGetScrollSpeed) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulObstacleType = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vGetScrollSpeedMatCollided(p_SuperObjPerso, &stVector, ulObstacleType, stParam.uDummy.uParam.lValue);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVector);
        p_stValue->eType = E_vt_Vector;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (eFuncId == eFunc_GetNbFrame) {
        p_stValue->uDummy.uParam.lValue = PLA_fn_uwGetNbFrameInCurrAnim(hNewSuperObjPerso);
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    fn_vOnAIErm_M_UpdateLastError(39, NULL);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetNbActivePerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_GetNbActivePerso) {
        p_stValue->uDummy.uParam.lValue = GAM_fn_lGetNbPersoActive();
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    } else {
        fn_vOnAIErm_M_UpdateLastError(39, NULL);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTractionFactorFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned char ucTractionFactor;
    enum tdeFuncId_ eFuncId;
    struct tdstEngineObject_* p_stEngineObj;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    ucTractionFactor = 0;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2) { p_stEngineObj = NULL; } else { p_stEngineObj = hNewSuperObjPerso->hLinkedObject.p_stCharacter; }
    switch (eFuncId) {
    case eFunc_GetTractionFactor:
        ucTractionFactor = p_stEngineObj->h_StandardGame->ucTractionFactor;
        break;
    }
    p_stValue->uDummy.uParam.ucValue = ucTractionFactor;
    p_stValue->eType = E_vt_0To255;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetZDxCenter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct HIE_tdstSuperObject_* hCharacter;
    unsigned short xMask;
    unsigned char ucZoneType;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hCharacter = fn_h_StandardGameGetSuperObject((p_stValue->uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xMask = (unsigned short)p_stValue->uDummy.uParam.lValue;
    p_stValue->uDummy.uParam.stVectorValue.xX = 0;
    p_stValue->uDummy.uParam.stVectorValue.xY = 0;
    p_stValue->uDummy.uParam.stVectorValue.xZ = 0;
    switch (eFuncId) {
    case eFunc_GetCenterZDEType:
        ucZoneType = 2;
        break;
    case eFunc_GetCenterZDMType:
        ucZoneType = 1;
        break;
    case eFunc_GetCenterZDRType:
        ucZoneType = 3;
        break;
    case eFunc_GetCenterZDDType:
        ucZoneType = 0;
        break;
    default:
        ucZoneType = 255;
        break;
    }
    p_stValue->eType = E_vt_Vector;
    fn_vInternGetZDxCenter(hCharacter, xMask, ucZoneType, 0, &p_stValue->uDummy.uParam.stVectorValue);
    return p_stTree;
}

void fn_vInternGetZDxCenter(
    struct HIE_tdstSuperObject_ *_hCharacter,
    GMT_tdxMask _xMask,
    unsigned char _ucZoneType,
    ACP_tdxBool _bInGlobalCoordinates,
    struct MTH3D_tdstVector_ *_p_stReturnVector
)
{
    long lI, lMax;
    ACP_tdxHandleOfObject hGeoObj;
    ACP_tdxBool bFoundOne = 0;

    lMax = fn_lGetZdxListNumberOfElements(_ucZoneType, _hCharacter);
    for ( lI = 0; lI < lMax; lI ++ )
    {
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(_ucZoneType, (unsigned short)lI, _hCharacter);
        if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && fn_hIsThisZoneActive(_hCharacter, _ucZoneType, (unsigned char) lI) )
        {
            if ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0 )
            {
                if ( _bInGlobalCoordinates )
                {
                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter),_p_stReturnVector);
                }
                else
                {
                    struct MTH3D_tdstVector_ stScale;
                    struct MAT_tdstTransformation_ *hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter);

                    if ( MAT_M_bTransformHasScale(hGlobalMatrix) )
                    {
                        MAT_fn_vGetScale(hGlobalMatrix, &stScale);
                        MTH3D_M_vMulVectorASM(_p_stReturnVector, &stScale, _p_stReturnVector);
                    }
                }
                break;
            }
        }
    }

    if ( !bFoundOne )
    {
		struct tdstPhysicalCollSet_* hPhysicalCollideSet;
        struct tdstAChannel_* hChannel;

        struct HIE_tdstSuperObject_ *hModule;

        hChannel = fn_h3dDataGetFirstActiveChannel(M_GetMSHandle(_hCharacter,3dData));
        while (hChannel)
        {
            hModule = hChannel->hSupObject;
            if
            (
                hModule
                && ( (HIE_fn_ulGetSuperObjectType(hModule) & (HIE_C_ulPO | HIE_C_ulPO_Mirror)) )

                && ( ! ( HIE_M_xGetSuperObjectMember(hModule, ulFlags) & HIE_C_Flag_ulHidden ) )
            )
            {
				hPhysicalCollideSet = PO_fn_hGetCollideSet( (struct PO_tdstPhysicalObject_*)HIE_fn_hGetSuperObjectObject(hModule) );
                switch ( _ucZoneType )
                {
                case C_ucTypeZde:
                    hGeoObj = PCS_fn_hGetZdeGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdd:
                    hGeoObj = PCS_fn_hGetZddGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdr:
                    hGeoObj = PCS_fn_hGetZdrGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                case C_ucTypeZdm:
                    hGeoObj = PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(hPhysicalCollideSet);
                    break;

                default:
                    hGeoObj = NULL;
                    break;
                }
                if ( hGeoObj && fn_hIsTypeExistsInGeoObj(hGeoObj, _xMask) && ( (bFoundOne = fn_vGetZoneCenter(hGeoObj, _p_stReturnVector)) != 0) )
                {
                    struct MAT_tdstTransformation_ stGlobToPerso;

                    MAT_fn_vApplyOnVertex(_p_stReturnVector,HIE_fn_hGetSuperObjectGlobalMatrix(hModule),_p_stReturnVector);
                    if ( !_bInGlobalCoordinates )
                    {
                        MAT_fn_vInvert(&stGlobToPerso,HIE_fn_hGetSuperObjectGlobalMatrix(_hCharacter));
                        MAT_fn_vApplyOnVertex(_p_stReturnVector,&stGlobToPerso,_p_stReturnVector);
                    }

                    break;
                }
            }
            hChannel = hChannel->p_stNextActiveChannel;
        }
    }
}

ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter)
{
    ACP_tdxBool bZoneIsValid;
    ACP_tdxIndex *p_xListOfTypes = _hGeoObj->d_xListOfElementsTypes;

    switch (*p_xListOfTypes)
    {

    case GEO_C_xElementSpheres:
        {
            MTH_tdxReal xRadius;

            COL_fn_vGetInfoFromGeometricSphere(_hZoneCenter, &xRadius, _hGeoObj);
            bZoneIsValid = 1;
        }
        break;

    case GEO_C_xElementAlignedBoxes:
        {
            ACP_tdxIndex xMin, xMax;
            struct MTH3D_tdstVector_ stMin, stMax;

            COL_vGetMinMaxPointOfIndexedAlignedBox(_hGeoObj, 0, 0, &xMin, &xMax);
            COL_vGetPointOfObject(_hGeoObj, &stMin, xMin);
            COL_vGetPointOfObject(_hGeoObj, &stMax, xMax);

            MTH3D_M_vAddVector(_hZoneCenter, &stMin, &stMax);
            MTH3D_M_vMulScalarVector(_hZoneCenter, MTH_C_Inv2, _hZoneCenter);
            bZoneIsValid = 1;
        }
        break;

    default:
        bZoneIsValid = 0;
        break;
    }
    return bZoneIsValid;
}

struct tdstNodeInterpret_* fn_p_stDotProduct(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stV1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stV1 = p_stValue->uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stValue->uDummy.uParam.xValue = MTH3D_M_xDotProductVector(&stV1, &p_stValue->uDummy.uParam.stVectorValue);
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSAV2_DoVarsNeedToBeSet(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    static int SAV2_NotInitialized;
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    int lValue = 0;

    if (eFuncId == eFunc_SAV2_DoVarsNeedToBeSet)
    {
        lValue = SAV2_NotInitialized;
        SAV2_NotInitialized = 0;
    }

    p_stValue->uDummy.uParam.lValue = lValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTextComparison(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* szString2;
    char* szString1;
    int lValue;
    enum tdeFuncId_ eFuncId;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    lValue = 0;
    if (eFuncId == eFunc_StringCompare) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        szString1 = fn_szGetStringFromTextOrStringParam(p_stValue);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        szString2 = fn_szGetStringFromTextOrStringParam(p_stValue);
        lValue = strcasecmp(szString1, szString2);
    }
    p_stValue->uDummy.uParam.lValue = lValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEmptyText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    static char szString[1];

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    if (eFuncId == eFunc_EmptyString) {
        p_stValue->uDummy.uParam.lValue = szString;
        p_stValue->eType = E_vt_String;
    }
    return p_stTree;
}

void fn_vSetDistanceActMin(float xDistACT)
{
    g_DistanceActMin = xDistACT;
}

void fn_vSetDistanceActMax(float xDistACT)
{
    g_DistanceActMax = xDistACT;
}
