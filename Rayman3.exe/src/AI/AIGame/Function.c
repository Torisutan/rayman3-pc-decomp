#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MAT.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "ISI.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "PLD.h"
#include "RND.h"
#include "ago.h"
#include "AI/AIGame/Specif/AITools.h"
#include "LDR/Specif/u_script.h"
#include "PCS.h"
#include "SND.h"
#include "POS.h"
#include "GLI/GLI_BigGlobals.h"
#include "GLI/Specif/PC_DeviceCaps.h"
#include "GLI/Specif/PC_WaterEffect.h"

extern char g_szCDRomPath[];

void POS_fn_vMulMatrixVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);
ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);
#define C_DISTANCE_X   1
#define C_DISTANCE_XY  3
#define C_DISTANCE_XZ  5
#define C_DISTANCE_Y   2
#define C_DISTANCE_YZ  6
#define C_DISTANCE_Z   4
#define DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME 0x80
#define DISTANCE_TO_ORIGIN                    0x00

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRGB( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);
struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRed( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);
struct tdstNodeInterpret_ *__cdecl fn_p_stEvalGreen( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);
struct tdstNodeInterpret_ *__cdecl fn_p_stEvalBlue( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);
struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRGBA( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);
struct tdstNodeInterpret_ *__cdecl fn_p_stEvalAlpha( struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue);

int g_bReInitAllDynamicActors = 0;
int g_MaxLinePerChapter = 0;
float g_DistanceActMin = 0.0f;
float g_DistanceActMax = 0.0f;
unsigned char g_ucDisplayWaypoints = 0;
unsigned char DAT_00754e51 = 0;
struct HIE_tdstSuperObject_* g_hCharacterMaskedForResearch;
char g_CreditsPath[256];
char** g_ppCreditsCurrentChapter;
struct HIE_tdstSuperObject_* g_hSuperObjectHit;
struct MTH3D_tdstVector_ g_stCollideResultVector;
struct MTH3D_tdstVector_ g_stCollideResultPoint;
struct MTH3D_tdstVector_ g_stCollideParameterVector;
struct MTH3D_tdstVector_ g_stCollideParameterPoint;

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

