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

void fn_vOnAIErm_M_UpdateLastError(unsigned short FatalErrorNum,char *szMsg);
typedef struct tdstMSSound_* MS_tdxHandleToMSSound;
static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj);

void POS_fn_vMulMatrixVector ( struct MTH3D_tdstVector_ *_p_stDest , struct MAT_tdstTransformation_* _hMatrix , struct MTH3D_tdstVector_ *_p_stSource );

ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);
struct tdstNodeInterpret_* fn_p_stEvalRedOrGreenOrBlueOrAlpha(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* lValue);
void fn_vReinitActors(struct HIE_tdstSuperObject_* hSuperObj);

#include "PCS.h"
#include "SND.h"
#define __FATAL_ERR_AI__
#define __WARNING_ERR_AI__
typedef enum e_uwAIErrNumber_{
	E_uwAIFatalErr = 0,
#ifdef __FATAL_ERR_AI__
		E_uwAIFatalNotAFatalError,
		E_uwAIFatalTooMuchCond,
		E_uwAIFatalTooMuchAction,
		E_uwAIFatalTooMuchParamCond,
		E_uwAIFatalTooMuchParamAction,
		E_uwAIFatalNoEltInStackCond,
		E_uwAIFatalTooMuchEltInStackCond,
		E_uwAIFatalWrongParamCond,
		E_uwAIFatalWrongParamAction,
		E_uwAIFatalNotValidField,
		E_uwAIFatalInvalidAction,
		E_uwAIFatalFailedAllocationMem,
		E_uwAIFatalWrongTypeVar,
		E_uwAIFatalPersoListFull,
		E_uwAIFatalPbPersoListInsert,
		E_uwAIFatalPbDeleteInPersoList,
		E_uwAIFatalUnknownFieldName,
		E_uwAIFatalUnknownFunc,
		E_uwAIFatalUnknownProcedure,
		E_uwAIFatalUnknownCond,
		E_uwAIFatalNotValidPriority,
		E_uwAIFatalUnknownKeyWord,
		E_uwAIFatalTooMuchNode,
		E_uwAIActionTableTooSmall,
		E_uwAIBadLeftInAffectation,
		E_uwAIFatalBadComportNumber,
		E_uwAIFatalBadNodeNumber,
		E_uwAIFatalBadRuleNumber,
		E_uwAIFatalNodeNotInRule,
		E_uwAIFatalRuleNotInComport,
		E_uwAIFatalComportNotInIntelligence,
		E_uwAIFatalCantFindPerso,
		E_uwAIFatalUnknownNode,
		E_uwAIFatalInvalidAccessToField,
		E_uwAIFatalInvalidAccessToDsgVar,
		E_uwAIFatalInvalidAccessToFieldOrDsgVar,
		E_uwAIFatalNotAGoodAction,
		E_uwAIFatalWrongTypeParamAction,
		E_uwAIFatalNotValidFunction,
		E_uwAIFatalNotValidProcedure,
		E_uwAIFatalNotValidDsgVarId,
		E_uwAIFatalNotValidOperator,
		E_uwAIFatalNotValidCondition,
		E_uwAIFatalUnknownOperator,
		E_uwAIFatalInvalidParameter,
		E_uwAIFatalInvalidWPValue,
		E_uwAIFatalArrayAlreadyFull,
		E_uwAIFatalArrayEmpty,
		E_uwAIFatalAssertionFailure,
		E_uwAIFatalTypeLinkInvalid,
		E_uwAIFatalDynTypeLinkInvalid,
		E_uwAIFatalWayPositionInvalid,
		E_uwAIFatalWayFirstLinkMustBeLine,
		E_uwAIFatalNullVectorNotAllowed,
		E_uwAIFatalBadEntryAIModel,
		E_uwAIWrongOperatorInLeftAffect,
		E_uwAIDivisionByZero,
		E_uwAIFatalUnknown_42,
		E_uwAIFatalNoDynamics,
		E_uwAIFatalUnknownButton,
		E_uwAIFatalReferenceNotLoaded,
		E_uwAIFatalScriptError,
		E_uwAIFatalNotMSCamera,
		E_uwAIFatalInvalidUseOfUltraOperator,
		E_uwAIFatalInvalidModelCast,
		E_uwAIFatalInvalidDsgvarSaveType,
#endif
		E_uwAIStartOfWarning,
#ifdef __WARNING_ERR_AI__
		E_uwAIWarningCanNotFree,
		E_uwAIWarningTruncateAffectation,
		E_uwAIWarningBadType,
		E_uwAIWarningChangeToCurrentComport,
        E_uwAIWarningCycleComport,
		E_uwAIWarningArrayCyclingComportTooSmall,
		E_uwAIWarningExecuteActionInt,
		E_uwAIWarningComportOfAnotherPerso,
	    E_uwAIDebugDynamicAllocation,
		E_uwAIWarningScriptError,
		E_uwAIWarningEngineGoto,
		E_uwAIWarningChannelNotControlled,
#endif
		E_uwAIErrNumber
} e_uwAIErrNumber;
#define M_AIFatalError(FatalErrorNum) M_AIFatalErrorMsg(FatalErrorNum,NULL)
#define M_AIFatalErrorMsg(FatalErrorNum,szMsg) fn_vOnAIErm_M_UpdateLastError(FatalErrorNum,szMsg)
#define MAT_M_bTransformHasScale(_hTransform)	((_hTransform)->eType == MAT_eTransform_Scale || (_hTransform)->eType == MAT_eTransform_Zoom || (_hTransform)->eType == MAT_eTransform_RotationScale || (_hTransform)->eType == MAT_eTransform_RotationZoom || (_hTransform)->eType == MAT_eTransform_ComplexRotationScale)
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

