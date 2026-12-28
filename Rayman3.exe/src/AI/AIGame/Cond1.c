#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "INO.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"
#include "SPO.h"

ACP_tdxBool __cdecl fn_bTestTypeOfGameMaterial(struct GMT_tdstGameMaterial_* hGameMat, unsigned short xTestMask);

unsigned char IPT_fn_bIsJoystickControlAvailable(void);

__inline int MTH_bIsNull(float xValue)
{
    int bResult = 1;
    if (!(MTH_M_xAbs(xValue) < 0.00001f))
        bResult = 0;
    return bResult;
}

__inline int TestStateCustomBits(struct tdstState_* hState, unsigned int ulMask)
{
    int bResult;
    if (hState) {
        if (!(ulMask & fn_ucGetStateCustomBits(hState)))
            bResult = 0;
        else
            bResult = 1;
    } else {
        bResult = 0;
    }
    return bResult;
}

__inline unsigned char TestCollidedMaterial(struct GMT_tdstGameMaterial_* hMaterial, unsigned short xTestMask)
{
    struct GMT_tdstCollideMaterial_* hCollideMaterial;
    unsigned short xIdentifier;
    if (!GMT_fn_b_ulIsValid(hMaterial))
        return 0;
    hCollideMaterial = GMT_fn_hGetCollideMaterial(hMaterial);
    if (hCollideMaterial == (struct GMT_tdstCollideMaterial_*)-1)
        return 0;
    xIdentifier = GMT_fn_hGetCollideMaterialIdentifier(hCollideMaterial);
    return xTestMask == (xTestMask & xIdentifier);
}

struct tdstNodeInterpret_ *fn_p_stZDMCollideWithObstacle(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    GMT_tdxMask xTestMask;
    unsigned long ulSurfState;
    struct DNM_stReport *p_stDynamReport;

    enum tdeCondId_ eCondId=M_eCondIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    if ((p_stDynamReport=fn_pstGetDNMReport(hNewSuperObjPerso))==NULL)
    {
        *p_lValue = (long)FALSE;
        return p_stTree;
    }

    M_EvalNextParameter(&stParam);
    ulSurfState = DNM_M_ulReportGetSurfaceState(p_stDynamReport);

    xTestMask = (GMT_tdxMask) M_GetSetParam_xMaskValue(&stParam);
    *p_lValue = FALSE;

    switch (eCondId)
    {
    case eCond_IsZDMCollideWithObstacle :
        if (ulSurfState!=C_WOT_ulNoObstacle)
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetObstacle(p_stDynamReport)), xTestMask);
        break;

    case eCond_IsZDMCollideWithWall :
        if (ulSurfState & C_WOT_ulWall)
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetWall(p_stDynamReport)), xTestMask);
        break;

    case eCond_IsZDMCollideWithGround :
        if (ulSurfState & (C_WOT_ulGround ))
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetGround(p_stDynamReport)), xTestMask);
        break;

    case eCond_IsZDMCollideWithCeiling :
        if (ulSurfState & ( C_WOT_ulCeiling))
            *p_lValue = (long)fn_bTestTypeOfGameMaterial(DNM_M_hObstacleGetCollidedMaterial(DNM_M_p_stReportGetCeil(p_stDynamReport)), xTestMask);
        break;
    default:
        break;
    }
    return(p_stTree);
}

struct tdstNodeInterpret_ *fn_p_stMechanicOption(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, int *p_lValue)
{
    enum tdeCondId_      eCondId = M_eCondIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    struct tdstDynam_   *h_Dynam;
    struct DNM_stDynamics    *pstDynamic;
    unsigned long        bOption;

