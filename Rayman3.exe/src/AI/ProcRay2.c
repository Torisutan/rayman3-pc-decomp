#include "AI.h"

#include "SCT.h"
#include "GAM.h"
#include "COL.h"
#include "SPO.h"

typedef struct
{
  int			iMagicPoints4Ray;
  int			iMagicPointsMax4Ray;

  MTH_tdxReal	xAirPoints4Ray;
  MTH_tdxReal	xAirPointsMax4Ray;

} tdstExtendDatas4Ray;
extern tdstExtendDatas4Ray stExtendDatas4Ray;
struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucZoneType,unsigned short uwIndex,struct HIE_tdstSuperObject_ * hSuperObj);

struct tdstNodeInterpret_* fn_p_stCode4MagicPointsProcedures(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    unsigned char iMagicPoints;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    iMagicPoints = (unsigned char)M_GetSetParam_ulValue(&stParam);
    switch (eProcedureId) {
    case eProc_FixePointsDeMagie:
    case eProc_InitPointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray = iMagicPoints;
        return p_stTree;
    case eProc_FixePointsDeMagieMax:
    case eProc_InitPointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray = iMagicPoints;
        return p_stTree;
    case eProc_AjoutePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray += iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray > stExtendDatas4Ray.iMagicPointsMax4Ray)
            stExtendDatas4Ray.iMagicPoints4Ray = stExtendDatas4Ray.iMagicPointsMax4Ray;
        return p_stTree;
    case eProc_EnlevePointsDeMagie:
        stExtendDatas4Ray.iMagicPoints4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPoints4Ray < 0)
            stExtendDatas4Ray.iMagicPoints4Ray = 0;
        return p_stTree;
    case eProc_AjoutePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray += iMagicPoints;
        return p_stTree;
    case eProc_EnlevePointsDeMagieMax:
        stExtendDatas4Ray.iMagicPointsMax4Ray -= iMagicPoints;
        if (stExtendDatas4Ray.iMagicPointsMax4Ray < 0)
            stExtendDatas4Ray.iMagicPointsMax4Ray = 0;
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetLocalLightOnOff(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    unsigned char bOnOff;
    struct HIE_tdstSuperObject_* p_SuperObjPersoTreated;
    struct tdstMSLight_* hMSLight;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    if (eProcedureId == eProc_FixeLumierePersoOnOff) {
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_SuperObjPersoTreated = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        bOnOff = (unsigned char)M_GetSetParam_lValue(&stParam);
        hMSLight = p_SuperObjPersoTreated->hLinkedObject.p_stCharacter->h_MSLight;
        if (!hMSLight)
            return p_stTree;
        fn_vMSLightSetOnOff(hMSLight, bOnOff);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetZDxSize(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    int lZoneNumber;
    float xRadius;
    struct COL_tdstCollideObject_* hGeoObj;
    enum tdeProcedureId_ eProcedureId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);
    switch (eProcedureId) {
    case eProc_SetZDMSizeSphere:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    case eProc_SetZDDSizeCone:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hNewSuperObjPerso);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }
    if (hGeoObj) {
        switch (eProcedureId) {
        case eProc_SetZDMSizeSphere:
            if (*hGeoObj->d_xListOfElementsTypes == 7) {
                p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
                xRadius = M_GetSetParam_xValue(&stParam);
                COL_vSetRadiusOfIndexedSphere(hGeoObj, 0, 0, xRadius);
            }
            return p_stTree;
        case eProc_SetZDDSizeCone:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            return p_stTree;
        default:
            break;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SPOParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSpo;
    struct tdstSuperObjectLinks_* hSOL;
    struct MTH3D_tdstVector_* p_stCoordinatesAfter;
    eProcId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSpo = M_GetSetParam_SuperObjectValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &M_GetSetParam_stVectorValue(&stParam);
    hSOL = SOL_SearchSOLFromSPO(hSpo);
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetSOLCoordinates_SOLParam(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcId;
    struct tdstGetSetParam_ stParam;
    struct tdstSuperObjectLinks_* hSOL;
    struct MTH3D_tdstVector_* p_stCoordinatesAfter;
    eProcId = M_eProcedureIdInterpret(p_stTree - 1);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hSOL = stParam.uDummy.uParam.hSOLinks;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stCoordinatesAfter = &M_GetSetParam_stVectorValue(&stParam);
    if (!hSOL)
        return p_stTree;
    fn_v_TranslateSOL_FromWhere(hSOL, p_stCoordinatesAfter, eProcId);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCharacterMaskedForResearch(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hCharacter = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    fn_vSetCharacterMaskedForResearch(hCharacter);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetOutlineMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    unsigned int ulRed;
    unsigned int ulGreen;
    unsigned char bMode;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    switch (eProcedureId) {
    case eProc_SetOutlineMode:
        fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
        break;
    case eProc_SetOutlineModeSPO:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj = M_GetSetParam_SuperObjectValue(&stParam);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        return p_stTree;
    }
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bMode = (unsigned char)M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulRed = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulGreen = M_GetSetParam_ulValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    HIE_fn_SO_vSetOutLineMode(hSuperObj, bMode, M_GetSetParam_ulValue(&stParam) | ((ulRed << 16) | (ulGreen << 8)));
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetDiscreetSpeed(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    struct tdst3dData_* h_3dData;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    h_3dData = hSuperObj->hLinkedObject.p_stCharacter->h_3dData;
    switch (eProcedureId) {
    case eProc_SetDiscreetSpeed:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        h_3dData->bDiscreetSpeed = (unsigned char)M_GetSetParam_ulValue(&stParam);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCode4InternalLights(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hSuperObj;
    eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hSuperObj);
    switch (eProcedureId) {
    case eProc_ActivateInternalLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->lIL_Status = (unsigned char)M_GetSetParam_ulValue(&stParam);
        break;
    case eProc_SetInternalLightParams:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_AmbientColor.xX = M_GetSetParam_stVectorValue(&stParam).xX;
        hSuperObj->stIL_AmbientColor.xY = M_GetSetParam_stVectorValue(&stParam).xY;
        hSuperObj->stIL_AmbientColor.xZ = M_GetSetParam_stVectorValue(&stParam).xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelDirection.xX = M_GetSetParam_stVectorValue(&stParam).xX;
        hSuperObj->stIL_ParallelDirection.xY = M_GetSetParam_stVectorValue(&stParam).xY;
        hSuperObj->stIL_ParallelDirection.xZ = M_GetSetParam_stVectorValue(&stParam).xZ;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        hSuperObj->stIL_ParallelColor.xX = M_GetSetParam_stVectorValue(&stParam).xX;
        hSuperObj->stIL_ParallelColor.xY = M_GetSetParam_stVectorValue(&stParam).xY;
        hSuperObj->stIL_ParallelColor.xZ = M_GetSetParam_stVectorValue(&stParam).xZ;
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidFunction);
        break;
    }
    return p_stTree;
}