void fn_vComputeCollideResult(struct HIE_tdstSuperObject_ *hSender)
{
    struct HIE_tdstSuperObject_ *hSuperObjectHit;
    struct SECT_tdstListOfSOCharacters_* hCharacterList;
    struct HIE_tdstSuperObject_ *hSector1;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hList;
    struct HIE_tdstSuperObject_ *hSector;
    long i;
    struct GMT_tdstCollideMaterial_ *hColMatHit = NULL;
    struct SECT_tdstListOfSOSectorsInActivityInteraction_* hInterList;
    struct HIE_tdstSuperObject_ *hCurrentPerso;

    MTH3D_M_vNullVector(&g_stCollideResultPoint);
    MTH3D_M_vNullVector(&g_stCollideResultVector);
    g_hSuperObjectHit = NULL;
    g_hColMatHit = NULL;
    hSuperObjectHit = NULL;
    hSector = SECT_fn_hResearchInWhatSectorIAm(SECT_hFatherSector, &g_stCollideParameterPoint);
    if (g_ulMode != 1)
    {
        g_ulSpoMask = g_ulOverRideRayTraceSpoMask;
        if (hSector == NULL)
            HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, SECT_hFatherSector, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
        else
        {
            HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hSector, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
            for (i = LST2_M_StaticGetNumberOfElements(&hSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction), hList = LST2_M_StaticGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfSectorsInGraphicInteraction); i > 0; i--, hList = LST2_M_StaticGetNextElement(hList))
            {
                if (hList->cDisplayMode == C_SECT_ModeLookOnly)
                    break;
                hSector1 = hList->hPointerOfSectorSO;
                if (!SECT_fn_bIsThisSectorVirtual(hSector1))
                    HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hSector1, &g_stCollideResultPoint, &g_stCollideResultVector, &g_hSuperObjectHit, &hColMatHit);
            }
        }
        if (g_ulMode == 0)
        {
            g_hColMatHit = hColMatHit;
            return;
        }
    }
    g_ulSpoMask = 0;
    for (hCharacterList = LST2_M_DynamicGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfCharacters); hCharacterList != NULL; hCharacterList = LST2_M_DynamicGetNextElement(hCharacterList))
    {
        hCurrentPerso = hCharacterList->hPointerOfCharacter;
        if (hCurrentPerso != hSender)
        {
            if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & 0x10) && fn_bf1StandardGameGetIsActive(hCurrentPerso->hLinkedObject.p_stCharacter->h_StandardGame))
            {
                if (HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hCurrentPerso, &g_stCollideResultPoint, &g_stCollideResultVector, &hSuperObjectHit, &hColMatHit))
                {
                    while (hSuperObjectHit != NULL && hSuperObjectHit->ulTypeOfLinkedObject != 2)
                        hSuperObjectHit = HIE_fn_hGetSuperObjectFather(hSuperObjectHit);
                    if (hSuperObjectHit != NULL)
                        g_hSuperObjectHit = hSuperObjectHit;
                }
            }
        }
    }
    for (i = LST2_M_StaticGetNumberOfElements(&hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction), hInterList = LST2_M_StaticGetFirstElement(&hSector->hLinkedObject.p_stSector->stListOfSectorsInActivityInteraction); i > 0; i--, hInterList = LST2_M_StaticGetNextElement(hInterList))
    {
        struct MTH3D_tdstVector_ stMin, stMax;
        struct SECT_tdstSector_ *hSectorObject;

        hSector1 = hInterList->hPointerOfSectorSO;
        hSectorObject = hSector1->hLinkedObject.p_stSector;
        SECT_fn_vGetMinPointInBorder(hSectorObject, &stMin);
        SECT_fn_vGetMaxPointInBorder(hSectorObject, &stMax);
        if (INT_fn_bDetectIntersectSegmentWithBox(&g_stCollideParameterPoint, &g_stCollideParameterVector, &stMin, &stMax, NULL))
        {
            for (hCharacterList = LST2_M_DynamicGetFirstElement(&hSector1->hLinkedObject.p_stSector->stListOfCharacters); hCharacterList != NULL; hCharacterList = LST2_M_DynamicGetNextElement(hCharacterList))
            {
                hCurrentPerso = hCharacterList->hPointerOfCharacter;
                if (hCurrentPerso != hSender)
                {
                    if ((fn_ulStandardGameGetCustomBitsSO(hCurrentPerso) & 0x10) && fn_bf1StandardGameGetIsActive(hCurrentPerso->hLinkedObject.p_stCharacter->h_StandardGame))
                    {
                        if (HIE_bIntersectSegmentWithFirstSuperObject(&g_stCollideParameterPoint, &g_stCollideParameterVector, hCurrentPerso, &g_stCollideResultPoint, &g_stCollideResultVector, &hSuperObjectHit, &hColMatHit))
                        {
                            while (hSuperObjectHit != NULL && hSuperObjectHit->ulTypeOfLinkedObject != 2)
                                hSuperObjectHit = HIE_fn_hGetSuperObjectFather(hSuperObjectHit);
                            if (hSuperObjectHit != NULL)
                                g_hSuperObjectHit = hSuperObjectHit;
                        }
                    }
                }
            }
        }
    }
    g_hColMatHit = hColMatHit;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4VitessePadAnalogique(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{

    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    switch (eFuncId)
    {
    case eFunc_VitessePadAnalogique:
        {
            long                  lSpeedFromIA;
            MTH_tdxReal           xXvalue, xYvalue, xSpeedX, xSpeedY;
            struct MTH3D_tdstVector_      stSpeedVector;

            M_EvalNextParameter(p_stValue);
            xYvalue = MTH_M_xNeg( M_ReturnParam_xValue(p_stValue) );

            M_EvalNextParameter(p_stValue);
            xXvalue = MTH_M_xNeg( M_ReturnParam_xValue(p_stValue) );

            M_EvalNextParameter(p_stValue);
            lSpeedFromIA = M_ReturnParam_lValue(p_stValue);

            xSpeedX = MTH_M_xMul( lSpeedFromIA, MTH_M_xDiv( xXvalue, 100 ) );

            xSpeedY = MTH_M_xMul( lSpeedFromIA, MTH_M_xDiv( xYvalue, 100 ) );

            MTH3D_M_vNullVector( &stSpeedVector );
            MTH3D_M_vSetXofVector( &stSpeedVector, xSpeedX );
            MTH3D_M_vSetZofVector( &stSpeedVector, xSpeedY );
            MTH3D_M_vNormalizeVector( &stSpeedVector, &stSpeedVector );
            MTH3D_M_vMulScalarVector( &stSpeedVector, lSpeedFromIA, &stSpeedVector );

            M_Full_GetSetParam_p_stVertex( p_stValue, &stSpeedVector );
        }
        return p_stTree;

    default:
        break;
    }
    return(p_stTree);
}

unsigned short __cdecl fn_xMaskOfObstacle(struct DNM_stObstacle *_p_stObstacle)
{
    if (_p_stObstacle != (void *)0)
    {
        struct GMT_tdstGameMaterial_* hGameMaterial = DNM_M_hObstacleGetCollidedMaterial(_p_stObstacle);
        if (GMT_fn_b_ulIsValid(hGameMaterial))
        {
            struct GMT_tdstCollideMaterial_* hMaterialCollide = GMT_fn_hGetCollideMaterial(hGameMaterial);
            if (hMaterialCollide != 0 && hMaterialCollide != (struct GMT_tdstCollideMaterial_*)-1)
                return GMT_fn_hGetCollideMaterialIdentifier(hMaterialCollide);
        }
    }
    return 0;
}

typedef unsigned long (*tdfn_ulExecVar)(unsigned char *p_ucData, unsigned long *p_ulTable);

#pragma optimize("", off)
struct tdstNodeInterpret_ *fn_p_ExecuteVariable(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct AI_tdstMind_ *p_stMind;
    enum tdeFuncId_ eFuncId;
    unsigned long ulVarId1;
    unsigned long lResult = 0;
    tdfn_ulExecVar pfnCode;
    unsigned long a_ulTable[16];
    unsigned char *p_ucDatas;
    unsigned long ulDataVarId;

    eFuncId = M_eFuncIdInterpret(p_stTree-1);
    if (eFuncId == eFunc_ExecuteVariable)
    {
        M_vEvalNextVarId(p_stMind, ulVarId1);
        pfnCode = (tdfn_ulExecVar)((struct tdstArray_ *)M_GetDsgVarAddr(p_stMind, ulVarId1))->d_ArrayElement;
        if (*(unsigned char *)pfnCode != 0)
        {
            M_vEvalNextVarId(p_stMind, ulDataVarId);
            p_ucDatas = (unsigned char *)((struct tdstArray_ *)M_GetDsgVarAddr(p_stMind, ulDataVarId))->d_ArrayElement;
            FUN_004ba310(a_ulTable);
            M_EvalNextParameter(p_stValue);
            if (M_ReturnParam_lValue(p_stValue) != 0)
            {
                *p_ucDatas = g_szCDRomPath[0];
            }
            lResult = pfnCode(p_ucDatas, a_ulTable);
        }
        else
        {
            p_stTree = fn_p_stSkipThisArgument(p_stTree);
            p_stTree = fn_p_stSkipThisArgument(p_stTree);
        }
    }
    M_Full_GetSetParam_Integer(p_stValue, lResult);
    return p_stTree;
}
#pragma optimize("", on)

struct tdstNodeInterpret_* fn_p_stR3GetValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned int ulIndEnv;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;
    unsigned int ulValue;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    ulValue = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulIndEnv = stParam.uDummy.uParam.ulValue;

    switch (eFuncId)
    {
    case eFunc_R3GetScore:
        ulValue = fn_ulR3GetEnvScoreWithRevisit(ulIndEnv);
        break;
    case eFunc_R3GetNbCage:
        ulValue = fn_ulR3GetEnvNbCage(ulIndEnv);
        break;
    }

    p_stValue->uDummy.uParam.ulValue = ulValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDistanceToPersoCenter(
	struct HIE_tdstSuperObject_ * p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_					eFuncId=M_eFuncIdInterpret(p_stTree-1);
	struct COL_tdstBoundingSphere_ *hBoundingSphere1, *hBoundingSphere2;
	struct MTH3D_tdstVector_				stCenter1, *p_stCenter1;
	struct MTH3D_tdstVector_				stCenter2, *p_stCenter2;
	struct MTH3D_tdstVector_				stVect;
	struct HIE_tdstSuperObject_ *		p_SuperObjTarget;
	struct HIE_tdstSuperObject_ * hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);
	M_EvalNextParameter(p_stValue);
	p_SuperObjTarget=M_GetSetParam_p_stSupObjValue(p_stValue);
	hBoundingSphere1 = (struct COL_tdstBoundingSphere_ *)p_SuperObjTarget->hCollideBoundingVolume;
	hBoundingSphere2 = (struct COL_tdstBoundingSphere_ *)hNewSuperObjPerso->hCollideBoundingVolume;
	if (hBoundingSphere1)
	{
		p_stCenter1 = &stCenter1;
		MAT_fn_vApplyOnVertex(p_stCenter1, p_SuperObjTarget->hGlobalMatrix, &hBoundingSphere1->stCenterPoint);
	}
	else
		p_stCenter1 = POS_fn_p_stGetTranslationVector(p_SuperObjTarget->hGlobalMatrix);
	if (hBoundingSphere2)
	{
		p_stCenter2 = &stCenter2;
		MAT_fn_vApplyOnVertex(p_stCenter2, hNewSuperObjPerso->hGlobalMatrix, &hBoundingSphere2->stCenterPoint);
	}
	else
		p_stCenter2 = POS_fn_p_stGetTranslationVector(hNewSuperObjPerso->hGlobalMatrix);
	MTH3D_M_vSubVector(&stVect,p_stCenter1,p_stCenter2);
	M_Full_GetSetParam_Float(p_stValue, MTH3D_M_xQuickNormVector(&stVect));
	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stDistanceToPerso(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId=M_eFuncIdInterpret(p_stTree-1);
    struct MTH3D_tdstVector_      stVect;
    struct HIE_tdstSuperObject_  *p_SuperObjTarget;
    struct MTH3D_tdstVector_     *p_stTargetPos, *p_stPersoPos;

    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(p_stValue);

    if (M_GetSetParam_xValue(p_stValue)==0)
    {

        M_Full_GetSetParam_Float(p_stValue, MTH_C_InfinitPlus);
        return(p_stTree);
    }
    p_SuperObjTarget=M_GetSetParam_p_stSupObjValue(p_stValue);

    p_stTargetPos=POS_fn_vGetTranslationVectorReadOnly(p_SuperObjTarget->hGlobalMatrix);
    p_stPersoPos=POS_fn_vGetTranslationVectorReadOnly(hNewSuperObjPerso->hGlobalMatrix);
    MTH3D_M_vSubVector(&stVect, p_stTargetPos, p_stPersoPos);
    M_Full_GetSetParam_Float(p_stValue, MTH3D_M_xQuickNormVector(&stVect));
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetPersoAbsolutePosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &hNewSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3); p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetMyAbsolutePosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &p_SuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3); p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetRadiusWP(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    float xReal;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xReal = WP_fnx_WayPoint_GetRadius(p_stValue->uDummy.uParam.m_hWayPoint);
    p_stValue->uDummy.uParam.xValue = xReal;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stBezierBt3WP(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    struct tdstGetSetParam_ stParam;
    unsigned char ucVarId1;
    unsigned char ucVarId2;
    struct AI_tdstMind_ *p_stMind;
    struct WP_tdstWayPoint_ *hPrevious;
    struct WP_tdstWayPoint_ *hCurrent;
    struct WP_tdstWayPoint_ *hNext;
    struct MTH3D_tdstVector_ stPosPrevious;
    struct MTH3D_tdstVector_ stP0;
    struct MTH3D_tdstVector_ stP1;
    struct MTH3D_tdstVector_ stP2;
    struct MTH3D_tdstVector_ stPosNext;
    struct MTH3D_tdstVector_ stParamatersVector;
    float xA;
    float xB;
    float xC;
    float xU;
    float xInvU;
    float xIncrementStepOfU;
    struct MTH3D_tdstVector_ stResult;
    struct MTH3D_tdstVector_ stDirection;
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_vEvalNextVarId(p_stMind, ucVarId1);
    M_vEvalNextVarId(p_stMind, ucVarId2);

    M_EvalNextParameter(p_stValue);
    hPrevious = M_GetSetParam_WayPointValue(p_stValue);

    M_EvalNextParameter(p_stValue);
    hCurrent = M_GetSetParam_WayPointValue(p_stValue);

    M_EvalNextParameter(p_stValue);
    hNext = M_GetSetParam_WayPointValue(p_stValue);

    M_EvalNextParameter(p_stValue);
    stParamatersVector = M_GetSetParam_stVertexValue(p_stValue);
    xU = stParamatersVector.xX;
    xIncrementStepOfU = stParamatersVector.xY;

    if (!(xU < 0.0f || xU >= 1.0f))
    {
        if (!(xIncrementStepOfU <= 0.0f))
        {
            if (!(hNext == NULL || hPrevious == NULL || hCurrent == NULL))
            {
                WP_fnv_WayPoint_GetVertex(hPrevious, &stPosPrevious);
                WP_fnv_WayPoint_GetVertex(hCurrent, &stP1);
                WP_fnv_WayPoint_GetVertex(hNext, &stPosNext);

                stP0.xX = stPosPrevious.xX + (stP1.xX - stPosPrevious.xX) * 0.5f;
                stP0.xY = stPosPrevious.xY + (stP1.xY - stPosPrevious.xY) * 0.5f;
                stP0.xZ = stPosPrevious.xZ + (stP1.xZ - stPosPrevious.xZ) * 0.5f;

                stP2.xX = stP1.xX + (stPosNext.xX - stP1.xX) * 0.5f;
                stP2.xY = stP1.xY + (stPosNext.xY - stP1.xY) * 0.5f;
                stP2.xZ = stP1.xZ + (stPosNext.xZ - stP1.xZ) * 0.5f;

                xInvU = 1.0f - xU;
                xB = 2.0f * xU * xInvU;
                xA = xInvU * xInvU;
                xC = xU * xU;
                stResult.xX = xA * stP0.xX + xB * stP1.xX + xC * stP2.xX;
                stResult.xY = xA * stP0.xY + xB * stP1.xY + xC * stP2.xY;
                stResult.xZ = xA * stP0.xZ + xB * stP1.xZ + xC * stP2.xZ;

                xU += xIncrementStepOfU;
                if (xU > 1.0f)
                    xU = 1.0f;

                xInvU = 1.0f - xU;
                xB = 2.0f * xU * xInvU;
                xA = xInvU * xInvU;
                xC = xU * xU;
                stDirection.xX = xA * stP0.xX + xB * stP1.xX + xC * stP2.xX;
                stDirection.xY = xA * stP0.xY + xB * stP1.xY + xC * stP2.xY;
                stDirection.xZ = xA * stP0.xZ + xB * stP1.xZ + xC * stP2.xZ;

                MTH3D_M_vSubVector(&stDirection, &stDirection, &stResult);
                MTH3D_M_vDivScalarVector(&stDirection, &stDirection, MTH3D_M_xNormVector(&stDirection));

                M_Full_GetSetParam_p_stVertex(&stParam, &stResult);
                fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
                M_Full_GetSetParam_p_stVertex(&stParam, &stDirection);
                fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);

                M_Full_GetSetParam_Float(p_stValue, MTH_M_xMul(xU, 1));
                return p_stTree;
            }
            M_Full_GetSetParam_Float(p_stValue, -3.0f);
            return p_stTree;
        }
        M_Full_GetSetParam_Float(p_stValue, -2.0f);
        return p_stTree;
    }
    M_Full_GetSetParam_Float(p_stValue, -1.0f);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stInterpolationBt3WP(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct tdstGetSetParam_ stParam;
	float xRadius;
	float xRadiusPrevious;
	float xRadiusNext;
	struct MTH3D_tdstVector_ stRadiusVec;
	struct MTH3D_tdstVector_ stProjectedPos;
	struct WP_tdstWayPoint_ *hPrevious;
	struct WP_tdstWayPoint_ *hCurrent;
	struct WP_tdstWayPoint_ *hNext;
	struct MTH3D_tdstVector_ stV1;
	struct MTH3D_tdstVector_ stPV1;
	struct MTH3D_tdstVector_ stV2;
	struct MTH3D_tdstVector_ stPV2;
	struct MTH3D_tdstVector_ stPosPrevious;
	struct MTH3D_tdstVector_ stPosCurrent;
	struct MTH3D_tdstVector_ stPosNext;
	struct MTH3D_tdstVector_ stPlaneNormal;
	struct MTH3D_tdstVector_ stSighting;
	float xPlaneDist;
	float xDC1;
	float xDC2;
	float xTimeParameter;
	float xReturnValue;
	unsigned char ucVarId1;
	unsigned char ucVarId2;
	unsigned char bWpAreAligned;
	struct AI_tdstMind_ *p_stMind;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	struct MTH3D_tdstVector_ *p_stCharPos;
	struct MTH3D_tdstVector_ stP1;
	struct MTH3D_tdstVector_ stP2;
	struct MTH3D_tdstVector_ stCentre;
	struct MTH3D_tdstVector_ stTemp;
	float xDP1;
	float xDP2;
	float xCos;
	enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);

	bWpAreAligned = 0;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

	p_stCharPos = (struct MTH3D_tdstVector_ *)&hNewSuperObjPerso->hGlobalMatrix->stTransformMatrix.stCol_3;

	M_vEvalNextVarId(p_stMind, ucVarId1);
	M_vEvalNextVarId(p_stMind, ucVarId2);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hPrevious = M_GetSetParam_WayPointValue(p_stValue);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hCurrent = M_GetSetParam_WayPointValue(p_stValue);

	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hNext = M_GetSetParam_WayPointValue(p_stValue);

	if (hNext == NULL || hPrevious == NULL || hCurrent == NULL)
	{
		M_GetSetParam_xValue(p_stValue) = -10.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	WP_fnv_WayPoint_GetVertex(hPrevious, &stPosPrevious);
	WP_fnv_WayPoint_GetVertex(hCurrent, &stPosCurrent);
	WP_fnv_WayPoint_GetVertex(hNext, &stPosNext);

	MTH3D_M_vSubVector(&stV1, &stPosCurrent, &stPosPrevious);
	MTH3D_M_vNormalizeVector(&stV1, &stV1);
	MTH3D_M_vSubVector(&stV2, &stPosNext, &stPosCurrent);
	MTH3D_M_vNormalizeVector(&stV2, &stV2);

	xRadius = WP_fnx_WayPoint_GetRadius(hCurrent);
	xRadiusPrevious = WP_fnx_WayPoint_GetRadius(hPrevious);
	xRadiusNext = WP_fnx_WayPoint_GetRadius(hNext);

	MTH3D_M_vMulScalarVector(&stP1, xRadius, &stV1);
	MTH3D_M_vSubVector(&stP1, &stPosCurrent, &stP1);
	MTH3D_M_vMulScalarVector(&stP2, xRadius, &stV2);
	MTH3D_M_vAddVector(&stP2, &stPosCurrent, &stP2);

	MTH3D_M_vCrossProductVectorWithoutBuffer(&stPlaneNormal, &stV1, &stV2);
	if (MTH_M_bEqualZero(stPlaneNormal.xX) && MTH_M_bEqualZero(stPlaneNormal.xY) && MTH_M_bEqualZero(stPlaneNormal.xZ))
	{
		bWpAreAligned = 1;
		stPlaneNormal.xZ = 1.0f;
	}

	MTH3D_M_vNormalizeVector(&stPlaneNormal, &stPlaneNormal);

	xPlaneDist = -MTH3D_M_xDotProductVector(&stPlaneNormal, &stPosPrevious);

	MTH3D_M_vSubVector(&stPV1, p_stCharPos, &stPosPrevious);
	xDP1 = MTH3D_M_xDotProductVector(&stPV1, &stV1);
	MTH3D_M_vMulScalarVector(&stPV1, xDP1, &stV1);
	MTH3D_M_vAddVector(&stPV1, &stPV1, &stPosPrevious);

	MTH3D_M_vSubVector(&stPV2, p_stCharPos, &stPosCurrent);
	xDP2 = MTH3D_M_xDotProductVector(&stPV2, &stV2);
	xDC1 = -MTH3D_M_xDotProductVector(&stPV2, &stV1);
	MTH3D_M_vMulScalarVector(&stPV2, xDP2, &stV2);
	MTH3D_M_vAddVector(&stPV2, &stPV2, &stPosCurrent);

	MTH3D_M_vSubVector(&stTemp, p_stCharPos, &stPosNext);
	xDC2 = -MTH3D_M_xDotProductVector(&stTemp, &stV2);

	if (xDP1 < xRadiusPrevious)
	{
		M_GetSetParam_xValue(p_stValue) = -3.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDC2 < xRadiusNext)
	{
		M_GetSetParam_xValue(p_stValue) = 3.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if ((xDP1 > xRadiusPrevious && xDC1 > xRadius && xDP2 > xRadius) || (xDP2 > xRadius && xDC2 > xRadiusNext && xDC1 > xRadius))
	{
		M_GetSetParam_xValue(p_stValue) = 4.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDP1 > xRadiusPrevious && xDC1 > xRadius && xDP2 < xRadius)
	{
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stPV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);
		M_GetSetParam_xValue(p_stValue) = -2.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (xDP2 > xRadius && xDC2 > xRadiusNext && xDC1 < xRadius)
	{
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stPV2); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stV2); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);
		M_GetSetParam_xValue(p_stValue) = 2.0f; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}

	if (!bWpAreAligned)
	{
		MTH3D_M_vCrossProductVectorWithoutBuffer(&stPV1, &stPlaneNormal, &stV1);
		MTH3D_M_vCrossProductVectorWithoutBuffer(&stPV2, &stPlaneNormal, &stV2);

		if (stPV1.xX - stPV2.xX != 0.0f)
		{
			xTimeParameter = (stP2.xX - stP1.xX) / (stPV1.xX - stPV2.xX);
		}
		else if (stPV1.xY - stPV2.xY != 0.0f)
		{
			xTimeParameter = (stP2.xY - stP1.xY) / (stPV1.xY - stPV2.xY);
		}
		else if (stPV1.xZ - stPV2.xZ != 0.0f)
		{
			xTimeParameter = (stP2.xZ - stP1.xZ) / (stPV1.xZ - stPV2.xZ);
		}
		else
		{
			M_GetSetParam_xValue(p_stValue) = -11.0f; p_stValue->eType = E_vt_Float;
			return p_stTree;
		}

		MTH3D_M_vMulScalarVector(&stCentre, xTimeParameter, &stPV1);
		MTH3D_M_vAddVector(&stCentre, &stCentre, &stP1);
		xRadius = xTimeParameter;

		MTH3D_M_vMulScalarVector(&stProjectedPos, -xPlaneDist - MTH3D_M_xDotProductVector(&stPlaneNormal, p_stCharPos), &stPlaneNormal);
		MTH3D_M_vAddVector(&stProjectedPos, &stProjectedPos, p_stCharPos);

		MTH3D_M_vSubVector(&stRadiusVec, &stProjectedPos, &stCentre);
		MTH3D_M_vNormalizeVector(&stRadiusVec, &stRadiusVec);

		MTH3D_M_vCrossProductVectorWithoutBuffer(&stSighting, &stPlaneNormal, &stRadiusVec);

		xTimeParameter = (float)acos(MTH3D_M_xDotProductVector(&stPV1, &stPV2));
		if (xTimeParameter != 0.0f)
		{
			MTH3D_M_vNegVector(&stPV1, &stPV1);
			xCos = MTH3D_M_xDotProductVector(&stRadiusVec, &stPV1);
			if (xCos >= 1.0f)
				xReturnValue = 0.0f;
			else
				xReturnValue = (float)acos(xCos) / xTimeParameter;
		}
		else
		{
			M_GetSetParam_xValue(p_stValue) = -12.0f; p_stValue->eType = E_vt_Float;
			return p_stTree;
		}

		MTH3D_M_vMulScalarVector(&stRadiusVec, xRadius, &stRadiusVec);
		MTH3D_M_vAddVector(&stProjectedPos, &stCentre, &stRadiusVec);

		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stProjectedPos); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stSighting); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);

		M_GetSetParam_xValue(p_stValue) = xReturnValue; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}
	else
	{
		MTH3D_M_vSubVector(&stPV1, p_stCharPos, &stP1);
		xDP1 = MTH3D_M_xDotProductVector(&stPV1, &stV1);
		if (xRadius != 0.0f)
		{
			xReturnValue = xDP1 / (2.0f * xRadius);
			MTH3D_M_vMulScalarVector(&stPV1, xRadius, &stV1);
			MTH3D_M_vAddVector(&stPV1, &stPV1, &stPosCurrent);
			MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stPV1); stParam.eType = E_vt_Vector;
			fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		}
		else
		{
			xReturnValue = 0.0f;
			MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stPosCurrent); stParam.eType = E_vt_Vector;
			fn_ucSetDsgVar(ucVarId1, 0, p_stMind, &stParam);
		}
		MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(&stParam), &stV1); stParam.eType = E_vt_Vector;
		fn_ucSetDsgVar(ucVarId2, 0, p_stMind, &stParam);

		M_GetSetParam_xValue(p_stValue) = xReturnValue; p_stValue->eType = E_vt_Float;
		return p_stTree;
	}
}