    fn_vGetUltraOperatorPerso(
        fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);
    if ((h_Dynam == NULL) || (fn_p_stDynamGetDynamics(h_Dynam) == NULL))
    {
        *p_lValue = FALSE;
        return p_stTree;
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

    switch (eCondId)
    {
    case eCond_IsMechanicAnimation:               bOption = DNM_M_bDynamicsIsAnimation (pstDynamic); break;
    case eCond_IsMechanicCollide:                 bOption = DNM_M_bDynamicsIsCollide (pstDynamic); break;
    case eCond_IsMechanicGravity:                 bOption = DNM_M_bDynamicsIsGravity (pstDynamic); break;
    case eCond_IsMechanicTilt:                    bOption = DNM_M_bDynamicsIsTilt (pstDynamic); break;
    case eCond_IsMechanicGi:                      bOption = DNM_M_bDynamicsIsGi (pstDynamic); break;
    case eCond_IsMechanicClimb:                   bOption = DNM_M_bDynamicsIsClimb (pstDynamic); break;
    case eCond_IsMechanicOnGround:                bOption = DNM_M_bDynamicsIsOnGround (pstDynamic); break;
    case eCond_IsMechanicSpider:                  bOption = DNM_M_bDynamicsIsSpider (pstDynamic); break;
    case eCond_IsMechanicShoot:                   bOption = DNM_M_bDynamicsIsShoot (pstDynamic); break;
    case eCond_IsMechanicSwim:                    bOption = DNM_M_bDynamicsIsShoot (pstDynamic); break;
    case eCond_IsMechanicNeverFall:               bOption = DNM_M_bDynamicsIsNeverFall (pstDynamic); break;
    case eCond_IsMechanicCollisionControl:        bOption = DNM_M_bDynamicsIsCollisionControl (pstDynamic); break;
    case eCond_IsMechanicKeepSpeedZ:              bOption = DNM_M_bDynamicsIsKeepWallSpeedZ (pstDynamic); break;
    case eCond_IsMechanicSpeedLimit:              bOption = DNM_M_bDynamicsIsSpeedLimit (pstDynamic); break;
    case eCond_IsMechanicInertia:                 bOption = DNM_M_bDynamicsIsInertia (pstDynamic); break;
    case eCond_IsMechanicStream:                  bOption = DNM_M_bDynamicsIsStream (pstDynamic); break;
    case eCond_IsMechanicStickOnPlatform:         bOption = DNM_M_bDynamicsIsStickOnPlatform (pstDynamic); break;
    case eCond_IsMechanicPatformCrash:            bOption = DNM_M_bDynamicsIsPlatformCrash (pstDynamic); break;

    case eCond_CanFall:
        if ( (bOption = DNM_M_bDynamicsIsCanFall (pstDynamic)) != 0 )
        {
            struct tdstGetSetParam_ stParam;
            struct AI_tdstMind_ *p_stMind;
            unsigned char ucVectorId;

            M_vEvalNextVarId(p_stMind, ucVectorId);

			M_GetSetParam_stVertexValue(&stParam) = *DNM_M_pDynamicsGetFallTranslation(pstDynamic);
			M_GetSetParam_Type(&stParam) = E_vt_Vector;
            ucVectorId = fn_ucSetDsgVar(ucVectorId, 0, p_stMind, &stParam);
        }
        else
            p_stTree = fn_p_stSkipThisArgument(p_stTree);
        break;

    case eCond_IsGiBlock:
    case eCond_IsMechanicBlock:
        bOption=DNM_M_bDynamicsIsStop (pstDynamic);
        DNM_M_vDynamicsSetStop (pstDynamic,FALSE);
        break;

    case eCond_IsMechanicScale:                   bOption = DNM_M_bDynamicsIsScale (pstDynamic); break;

    case eCond_IsMechanicExec:
        bOption = DNM_M_bDynamicsIsExec (pstDynamic);
        DNM_M_vDynamicsSetExec (pstDynamic,FALSE);
        break;

    case eCond_IsMechanicCrash:                   bOption = DNM_M_bDynamicsIsCrash (pstDynamic); break;

    default:
        bOption = FALSE;
        break;
    }

    *p_lValue = bOption ? TRUE : FALSE;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCheckAnimEnd(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_CheckAnimEnd:
        *p_lValue = PLA_fn_bTestIfEndOfAnim(hNewSuperObjPerso);
        return p_stTree;
    case eCond_CheckActionEnd:
        *p_lValue = PLA_fn_bTestIfEndOfAction(hNewSuperObjPerso);
        return p_stTree;
    case eCond_IsInAction:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = PLA_fn_bTestCurrentAction(hNewSuperObjPerso, stParam.uDummy.uParam.lValue);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stCheckAnimSmooth(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeCondId_ eCondId;
    eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_CheckAnimSmooth:
        *p_lValue = PLA_fn_bTestIfActorIsInSmoothAnim(hNewSuperObjPerso);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stHierarchySon(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* pstDynamic;
    struct HIE_tdstSuperObject_* hChild;
    struct HIE_tdstSuperObject_* hFather;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    *p_lValue = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hFather = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    h_Dynam = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam) {
        pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
        if (pstDynamic) {
            if (pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags & 4 ? 1 : 0) {
                if (pstDynamic->m_tdstDynamicsComplexBlock.m_hPlatform == hFather) {
                    *p_lValue = 1;
                }
                return p_stTree;
            }
        }
    }
    hChild = hFather->hFirstElementDyn;
    if (hChild) {
        do {
            if (hChild == hNewSuperObjPerso) {
                *p_lValue = 1;
                return p_stTree;
            }
            hChild = hChild->hNextBrotherDyn;
        } while (hChild);
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCheckCapabilities(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, long *p_lValue)
{
	enum tdeCondId_ eCondId = M_eCondIdInterpret(p_stTree-1);
  struct tdstGetSetParam_ stParam;

  unsigned long ubf32CapabilityToTest = 0;
  unsigned long  ubf32BitOfCapability = 0;
  unsigned char ucBitNumber;
  struct tdstEngineObject_ * hEngineObj;

	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId),p_SuperObjPerso,&hNewSuperObjPerso);

  *p_lValue = FALSE;

  switch(eCondId)
  {
    case eCond_HasTheCapability:
    case eCond_HasOneOfTheCapabilities:
    {
		  M_EvalNextParameter(&stParam);
			ubf32CapabilityToTest = M_GetSetParam_CapsValue(&stParam);

		  M_EvalNextParameter(&stParam);
			ubf32BitOfCapability = M_GetSetParam_CapsValue(&stParam);
      break;
    }
    case eCond_HasTheCapabilityNumber:
    {
		  M_EvalNextParameter(&stParam);
			ubf32CapabilityToTest = M_GetSetParam_CapsValue(&stParam);

		  M_EvalNextParameter(&stParam);
      ucBitNumber = (unsigned char) M_GetSetParam_lValue(&stParam);

      if (ucBitNumber >= 32)
      {
        return(p_stTree);
		break;
      }
      ubf32BitOfCapability = 1<<ucBitNumber;
      break;
    }
    case eCond_PersoHasTheCapability:
    case eCond_PersoHasOneOfTheCapabilities:
    {

      hEngineObj = M_GetEngineObject(hNewSuperObjPerso);
      ubf32CapabilityToTest = fn_ulGetCapabilities(hEngineObj);

		  M_EvalNextParameter(&stParam);
			ubf32BitOfCapability = M_GetSetParam_CapsValue(&stParam);
      break;
    }
    case eCond_PersoHasTheCapabilityNumber:
    {

      hEngineObj = M_GetEngineObject(hNewSuperObjPerso);
      ubf32CapabilityToTest = fn_ulGetCapabilities(hEngineObj);

		  M_EvalNextParameter(&stParam);
      ucBitNumber = (unsigned char) M_GetSetParam_lValue(&stParam);

      if (ucBitNumber >= 32)
      {
        return(p_stTree);
		break;
      }
      ubf32BitOfCapability = 1<<ucBitNumber;
      break;
    }
	default:
	  break;
  }

  if ( (eCondId == eCond_HasOneOfTheCapabilities) || (eCondId == eCond_PersoHasOneOfTheCapabilities) )
    *p_lValue = ((ubf32CapabilityToTest & ubf32BitOfCapability) != 0);
  else
    *p_lValue = ((ubf32CapabilityToTest & ubf32BitOfCapability) == ubf32BitOfCapability);

	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stIsPersoActive(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if ((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame)
        *p_lValue = GAM_fn_bIsCharacterActive(fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame));
    else
        *p_lValue = 0;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsCollisionFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstCollSet_* hCollSet;
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eCondId = p_stTree[-1].uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCollSet = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_CollSet;
    switch (eCondId) {
    case eCond_NEstPasEnCollisionAvecMap:
        *p_lValue = fn_bCollSetGetCharacterNoCollisionWithMap(hCollSet);
        break;
    case eCond_NEstPasEnCollisionAvecProjectile:
        *p_lValue = fn_bCollSetGetCharacterNoCollisionWithProjectile(hCollSet);
        break;
    case eCond_NEstPasEnCollisionAvecSecondCharact:
        *p_lValue = fn_bCollSetGetCharacterNoCollisionWithSecondaryCharacter(hCollSet);
        break;
    case eCond_NEstPasEnCollisionAvecMainCharact:
        *p_lValue = fn_bCollSetGetCharacterNoCollisionWithMainCharacter(hCollSet);
        break;
    case eCond_NEstPasEnCollisionAvecAutresSecteurs:
        *p_lValue = fn_bCollSetGetCharacterNoCollisionWithOtherSectors(hCollSet);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIsOf(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
	enum tdeCondId_ eCondId=M_eCondIdInterpret(p_stTree-1);
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	struct tdstGetSetParam_ stParam;

	fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    switch( eCondId )
    {
	case  eCond_IsInFamily:
	{
		*p_lValue=(fn_h3dDataGetFamily(M_GetMSHandle(hNewSuperObjPerso,3dData)) == M_GetSetParam_hFamily(&stParam));
		return (p_stTree);
		break;
	}
	case  eCond_IsInModel:
	{
		struct tdstBrain_* hBrain = M_GetMSHandle(hNewSuperObjPerso,Brain);
		*p_lValue=(
					hBrain
					&&	(AI_M_p_stGetAIModel(M_pstGetMindOfBrain(hBrain)) == M_GetSetParam_p_stModel(&stParam))
			      );

		return (p_stTree);
		break;
	}

	default:
		break;
	}

	M_AIFatalError(E_uwAIFatalNotValidCondition);
	return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stAJoypadIsConnected(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *p_lValue = IPT_fn_bIsJoystickControlAvailable();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAKeyJustPressed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAKeyJustPressed();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stAButtonPadJustPressed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = IPT_fn_bAButtonPadJustPressed();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stDemoCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = g_stEngineStructure.xDemoMode;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stTooFarCondition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstStandardGame_* param0;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeCondId_ eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso == MC_fn_hGetCharacterInMainCharacterNode(MC_fn_hGetFirstMainCharNode()))
        *p_lValue = 0;
    else {
        param0 = hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_StandardGame;
        if (param0) {
            if (param0->ulCustomBits & 0x4c0000)
                *p_lValue = (unsigned char)((param0->ucMiscFlags & 0x80) ? 1 : 0);
            else
                *p_lValue = 0;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCheckSubAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    eCondId = p_stTree[-1].uDummy.uParam.ulValue;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_IsInSubAnim:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestSubAnim(hNewSuperObjPerso, stParam.uDummy.uParam.lValue);
        return p_stTree;
    case eCond_IsSubAnimPlaying:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = !fn_bTestSubAnim(hNewSuperObjPerso, stParam.uDummy.uParam.lValue);
        return p_stTree;
    case eCond_IsSubAnimNearEnd:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestSubAnimNearEnd(hNewSuperObjPerso, stParam.uDummy.uParam.lValue);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stCheckCustomBitSubAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    unsigned int ulSubAnimNumber;
    eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_TestCBSubAnim:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulSubAnimNumber = stParam.uDummy.uParam.ulValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestCustomBitSubAnim(hNewSuperObjPerso, ulSubAnimNumber, stParam.uDummy.uParam.lValue);
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stLoadInProgress(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    *p_lValue = fn_bIsLoadInProgress();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCheckSAV2LastError(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    eCondId = (p_stTree - 1)->uDummy.uId.eCondId;
    switch (eCondId) {
    case eCond_SAV2LastError:
        *p_lValue = SAV2_LastError();
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(43, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_ *fn_p_stCheckMCStatus(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, int *p_lValue)
{
	struct tdstGetSetParam_ stParam;

	switch (M_eCondIdInterpret(p_stTree-1))
	{
	case eCond_CheckMCStatus:
		M_EvalNextParameter(&stParam);
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidCondition);
		return p_stTree;
	}
}