ACP_tdxHandleOfObject PCS_fn_hGetZdmGeoObjOfPhysicalCollSet(struct tdstPhysicalCollSet_* _hPhyCollSet);
struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);
ACP_tdxBool __cdecl fn_vGetZoneCenter(struct COL_tdstCollideObject_ *_hGeoObj, struct MTH3D_tdstVector_ *_hZoneCenter);
typedef struct tdstCollSet_* MS_tdxHandleToCollSet;
static __inline
unsigned char fn_uc3dDataGetBrainComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucBrainComputationFrequency : 1);
}

static __inline
unsigned char fn_uc3dDataGetLightComputationFrequency(struct tdst3dData_* h_3dData)
{
	return(unsigned char)(h_3dData ? h_3dData->ucLightComputationFrequency : 1);
}

#define C_DISTANCE_X   1
#define C_DISTANCE_XY  3
#define C_DISTANCE_XZ  5
#define C_DISTANCE_Y   2
#define C_DISTANCE_YZ  6
#define C_DISTANCE_Z   4
#define DISTANCE_TO_CENTER_OF_BOUNDING_VOLUME 0x80
#define DISTANCE_TO_ORIGIN                    0x00
static __inline GEO_tdxHandleToMatrix HIE_fn_hGetSuperObjectGlobalMatrix(struct HIE_tdstSuperObject_ *_hSprObj)
{
	return HIE_M_xGetSuperObjectMember(_hSprObj,hGlobalMatrix);
}

static __inline
void POS_fn_vGetTranslationVector( struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_ *_p_stTrs )
{
	struct MTH3D_tdstVector_ *p_stColumn = POS_fn_p_stGetTranslationVector( _hMatrix );
	MTH3D_M_vCopyVector( _p_stTrs, p_stColumn );
}

__inline struct tdstNodeInterpret_* fn_p_stEvalRGB(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lBlue;
    int lGreen;
    int lRed;

    ((union RGBAStruct_*)&p_stValue->uDummy.uParam.ColorValue)->Component.Alpha = 0;
    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lRed);
    ((union RGBAStruct_*)&p_stValue->uDummy.uParam.ColorValue)->Component.Red = (char)lRed;
    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lGreen);
    ((union RGBAStruct_*)&p_stValue->uDummy.uParam.ColorValue)->Component.Green = (char)lGreen;
    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lBlue);
    ((union RGBAStruct_*)&p_stValue->uDummy.uParam.ColorValue)->Component.Blue = (char)lBlue;
    p_stValue->eType = E_vt_Color;
    return p_stTree;
}