struct tdstNodeInterpret_* fn_p_stGetWpAbsolutePosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct WP_tdstWayPoint_* hWP;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    hWP = p_stValue->uDummy.uParam.m_hWayPoint;
    if (hWP != NULL)
    {
        if (hWP->m_hSuperObject != NULL)
        {
            WP_fnv_WayPoint_ComputeLocation(hWP, &p_stValue->uDummy.uParam.stVectorValue);
            p_stValue->eType = E_vt_Vector;
        }
        else
        {
            MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &hWP->m_stVertex); p_stValue->eType = E_vt_Vector;
        }
    }
    else
    {
        MTH3D_M_vNullVector(&p_stValue->uDummy.uParam.stVectorValue); p_stValue->eType = E_vt_Vector;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stDistanceFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned char         ucFlags;
    MTH_tdxReal           xReal = 0.0f;
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    switch (eFuncId)
    {
    case eFunc_GetPersoAbsolutePosition:
        {
            struct MTH3D_tdstVector_ stVector;

            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVector);
            M_Full_GetSetParam_p_stVertex(p_stValue,&stVector);
            return (p_stTree);
            break;
        }

    case eFunc_GetAngleAroundZToPerso:
        {
            struct MTH3D_tdstVector_     stVector1, stVector2;
            MTH_tdxReal          xAngleEnd, xAngleStart, xDeltaAngle;
            struct HIE_tdstSuperObject_ *hAimedPerso;

            p_stTree    = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            hAimedPerso = M_GetSetParam_p_stSupObjValue(p_stValue);

            MTH3D_M_vSetVectorElements(&stVector1, 0.0f, -1.0f, 0.0f);

            POS_fn_vMulMatrixVector(&stVector1, HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVector1);
            xAngleStart = fn_xComputeDirectionAngle(&stVector1);
            xAngleStart = fn_xRealModuloAround(MTH_C_ZERO, MTH_C_2Pi, xAngleStart);

            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stVector1);
            POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectGlobalMatrix(hAimedPerso), &stVector2);
            MTH3D_M_vSubVector(&stVector2, &stVector2, &stVector1);
            xAngleEnd = fn_xComputeDirectionAngle(&stVector2);
            xAngleEnd = fn_xRealModuloAround(MTH_C_ZERO, MTH_C_2Pi, xAngleEnd);

            xDeltaAngle = MTH_M_xRadToDeg(fn_xComputeBestEcartDirectionAngle(xAngleStart, xAngleEnd));

            M_Full_GetSetParam_Float(p_stValue, xDeltaAngle);
            return (p_stTree);
            break;
        }

    case eFunc_DistanceToWP:
        {
            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            xReal = fn_xDistanceBetweenPersoAndWP(hNewSuperObjPerso, M_GetSetParam_WayPointValue(p_stValue));
            M_Full_GetSetParam_Float(p_stValue, xReal);
            return (p_stTree);
            break;
        }

    default:
        {
            struct HIE_tdstSuperObject_ *p_SuperObjTarget;

            p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
            p_SuperObjTarget = M_GetSetParam_p_stSupObjValue(p_stValue);
            switch (eFuncId)
            {
            case eFunc_DistanceXToPerso:        ucFlags = C_DISTANCE_X  | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceYToPerso:        ucFlags = C_DISTANCE_Y  | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceZToPerso:        ucFlags = C_DISTANCE_Z  | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceXYToPerso:       ucFlags = C_DISTANCE_XY | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceXZToPerso:       ucFlags = C_DISTANCE_XZ | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceYZToPerso:       ucFlags = C_DISTANCE_YZ | DISTANCE_TO_ORIGIN; break;
            case eFunc_DistanceXToPersoCenter:  ucFlags = C_DISTANCE_X  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            case eFunc_DistanceYToPersoCenter:  ucFlags = C_DISTANCE_Y  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            case eFunc_DistanceZToPersoCenter:  ucFlags = C_DISTANCE_Z  | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            case eFunc_DistanceXYToPersoCenter: ucFlags = C_DISTANCE_XY | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            case eFunc_DistanceXZToPersoCenter: ucFlags = C_DISTANCE_XZ | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            case eFunc_DistanceYZToPersoCenter: ucFlags = C_DISTANCE_YZ | DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME; break;
            default:   ucFlags = 0; break;
            }
            xReal = fn_xExtendedDistanceBetweenPerso(hNewSuperObjPerso, p_SuperObjTarget, ucFlags);
            M_Full_GetSetParam_Float(p_stValue, xReal);
            return (p_stTree);
            break;
        }
    }
}

