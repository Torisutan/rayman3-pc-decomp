#include <windows.h>

#include "AI.h"

#include "MEC.h"
#include "SCT.h"

#include "GAM.h"

struct DNM_stReport *fn_pstGetDNMReport(struct HIE_tdstSuperObject_ *p_SuperObjPerso);

struct tdstNodeInterpret_* fn_p_GetCollidedSPO(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stReport* p_stDynamReport;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* p_CollidedSPO;
    enum tdeFuncId_ eValue;
    p_CollidedSPO = NULL;
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFunc_GetSPO_GetCollidedSPO), p_SuperObjPerso, &hNewSuperObjPerso);
    if (hNewSuperObjPerso->hLinkedObject.p_stCharacter->h_Dynam == NULL) {
        return p_stTree;
    }
    p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
    if (p_stDynamReport != NULL) {
        eValue = M_eFuncIdInterpret(p_stTree - 1);
        switch (eValue) {
        case eFunc_GetSPO_GetCollidedSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 1) == 1) {
                p_CollidedSPO = p_stDynamReport->m_stGround.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedWallSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 4) == 4) {
                p_CollidedSPO = p_stDynamReport->m_stWall.mp_stSupObj;
            }
            break;
        case eFunc_GetSPO_GetCollidedCeilingSPO:
            if ((p_stDynamReport->m_ulCurrSurfaceState & 16) == 16) {
                p_CollidedSPO = p_stDynamReport->m_stCeil.mp_stSupObj;
            }
            break;
        default:
            break;
        }
    }
    M_GetSetParam_lValue(p_stValue) = p_CollidedSPO;
    M_GetSetParam_Type(p_stValue) = E_vt_SuperObject;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl FUN_004d8ca0(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    M_Full_GetSetParam_Integer(p_stValue,(long)g_stEngineStructure.ucNbLanguages);
    return(p_stTree);
}

struct tdstNodeInterpret_* fn_p_stGetCurrentFrame(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hPerso;
    enum tdeFuncId_ eFuncId;
    struct tdst3dData_* h3dData;
    unsigned int ulValue;
    ulValue = 0;
    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hPerso);
    h3dData = hPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h3dData != NULL) {
        switch (eFuncId) {
        case eFunc_GetCurrentFrame:
            ulValue = (unsigned short)MTH_M_xRealToLong(h3dData->xCurrentFrame);
            break;
        default:
            M_AIFatalError(E_uwAIFatalNotValidFunction);
            break;
        }
    }
    M_GetSetParam_lValue(p_stValue) = ulValue; M_GetSetParam_Type(p_stValue) = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stComputeXor(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct tdstGetSetParam_       stParam1, stParam2;
    enum tdeFuncId_       eFuncId = M_eFuncIdInterpret(p_stTree-1);
    unsigned long         ulResult = 0;
    unsigned long         ulModule;
    unsigned long         ulValue1;

    ulModule = (unsigned long)GetModuleHandleA(NULL);

    M_EvalNextParameter(&stParam1);
    ulValue1 = (unsigned long)M_GetSetParam_lValue(&stParam1);
    if (eFuncId == eFunc_GetMemoryValue)
    {
        ulResult = *(unsigned long *)(ulModule + ulValue1);
    }
    else
    {
        M_EvalNextParameter(&stParam2);
        switch (eFuncId)
        {
        case eFunc_Xor:         ulResult = ulValue1 ^ (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_And:       ulResult = ulValue1 & (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_Or:        ulResult = ulValue1 | (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_DivUnsigned: ulResult = ulValue1 / (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_MulUnsigned: ulResult = ulValue1 * (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_AddUnsigned: ulResult = ulValue1 + (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        case eFunc_SubUnsigned: ulResult = ulValue1 - (unsigned long)M_GetSetParam_lValue(&stParam2); break;
        }
    }

    M_GetSetParam_lValue(p_stValue) = (long)ulResult;
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stComputeNot(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstGetSetParam_ stParam1;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam1);
    M_GetSetParam_lValue(p_stValue) = ~M_GetSetParam_lValue(&stParam1);
    M_GetSetParam_Type(p_stValue) = E_vt_PositiveInteger;
    return p_stTree;
}
