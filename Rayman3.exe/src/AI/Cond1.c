#include "AI.h"

unsigned char IPT_fn_bIsJoystickControlAvailable(void);

struct tdstNodeInterpret_* fn_p_stAJoypadIsConnected(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    *p_lValue = IPT_fn_bIsJoystickControlAvailable();
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCheckCustomBitSubAnim(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct tdstGetSetParam_ stParam;
    unsigned int ulSubAnimNumber;
    eCondId = M_eCondIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetConditionUltraOperator(eCondId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eCondId) {
    case eCond_TestCBSubAnim:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ulSubAnimNumber = M_GetSetParam_ulValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        *p_lValue = fn_bTestCustomBitSubAnim(hNewSuperObjPerso, ulSubAnimNumber, M_GetSetParam_lValue(&stParam));
        return p_stTree;
    default:
        M_AIFatalError(E_uwAIFatalNotValidCondition);
        return p_stTree;
    }
}

struct tdstNodeInterpret_* fn_p_stCheckSAV2LastError(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, int* p_lValue)
{
    enum tdeCondId_ eCondId;
    eCondId = M_eCondIdInterpret(p_stTree - 1);
    switch (eCondId) {
    case eCond_SAV2LastError:
        *p_lValue = SAV2_LastError();
        return p_stTree;
    default:
        M_AIFatalError(E_uwAIFatalNotValidCondition);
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