struct tdstNodeInterpret_* fn_p_stMathTernarReal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned char bTestResult;
    float xRet;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    if (eFuncId == eFunc_TernOp)
    {
        bTestResult = p_stValue->uDummy.uParam.ucValue;
    }
    else
    {
        xRet = (p_stValue->eType == E_vt_Float) ? p_stValue->uDummy.uParam.xValue : (float)p_stValue->uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        {
            float xValue = (p_stValue->eType == E_vt_Float) ? p_stValue->uDummy.uParam.xValue : (float)p_stValue->uDummy.uParam.lValue;
            switch (eFuncId)
            {
            case eFunc_TernInf:
                bTestResult = (xRet < xValue);
                break;
            case eFunc_TernSup:
                bTestResult = (xRet > xValue);
                break;
            case eFunc_TernInfEq:
                bTestResult = (xRet <= xValue);
                break;
            case eFunc_TernSupEq:
                bTestResult = (xRet >= xValue);
                break;
            case eFunc_TernEq:
                bTestResult = (xRet == xValue);
                break;
            default:
                bTestResult = 0;
                break;
            }
        }
    }
    if (bTestResult)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        xRet = (p_stValue->eType == E_vt_Float) ? p_stValue->uDummy.uParam.xValue : (float)p_stValue->uDummy.uParam.lValue;
        p_stTree = fn_p_stSkipThisArgument(p_stTree);
    }
    else
    {
        p_stTree = fn_p_stSkipThisArgument(p_stTree);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        xRet = (p_stValue->eType == E_vt_Float) ? p_stValue->uDummy.uParam.xValue : (float)p_stValue->uDummy.uParam.lValue;
    }
    p_stValue->uDummy.uParam.xValue = xRet;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMathFunctionInt(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lFirstValue;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    lFirstValue = (p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue;
    switch (eFuncId)
    {
    case eFunc_Int:
        break;
    case eFunc_RandomInt:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lFirstValue = RND_fn_lGetLongRandomValue(0, lFirstValue, (p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue);
        break;
    default:
        p_stValue->uDummy.uParam.lValue = lFirstValue;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    p_stValue->uDummy.uParam.lValue = lFirstValue; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMathAbsoluteValue(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    float xValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xValue = (p_stValue->eType == E_vt_Float) ? p_stValue->uDummy.uParam.xValue : (float)p_stValue->uDummy.uParam.lValue;
    xValue = MTH_M_xAbs(xValue);
    p_stValue->uDummy.uParam.xValue = xValue;
    p_stValue->eType = E_vt_Float;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMathFunctionReal(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree-1);
    MTH_tdxReal xFirstReal;
    M_EvalNextParameter(p_stValue);
    xFirstReal = M_ReturnParam_xValue(p_stValue);
        switch (eFuncId)
    {
    case eFunc_Real:
        break;
    case eFunc_Sinus:
        xFirstReal = MTH_M_xSin(MTH_M_xDegToRad(xFirstReal));
        break;
    case eFunc_Cosinus:
        xFirstReal = MTH_M_xCos(MTH_M_xDegToRad(xFirstReal));
        break;
    case eFunc_Square:
        xFirstReal = MTH_M_xSqr(xFirstReal);
        break;
    case eFunc_SquareRoot:
        xFirstReal = MTH_M_xQuickSqrt(xFirstReal);
        break;
    case eFunc_RandomReal:
        {
            MTH_tdxReal xMax;
            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);
            xFirstReal = RND_fn_xGetRealRandomValue(0, xFirstReal, xMax);
        }
        break;
    case eFunc_Sign:
        xFirstReal = MTH_M_bLessZero(xFirstReal)
            ? MTH_C_MinusONE
            : (MTH_M_bGreaterZero(xFirstReal) ? MTH_C_ONE : MTH_C_ZERO);
        break;
    case eFunc_Cube:
        xFirstReal = MTH_M_xMul(MTH_M_xSqr(xFirstReal), xFirstReal);
        break;
    case eFunc_Modulo:
        {
            MTH_tdxReal xMin, xMax, xModulo;
            M_EvalNextParameter(p_stValue);
            xMin = M_ReturnParam_xValue(p_stValue);
            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);
            if (MTH_M_bLess(xMax, xMin))
            {
                xModulo = xMin;
                xMin = xMax;
                xMax = xModulo;
            }
            xModulo = MTH_M_xSub(xMax, xMin);
            while (MTH_M_bGreaterEqual(xFirstReal, xMax))
                xFirstReal = MTH_M_xSub(xFirstReal, xModulo);
            while (MTH_M_bLess(xFirstReal, xMin))
                xFirstReal = MTH_M_xAdd(xFirstReal, xModulo);
        }
        break;
    case eFunc_MinimumReal:
        {
            MTH_tdxReal xMax;
            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);
            xFirstReal = MTH_M_xMin(xFirstReal, xMax);
        }
        break;
    case eFunc_MaximumReal:
        {
            MTH_tdxReal xMax;
            M_EvalNextParameter(p_stValue);
            xMax = M_ReturnParam_xValue(p_stValue);
            xFirstReal = MTH_M_xMax(xFirstReal, xMax);
        }
        break;
    case eFunc_DegreeToRadian:
        xFirstReal = MTH_M_xDegToRad(xFirstReal);
        break;
    case eFunc_RadianToDegree:
        xFirstReal = MTH_M_xRadToDeg(xFirstReal);
        break;
    case eFunc_LimitRealInRange:
        {
            MTH_tdxReal xMin, xMax;
            M_EvalNextParameter(p_stValue);
            xMin = M_ReturnParam_xValue(p_stValue);
            if (MTH_M_bLess(xFirstReal, xMin))
            {
                xFirstReal = xMin;

                p_stTree = fn_p_stSkipThisArgument(p_stTree);
            }
            else
            {
                M_EvalNextParameter(p_stValue);
                xMax = M_ReturnParam_xValue(p_stValue);
                if (MTH_M_bGreater(xFirstReal, xMax))
                    xFirstReal = xMax;
            }
        }
        break;
    default:
        M_Full_GetSetParam_Float(p_stValue, xFirstReal);
        return (p_stTree);
        break;
    }
    M_Full_GetSetParam_Float(p_stValue, xFirstReal);
    return (p_stTree);
}

struct tdstNodeInterpret_* fn_p_stLocalToGlobal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    MAT_fn_vRotateVector(&p_stValue->uDummy.uParam.stVectorValue, hNewSuperObjPerso->hGlobalMatrix, &p_stValue->uDummy.uParam.stVectorValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDummyFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGlobalToLocal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MAT_tdstTransformation_ stInvertRotation;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    MAT_fn_vInvertRotation(&stInvertRotation, hNewSuperObjPerso->hGlobalMatrix);
    MAT_fn_vApplyOnVector(&p_stValue->uDummy.uParam.stVectorValue, &stInvertRotation, &p_stValue->uDummy.uParam.stVectorValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stVectorFunction(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    struct MTH3D_tdstVector_     *p_stVector = &M_GetSetParam_stVertexValue(p_stValue);
    M_EvalNextParameter(p_stValue);
    switch ( eFuncId )
    {
    case eFunc_RotateVector:
        {

            struct MTH3D_tdstVector_ stRotated = *p_stVector;
            struct MTH4D_tdstMatrix_ stMatrix;
            MTH_tdxReal xAngle;

            M_EvalNextParameter(p_stValue);
            xAngle = M_ReturnParam_xValue(p_stValue);
            if ( !MTH_M_bIsNull(xAngle) )
            {

                M_EvalNextParameter(p_stValue);

                xAngle = MTH_M_xMul(MTH_M_xDegToRad(xAngle),MTH_M_xNeg(MTH_C_Inv2));
                MTH3D_M_vMulScalarVector(p_stVector,MTH_M_xSin(xAngle),p_stVector);
                MAT_fn_vQuatToMatrix(&stMatrix,p_stVector->xX,p_stVector->xY,p_stVector->xZ,MTH_M_xCos(xAngle));

                MTH4D_M_vMulMatrixVector(p_stVector, &stMatrix, &stRotated);
            }
            else
            {

                p_stTree = fn_p_stSkipThisArgument(p_stTree);

                M_Full_GetSetParam_p_stVertex(p_stValue, &stRotated);
            }
        }
        return p_stTree;
        break;
    case eFunc_TemporalVectorCombination:
    case eFunc_VectorCombination:
        {
            MTH_tdxReal xScalar, xTmp;
            struct MTH3D_tdstVector_ stVCurrent = *p_stVector;
            M_EvalNextParameter(p_stValue);
            xTmp = M_ReturnParam_xValue(p_stValue);
            if ( (eFuncId == eFunc_VectorCombination) || MTH_M_bEqualZero(xTmp) )
                xScalar = xTmp;
            else
            {
                int iNbFrames = MTH_M_xRealToLong(
                    MTH_M_xAdd(
                        MTH_M_xDiv(
                            MTH_M_xLongToReal(M_ulGetUsefulDeltaTimeInMilliSeconds(g_stEngineStructure.stEngineTimer)),
                            MTH_M_xMul(M_xGetFrameLength(g_stEngineStructure.stEngineTimer), MTH_M_xLongToReal(1000))
                        ),
                        MTH_C_Inv2
                    )
                );
                switch ( iNbFrames )
                {
                case 1:
                    xScalar = xTmp;
                    break;
                case 2:
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    break;
                case 3:
                    xScalar = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xTmp);
                    break;
                case 4:
                    xTmp = MTH_M_xMul(xTmp, xTmp);
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    break;
                case 5:
                    xScalar = MTH_M_xMul(xTmp, xTmp);
                    xScalar = MTH_M_xMul(MTH_M_xMul(xScalar, xScalar), xTmp);
                    break;
                default:
                    xScalar = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xTmp);
                    xScalar = MTH_M_xMul(xScalar, xScalar);
                    break;
                }
            }
            M_EvalNextParameter(p_stValue);
            MTH3D_M_vSubVector(&stVCurrent, &stVCurrent, p_stVector);
            MTH3D_M_vMulScalarVector(&stVCurrent, xScalar, &stVCurrent);
            MTH3D_M_vAddVector(p_stVector, &stVCurrent, p_stVector);
        }
        return p_stTree;
        break;
    case eFunc_VectorContribution:
        {
            MTH_tdxReal xScalar;

            struct MTH3D_tdstVector_ stProjectedVector = *p_stVector;

            M_EvalNextParameter(p_stValue);
            if ( !MTH3D_M_bIsNullVector(p_stVector) )
            {
                MTH3D_M_vNormalizeVector(p_stVector, p_stVector);

                xScalar = MTH3D_M_xDotProductVector(p_stVector, &stProjectedVector);

                MTH3D_M_vMulScalarVector(p_stVector, xScalar, p_stVector);

            }
            else
                *p_stVector = stProjectedVector;
        }
        return p_stTree;
        break;
    case eFunc_ScaledVector:
        {
            struct MTH3D_tdstVector_ stVertex;
            MTH_tdxReal xScalar;

            stVertex = *p_stVector;
            M_EvalNextParameter(p_stValue);
            xScalar = M_ReturnParam_xValue(p_stValue);
            MTH3D_M_vMulScalarVector(&stVertex, xScalar, &stVertex);
            M_Full_GetSetParam_p_stVertex(p_stValue, &stVertex);
        }
        return(p_stTree);
        break;
    case eFunc_GetVectorNorm:
        M_Full_GetSetParam_Float(p_stValue,MTH3D_M_xNormVector(p_stVector) );
        return(p_stTree);
        break;
    default:
        break;
    }
    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stRealFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{

	MTH_tdxReal xValue1, xValue2, xCoeff, xResult, xTmp;
	int iNbFrames;

	M_EvalNextParameter(p_stValue);
	xValue1 = M_ReturnParam_xValue (p_stValue);

	M_EvalNextParameter(p_stValue);
	xCoeff = M_ReturnParam_xValue (p_stValue);

	M_EvalNextParameter(p_stValue);
	xValue2 = M_ReturnParam_xValue (p_stValue);

	iNbFrames = MTH_M_xRealToLong(
		MTH_M_xAdd(
			MTH_M_xDiv(
				MTH_M_xLongToReal(M_ulGetUsefulDeltaTimeInMilliSeconds(g_stEngineStructure.stEngineTimer)),
				MTH_M_xMul(M_xGetFrameLength(g_stEngineStructure.stEngineTimer), MTH_M_xLongToReal(1000))
		),
			MTH_C_Inv2
		)
	);

	switch ( iNbFrames )
	{
	case 1:
		xResult = xCoeff;
		break;

	case 2:
		xResult = MTH_M_xMul(xCoeff, xCoeff);
		break;

	case 3:
		xResult = MTH_M_xMul(MTH_M_xMul(xCoeff, xCoeff), xCoeff);
		break;

	case 4:
		xTmp = MTH_M_xMul(xCoeff, xCoeff);
		xResult = MTH_M_xMul(xTmp, xTmp);
		break;

	case 5:
		xTmp = MTH_M_xMul(xCoeff, xCoeff);
		xResult = MTH_M_xMul(MTH_M_xMul(xTmp, xTmp), xCoeff);
		break;

	default:
		xTmp = MTH_M_xMul(MTH_M_xMul(xCoeff, xCoeff), xCoeff);
		xResult = MTH_M_xMul(xTmp, xTmp);
	}

	xValue1 = MTH_M_xSub ( xValue1, xValue2 );
	xResult = MTH_M_xMul ( xValue1,xResult );
	xResult = MTH_M_xAdd ( xResult, xValue2 );
	M_Full_GetSetParam_Float ( p_stValue, xResult );
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stHitPointsAndHitPointsMaxFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lValue;
    struct tdstEngineObject_* p_stObject;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stObject = p_stValue->uDummy.uParam.p_stEngObjValue;

    switch (eFuncId)
    {
    case eFunc_GetHitPoints:
        lValue = fn_ucGetHitPoints(p_stObject);
        break;

    case eFunc_AddAndGetHitPoints:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        fn_vAddHitPoints(p_stObject, (unsigned char)((p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue));
        lValue = fn_ucGetHitPoints(p_stObject);
        break;

    case eFunc_SubAndGetHitPoints:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lValue = fn_ucSubHitPoints(p_stObject, (unsigned char)((p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue));
        break;

    case eFunc_GetHitPointsMax:
        lValue = fn_ucGetHitPointsMax(p_stObject);
        break;

    case eFunc_AddAndGetHitPointsMax:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        fn_vAddHitPointsMax(p_stObject, (unsigned char)((p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue));
        lValue = fn_ucGetHitPointsMax(p_stObject);
        break;

    case eFunc_SubAndGetHitPointsMax:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lValue = fn_ucSubHitPointsMax(p_stObject, (unsigned char)((p_stValue->eType == E_vt_Float) ? MTH_M_xRealToLong(p_stValue->uDummy.uParam.xValue) : p_stValue->uDummy.uParam.lValue));
        break;

    default:
        lValue = 0;
        break;
    }

    p_stValue->uDummy.uParam.lValue = lValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTimeFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned int ulSavedTime;
    unsigned int ulCurrentTime;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;

    switch (eFuncId)
    {
    case eFunc_GetTime:
        break;

    case eFunc_GetElapsedTime:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        ulSavedTime = p_stValue->uDummy.uParam.ulValue;
        if (ulCurrentTime >= ulSavedTime)
            ulCurrentTime = ulCurrentTime - ulSavedTime;
        else
            ulCurrentTime = -(ulCurrentTime - ulSavedTime);
        break;
    }

    p_stValue->uDummy.uParam.ulValue = ulCurrentTime;
    p_stValue->eType = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stListFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstList_* p_stList;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stList = *(struct tdstList_**)p_stValue;
    switch (eFuncId)
    {
    case eFunc_GivePersoInList:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        p_stValue->uDummy.uParam.p_stEngObjValue = (fn_p_stGetPersoInList(p_stList, p_stValue->uDummy.uParam.ucValue) == NULL) ? NULL : ((fn_p_stGetPersoInList(p_stList, p_stValue->uDummy.uParam.ucValue)->ulTypeOfLinkedObject != 2) ? NULL : fn_p_stGetPersoInList(p_stList, p_stValue->uDummy.uParam.ucValue)->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    case eFunc_ListSize:
        p_stValue->uDummy.uParam.lValue = p_stList->ucNbElt;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stInputFunction(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	struct IPT_tdstEntryElement_ *hJoystickAxeX;
	struct IPT_tdstEntryElement_ *hJoystickAxeY;
	enum tdeFuncId_ eFuncId;

	eFuncId = M_eFuncIdInterpret(p_stTree-1);

	switch (eFuncId)
	{
	case eFunc_PAD2_GetLongDescValue:
	{
		struct IPT_tdstEntryElement_ *hEntryElement;

		M_EvalNextParameter(p_stValue);
		hEntryElement = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(p_stValue);
		M_GetSetParam_ulValue(p_stValue) = IPT_fn_ulGetUniqueValueForHandle(hEntryElement);
		M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		break;
	}
	case eFunc_InputAnalogicValueV:
	case eFunc_InputRealAnalogicValueV:
		M_EvalNextParameter(p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)M_ReturnParam_xValue(p_stValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueV)
		{
			M_GetSetParam_lValue(p_stValue) = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
			M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueV)
		{
			M_GetSetParam_xValue(p_stValue) = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeX), 1);
			M_GetSetParam_Type(p_stValue) = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValueZ:
	case eFunc_InputRealAnalogicValueZ:
		M_EvalNextParameter(p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)M_ReturnParam_xValue(p_stValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueZ)
		{
			M_GetSetParam_lValue(p_stValue) = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
			M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueZ)
		{
			M_GetSetParam_xValue(p_stValue) = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeY), 1);
			M_GetSetParam_Type(p_stValue) = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValue2:
		M_EvalNextParameter(p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber2((unsigned char)M_ReturnParam_xValue(p_stValue), &hJoystickAxeX, &hJoystickAxeY);
		break;
	case eFunc_InputAnalogicValueX:
	case eFunc_InputRealAnalogicValueX:
		M_EvalNextParameter(p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber((unsigned char)M_ReturnParam_xValue(p_stValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueX)
		{
			M_GetSetParam_lValue(p_stValue) = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
			M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueX)
		{
			M_GetSetParam_xValue(p_stValue) = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeX), 1);
			M_GetSetParam_Type(p_stValue) = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValueY:
	case eFunc_InputRealAnalogicValueY:
		M_EvalNextParameter(p_stValue);
		IPT_fn_vGetJoystickAxesForPadNumber((unsigned char)M_ReturnParam_xValue(p_stValue), &hJoystickAxeX, &hJoystickAxeY);
		if (eFuncId == eFunc_InputAnalogicValueY)
		{
			M_GetSetParam_lValue(p_stValue) = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
			M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValueY)
		{
			M_GetSetParam_xValue(p_stValue) = MTH_M_xMul(IPT_fn_xGetAnalogicValue(hJoystickAxeY), 1);
			M_GetSetParam_Type(p_stValue) = E_vt_Float;
		}
		break;
	case eFunc_InputAnalogicValue:
	case eFunc_InputRealAnalogicValue:
		M_EvalNextParameter(p_stValue);
		if (eFuncId == eFunc_InputAnalogicValue)
		{
			M_GetSetParam_lValue(p_stValue) = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue((struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(p_stValue)));
			M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		}
		else if (eFuncId == eFunc_InputRealAnalogicValue)
		{
			M_GetSetParam_xValue(p_stValue) = MTH_M_xMul(IPT_fn_xGetAnalogicValue((struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(p_stValue)), 1);
			M_GetSetParam_Type(p_stValue) = E_vt_Float;
		}
		break;
	case eFunc_GetFirstActivePad:
		M_GetSetParam_lValue(p_stValue) = IPT_fn_ucGetFirstValidJoystick();
		M_GetSetParam_Type(p_stValue) = E_vt_Integer;
		break;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMiscFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MAT_tdstTransformation_ stMatrix;
    struct HIE_tdstSuperObject_* p_SuperObjPersoGenerated;
    struct tdstEngineObject_* p_stEngineObject;
    int lNbAlways;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    switch (eFuncId)
    {
    case eFunc_GetSubMapId:
        p_stValue->uDummy.uParam.lValue = (fn_lGetSubMapNumber() & 0xFFFF0000) >> 16; p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_GetGlobalCounter:
        p_stValue->uDummy.uParam.lValue = g_stEngineStructure.ucLevelGlobalCounter;
        p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_CountGeneratedObjects:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        lNbAlways = fn_ulGetNumberOfAlwaysBelongingToMe(fn_h_StandardGameGetSuperObject(p_stValue->uDummy.uParam.p_stEngObjValue->h_StandardGame));
        p_stValue->uDummy.uParam.lValue = lNbAlways; p_stValue->eType = E_vt_Integer;
        return p_stTree;
    case eFunc_CastIntegerToChannel:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        p_stValue->eType = E_vt_Module;
        return p_stTree;
    case eFunc_GenerateObject:
        p_SuperObjPersoGenerated = NULL;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        p_stEngineObject = p_stValue->uDummy.uParam.p_stEngObjValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        if (p_stEngineObject)
        {
            if (fn_ucIsAnAlwaysModel(p_stEngineObject))
            {
                int otModel = p_stEngineObject->h_StandardGame->otObjectModelType;
                MAT_fn_vSetIdentity(&stMatrix);
                MAT_M_vSetTranslation(&stMatrix, &p_stValue->uDummy.uParam.stVectorValue);
                p_SuperObjPersoGenerated = fn_p_stAllocateAlways(otModel, gp_stDynamicWorld, p_SuperObjPerso, 0, &stMatrix);
            }
        }
        p_stValue->uDummy.uParam.p_stEngObjValue = (p_SuperObjPersoGenerated == NULL) ? NULL : ((p_SuperObjPersoGenerated->ulTypeOfLinkedObject != 2) ? NULL : p_SuperObjPersoGenerated->hLinkedObject.p_stCharacter);
        p_stValue->eType = E_vt_Perso;
        return p_stTree;
    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *FUN_004dcbd0(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_GetSetParam_ulValue(p_stValue) = 1;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_ *FUN_004dcbf0(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_GetSetParam_ulValue(p_stValue) = 0;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_ *FUN_004dcc10(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_GetSetParam_ulValue(p_stValue) = 97512;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGameMaterialFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    unsigned short xMask;
    struct GMT_tdstCollideMaterial_* hMaterialCollide;
    struct tdstBrain_* hBrain;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct DNM_stReport* p_stDynamReport;
    struct GMT_tdstGameMaterial_* hGameMaterial;
    enum tdeFuncId_ eFuncId;

    hGameMaterial = (struct GMT_tdstGameMaterial_*)0xcdcdcdcd;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eFuncId)
    {
    case eFunc_GetLastTraversedMaterialType:
    case eFunc_GetLastTraversedMaterial:
        hBrain = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Brain; if (hBrain)
        {
            hGameMaterial = hBrain->hLastCollidedGoThroughMaterial;
            if (GMT_fn_b_ulIsValid(hGameMaterial))
            {
                if (eFuncId == eFunc_GetLastTraversedMaterialType)
                {
                    hMaterialCollide = GMT_fn_hGetCollideMaterial(hGameMaterial);
                    xMask = 0;
                    if ((int)hMaterialCollide != -1)
                        xMask = GMT_fn_hGetCollideMaterialIdentifier(hMaterialCollide);
                    p_stValue->uDummy.uParam.ulValue = xMask; p_stValue->eType = E_vt_Mask;
                }
            }
            else
            {
                p_stValue->uDummy.uParam.lValue = 0;
            }
            p_stValue->eType = E_vt_Mask;
        }
        return p_stTree;
    case eFunc_GetCurrentCollidedGMT:
        p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso); if (p_stDynamReport)
            hGameMaterial = p_stDynamReport->m_stGround.hCollidedMaterial;
        break;
    default:
        break;
    }
    p_stValue->uDummy.uParam.lValue = (int)hGameMaterial;
    p_stValue->eType = E_vt_GameMaterial;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stVisualMaterialFunction(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId;
	struct GLI_tdstMaterial_ *hVisualMaterial;
	struct GEO_tdstColor_ stColor;
	long lValue;
	float fU;
	float fV;
	eFuncId = M_eFuncIdInterpret(p_stTree-1);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
	hVisualMaterial = p_stValue->uDummy.uParam.hVisualMaterial;
	if (hVisualMaterial)
	{
		switch (eFuncId)
		{
		case eFunc_GetVMTColor:
			GLI_xGetMaterialColor(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTSpecularCoef:
			GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTSpecularExponent:
			GLI_xGetMaterialSpecularCoef(hVisualMaterial, &lValue, &stColor);
			p_stValue->uDummy.uParam.lValue = lValue; p_stValue->eType = E_vt_Integer;
			return p_stTree;
		case eFunc_GetVMTDiffuseCoef:
			GLI_xGetMaterialDiffuseCoef(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTAmbientCoef:
			GLI_xGetMaterialAmbientCoef(hVisualMaterial, &stColor);
			fn_vConvertColorToParam(&stColor, p_stValue);
			return p_stTree;
		case eFunc_GetVMTTextureScrollingCoefU:
			GLI_xGetMaterialTextureScrollingCoef(hVisualMaterial, 0, &lValue, &fU, &fV);
			M_Full_GetSetParam_Float(p_stValue, MTH_M_xMul(fU, 1));
			return p_stTree;
		case eFunc_GetVMTTextureScrollingCoefV:
			GLI_xGetMaterialTextureScrollingCoef(hVisualMaterial, 0, &lValue, &fU, &fV);
			M_Full_GetSetParam_Float(p_stValue, MTH_M_xMul(fV, 1));
			return p_stTree;
		case eFunc_GetVMTFrame:
			p_stValue->uDummy.uParam.lValue = GLI_lGetCurrentAnimatedTextureNumber(hVisualMaterial);
			p_stValue->eType = E_vt_Integer;
			return p_stTree;
		case eFunc_GetVMTNumberOfFrames:
			p_stValue->uDummy.uParam.lValue = GLI_lGetMaterialNumberOfAnimatedTexture(hVisualMaterial);
			p_stValue->eType = E_vt_Integer;
			return p_stTree;
		}
	}
	p_stValue->uDummy.uParam.lValue = 0; p_stValue->eType = E_vt_Integer;
	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stColorFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
	long lValue=0;
	long color1=0,color2=0;
	union RGBAStruct_ rgba;

	RGBA_Color(rgba)=0;

	switch(eFuncId)
	{
	case eFunc_ColorRedGreenBlueAlpha:
		M_GetSetParam_lValue(p_stValue)=0;
		return(fn_p_stEvalRGBA(p_SuperObjPerso,p_stTree,p_stValue));
		break;

	case eFunc_ColorRedGreenBlue:
		M_GetSetParam_lValue(p_stValue)=0;
		return(fn_p_stEvalRGB(p_SuperObjPerso,p_stTree,p_stValue));
		break;

	case eFunc_AddColor:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);	color2=M_GetSetParam_ColorValue(p_stValue);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddRed:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Red(rgba)=M_ReturnParam_lValue(p_stValue);	color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddGreen:
		M_EvalNextParameter(p_stValue); color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Green(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddBlue:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Blue(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_AddAlpha:
		M_EvalNextParameter(p_stValue);	color1=M_GetSetParam_ColorValue(p_stValue);
		M_EvalNextParameter(p_stValue);
		RGBA_Alpha(rgba)=M_ReturnParam_lValue(p_stValue); color2=RGBA_Color(rgba);
		M_Full_GetSetParam_ColorValue(p_stValue,fn_lAddColor(color1,color2));
		return(p_stTree);
		break;

	case eFunc_ColorRed:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_RedValue(p_stValue);
		break;

	case eFunc_ColorGreen:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_GreenValue(p_stValue);
		break;

	case eFunc_ColorBlue:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_BlueValue(p_stValue);
		break;

	case eFunc_ColorAlpha:
		M_EvalNextParameter(p_stValue);
		lValue=M_GetSetParam_AlphaValue(p_stValue);
		break;

	default:
		break;
	}

	if (lValue<0) lValue=0; else if (lValue>100) lValue=100;
	M_Full_GetSetParam_Integer(p_stValue,lValue);
	return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRGB(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_GetSetParam_AlphaValue(p_stValue)=0;

    p_stTree = fn_p_stEvalRed(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalGreen(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalBlue(p_SuperObjPerso, p_stTree, p_stValue);

    M_GetSetParam_Type(p_stValue)=E_vt_Color;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRed(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_RedValue(p_stValue)=lValue;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stEvalRedOrGreenOrBlueOrAlpha(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* lValue)
{
    struct tdstGetSetParam_ stParam;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    if (*lValue > 100) *lValue = 100;
    else if (*lValue < 0) *lValue = 0;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalGreen(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_GreenValue(p_stValue)=lValue;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalBlue(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_BlueValue(p_stValue)=lValue;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalRGBA(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    p_stTree = fn_p_stEvalRGB(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalAlpha(p_SuperObjPerso, p_stTree, p_stValue);
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stEvalAlpha(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    long lValue;

    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lValue);
    M_GetSetParam_AlphaValue(p_stValue)=lValue;
    return p_stTree;
}

int fn_lAddColor(int color1, int color2)
{
    int a;
    int b;
    int g;
    int r;
    union RGBAStruct_ c1;
    union RGBAStruct_ c2;
    union RGBAStruct_ c3;

    c1.Color = color1;
    c2.Color = color2;

    r = c1.Component.Red + c2.Component.Red;
    g = c1.Component.Green + c2.Component.Blue;
    b = c1.Component.Blue + c2.Component.Green;
    a = c1.Component.Alpha + c2.Component.Alpha;

    if (r < 0) r = 0; else if (r > 100) r = 100;
    if (g < 0) g = 0; else if (g > 100) g = 100;
    if (b < 0) b = 0; else if (b > 100) b = 100;
    if (a < 0) a = 0; else if (a > 100) a = 100;

    c3.Component.Red = r;
    c3.Component.Green = g;
    c3.Component.Blue = b;
    c3.Component.Alpha = a;

    return c3.Color;
}

struct tdstNodeInterpret_* fn_p_st_SPO_GetDrawFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lBit;
    struct HIE_tdstSuperObject_* hSpo;
    int lReturn;
    struct tdstGetSetParam_ stParam;

    lReturn = -1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = stParam.uDummy.uParam.hSuperObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lBit = stParam.uDummy.uParam.lValue;

    if ((hSpo != NULL) && (lBit >= 0) && (lBit <= 31))
        lReturn = ((1 << lBit) & hSpo->lDrawModeMask) ? 1 : 0;

    p_stValue->uDummy.uParam.lValue = lReturn;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetFrameLength(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.xValue = g_stEngineStructure.stEngineTimer.xFrameLength; p_stValue->eType = E_vt_Float;
    return p_stTree;
}

void fn_vReInitAllDynamicActors(void)
{
    fn_vReinitActors(gp_stDynamicWorld);
    fn_vReinitActors(gp_stInactiveDynamicWorld);
}

void fn_vReinitActors(struct HIE_tdstSuperObject_* hSuperObj)
{
    struct HIE_tdstSuperObject_* hChild;
    struct HIE_tdstSuperObject_* hNextChild;

    if (hSuperObj->ulTypeOfLinkedObject == 2)
    {
        struct tdstBrain_* hBrain = ((hSuperObj->ulTypeOfLinkedObject != 2) ? NULL : hSuperObj->hLinkedObject.p_stCharacter)->h_Brain; if (hBrain)
            fn_vReinitAIWithFlags(hBrain->p_stMind, 0);
    }
    else
        for (hChild = hSuperObj->hFirstElementDyn, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild); hChild != NULL; hChild = hNextChild, hNextChild = HIE_fn_hForceGetSuperObjectNextBrother(hChild))
            fn_vReinitActors(hChild);
}

struct tdstNodeInterpret_* fn_p_st_MultiPlayerFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_MP_GetNumberOfPlayers:
        p_stValue->uDummy.uParam.ulValue = GAM_MultiVP_fn_ucGetNumberOfPlayers();
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_MP_GetMaxNumberOfPlayers:
        p_stValue->uDummy.uParam.ulValue = GAM_MultiVP_fn_ucGetMaxNumberOfPlayers();
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_MP_GetViewPortOfPlayer:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stValue->uDummy.uParam.ulValue = GAM_MultiVP_fn_vGetViewPortFromPlayer(fn_h_StandardGameGetSuperObject(stParam.uDummy.uParam.p_stEngObjValue->h_StandardGame));
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

int fn_iGetActiveMainActors(struct HIE_tdstSuperObject_ **pp_SuperObjArray)
{
    struct tdstEngineObject_ *p_stEngObj;
    int i;
    struct HIE_tdstSuperObject_ *hMainChar;
    struct tdstNodeMainCharacter_ * hMCN;
    for (i = 0; i < 4; i++)
        pp_SuperObjArray[i] = NULL;
    i = 0;
    for (hMCN = MC_fn_hGetFirstMainCharNode(); i < 4 && hMCN; hMCN = MC_fn_hGetNextMainCharNode(hMCN))
    {
        hMainChar = MC_fn_hGetCharacterInMainCharacterNode(hMCN);
        if (hMainChar)
        {
            p_stEngObj = M_GetEngineObject(hMainChar);
            if (p_stEngObj && (p_stEngObj->h_StandardGame->ucMiscFlags & 4) == 4)
                pp_SuperObjArray[i++] = hMainChar;
        }
    }
    return i;
}

struct tdstNodeInterpret_ * fn_p_st_GetActiveMainActors(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_ *pp_SuperObjArray[5];
    int NumberOfActiveSPO;
    struct AI_tdstMind_ *p_stMind;
    unsigned char ucVarId;
    int i;

    eFuncId = M_eFuncIdInterpret(p_stTree-1);

    switch (eFuncId)
    {
    case eFunc_MP_GetActiveMainActors:
        NumberOfActiveSPO = fn_iGetActiveMainActors(pp_SuperObjArray);

        for (i = 0; i < 4; i++)
        {
            M_vEvalNextVarId(p_stMind, ucVarId);
            if (fn_ucGetDsgVar(ucVarId, 0, p_stMind, &stParam) == TRUE)
            {
                if (pp_SuperObjArray[i] == NULL)
                    stParam.uDummy.uParam.p_stEngObjValue = NULL;
                else
                    stParam.uDummy.uParam.p_stEngObjValue = M_GetEngineObject(pp_SuperObjArray[i]);
                fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
            }
        }

        M_Full_GetSetParam_Integer(p_stValue, NumberOfActiveSPO);
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_RLIFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_GetRLITableIndex:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszString = fn_szGetStringFromTextOrStringParam(&stParam);
        p_stValue->uDummy.uParam.ulValue = IPO_fn_ucGetRLITableIndex(pszString);
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_PAD2_Function(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stVector;
    unsigned char ucPadNumber;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = stParam.uDummy.uParam.ucValue;
    if (ucPadNumber > 15)
        ucPadNumber = 0;

    switch (eFuncId)
    {
    case eFunc_PAD2_GetGlobalVector:
        IPT_fn_vGetGlobalVectorForPadNumber(ucPadNumber, &stVector);
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVector);
        p_stValue->eType = E_vt_Vector;
        break;
    case eFunc_PAD2_GetHorizontalAxis:
        p_stValue->uDummy.uParam.lValue = IPT_fn_vGetHAxisForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_PAD2_GetVerticalAxis:
        p_stValue->uDummy.uParam.lValue = IPT_fn_wGetVAxisForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    case eFunc_PAD2_GetAnalogForce:
        p_stValue->uDummy.uParam.xValue = IPT_fn_xGetAnalogForceForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetTrueAnalogForce:
        p_stValue->uDummy.uParam.xValue = IPT_fn_xGetTrueAnalogForceForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetRotationAngle:
        p_stValue->uDummy.uParam.xValue = IPT_fn_xGetRotationAngleForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Float;
        break;
    case eFunc_PAD2_GetPadSector:
        p_stValue->uDummy.uParam.lValue = IPT_fn_xGetSectorForPadNumber(ucPadNumber);
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_TXT_Function(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    long lNumberOfLines;
    char* pszTempString;
    struct tdstGetSetParam_ stParam;
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    lNumberOfLines = 0;

    switch (eFuncId)
    {
    case eFunc_TXT_GetNumberOfLines:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        pszString = fn_szGetStringFromTextOrStringParam(&stParam);
        pszTempString = pszString;
        while (pszTempString != NULL)
        {
            pszTempString = strstr(pszTempString, "\\l");
            if (pszTempString != NULL)
            {
                lNumberOfLines++;
                pszTempString += strlen("\\l");
                if ((unsigned int)(pszTempString - pszString) >= strlen(pszString))
                    pszTempString = NULL;
            }
        }
        p_stValue->uDummy.uParam.lValue = lNumberOfLines + 1;
        p_stValue->eType = E_vt_Integer;
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSAV2SaveFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    char* p_szElementName;
    struct tdstGetSetParam_ stParam;
    int lIndex;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    p_szElementName = NULL;
    if (eFuncId != eProc_SAV2_GetNumberOfExistingSave)
    {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_szElementName = fn_szGetStringFromTextOrStringParam(&stParam);
    }
    switch (eFuncId)
    {
    case eProc_SAV2_GetValue:
        SAV2_fn_xGetASingleValue(p_szElementName, p_stValue);
        SAV2_fn_vDeletePipelineElement(p_szElementName);
        break;
    case eProc_SAV2_GetValueIndex:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lIndex = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
        SAV2_fn_xGetAValueAtIndex(p_szElementName, lIndex, p_stValue);
        break;
    case eProc_SAV2_GetTimeSaveGame:
        break;
    case eProc_SAV2_GetDateSaveGame:
        break;
    case eProc_SAV2_GetNumberOfExistingSave:
        p_stValue->uDummy.uParam.ulValue = SAV2_fn_ucGetNumberOfExistingSave();
        p_stValue->eType = E_vt_Integer;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stGetTransitionSectorIDFunction(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = GAM_fn_hGetCurrentSector(g_stEngineStructure.h_StdCamCaracter)->hLinkedObject.p_stSector->xTransition; p_stValue->eType = (enum tdeVariableType_)6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stFFBFunctions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    signed char cEffectNumber;
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    struct MTH3D_tdstVector_ stFadeIn;
    struct MTH3D_tdstVector_ stConstant;
    struct MTH3D_tdstVector_ stFadeOut;
    unsigned int ulCurrentTime;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    cEffectNumber = -1;
    ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = stParam.uDummy.uParam.ucValue;
    if (ucPadNumber > 15)
        ucPadNumber = 0;

    switch (eFuncId)
    {
    case eFunc_FFBPreCreateConstantEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeIn = M_GetSetParam_stVectorValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stConstant = M_GetSetParam_stVectorValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = M_GetSetParam_stVectorValue(&stParam);
        cEffectNumber = IPT_fn_cPreCreateConstantFFBEffect(ucPadNumber, stFadeIn.xX, stFadeIn.xY, stConstant.xX, stConstant.xY, stFadeOut.xX, stFadeOut.xY);
        break;

    case eFunc_FFBCreateAndLaunchConstantEffect:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeIn = M_GetSetParam_stVectorValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stConstant = M_GetSetParam_stVectorValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = M_GetSetParam_stVectorValue(&stParam);
        cEffectNumber = IPT_fn_cCreateAndLaunchConstantFFBEffect(ulCurrentTime, ucPadNumber, stFadeIn.xX, stFadeIn.xY, stConstant.xX, stConstant.xY, stFadeOut.xX, stFadeOut.xY);
        break;

    case eFunc_FFBStopEffectWithFade:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        cEffectNumber = M_GetSetParam_cValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stFadeOut = M_GetSetParam_stVectorValue(&stParam);
        cEffectNumber = IPT_fn_cStopFFBEffectWithFade(ulCurrentTime, ucPadNumber, cEffectNumber, stFadeOut.xX, stFadeOut.xY);
        break;
    }

    M_GetSetParam_lValue(p_stValue) = cEffectNumber;
    M_GetSetParam_Type(p_stValue) = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stScreenFunctions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    switch (eFuncId)
    {
        case eFunc_GetScreenDisplayFrequency:
            p_stValue->uDummy.uParam.lValue = 60;
            p_stValue->eType = E_vt_Integer;
            break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMCFunc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    switch (eFuncId)
    {
    case eFunc_GetLastSaveGameOperationResult:
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = E_vt_Integer;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stMonitoringSetVariable(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* p_stResultOwnerPerso;
    long lChannel;
    char* szVarName;
    struct tdstGetSetParam_ stValue;
    struct AI_tdstMind_* p_stMind;
    unsigned char ucVarId;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    szVarName = fn_szGetStringFromTextOrStringParam(&stValue);
    if (p_stTree->eType == E_ti_Operator)
    {
        p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree + 1, &p_stResultOwnerPerso);
    }
    else
    {
        p_stResultOwnerPerso = p_SuperObjPerso;
    }
    p_stMind = p_stResultOwnerPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind;
    ucVarId = p_stTree->uDummy.uParam.ucValue;
    lChannel = fn_wBbDeclareVariable2Monitor((void*)(p_stMind->p_stDsgMem->p_cDsgMemBuffer + (*p_stMind->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo[ucVarId].ulOffsetInDsgMem), 4, szVarName, 1);
    p_stValue->uDummy.uParam.lValue = lChannel;
    p_stValue->eType = E_vt_Integer;
    return p_stTree + 1;
}

struct tdstNodeInterpret_* fn_p_st_SinusEffect_GetPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    union { struct MTH3D_tdstVector_ stVector; unsigned int a3_ulWord[3]; } uVector;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    uVector.stVector = p_stValue->uDummy.uParam.stVectorValue;
    GLI_vSinusEffetOn3DVertex(&uVector.stVector, &uVector.stVector);
    ((unsigned int*)p_stValue)[0] = uVector.a3_ulWord[0];
    ((unsigned int*)p_stValue)[1] = uVector.a3_ulWord[1];
    ((unsigned int*)p_stValue)[2] = uVector.a3_ulWord[2];
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_GetLightReflectionStatus(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    long lValue;

    if ((GLI_BIG_GLOBALS->lUnknown_5A6E0 & 1) == 1 && (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 1) == 1)
        lValue = 1;
    else
        lValue = 0;
    p_stValue->uDummy.uParam.lValue = lValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_GetWaterCirclesStatus(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    long lValue;

    if ((GLI_BIG_GLOBALS->lUnknown_5A6E0 & 2) == 2 && (GLI_BIG_GLOBALS->lUnknown_5A6E4 & 2) == 2)
        lValue = 1;
    else
        lValue = 0;
    p_stValue->uDummy.uParam.lValue = lValue;
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_IsLightReflectionPossible(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = FUN_00496a90(NULL);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_IsWaterCirclesPossible(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = FUN_00491510(NULL);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsMcValid(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
}

struct tdstNodeInterpret_* fn_p_st_FormatMC(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stValue->uDummy.uParam.lValue = 0;
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_GetPadInversions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId = *(enum tdeFuncId_ *)((char *)p_stTree - 8);

    switch (eFuncId)
    {

        case eFunc_PAD_GetHorizontalInvertion:
            p_stValue->uDummy.uParam.xValue = MENU_g_bInversionHor ? -1.0f : 1.0f; p_stValue->eType = E_vt_Float;
            break;

        case eFunc_PAD_GetVerticalInvertion:
            p_stValue->uDummy.uParam.xValue = MENU_g_bInversionVert ? -1.0f : 1.0f; p_stValue->eType = E_vt_Float;
            break;

    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_AGO_GetHandle(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int iHandle;
    iHandle = AGO3_dwGetLastHandle();
    p_stValue->uDummy.uParam.lValue = iHandle;
    p_stValue->eType = 6;
    return p_stTree;
}