__inline struct tdstNodeInterpret_* fn_p_stEvalRGBA(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lAlpha;

    p_stTree = fn_p_stEvalRGB(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stEvalRedOrGreenOrBlueOrAlpha(p_SuperObjPerso, p_stTree, &lAlpha);
    *((char*)&p_stValue->uDummy.uParam.ColorValue.Color + 3) = (char)lAlpha;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCode4VitesseHorizontaleDuPerso(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    struct DNM_stReport      *p_stDynamReport;
    MTH_tdxReal          xValue = 0;

    fn_vGetUltraOperatorPerso(
        fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);

    if ((p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso)) == NULL)
        return p_stTree;

    switch (eFuncId)
    {
    case eFunc_VitesseHorizontaleDuPerso:
        M_Full_GetSetParam_Float(p_stValue, xValue);
        return p_stTree;

    case eFunc_VitesseVerticaleDuPerso:
        M_Full_GetSetParam_Float(p_stValue, xValue);
        return p_stTree;

    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
    }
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

struct tdstNodeInterpret_ *__cdecl fn_p_stGetNbActivePerso(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    enum tdeFuncId_ eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    if (eFuncId == eFunc_GetNbActivePerso)
    {
        M_Full_GetSetParam_Integer(p_stValue, GAM_fn_lGetNbPersoActive());
        return (p_stTree);
    }
    M_AIFatalError(E_uwAIFatalNotValidFunction);
    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl fn_p_stTractionFactorFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
	enum tdeFuncId_ eFuncId=M_eFuncIdInterpret(p_stTree-1);
  unsigned char ucTractionFactor = 0;

  struct tdstEngineObject_ * hEngineObj;

  struct HIE_tdstSuperObject_* hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hNewSuperObjPerso);

  hEngineObj = M_GetEngineObject(hNewSuperObjPerso);

  switch(eFuncId)
	{
	  case eFunc_GetTractionFactor :
      ucTractionFactor = fn_ucStandardGameGetTractionFactor(hEngineObj->h_StandardGame);
			break;

    default:
			break;
  }

  M_GetSetParam_ucValue(p_stValue) = ucTractionFactor;
  M_GetSetParam_Type(p_stValue) = E_vt_0To255;

	return(p_stTree);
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

struct tdstNodeInterpret_ *__cdecl fn_p_stGetDTFunction(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{

    M_Full_GetSetParam_Float(p_stValue, MTH_M_xLongToReal(g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime));
    return (p_stTree);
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

struct tdstNodeInterpret_* fn_p_st_SFX_IsWaterCirclesPossible(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_IsLightReflectionPossible(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_SFX_GetWaterCirclesStatus(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComputeRebondVector(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct MTH3D_tdstVector_ stNormalVector;
    struct MTH3D_tdstVector_ stInitVector;
    MTH_tdxReal      xCoefAbsorption;
    MTH_tdxReal      xReactionNorm;
    struct MTH3D_tdstVector_ stReactionVector;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stInitVector = M_GetSetParam_stVectorValue(p_stValue);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    stNormalVector = M_GetSetParam_stVectorValue(p_stValue);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    xCoefAbsorption = M_ReturnParam_xValue(p_stValue);

    xReactionNorm = MTH_M_xMul(-2.0f, MTH3D_M_xDotProductVector(&stInitVector, &stNormalVector));

    MTH3D_M_vMulScalarVector(&stReactionVector, xReactionNorm, &stNormalVector);

    MTH3D_M_vAddVector(&stReactionVector, &stReactionVector, &stInitVector);

    MTH3D_M_vMulScalarVector(&stReactionVector, xCoefAbsorption, &stReactionVector);

    M_GetSetParam_Type(p_stValue) = E_vt_Vector;
    M_GetSetParam_stVectorValue(p_stValue) = stReactionVector;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_GetComputationFrequency(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_ *hPerso;
    unsigned char        ucFrequency;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree - 1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    switch( eFuncId )
    {
    case eFunc_GetBrainFrequency:
        ucFrequency = fn_uc3dDataGetBrainComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetCollisionFrequency:
        ucFrequency = fn_ucCollSetGetCollComputeFrequency( M_GetMSHandle(hPerso,CollSet) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    case eFunc_GetLightFrequency:
        ucFrequency = fn_uc3dDataGetLightComputationFrequency( M_GetMSHandle(hPerso,3dData) );
        M_GetSetParam_ucValue(p_stValue) = ucFrequency;
        M_GetSetParam_Type	 (p_stValue) = E_vt_0To255;
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return(p_stTree);
        break;
    }

    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_st_SFX_GetLightReflectionStatus(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    p_stValue->uDummy.uParam.lValue = 0;
    p_stValue->eType = 6;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stGetMSSoundValues(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_  *hPerso;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    struct tdstMSSound_* hMSSound;
    unsigned long         ulValue = 0;
    long                  xSndValue;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);

    hMSSound = M_GetMSHandle(hPerso, MSSound);

    if (hMSSound)
    {
        switch (eFuncId)
        {
        case eFunc_GetSaturationDistance:
            xSndValue = fn_xMSSoundGetSaturationDistance(hMSSound);
            ulValue = M_RealToIntSnd(xSndValue);
            break;
        case eFunc_GetBackgroundDistance:
            xSndValue = fn_xMSSoundGetBackGroundDistance(hMSSound);
            ulValue = M_RealToIntSnd(xSndValue);
            break;
        default:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            break;
        }
    }

    M_Full_GetSetParam_Integer(p_stValue, ulValue);

    return(p_stTree);
}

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

struct tdstNodeInterpret_* fn_p_stLocalToGlobal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    MAT_fn_vRotateVector(&p_stValue->uDummy.uParam.stVectorValue, hNewSuperObjPerso->hGlobalMatrix, &p_stValue->uDummy.uParam.stVectorValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDummyFunction(int lUnused, struct tdstNodeInterpret_* p_stTree)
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
