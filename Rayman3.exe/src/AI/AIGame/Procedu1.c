#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "FMN.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "SPO.h"
#include "SVG.h"
#include "TXT.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"
#include "GLI/Specif/InitRast.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
#include "PCS.h"
#include "POS.h"

#define CHEAT_CODE_INVERT_PAD	2
#define CHEAT_CODE_RANDOM_PAD	3
extern long AI_PAD_lCurXValue;
long AI_PAD_lCurXValue, AI_PAD_lCurYValue;
#define PRF_C_lMaxNbCheatCodeVariable 3
extern int a_lCheatCodeVariable[PRF_C_lMaxNbCheatCodeVariable];
extern void (*a_p_fnCheatCodeFonction[PRF_C_lMaxNbCheatCodeVariable])(void);

void fn_vUpdateSuperObjectAfter3DChanges(struct HIE_tdstSuperObject_ *_p_SuperObj, struct MAT_tdstTransformation_ *_hGLobalMovedMatrix, struct MTH3D_tdstVector_ *_p_stNewPosition, ACP_tdxBool _bIsAnActor);

struct COL_tdstCollideObject_ *fn_hGetGeometricZdxOfTypeAtIndex(unsigned char ucType, unsigned short uwIndex, struct HIE_tdstSuperObject_ *hPerso);

struct HIE_tdstSuperObject_ *g_hSPOChangeFlag;

#define AI_M_SetOption(_ulFlags, _ulMask) \
    { \
        unsigned int _ulResult; \
        if (stValue.uDummy.uParam.lValue ? 1 : 0) _ulResult = (_ulFlags |= (_ulMask)); \
        else _ulResult = (_ulFlags &= ~(_ulMask)); \
        _ulFlags = _ulResult; \
    }

unsigned short AI_gs_uwNbrBatchOrder;

struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];

union AI_tduFloatBits_ { float f; unsigned int u; };

void AI_vComputeNewRotationMatrix(struct MAT_tdstTransformation_* hMatrix, struct MTH3D_tdstVector_ stImposedAxis, struct MTH3D_tdstVector_ stProposedAxis, unsigned short uwMode);
void AI_vProcessSetPersoAtModulePosition(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoOrientation(struct AI_tdstBatchOrder_* p_stBatchOrder);
void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder);

__inline float AI_xSquareNorm(float _xX, float _xY, float _xZ)
{
    float _xResult;
    _xResult = _xX * _xX + _xY * _xY + _xZ * _xZ;
    return _xResult;
}

__inline unsigned char AI_M_bDynamicsIsBase(struct DNM_stDynamics* _p_stDynamic)
{
    int _bResult = _p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard != 0;
    if (_bResult) _bResult = DNM_fn_eIdentityCardGetType((void*)_p_stDynamic->m_tdstDynamicsBaseBlock.m_pCurrentIdCard) == 1;
    return (unsigned char)_bResult;
}

__inline float AI_xSign(float _xValue)
{
    union AI_tduFloatBits_ uValue;
    union AI_tduFloatBits_ uSign;
    uValue.f = _xValue;
    if ((uValue.u & 0x7FFFFFFF) == 0)
        return 0.0f;
    uSign.u = uValue.u;
    uSign.u &= 0x80000000;
    uSign.u |= 0x3F800000;
    return uSign.f;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stCustomBitsProc(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    unsigned long ulCurrentBits;
    struct tdstStandardGame_* hStdGame;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    hStdGame = M_GetMSHandle(hNewSuperObjPerso,StandardGame);

    M_EvalNextParameter(&stParam);
    switch ( eProcedureId )
    {
    case eProc_ChangeOneCustomBit:
        {
            short wBit = (short)(M_GetSetParam_lValue(&stParam) - 1);
            unsigned char bSet;
            unsigned long ulMask;

            M_EvalNextParameter(&stParam);
            bSet = (M_GetSetParam_lValue(&stParam) != 0);
            if ( wBit < 32 )
            {
                ulMask = 1 << wBit;
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            }
            else
            {

                ulMask = 1 << (wBit - 32);
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);
                if ( bSet )
                    ulCurrentBits |= ulMask;
                else
                    ulCurrentBits &= ~ulMask;
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
            }
        }
        break;

    case eProc_ChangeManyCustomBits:
    case eProc_ChangeManyCustomBitsExtended:
        {
            unsigned long ulBitMask, ulNewBits;

            ulBitMask = M_GetSetParam_lValue(&stParam);

            M_EvalNextParameter(&stParam);
            ulNewBits = M_GetSetParam_lValue(&stParam);

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                ulCurrentBits = fn_ulStandardGameGetCustomBits(hStdGame);
            else
                ulCurrentBits = fn_ulStandardGameGetAICustomBits(hStdGame);

            ulCurrentBits &= ~ulBitMask;

            ulCurrentBits |= ulNewBits & ulBitMask;

            if ( eProcedureId == eProc_ChangeManyCustomBits )
                fn_vStandardGameSetCustomBits(hStdGame, ulCurrentBits);
            else
                fn_vStandardGameSetAICustomBits(hStdGame, ulCurrentBits);
        }
        break;

    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCustomValuesProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    short xIndex;
    float xValue;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eProcedureId) {
    case eProc_ChangeOneCustomFloat:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xValue = M_GetSetParam_xValue(&stParam);
        fn_vStandardGameSetCustomFloatSO(hNewSuperObjPerso, xIndex, xValue);
        break;
    case eProc_ChangeOneCustomLong:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vStandardGameSetCustomLongSO(hNewSuperObjPerso, xIndex, M_GetSetParam_lValue(&stParam));
        break;
    case eProc_ChangeOneCustomVector: {
            struct MTH3D_tdstVector_ stTmpVec;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xIndex = (short)M_GetSetParam_lValue(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        stTmpVec = M_GetSetParam_stVectorValue(&stParam);
        fn_vStandardGameSetCustomVectorSO(hNewSuperObjPerso, xIndex, &stTmpVec);
        } break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeTextDefaultColor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float xR;
    float xG;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xR = (float)stParam.uDummy.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xG = (float)stParam.uDummy.uParam.lValue / 255.0f;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    TXT_ChangeDefaultColor(xR, xG, (float)stParam.uDummy.uParam.lValue / 255.0f);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stCreateTextWithFormat(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
	char *szStringFormat, *szStringDest, *szTmp;
	char szFormatedText[200];
	char szNumTmp[20];
	unsigned char ucNbParam = 0;
	unsigned char i;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	switch (eProcedureId)
	{
	case eProc_CreateTextWithParamFormat:
		ucNbParam = 1;
		break;
	case eProc_CreateTextWith2ParamsFormat:
		ucNbParam = 2;
		break;
	}
	szFormatedText[0] = 0;
	M_EvalNextParameter(&stParam);
	szStringDest = fn_szGetStringFromTextOrStringParam(&stParam);
	M_EvalNextParameter(&stParam);
	szStringFormat = fn_szGetStringFromTextOrStringParam(&stParam);
	for (i = 0; i < ucNbParam; i++)
	{
		szTmp = strstr(szStringFormat, "%");
		strncat(szFormatedText, szStringFormat, szTmp - szStringFormat);
		szStringFormat = szTmp + 2;
		M_EvalNextParameter(&stParam);
		switch (M_GetSetParam_Type(&stParam))
		{
		case E_vt_Integer:
			sprintf(szNumTmp, "%d", M_GetSetParam_lValue(&stParam));
			strcat(szFormatedText, szNumTmp);
			break;
		case E_vt_Float:
			sprintf(szNumTmp, "%.3f", M_GetSetParam_xValue(&stParam));
			strcat(szFormatedText, szNumTmp);
			break;
		case E_vt_String:
		case E_vt_Text:
			strcat(szFormatedText, fn_szGetStringFromTextOrStringParam(&stParam));
			break;
		}
	}
	strcpy(szStringDest, szFormatedText);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stStringProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	short wAffectedPos, wNewCharacter;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	char *pszString = NULL;
	short wStringLength = 0;

	M_EvalNextParameter(&stParam);
	if (eProcedureId != eProc_ChangeLanguage)
	{
		pszString = fn_szGetStringFromTextOrStringParam(&stParam);
		if (pszString != NULL)
			wStringLength = (short)strlen(pszString);
		M_EvalNextParameter(&stParam);
	}
	wAffectedPos = (short)M_GetSetParam_lValue(&stParam);

	switch (eProcedureId)
	{
	case eProc_ChangeLanguage:
		g_stEngineStructure.ucCurrentLanguage = (unsigned char)wAffectedPos;
		GAM_fn_vWriteStringInUbiIniFile("Rayman3", "Language", g_stEngineStructure.p_stLanguageTable[g_stEngineStructure.ucCurrentLanguage].szLanguageCode);
		break;
	case eProc_StringAddChar:
	case eProc_StringReplaceChar:
		if (wAffectedPos >= 0 && wAffectedPos <= wStringLength)
		{
			M_EvalNextParameter(&stParam);
			wNewCharacter = (short)M_GetSetParam_lValue(&stParam);
			pszString += wAffectedPos;
			if (eProcedureId == eProc_StringAddChar)
				memmove(pszString + 1, pszString, wStringLength - wAffectedPos + 1);
			*pszString = (char)wNewCharacter;
		}
		break;
	case eProc_StringRemoveChar:
		if (wAffectedPos >= 0 && wAffectedPos < wStringLength)
		{
			pszString += wAffectedPos;
			memmove(pszString, pszString + 1, wStringLength - wAffectedPos);
		}
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stIntToText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    char* pszString;
    struct tdstGetSetParam_ stParam;
    long lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lValue = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;

    itoa(lValue, pszString, 10);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stRealToText(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    long lPrecision;
    float xValue;
    struct tdstGetSetParam_ stParam;
    char* pszString;
    char cFormater[32];
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    pszString = fn_szGetStringFromTextOrStringParam(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    xValue = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lPrecision = (stParam.eType == E_vt_Float) ? MTH_M_xRealToLong(stParam.uDummy.uParam.xValue) : stParam.uDummy.uParam.lValue;
    sprintf(cFormater, "%%.%uf", lPrecision);
    sprintf(pszString, cFormater, xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCollideCommunicationProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct tdstEngineObject_* p_stEngineObject;
    struct tdstCollSet_* hCollSet;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned char ucPriority;
    short wIndex;
    wIndex = -1;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stEngineObject = (struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter;
    hCollSet = p_stEngineObject->h_CollSet;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPriority = stParam.uDummy.uParam.ucValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_SetColliderType:
        break;
    case eProc_SetColliderActor:
    case eProc_SetColliderVector:
    case eProc_SetColliderReal:
        wIndex = (short)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        return p_stTree;
    }
    if (hCollSet) {
    if (ucPriority >= fn_ucCollSetGetColliderPriority(hCollSet)) {
    fn_vCollSetSetColliderPriority(hCollSet, ucPriority);
    switch ((int)eProcedureId) {
    case eProc_SetColliderType:
        fn_vCollSetSetColliderType(hCollSet, stParam.uDummy.uParam.ucValue);
        break;
    case eProc_SetColliderActor:
        fn_vCollSetSetColliderActor(hCollSet, wIndex, stParam.uDummy.uParam.lValue ? fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame) : 0);
        break;
    case eProc_SetColliderVector:
        fn_vCollSetSetColliderVector(hCollSet, wIndex, &stParam.uDummy.uParam.stVectorValue);
        break;
    case eProc_SetColliderReal:
        fn_vCollSetSetColliderReal(hCollSet, wIndex, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    }
    }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stCollideReinitCommunicationProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct tdstCollSet_* hCollSet;
    short wIndex;
    struct MTH3D_tdstVector_ stV;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    hCollSet = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_CollSet;
    fn_vCollSetSetColliderType(hCollSet, 0);
    fn_vCollSetSetColliderPriority(hCollSet, 0);
    for (wIndex = 0; wIndex < 2; wIndex++)
        fn_vCollSetSetColliderActor(hCollSet, wIndex, 0);
    for (wIndex = 0; wIndex < 2; wIndex++) {
        stV.xX = 0.0f; stV.xY = 0.0f; stV.xZ = 0.0f;
        fn_vCollSetSetColliderVector(hCollSet, wIndex, &stV);
    }
    for (wIndex = 0; wIndex < 2; wIndex++)
        fn_vCollSetSetColliderReal(hCollSet, wIndex, 0.0f);
    return p_stTree;
}

struct tdstNodeInterpret_ * fn_p_st3DProc_ForReorientation(struct HIE_tdstSuperObject_ * p_SuperObjPerso, struct tdstNodeInterpret_ * p_stTree)
{
	struct tdstGetSetParam_ stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	struct HIE_tdstSuperObject_ * hNewSuperObjPerso = p_SuperObjPerso;
	struct HIE_tdstSuperObject_ * hChannelSuperObject = NULL;
	struct HIE_tdstSuperObject_ * hCharSO;
	unsigned char uwChannel = C_ucUnknownChannel;
	unsigned char uwSecondaryMode;
	struct MTH3D_tdstVector_ stImposedAxis, stProposedAxis, stGlobalTranslation, stInducedTranslation;
	unsigned char bTranslationChanged = 0;
	unsigned char bGlobalVectors = 1;
	struct MTH3D_tdstVector_ stTmp;
	struct HIE_tdstSuperObject_ * hChild;
	struct MAT_tdstTransformation_ * hMatrix;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hCharSO = hNewSuperObjPerso;
	switch (eProcedureId)
	{
	case eProc_SetFullModuleOrientationWithOffset:
	case eProc_SetFullModuleOrientation:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		uwChannel = M_GetSetParam_ucValue(&stParam);
		if (uwChannel == C_ucUnknownChannel)
			return fn_p_stSwapNextParameter(p_stTree);
		hChannelSuperObject = (uwChannel <= M_GetMSHandle(hNewSuperObjPerso, 3dData)->ulNumberOfChannels) ? fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso, 3dData)->hArrayOfChannels, uwChannel) : NULL;
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		bGlobalVectors = M_GetSetParam_ucValue(&stParam);
		bTranslationChanged |= (eProcedureId == eProc_SetFullModuleOrientationWithOffset);
	case eProc_SetFullPersoOrientation:
	case eProc_SetFullPersoOrientationWithOffset:
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stImposedAxis = M_GetSetParam_stVectorValue(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		stProposedAxis = M_GetSetParam_stVectorValue(&stParam);
		p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
		uwSecondaryMode = M_GetSetParam_ucValue(&stParam);
		bTranslationChanged |= (eProcedureId == eProc_SetFullPersoOrientationWithOffset);
		if (bTranslationChanged)
		{
			p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
			stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
		}
		break;
	default:
		return p_stTree;
	}
	HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);
	if (uwChannel != C_ucUnknownChannel)
	{
		if (!bGlobalVectors)
		{
			hMatrix = hNewSuperObjPerso->hGlobalMatrix;
			MAT_fn_vApplyOnVector(&stImposedAxis, hMatrix, &stImposedAxis);
			MAT_fn_vApplyOnVector(&stProposedAxis, hMatrix, &stProposedAxis);
		}
		if (hChannelSuperObject)
			hNewSuperObjPerso = hChannelSuperObject;
	}
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	if (bTranslationChanged)
		MAT_fn_vApplyOnVector(&stInducedTranslation, hMatrix, &stGlobalTranslation);
	AI_vComputeNewRotationMatrix(hMatrix, stImposedAxis, stProposedAxis, uwSecondaryMode);
	if (bTranslationChanged)
	{
		MAT_fn_vApplyOnVector(&stTmp, hMatrix, &stGlobalTranslation);
		MTH3D_M_vSubVector(&stInducedTranslation, &stInducedTranslation, &stTmp);
		POS_fn_vGetTranslationVector(hMatrix, &stGlobalTranslation);
		MTH3D_M_vAddVector(&stGlobalTranslation, &stGlobalTranslation, &stInducedTranslation);
		POS_fn_vSetTranslationVector(hMatrix, &stGlobalTranslation);
	}
	fn_vUpdateSuperObjectAfter3DChanges(hNewSuperObjPerso, hMatrix, bTranslationChanged ? &stGlobalTranslation : NULL, (ACP_tdxBool)(uwChannel == C_ucUnknownChannel));
	for (hChild = hNewSuperObjPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
		HIE_fn_vInvalidateHierarchy(hChild);
	if (uwChannel != C_ucUnknownChannel)
		M_GetMSHandle(hCharSO, 3dData)->bAnimMatrixChanged = TRUE;
	return p_stTree;
}

void AI_vComputeNewRotationMatrix(struct MAT_tdstTransformation_* hMatrix, struct MTH3D_tdstVector_ stImposedAxis, struct MTH3D_tdstVector_ stProposedAxis, unsigned short uwMode)
{
    struct MTH3D_tdstVector_ stI;
    struct MTH3D_tdstVector_ stJ;
    struct MTH3D_tdstVector_ stK;
    struct MTH3D_tdstVector_ stTmp;

    MAT_fn_vGetRotationVectors(hMatrix, &stI, &stJ, &stK);
    if (MTH3D_M_bIsNullVector(&stImposedAxis)) {
        switch (uwMode) {
        case 0:
        case 1:
            MTH3D_M_vCopyVector(&stImposedAxis, &stJ);
            break;
        case 2:
        case 3:
            MTH3D_M_vCopyVector(&stImposedAxis, &stK);
            break;
        case 4:
        case 5:
            MTH3D_M_vCopyVector(&stImposedAxis, &stI);
            break;
        }
    } else {
        MTH3D_M_vNormalizeVector(&stImposedAxis, &stImposedAxis);
        if (uwMode == 0 || uwMode == 1) {
            MTH3D_M_vNegVector(&stImposedAxis, &stImposedAxis);
        }
    }
    if (MTH3D_M_bIsNullVector(&stProposedAxis)) {
        switch (uwMode) {
        case 0:
        case 4:
            MTH3D_M_vCopyVector(&stProposedAxis, &stK);
            break;
        case 1:
        case 3:
            MTH3D_M_vCopyVector(&stProposedAxis, &stI);
            break;
        case 2:
        case 5:
            MTH3D_M_vCopyVector(&stProposedAxis, &stJ);
            break;
        }
    } else {
        MTH3D_M_vNormalizeVector(&stProposedAxis, &stProposedAxis);
        if (uwMode == 2 || uwMode == 5) {
            MTH3D_M_vNegVector(&stProposedAxis, &stProposedAxis);
        }
    }

    switch (uwMode) {
    case 5:
    default:
        MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stK, &stTmp);
        MTH3D_M_vCrossProductVector(&stJ, &stK, &stImposedAxis);
        break;
    case 4:
        MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stJ, &stTmp);
        MTH3D_M_vCrossProductVector(&stK, &stImposedAxis, &stJ);
        break;
    case 3:
        MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stJ, &stTmp);
        MTH3D_M_vCrossProductVector(&stI, &stJ, &stImposedAxis);
        break;
    case 2:
        MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stI, &stTmp);
        MTH3D_M_vCrossProductVector(&stJ, &stImposedAxis, &stI);
        break;
    case 1:
        MTH3D_M_vCrossProductVector(&stTmp, &stProposedAxis, &stImposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stK, &stTmp);
        MTH3D_M_vCrossProductVector(&stI, &stImposedAxis, &stK);
        break;
    case 0:
        MTH3D_M_vCrossProductVector(&stTmp, &stImposedAxis, &stProposedAxis);
        if (!MTH3D_M_bIsNullVector(&stTmp))
            MTH3D_M_vNormalizeVector(&stI, &stTmp);
        MTH3D_M_vCrossProductVector(&stK, &stI, &stImposedAxis);
        break;
    }

    if (uwMode < 2) {
        MAT_fn_vSetRotationVectors(hMatrix, &stI, &stImposedAxis, &stK);
    } else if (uwMode < 4) {
        MAT_fn_vSetRotationVectors(hMatrix, &stI, &stJ, &stImposedAxis);
    } else {
        MAT_fn_vSetRotationVectors(hMatrix, &stImposedAxis, &stJ, &stK);
    }
}

struct tdstNodeInterpret_* fn_p_stChangePersoHorizSighting(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_      eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_        stParam;
    struct MTH3D_tdstVector_          stSightVector;
    struct MTH3D_tdstVector_          stXvect, stZvect;
    struct MAT_tdstTransformation_ *hGlobalMatrix;
    struct MAT_tdstTransformation_ *hLocalMatrix;
    struct tdstDynam_        *hDynam;
    unsigned long             ulCustomBits;
    struct HIE_tdstSuperObject_      *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

    M_EvalNextParameter(&stParam);
    stSightVector = M_GetSetParam_stVectorValue(&stParam);

    hGlobalMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso);
    hLocalMatrix  = HIE_fn_hGetSuperObjectMatrix(hNewSuperObjPerso);
    hDynam        = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    stSightVector.xZ = 0.0f;

    if (MTH3D_M_bIsNullVector(&stSightVector))
    {
        MAT_fn_vGetRotationVectorBaseJ(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stSightVector);
        MTH3D_M_vNegVector(&stSightVector, &stSightVector);
        stSightVector.xZ = 0.0f;
        if (MTH3D_M_bIsNullVector(&stSightVector))
            MAT_fn_vGetRotationVectorBaseK(HIE_fn_hGetSuperObjectGlobalMatrix(hNewSuperObjPerso), &stSightVector);
    }

    {
        MTH3D_M_vMulScalarVector(&stSightVector, MTH_M_xInv(MTH_M_xSqrt(MTH3D_M_xSqrVector(&stSightVector))), &stSightVector);
    }

    stXvect.xZ = 0.0f;
    MTH3D_M_vSetBaseKVector(&stZvect);

    stXvect.xY = stSightVector.xX;
    stSightVector.xX = MTH_M_xNeg(stSightVector.xX);
    stSightVector.xY = MTH_M_xNeg(stSightVector.xY);
    stXvect.xX = stSightVector.xY;

    MAT_fn_vSetRotationVectors(hGlobalMatrix, &stXvect, &stSightVector, &stZvect);

    HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);

    if (HIE_M_xGetSuperObjectMember(HIE_M_hGetSuperObjectFather(hNewSuperObjPerso), ulTypeOfLinkedObject) & HIE_C_ulActor)
        HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
    else
        MAT_fn_vSetRotationVectors(hLocalMatrix, &stXvect, &stSightVector, &stZvect);

    ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso);
    if ((ulCustomBits & GAM_C_CustBitNeedModuleMatrices)
        && (!hDynam || (ulCustomBits & GAM_C_CustBitNoMechanic)))
    HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);

    if (hDynam && fn_p_stDynamGetDynamics(hDynam))
    {
        MEC_vImposeRotationVector(fn_p_stDynamGetDynamics(hDynam), &stXvect, &stSightVector, &stZvect);
        if (ulCustomBits & GAM_C_CustBitNoMechanic)
            fn_v_SetRotationMechanicsImmediateTeleportation(fn_p_stDynamGetDynamics(hDynam), hNewSuperObjPerso, &stXvect, &stSightVector, &stZvect);
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSetPersoAtModulePosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.hRefPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    if (p_stBatchOrder->u.SetPersoAtModPos.hRefPerso == hNewSuperObjPerso)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel = M_GetSetParam_cValue(&stParam);
    if (p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel == 0xff)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.stShift = M_GetSetParam_stVectorValue(&stParam);
    p_stBatchOrder->ucBatchOrderType = 0;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSetPersoOrientation(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoOrientation.hPerso = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.bGlobalVectors = M_GetSetParam_cValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.stImposedAxis = M_GetSetParam_stVectorValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.stProposedAxis = M_GetSetParam_stVectorValue(&stParam);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoOrientation.uwMode = M_GetSetParam_uwValue(&stParam);
    p_stBatchOrder->ucBatchOrderType = 1;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stBatchSynchroPersoWithPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
    struct HIE_tdstSuperObject_* hNewSuperObjPerso = p_SuperObjPerso;
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    if (AI_gs_uwNbrBatchOrder >= 20)
        return fn_p_stSwapNextParameter(p_stTree);
    p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[AI_gs_uwNbrBatchOrder];
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove = hNewSuperObjPerso;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    p_stBatchOrder->u.SetPersoAtModPos.hRefPerso = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);
    p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel = 0xff;
    p_stBatchOrder->ucBatchOrderType = 2;
    AI_gs_uwNbrBatchOrder++;
    return p_stTree;
}

void AI_vBatchProccessOrder(void)
{
    struct AI_tdstBatchOrder_* p_stBatchOrder;
    unsigned short uwCpt;
    for (uwCpt = 0; uwCpt < AI_gs_uwNbrBatchOrder; uwCpt++) {
        p_stBatchOrder = &AI_gs_a_stBatchSetPersoTab[uwCpt];
        switch (p_stBatchOrder->ucBatchOrderType) {
        case 0:
            AI_vProcessSetPersoAtModulePosition(p_stBatchOrder);
            break;
        case 1:
            AI_vProcessSetPersoOrientation(p_stBatchOrder);
            break;
        case 2:
            AI_vProcessSetPersoWithPerso(p_stBatchOrder);
            break;
        }
    }
    AI_gs_uwNbrBatchOrder = 0;
}

void AI_vProcessSetPersoAtModulePosition(struct AI_tdstBatchOrder_* p_stBatchOrder)
{
    struct HIE_tdstSuperObject_* hPersoToMove;
    struct HIE_tdstSuperObject_* hChannelSO;
    struct HIE_tdstSuperObject_* hChild;
    struct tdstDynam_* hDynam;
    struct MAT_tdstTransformation_* hRefMatrix;
    struct MAT_tdstTransformation_* hMatrix;
    struct MTH3D_tdstVector_ stTempVector1;
    struct MTH3D_tdstVector_ stTempVector2;

    hChannelSO = fn_hGetSuperObjectInChannel(fn_h3dDataGetChannelSOList(M_GetMSHandle(p_stBatchOrder->u.SetPersoAtModPos.hRefPerso, 3dData)), p_stBatchOrder->u.SetPersoAtModPos.ucRefChannel);
    if (hChannelSO)
    {
        hPersoToMove = p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove;
        HIE_fn_vUpdateGlobalMatrix(hChannelSO);
        HIE_fn_vUpdateGlobalMatrix(hPersoToMove->hFatherDyn);
        hRefMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hChannelSO);
        hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hPersoToMove);
        hDynam = M_GetMSHandle(hPersoToMove, Dynam);
        MAT_fn_vApplyOnVector(&stTempVector1, hRefMatrix, &p_stBatchOrder->u.SetPersoAtModPos.stShift);
        POS_fn_vGetTranslationVector(hRefMatrix, &stTempVector2);
        MTH3D_M_vAddVector(&stTempVector1, &stTempVector1, &stTempVector2);
        if (hDynam && fn_p_stDynamGetDynamics(hDynam))
        {
            MEC_vInitTranslation(fn_p_stDynamGetDynamics(hDynam), hPersoToMove, &stTempVector1);
            *hMatrix = *hRefMatrix;
            POS_fn_vSetTranslationVectorInlined(hMatrix, &stTempVector1);
            MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
            HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
        }
        else
        {
            *hMatrix = *hRefMatrix;
            POS_fn_vSetTranslationVectorInlined(hMatrix, &stTempVector1);
            HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
        }
        for (hChild = hPersoToMove->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
            HIE_fn_vInvalidateHierarchy(hChild);
        HIE_fn_vRefreshHierarchy(hPersoToMove);
    }
}

void AI_vProcessSetPersoOrientation(struct AI_tdstBatchOrder_* p_stBatchOrder)
{
    struct HIE_tdstSuperObject_* hPerso;
    struct HIE_tdstSuperObject_* hChild;
    struct MTH3D_tdstVector_ stImposedAxis;
    struct MTH3D_tdstVector_ stProposedAxis;
    struct tdstDynam_* hDynam;
    struct MAT_tdstTransformation_* hMatrix;

    hPerso = p_stBatchOrder->u.SetPersoOrientation.hPerso;
    HIE_fn_vUpdateGlobalMatrix(hPerso);
    hDynam = M_GetMSHandle(hPerso, Dynam);
    hMatrix = HIE_fn_hGetSuperObjectGlobalMatrix(hPerso);
    if (!p_stBatchOrder->u.SetPersoOrientation.bGlobalVectors)
    {
        MAT_fn_vApplyOnVector(&stImposedAxis, hMatrix, &p_stBatchOrder->u.SetPersoOrientation.stImposedAxis);
        MAT_fn_vApplyOnVector(&stProposedAxis, hMatrix, &p_stBatchOrder->u.SetPersoOrientation.stProposedAxis);
    }
    else
    {
        stImposedAxis = p_stBatchOrder->u.SetPersoOrientation.stImposedAxis;
        stProposedAxis = p_stBatchOrder->u.SetPersoOrientation.stProposedAxis;
    }
    AI_vComputeNewRotationMatrix(hMatrix, stImposedAxis, stProposedAxis, p_stBatchOrder->u.SetPersoOrientation.uwMode);
    HIE_fn_vComputeNewRelativeMatrix(hPerso);
    for (hChild = hPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
        HIE_fn_vInvalidateHierarchy(hChild);
    HIE_fn_vRefreshHierarchy(hPerso);
    if (hDynam && fn_p_stDynamGetDynamics(hDynam))
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
}

void AI_vProcessSetPersoWithPerso(struct AI_tdstBatchOrder_* p_stBatchOrder)
{
    struct HIE_tdstSuperObject_* hRefSPO;
    struct HIE_tdstSuperObject_* hPersoToMove;
    struct HIE_tdstSuperObject_* hChild;
    struct tdstDynam_* h_Dynam;
    struct MAT_tdstTransformation_* hGlobalMatrix;
    hRefSPO = p_stBatchOrder->u.SetPersoAtModPos.hRefPerso;
    if (hRefSPO == NULL)
        return;
    hPersoToMove = p_stBatchOrder->u.SetPersoAtModPos.hPersoToMove;
    HIE_fn_vUpdateGlobalMatrix(hRefSPO);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vUpdateGlobalMatrix(hPersoToMove->hFatherDyn);
    h_Dynam = ((struct tdstEngineObject_*)hPersoToMove->hLinkedObject.p_stCharacter)->h_Dynam;
    hGlobalMatrix = hPersoToMove->hGlobalMatrix;
    *hGlobalMatrix = *hRefSPO->hGlobalMatrix;
    if (h_Dynam != NULL && fn_p_stDynamGetDynamics(h_Dynam) != NULL)
        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(h_Dynam), hGlobalMatrix);
    if (hPersoToMove->hFatherDyn != NULL)
        HIE_fn_vComputeNewRelativeMatrix(hPersoToMove);
    for (hChild = hPersoToMove->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        HIE_fn_vInvalidateHierarchy(hChild);
    }
    HIE_fn_vRefreshHierarchy(hPersoToMove);
}

struct tdstNodeInterpret_ *fn_p_st3DProc(
    struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso = p_SuperObjPerso, *hChannelSuperObject = NULL, *hCharSO = p_SuperObjPerso;
	struct MAT_tdstTransformation_ stPersoToWorldMatrix, *hGLobalMovedMatrix;
	struct MTH3D_tdstVector_ stPositionToReach = { 0.0f, 0.0f, 0.0f }, stTempVector, stGlobalTranslation;
	ACP_tdxBool bGlobalAxis, bTranslationChanged = 0, bScaleChanged = 0;
	unsigned char ucChannel = C_ucUnknownChannel;
	MTH_tdxReal xAngle = MTH_C_ZERO;
	struct tdstDynam_ *hDynam;
	struct HIE_tdstSuperObject_ *hChild;
	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);
	hCharSO = hNewSuperObjPerso;
	hDynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	M_EvalNextParameter(&stParam);
	switch ( eProcedureId )
	{
	case eProc_RotateModuleAroundVectorWithOffset:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break;
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundVectorWithOffset:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = MTH_M_xNeg(MTH_M_xDegToRad(xAngle));
		M_EvalNextParameter(&stParam);
		stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
		bGlobalAxis = 1;
		bTranslationChanged = 1;
		break;
	case eProc_RotateModuleAroundVector:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break;
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundVector:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = -MTH_M_xDegToRad(xAngle);
		bGlobalAxis = 1;
		break;
	case eProc_SetPersoAtModulePosition:
		{
			p_SuperObjPerso	= M_GetSetParam_p_stSupObjValue(&stParam);
			if ( p_SuperObjPerso == hNewSuperObjPerso )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break;
			}
			M_EvalNextParameter(&stParam);
			ucChannel = M_GetSetParam_lModuleValue(&stParam);
			if ( ucChannel == C_ucUnknownChannel )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break;
			}
			hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(p_SuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
			if ( !hChannelSuperObject )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break;
			}
			ucChannel = C_ucUnknownChannel;
			bTranslationChanged = 1;
			bGlobalAxis = 1;
		}
		break;
	case eProc_ZoomModule:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break;
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_ZoomPerso:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bGlobalAxis = 1;
		break;
	case eProc_RotateModuleAroundXwithOffset:
	case eProc_RotateModuleAroundYwithOffset:
	case eProc_RotateModuleAroundZwithOffset:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break;
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundXwithOffset:
	case eProc_RotatePersoAroundYwithOffset:
	case eProc_RotatePersoAroundZwithOffset:
		xAngle = M_ReturnParam_xValue(&stParam);
		xAngle = MTH_M_xDegToRad(xAngle);
		M_EvalNextParameter(&stParam);
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bTranslationChanged = 1;
		bGlobalAxis = 1;
		break;
	case eProc_RotateModuleAroundX:
	case eProc_RotateModuleAroundY:
	case eProc_RotateModuleAroundZ:
		ucChannel = M_GetSetParam_lModuleValue(&stParam);
		if ( ucChannel == C_ucUnknownChannel )
		{
			return fn_p_stSwapNextParameter(p_stTree);
			break;
		}
		hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
		M_EvalNextParameter(&stParam);
	case eProc_RotatePersoAroundX:
	case eProc_RotatePersoAroundY:
	case eProc_RotatePersoAroundZ:
		xAngle = M_ReturnParam_xValue(&stParam);
		if ((eProcedureId == eProc_RotateModuleAroundX) || (eProcedureId == eProc_RotateModuleAroundY) || (eProcedureId == eProc_RotateModuleAroundZ))
		{
			if (MTH_M_bIsNullWithEpsilon(xAngle, 1.0f))
				return p_stTree;
		}
		xAngle = MTH_M_xDegToRad(xAngle);
		bGlobalAxis = 1;
		break;
	case eProc_SetPersoAbsolutePosition:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		bTranslationChanged = 1;
		bGlobalAxis = 1;
		break;
	case eProc_ChangePersoSightingWithOffset:
	case eProc_ChangePersoAnySighting:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		if ( eProcedureId == eProc_ChangePersoSightingWithOffset )
		{
			M_EvalNextParameter(&stParam);
			stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
			bTranslationChanged = 1;
		}
		bGlobalAxis = 1;
		break;
	case eProc_RelativeMovePerso:
		stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
		M_EvalNextParameter(&stParam);
		bGlobalAxis = M_GetSetParam_lValue(&stParam);
		bTranslationChanged = 1;
		break;
	case eProc_ChangeModuleSightingWithOffset:
	case eProc_ChangeModuleSighting:
	case eProc_RelativeMoveModule:
	case eProc_SetModuleAbsolutePosition:
		{
			stPositionToReach = M_GetSetParam_stVectorValue(&stParam);
			M_EvalNextParameter(&stParam);
			ucChannel = M_GetSetParam_lModuleValue(&stParam);
			if ( ucChannel == C_ucUnknownChannel )
			{
				return fn_p_stSwapNextParameter(p_stTree);
				break;
			}
			hChannelSuperObject = fn_hGetSuperObjectInChannel(M_GetMSHandle(hNewSuperObjPerso,3dData)->hArrayOfChannels, ucChannel);
			M_EvalNextParameter(&stParam);
			bGlobalAxis = M_GetSetParam_lValue(&stParam);
			if ( eProcedureId == eProc_ChangeModuleSightingWithOffset )
			{
				M_EvalNextParameter(&stParam);
				stGlobalTranslation = M_GetSetParam_stVectorValue(&stParam);
				bTranslationChanged = 1;
			}
		}
		break;
	default:
		return p_stTree;
		break;
	}
	if ( ucChannel != C_ucUnknownChannel )
	{
		if ( !hChannelSuperObject )
			return p_stTree;
		hNewSuperObjPerso = hChannelSuperObject;
	}
	HIE_fn_vUpdateGlobalMatrix(hNewSuperObjPerso);
	hGLobalMovedMatrix = hNewSuperObjPerso->hGlobalMatrix;
	if ( !bGlobalAxis )
	{
		stPersoToWorldMatrix = *hGLobalMovedMatrix;
	}
	switch ( eProcedureId )
	{
		case eProc_RotateModuleAroundVectorWithOffset:
		case eProc_RotatePersoAroundVectorWithOffset:
			MAT_fn_vApplyOnVector(&stTempVector, hGLobalMovedMatrix, &stGlobalTranslation);
		case eProc_RotateModuleAroundVector:
		case eProc_RotatePersoAroundVector:
				MTH3D_M_vNormalizeVector(&stPositionToReach, &stPositionToReach);
			MAT_fn_vRotateAroundAxisNoTranslation(hGLobalMovedMatrix, &stPositionToReach, xAngle);
			if ( bTranslationChanged )
			{
				MAT_fn_vApplyOnVector(&stPositionToReach, hGLobalMovedMatrix, &stGlobalTranslation);
				MTH3D_M_vSubVector(&stPositionToReach, &stTempVector, &stPositionToReach);
				goto label_RelativeMovePerso;
			}
			break;
		case eProc_SetPersoAtModulePosition:
			*hGLobalMovedMatrix = *hChannelSuperObject->hGlobalMatrix;
			break;
		case eProc_ZoomPerso:
			bScaleChanged = 1;
		case eProc_ZoomModule:
			if ( HIE_fn_SO_bHasNoTransformationMatrix(hNewSuperObjPerso) )
			{
				return p_stTree;
				break;
			}
			if ( HIE_fn_SO_bHasZoomInsteadOfScale(hNewSuperObjPerso) )
			{
				MTH3D_M_vSetYofVector(&stPositionToReach, MTH3D_M_xGetXofVector(&stPositionToReach));
				MTH3D_M_vSetZofVector(&stPositionToReach, MTH3D_M_xGetXofVector(&stPositionToReach));
			}
			if ( (ucChannel != C_ucUnknownChannel) || !hDynam )
			{
				struct MTH3D_tdstVector_ stScale;
				stScale = stPositionToReach;
				MAT_fn_vSetScale(hGLobalMovedMatrix, &stScale);
			}
			break;
		case eProc_RotateModuleAroundXwithOffset:
		case eProc_RotateModuleAroundYwithOffset:
		case eProc_RotateModuleAroundZwithOffset:
		case eProc_RotatePersoAroundXwithOffset:
		case eProc_RotatePersoAroundYwithOffset:
		case eProc_RotatePersoAroundZwithOffset:
			MAT_fn_vApplyOnVector(&stTempVector, hGLobalMovedMatrix, &stPositionToReach);
		case eProc_RotateModuleAroundX:
		case eProc_RotateModuleAroundY:
		case eProc_RotateModuleAroundZ:
		case eProc_RotatePersoAroundX:
		case eProc_RotatePersoAroundY:
		case eProc_RotatePersoAroundZ:
			{
				struct MTH3D_tdstVector_ stV1, stV2, stV3;
				MTH_tdxReal xDummy = MTH_M_xCos(xAngle);
				xAngle = MTH_M_xSin(xAngle);
				switch ( eProcedureId )
				{
				case eProc_RotateModuleAroundXwithOffset:
				case eProc_RotatePersoAroundXwithOffset:
				case eProc_RotateModuleAroundX:
				case eProc_RotatePersoAroundX:
					MTH3D_M_vSetVectorElements(&stV1, MTH_C_ONE, MTH_C_ZERO, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, xDummy, xAngle);
					MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, -xAngle, xDummy);
					break;
				case eProc_RotateModuleAroundY:
				case eProc_RotatePersoAroundY:
				case eProc_RotateModuleAroundYwithOffset:
				case eProc_RotatePersoAroundYwithOffset:
					MTH3D_M_vSetVectorElements(&stV1, xDummy, MTH_C_ZERO, xAngle);
					MTH3D_M_vSetVectorElements(&stV2, MTH_C_ZERO, MTH_C_ONE, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV3, -xAngle, MTH_C_ZERO, xDummy);
					break;
				case eProc_RotateModuleAroundZ:
				case eProc_RotatePersoAroundZ:
				case eProc_RotateModuleAroundZwithOffset:
				case eProc_RotatePersoAroundZwithOffset:
					MTH3D_M_vSetVectorElements(&stV1, xDummy, xAngle, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV2, -xAngle, xDummy, MTH_C_ZERO);
					MTH3D_M_vSetVectorElements(&stV3, MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE);
					break;
				default:
					break;
				}
				MAT_fn_vRotateVector(&stV1, hGLobalMovedMatrix, &stV1);
				MAT_fn_vRotateVector(&stV2, hGLobalMovedMatrix, &stV2);
				MAT_fn_vRotateVector(&stV3, hGLobalMovedMatrix, &stV3);
				MAT_fn_vSetRotationVectors(hGLobalMovedMatrix, &stV1, &stV2, &stV3);
				if ( bTranslationChanged )
				{
					MAT_fn_vApplyOnVector(&stPositionToReach, hGLobalMovedMatrix, &stPositionToReach);
					MTH3D_M_vSubVector(&stPositionToReach, &stTempVector, &stPositionToReach);
					goto label_RelativeMovePerso;
				}
			}
			break;
		case eProc_ChangePersoSightingWithOffset:
		case eProc_ChangeModuleSightingWithOffset:
			MAT_fn_vApplyOnVector(&M_GetSetParam_stVertexValue(&stParam), hGLobalMovedMatrix, &stGlobalTranslation);
		case eProc_ChangePersoAnySighting:
		case eProc_ChangeModuleSighting:
			{
				struct MTH3D_tdstVector_ stI, stJ, stK;
				unsigned char b_ucKisUp;
				MAT_fn_vGetRotationVectors(hGLobalMovedMatrix, &stI, &stTempVector, &stK);
				if ( MTH3D_M_bIsNullVector(&stPositionToReach) )
					stJ = stTempVector;
				else
				{
					MTH3D_M_vNegVector(&stPositionToReach, &stPositionToReach);
					if ( !bGlobalAxis )
						MAT_fn_vApplyOnVector(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
					MTH3D_M_vNormalizeVector(&stJ, &stPositionToReach);
				}
				if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&stJ), MTH_M_xConstFloatToReal(0.001f)) &&
					MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&stJ), MTH_M_xConstFloatToReal(0.001f)))
				{
					if (MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetXofVector(&stTempVector), MTH_M_xConstFloatToReal(0.001f)) &&
						MTH_M_bIsNullWithEpsilon(MTH3D_M_xGetYofVector(&stTempVector), MTH_M_xConstFloatToReal(0.001f)))
						stTempVector = stK;
				}
				else
				{
					MTH3D_M_vSetVectorElements(&stTempVector, MTH_M_xNeg(MTH3D_M_xGetXofVector(&stJ)), MTH_M_xNeg(MTH3D_M_xGetYofVector(&stJ)), MTH_M_xAdd(MTH3D_M_xGetZofVector(&stJ), 2.0f));
				}
				b_ucKisUp = MTH_M_bGreaterEqual(MTH_M_xSign(MTH3D_M_xGetZofVector(&stK)), MTH_C_ZERO);
				MTH3D_M_vCrossProductVectorWithoutBuffer(&stI, &stTempVector, &stJ);
				MTH3D_M_vSetZofVector(&stI, MTH_C_ZERO)
				MTH3D_M_vCrossProductVectorWithoutBuffer(&stK, &stI, &stJ);
				if ( MTH_M_bGreaterEqual(MTH_M_xSign(MTH3D_M_xGetZofVector(&stK)), MTH_C_ZERO) != b_ucKisUp )
					MTH3D_M_vNegVector(&stK, &stK);
				MTH3D_M_vCrossProductVectorWithoutBuffer(&stI, &stJ, &stK);
				MTH3D_M_vNormalizeVector(&stI, &stI);
				MTH3D_M_vNormalizeVector(&stK, &stK);
				MAT_fn_vSetRotationVectors(hGLobalMovedMatrix, &stI, &stJ, &stK);
				if ( bTranslationChanged )
				{
					MAT_fn_vApplyOnVector(&stGlobalTranslation, hGLobalMovedMatrix, &stGlobalTranslation);
					MTH3D_M_vSubVector(&stPositionToReach, &M_GetSetParam_stVertexValue(&stParam), &stGlobalTranslation);
					goto label_RelativeMovePerso;
				}
			}
			break;
		case eProc_RelativeMoveModule:
		case eProc_RelativeMovePerso:
label_RelativeMovePerso:
			if ( !bGlobalAxis )
				MAT_fn_vApplyOnVector(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
			POS_fn_vGetTranslationVector(hGLobalMovedMatrix, &stTempVector);
			MTH3D_M_vAddVector(&stPositionToReach, &stPositionToReach, &stTempVector);
			goto label_SetPersoAbsolutePosition;
		case eProc_SetModuleAbsolutePosition:
			if (!bGlobalAxis)
				MAT_fn_vApplyOnVertex(&stPositionToReach, &stPersoToWorldMatrix, &stPositionToReach);
		case eProc_SetPersoAbsolutePosition:
label_SetPersoAbsolutePosition:
			POS_fn_vGetTranslationVector(hGLobalMovedMatrix, &stGlobalTranslation);
			POS_fn_vSetTranslationVector(hGLobalMovedMatrix, &stPositionToReach);
			if
				(
				( (eProcedureId == eProc_SetPersoAbsolutePosition) || (eProcedureId == eProc_RelativeMovePerso) )
				&& hDynam && fn_p_stDynamGetDynamics(hDynam)
				)
				MEC_vImposeTranslation(fn_p_stDynamGetDynamics(hDynam),&stPositionToReach);
			break;
	default:
		goto label_End;
	}
	HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
	for (hChild = hNewSuperObjPerso->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
		HIE_fn_vInvalidateHierarchy(hChild);
	if ( ( ucChannel == C_ucUnknownChannel ) && hDynam )
	{
		struct DNM_stDynamics * pstDynamic = fn_p_stDynamGetDynamics ( hDynam ) ;
		if ( pstDynamic )
		{
			if ( bScaleChanged )
			{
				DNM_M_vDynamicsSetScale (
						pstDynamic ,
						MTH3D_M_xGetXofVector ( & stPositionToReach ) ,
						MTH3D_M_xGetYofVector ( & stPositionToReach ) ,
						MTH3D_M_xGetZofVector ( & stPositionToReach)
					);
				DNM_M_vDynamicsSetChangeScale ( pstDynamic , TRUE ) ;
			}
			MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hGLobalMovedMatrix);
		}
	}
label_End:
	if (ucChannel != C_ucUnknownChannel)
	{
		M_GetMSHandle(hCharSO,3dData)->bAnimMatrixChanged = TRUE;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stWorldMapProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct tdstGetSetParam_    stParam;

    switch (eProcedureId)
    {
    case eProc_SetGlobalCounter:
        M_EvalNextParameter(&stParam);
        g_stEngineStructure.ucLevelGlobalCounter = M_GetSetParam_ucValue(&stParam);
        break;

    case eProc_GetUsedExitIdentifier:
    {
        unsigned char ucVarId;

        ucVarId  = (unsigned char)M_ucVarIdInterpret(p_stTree);
        p_stTree ++;

        if (g_stEngineStructure.xDemoMode != 0)
        {
            g_stEngineStructure.ucPreviousLevel = 0;
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucPreviousLevel);
        }
        else
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucPreviousLevel);

        ucVarId = fn_ucSetDsgVar(ucVarId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);

        ucVarId  = (unsigned char)M_ucVarIdInterpret(p_stTree);
        p_stTree ++;
        if (g_stEngineStructure.xDemoMode != 0)
        {
            g_stEngineStructure.ucExitIdToQuitPrevLevel = 0;
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucExitIdToQuitPrevLevel);
        }
        else
            M_Full_GetSetParam_Integer(&stParam, g_stEngineStructure.ucExitIdToQuitPrevLevel);

        ucVarId = fn_ucSetDsgVar(ucVarId, 0, AI_M_stGetMindOfSuperObj(p_SuperObjPerso), &stParam);
        break;
    }

    case eProc_SetUsedExitIdentifier:
        M_EvalNextParameter(&stParam);
        if (g_stEngineStructure.xDemoMode == 0)
            g_stEngineStructure.ucPreviousLevel = M_GetSetParam_ucValue(&stParam);

        M_EvalNextParameter(&stParam);
        if (g_stEngineStructure.xDemoMode == 0)
            g_stEngineStructure.ucExitIdToQuitPrevLevel = M_GetSetParam_ucValue(&stParam);
        break;

    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stOptionChangerProc(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    char* p_szString;
    struct IPT_tdstEntryElement_* IPT_xHandle;
    unsigned char ucWhichTest;
    struct IPT_tdstEntryElement_* IPT_xHandleToChange;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch ((int)eProcedureId) {
    case eProc_OptionGetCurrentKeyValue:
        p_szString = fn_szGetStringFromTextOrStringParam(&stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        strcpy(p_szString, IPT_fn_szGetStringOf((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue));
        break;
    case eProc_OptionChangeKeyValue:
        IPT_xHandle = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        ucWhichTest = stParam.uDummy.uParam.ucValue;
        IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        while (!IPT_fn_bChangeIPTValue(IPT_xHandle, ucWhichTest))
            IPT_fn_vReadInput(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);
        break;
    case eProc_OptionResetKeyValueToDefault:
        IPT_fn_vResetIPTValueToDefault((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
        break;
    case eProc_OptionConfigureKey:
        IPT_xHandleToChange = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_bModifyIPTAction(IPT_xHandleToChange, (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
        break;
    case eProc_OptionChangeActionKey:
        IPT_fn_bChangeIPTValue((struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue, 1);
        break;
    case eProc_OptionChangeDetailsValue:
        fn_vChangeDetailsValue(stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeScreen(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned int ulMode;
    int lVal1;
    int lVal2;
    int lVal3;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned int ulChangeScreenPositionInPercent = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulMode = stParam.uDummy.uParam.lValue;
    switch ((int)eProcedureId) {
    case eProc_ChangeScreenClip:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal2 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal3 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, 2, 0, 0, lVal1, lVal2, lVal3, stParam.uDummy.uParam.lValue, 0, 0);
        break;
    case eProc_ChangeScreenSize:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal2 = stParam.uDummy.uParam.lValue;
        if (lVal1 < 0) lVal1 = 0;
        if (lVal1 > 100) lVal1 = 100;
        if (lVal2 < 0) lVal2 = 0;
        if (lVal2 > 100) lVal2 = 100;
        fn_vChangeViewPortPercent(0, ulMode, 1, lVal1, lVal2, 0, 0, 0, 0, 0, 0);
        break;
    case eProc_ChangeScreenPosPercent:
        ulChangeScreenPositionInPercent = 1;
    case eProc_ChangeScreenPos:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, ulChangeScreenPositionInPercent + 3, 0, 0, 0, 0, 0, 0, lVal1 * 10, stParam.uDummy.uParam.lValue * 10);
        break;
    case eProc_ChangeScreenPosPerThousand:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        lVal1 = stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewPortPercent(0, ulMode, 3, 0, 0, 0, 0, 0, 0, lVal1, stParam.uDummy.uParam.lValue);
        break;
    case eProc_ChangeScreenRatio:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        fn_vChangeViewportRatio(0, ulMode, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stFixePositionPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_ *hPerso;
	struct tdstDynam_ *h_Dynam;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stParam);
	hPerso = M_GetSetParam_p_stSupObjValue(&stParam);
	M_EvalNextParameter(&stParam);

	switch (eProcedureId)
	{
	case eProc_FixePositionPerso:
	case eProc_FixePositionPersoWithInterpol:
		h_Dynam = M_GetMSHandle(hPerso, Dynam);
		if (h_Dynam && fn_p_stDynamGetDynamics(h_Dynam))
		{
			struct DNM_stDynamics *p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);

			MEC_vInitTranslation(p_stDynamics, hPerso, &M_GetSetParam_stVertexValue(&stParam));
		}
		else
		{
			POS_fn_vSetTranslationVectorInlined(hPerso->hGlobalMatrix, &M_GetSetParam_stVertexValue(&stParam));
			HIE_fn_vComputeNewRelativeMatrix(hPerso);
		}
		return p_stTree;

	default:
		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeGameMaterialZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    int lZoneNumber;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPerso = fn_h_StandardGameGetSuperObject((stParam.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    lZoneNumber = stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    switch (eProcedureId) {
    case eProc_ChangeGameMaterialZDE:
        fn_hGetCollideZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stFixePositionZDx(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_    stParam;
    struct HIE_tdstSuperObject_ *hPerso;
    struct MTH3D_tdstVector_     *p_stVector;
    struct MTH3D_tdstVector_      stVectorMin, stVectorMax, stTmpVector;
    short                 xMaxPoint, xMinPoint;
    struct COL_tdstCollideObject_ *hGeoObj;
    long                  lZoneNumber;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    M_EvalNextParameter(&stParam);
    hPerso   = fn_h_StandardGameGetSuperObject(M_GetSetParam_p_stEngineObjValue(&stParam)->h_StandardGame);

    M_EvalNextParameter(&stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);

    M_EvalNextParameter(&stParam);
    p_stVector = &M_GetSetParam_stVertexValue(&stParam);

    switch (eProcedureId)
    {
    case eProc_FixePositionZDM:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(1, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    case eProc_FixePositionZDD:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(0, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    case eProc_FixePositionZDE:
        hGeoObj = fn_hGetGeometricZdxOfTypeAtIndex(2, (unsigned short)(lZoneNumber - 1), hPerso);
        break;

    default:

        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }

    if (hGeoObj)
    {
        switch (*hGeoObj->d_xListOfElementsTypes)
        {
        case 7:

            COL_vSetPointOfObject(hGeoObj, p_stVector, 0);
            break;

        case 8:

            COL_vGetMinMaxPointOfIndexedAlignedBox(hGeoObj, 0, 0, &xMinPoint, &xMaxPoint);

            COL_vGetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vGetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);

            MTH3D_M_vSubVector(&stTmpVector, p_stVector, &stVectorMin);

            MTH3D_M_vAddVector(&stVectorMin, &stVectorMin, &stTmpVector);
            MTH3D_M_vAddVector(&stVectorMax, &stVectorMax, &stTmpVector);

            COL_vSetPointOfObject(hGeoObj, &stVectorMin, xMinPoint);
            COL_vSetPointOfObject(hGeoObj, &stVectorMax, xMaxPoint);

            break;
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicOption(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_SetMechanicAnimation:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x1);
        break;
    case eProc_SetMechanicCollide:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x2);
        if (stValue.uDummy.uParam.lValue) {
            MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stCollisionTranslation, &pstDynamic->m_tdstDynamicsBaseBlock.m_stCurrentMatrix.stTransformMatrix.stCol_3);
        }
        break;
    case eProc_SetMechanicGravity:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x4);
        break;
    case eProc_SetMechanicTilt:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x8);
        break;
    case eProc_SetMechanicGi:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x10);
        break;
    case eProc_SetMechanicClimb:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x40);
        break;
    case eProc_SetMechanicOnGround:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x20);
        break;
    case eProc_SetMechanicSpider:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x100);
        break;
    case eProc_SetMechanicShoot:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x200);
        break;
    case eProc_SetMechanicSwim:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x100000);
        break;
    case eProc_SetMechanicNeverFall:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x200000);
        break;
    case eProc_SetMechanicCollisionControl:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x80);
        break;
    case eProc_SetMechanicKeepSpeedZ:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x100);
        break;
    case eProc_SetMechanicSpeedLimit:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x200);
        break;
    case eProc_SetMechanicInertia:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x400);
        break;
    case eProc_SetMechanicStream:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x800);
        break;
    case eProc_SetMechanicStickOnPlatform:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x1000);
        break;
    case eProc_SetMechanicScale:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulFlags, 0x2000);
        break;
    case eProc_SetMechanicNewMechanic:
        AI_M_SetOption(pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags, 0x4000000);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeLigthIntensity(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct tdstMSLight_* h_MSLight;
    float xR;
    float xG;
    float xB;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    h_MSLight = (stParam.uDummy.uParam.p_stEngObjValue)->h_MSLight;
    if (!h_MSLight)
        return p_stTree;
    if (eProcedureId == eProc_ChangeLightIntensity) {
        float xFactor;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xR = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xG = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xB = stParam.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        xFactor = stParam.uDummy.uParam.xValue;
        fn_vMSLightSetColorRGBA(h_MSLight, xR * xFactor, xG * xFactor, xB * xFactor, 0.0f);
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_SetMechanicRealParameter(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_    stValue;
    struct DNM_stDynamics     *pstDynamic;
    void                 *h_Dynam;
    struct HIE_tdstSuperObject_  *hNewSuperObjPerso;
    MTH_tdxReal           xValue;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    M_EvalNextParameter(&stValue);
    xValue = M_GetSetParam_xValue (&stValue);

    h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

    if (!h_Dynam)
    {

        return(p_stTree);
    }

    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return(p_stTree);

    switch (eProcedureId)
    {

    case eProc_SetMechanicGravityFactor :
        DNM_M_vDynamicsSetGravityFactor (pstDynamic,xValue);
        break;

    case eProc_SetMechanicSlide :
        DNM_M_vDynamicsSetSlide (pstDynamic,xValue);
        break;

    case eProc_SetMechanicRebound :
        DNM_M_vDynamicsSetRebound (pstDynamic,xValue);
        break;

    case eProc_SetMechanicSlopeLimit :
        {
            MTH_tdxReal xTan = MTH_M_xTan (MTH_M_xDegToRad (xValue));
            DNM_M_vDynamicsSetSlopeLimit (pstDynamic,xTan);
            DNM_M_vDynamicsSetCosSlope (pstDynamic,MTH_M_xSqrt (MTH_M_xDiv (MTH_C_ONE,MTH_M_xAdd (MTH_C_ONE,MTH_M_xSqr (xTan)))));
        }
        break;

    case eProc_SetMechanicInertiaX :
        DNM_M_vDynamicsSetInertiaFactorX (pstDynamic,xValue);
        break;

    case eProc_SetMechanicInertiaY :
        DNM_M_vDynamicsSetInertiaFactorY (pstDynamic,xValue);
        break;

    case eProc_SetMechanicInertiaZ :
        DNM_M_vDynamicsSetInertiaFactorZ (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltIntensity :
        DNM_M_vDynamicsSetTiltIntensity (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltInertia :
        DNM_M_vDynamicsSetTiltInertia (pstDynamic,xValue);
        break;

    case eProc_SetMechanicTiltOrigin :
        DNM_M_vDynamicsSetTiltOrigin (pstDynamic,xValue);
        break;

    case eProc_SetMechanicStreamPriority :
        DNM_M_vDynamicsSetStreamPriority (pstDynamic,xValue);
        break;

    case eProc_SetMechanicStreamFactor :
        DNM_M_vDynamicsSetStreamFactor (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorX :
        DNM_M_vDynamicsSetSlideFactorX (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorY :
        DNM_M_vDynamicsSetSlideFactorY (pstDynamic,xValue);
        break;

    case eProc_MecSetSlideFactorZ :
        DNM_M_vDynamicsSetSlideFactorZ (pstDynamic,xValue);
        break;

    case eProc_MecSetHangingLimit :
        DNM_M_vDynamicsSetHanging(pstDynamic, TRUE);
        DNM_M_vDynamicsSetCollide (pstDynamic,TRUE);
        DNM_M_vDynamicsSetKeepWallSpeedZ (pstDynamic,TRUE);
        DNM_M_vDynamicsSetCollisionControl (pstDynamic,TRUE);
        DNM_M_vDynamicsSetSlide (pstDynamic,MTH_C_ONE);
        DNM_M_vDynamicsSetRebound (pstDynamic,MTH_C_ZERO);

        DNM_fn_vSetHangingLimit (pstDynamic,xValue);
        break;

    case eProc_MecSetBaseCoeff : MEC_g_xBaseCoeff = xValue; break;
    case eProc_MecSetWalkCoeff : MEC_g_xWalkCoeff = xValue; break;

    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanic3RealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    float xValue1;
    float xValue2;
    float xValue3;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue1 = stValue.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue2 = stValue.uDummy.uParam.xValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue3 = stValue.uDummy.uParam.xValue;
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    switch (eProcedureId) {
    case eProc_SetMechanicInertiaXYZ:
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaX = xValue1;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaY = xValue2;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_xInertiaZ = xValue3;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicVectorParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct MTH3D_tdstVector_ *p_stVector, stVector;
	struct DNM_stDynamics* pstDynamic;
	struct tdstDynam_ *h_Dynam;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	p_stVector = &M_GetSetParam_stVertexValue(&stValue);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);

	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	if (!pstDynamic)
	{
		return(p_stTree);
	}

	switch (eProcedureId)
	{
	case eProc_SetMechanicSpeedMax:
		{
			MTH_tdxReal xTmp;

			stVector = *DNM_M_pDynamicsGetMaxSpeed(pstDynamic);

			xTmp = MTH3D_M_xGetXofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetXofVector(&stVector, xTmp);
			xTmp = MTH3D_M_xGetYofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetYofVector(&stVector, xTmp);
			xTmp = MTH3D_M_xGetZofVector(p_stVector);
			if ( MTH_M_bGreaterZero(xTmp) )
				MTH3D_M_vSetZofVector(&stVector, xTmp);

			DNM_M_vDynamicsSetMaxSpeed (pstDynamic,&stVector);
		}
		break;

	case eProc_SetMechanicStreamSpeed:
		DNM_M_vDynamicsSetStreamSpeed (pstDynamic,p_stVector);
		break;

	case eProc_AddMechanicStreamSpeed:
		MTH3D_M_vAddVector ( &stVector, DNM_M_pDynamicsGetStreamSpeed (pstDynamic), p_stVector );
		DNM_M_vDynamicsSetStreamSpeed (pstDynamic,&stVector);
		break;

	default:
		break;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicSpeedVector(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct MTH3D_tdstVector_* p_stVector;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    p_stVector = &stValue.uDummy.uParam.stVectorValue;
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_ProposeSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed, p_stVector);
        break;
    case eProc_ImposeSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed, p_stVector);
        break;
    case eProc_AddSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed, p_stVector);
        break;
    case eProc_ProposeAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed, p_stVector);
        break;
    case eProc_ImposeAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed, p_stVector);
        break;
    case eProc_AddAbsoluteSpeed:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed, p_stVector);
        break;
    case eProc_MoveLimit:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        MTH3D_M_vCopyVector(&pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit, p_stVector);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicSpeedReal(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    float xValueX;
    float xValueY;
    float xValueZ;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (h_Dynam == 0) return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (pstDynamic == 0) return p_stTree;
    switch ((int)eProcedureId) {
    case eProc_ImposeSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_ImposeSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_ImposeSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_ImposeSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_ImposeSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_ProposeSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        break;
    case eProc_ProposeSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueX;
        break;
    case eProc_ProposeSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueX;
        break;
    case eProc_ProposeSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        break;
    case eProc_ProposeSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueZ;
        break;
    case eProc_ImposeAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_ImposeAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_ImposeAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x20000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x40000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x80000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_ProposeAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueX;
        break;
    case eProc_ProposeAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        break;
    case eProc_ProposeAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x100000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x200000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x400000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stProposeSpeed.xZ = xValueZ;
        break;
    case eProc_AddSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        break;
    case eProc_AddSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueX;
        break;
    case eProc_AddSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xZ = xValueX;
        break;
    case eProc_AddSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueY;
        break;
    case eProc_AddSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stAddSpeed.xZ = xValueZ;
        break;
    case eProc_AddAbsoluteSpeedX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        break;
    case eProc_AddAbsoluteSpeedY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueX;
        break;
    case eProc_AddAbsoluteSpeedZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueX;
        break;
    case eProc_AddAbsoluteSpeedXY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        break;
    case eProc_AddAbsoluteSpeedXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x800000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x1000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x2000000);
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xX = xValueX;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xY = xValueY;
        pstDynamic->m_tdstDynamicsBaseBlock.m_stImposeSpeed.xZ = xValueZ;
        break;
    case eProc_MoveLimitX:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xX = xValueX;
        break;
    case eProc_MoveLimitY:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xY = xValueX;
        break;
    case eProc_MoveLimitXYZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueY = stValue.uDummy.uParam.xValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueZ = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xX = xValueX;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xY = xValueY;
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xZ = xValueZ;
        break;
    case eProc_MoveLimitZ:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        xValueX = stValue.uDummy.uParam.xValue;
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags |= 0x10000000);
        pstDynamic->m_tdstDynamicsAdvancedBlock.m_stLimit.xZ = xValueX;
        break;
    case eProc_StopMoveLimitX:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000000);
        break;
    case eProc_StopMoveLimitY:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000000);
        break;
    case eProc_StopMoveLimitZ:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000000);
        break;
    case eProc_StopMoveLimitXYZ:
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x4000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x8000000);
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulFlags &= ~0x10000000);
        break;
    case eProc_MecSetHangingOff:
        pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags = (pstDynamic->m_tdstDynamicsBaseBlock.ulEndFlags &= ~0x400000);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_SPO_p_stChangeFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hSPO;
    struct HIE_tdstSuperObject_* param0;
    int lFlag;
    int lSet;
    unsigned int ulFlags;
    unsigned int ulMask;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hSPO = stValue.uDummy.uParam.hSuperObject;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lFlag = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lSet = stValue.uDummy.uParam.lValue;
    switch (eProcedureId) {
    case eProc_SPO_ChangeFlagRecursively:
        param0 = hSPO->hFirstElementDyn;
        if (param0) {
            ulMask = 1 << lFlag;
            do {
                ulFlags = param0->ulFlags;
                if (lSet)
                    ulFlags |= ulMask;
                else
                    ulFlags &= ~ulMask;
                param0->ulFlags = ulFlags;
                param0 = param0->hNextBrotherDyn;
            } while (param0);
        }
    case eProc_SPO_ChangeFlag:
        ulFlags = hSPO->ulFlags;
        ulMask = 1 << lFlag;
        if (lSet)
            ulFlags |= ulMask;
        else
            ulFlags &= ~ulMask;
        hSPO->ulFlags = ulFlags;
        break;
    default:
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stChangeActorSpoFlag(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	long lFlag, lSet;
	unsigned long ulFlags, ulMask;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	lFlag = M_GetSetParam_lValue(&stValue);
	M_EvalNextParameter(&stValue);
	lSet = M_GetSetParam_lValue(&stValue);

	g_hSPOChangeFlag = hNewSuperObjPerso;
	ulFlags = hNewSuperObjPerso->ulFlags;
	ulMask = 1 << lFlag;
	if (lSet)
		ulFlags |= ulMask;
	else
		ulFlags &= ~ulMask;
	hNewSuperObjPerso->ulFlags = ulFlags;

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_PlatformLink(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct DNM_stDynamics* pstDynamic;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    struct HIE_tdstSuperObject_* hPlatform;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    h_Dynam = ((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    switch (eProcedureId) {
    case eProc_SetPlatformLink:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
        hPlatform = fn_h_StandardGameGetSuperObject((stValue.uDummy.uParam.p_stEngObjValue)->h_StandardGame);
        MEC_fn_vForcePlatformLink(pstDynamic, hNewSuperObjPerso, hPlatform);
        break;
    case eProc_FreePlatformLink:
        MEC_fn_vFreePlatformLink(pstDynamic, hNewSuperObjPerso);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_HierFatherLink(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct DNM_stDynamics* pstDynamic;
	struct tdstDynam_* h_Dynam;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	struct HIE_tdstSuperObject_ *hChildSuperObject;
	struct HIE_tdstSuperObject_ *hPlatform;
	struct tdstList_* p_stList;
	int i;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	if ( h_Dynam )
		pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	else
		pstDynamic = NULL;

	switch (eProcedureId)
	{
	case eProc_HierSetFather:
		M_EvalNextParameter( &stValue );

		if ( !M_GetSetParam_p_stEngineObjValue(&stValue) )
		{
			HIE_fn_vChangeFather(hNewSuperObjPerso, HIE_M_hGetSuperObjectFather(hNewSuperObjPerso), fn_bStandardGameIsAPlatform(hNewSuperObjPerso));
		}
		else
		{
			hPlatform = (struct HIE_tdstSuperObject_ *) M_GetSetParam_p_stSupObjValue( &stValue );

			if ( pstDynamic && MEC_fn_bIsBaseMechanic(pstDynamic) )
			{
				MEC_fn_vForcePlatformLink(pstDynamic,hNewSuperObjPerso,hPlatform);
			}
			else
			{

				HIE_fn_vChangeFather(hNewSuperObjPerso, hPlatform, FALSE);
			}
		}
		break;

	case eProc_HierFreeFather:
		if ( pstDynamic && MEC_fn_bIsBaseMechanic(pstDynamic) )
			MEC_fn_vFreePlatformLink(pstDynamic, hNewSuperObjPerso);
		else
			fn_vReputCharacterSuperObjectAtTheWorld(hNewSuperObjPerso);
		break;

	case eProc_HierListOfSon:
		M_EvalNextParameter(&stValue);
		p_stList=(struct tdstList_ *) M_GetSetParam_Dsg_List(&stValue);
		M_ClearList(p_stList);

		if ( M_ucGetMaxSizeOfList(p_stList) > 0 )
		{

			HIE_M_ForEachChildOf (hNewSuperObjPerso,hChildSuperObject,i)
			{
				if (HIE_fn_ulGetSuperObjectType(hChildSuperObject) == HIE_C_ulActor)
				{
					fn_vPutInList(p_stList, hChildSuperObject);

					if ( M_ucNbEltInList(p_stList)==M_ucGetMaxSizeOfList(p_stList) )
					{
						return p_stTree;
						break;
					}
				}
			}
		}
		break;

	default:
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicListParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct tdstList_* p_stList;
	struct MTH3D_tdstVector_* p_stVector;
	struct DNM_stDynamics* pstDynamic;
	struct tdstDynam_ *h_Dynam;
	unsigned long ulMaxList, ulCounter;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	M_EvalNextParameter(&stValue);
	p_stList=(struct tdstList_ *) M_GetSetParam_Dsg_List(&stValue);

	M_EvalNextParameter(&stValue);
	p_stVector = &M_GetSetParam_stVertexValue(&stValue);

	switch (eProcedureId)
	{
	case eProc_AddMechanicStreamSpeedList :
		ulMaxList = M_ucNbEltInList (p_stList);
		for (ulCounter = 0; ulCounter < ulMaxList; ulCounter ++)
		{
			struct HIE_tdstSuperObject_ *hSuperObject;
			struct MTH3D_tdstVector_ stVector;

			hSuperObject = fn_p_stGetPersoInList (p_stList,(unsigned char)ulCounter);
			h_Dynam = M_GetMSHandle(hSuperObject,Dynam);

			if (!h_Dynam | !fn_p_stDynamGetDynamics(h_Dynam))
			{
				return(p_stTree);
				break;
			}

			pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);

			MTH3D_M_vAddVector ( &stVector, DNM_M_pDynamicsGetStreamSpeed (pstDynamic), p_stVector );
			DNM_M_vDynamicsSetStreamSpeed (pstDynamic,&stVector);
		}
		break;

	default:
		break;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stResetLastCollisionActor(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct DNM_stReport* p_stDynamReport;
    struct HIE_tdstSuperObject_* hNewSuperObjPerso;
    enum tdeProcedureId_ eProcedureId;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
    switch (eProcedureId) {
    case eProc_ResetLastCollisionActor:
        if (((struct tdstEngineObject_*)hNewSuperObjPerso->hLinkedObject.p_stCharacter)->h_StandardGame)
            fn_vSuperObjectSetLastCollidedCharacter(hNewSuperObjPerso, 0);
        break;
    case eProc_ClearCollisionReport:
        p_stDynamReport = fn_pstGetDNMReport(hNewSuperObjPerso);
        if (p_stDynamReport)
            p_stDynamReport->m_ulCurrSurfaceState = 0;
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_SetMechanic3Real(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct DNM_stDynamics* pstDynamic;
	struct tdstDynam_* h_Dynam;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	MTH_tdxReal xValue1, xValue2, xValue3;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	h_Dynam = M_GetMSHandle(hNewSuperObjPerso,Dynam);
	if (!h_Dynam)
	{
		return(p_stTree);
	}

	pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
	if (!pstDynamic) return p_stTree;

	M_EvalNextParameter(&stValue);
	xValue1 = M_GetSetParam_xValue (&stValue);
	M_EvalNextParameter(&stValue);
	xValue2 = M_GetSetParam_xValue (&stValue);
	M_EvalNextParameter(&stValue);
	xValue3 = M_GetSetParam_xValue (&stValue);

	switch (eProcedureId)
	{

	case eProc_MecSetScale:
		DNM_M_vDynamicsSetScale ( pstDynamic, xValue1, xValue2, xValue3 );
		DNM_M_vDynamicsSetChangeScale ( pstDynamic, TRUE );
		break;

	case eProc_MecSetSlideFactorXYZ:
		DNM_M_vDynamicsSetSlideFactorX ( pstDynamic, xValue1 );
		DNM_M_vDynamicsSetSlideFactorY ( pstDynamic, xValue2 );
		DNM_M_vDynamicsSetSlideFactorZ ( pstDynamic, xValue3 );
		break;

	default:
		break;
	}

	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_SetMechanicClimbSpeedLimit(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stValue;
	struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
	MTH_tdxReal xValue;
	enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

	M_EvalNextParameter(&stValue);
	xValue = M_GetSetParam_xValue (&stValue);

	MEC_g_xClimbSpeedLimit = xValue;
	return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stShadow(
struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_ *hNewSuperObjPerso;
    long  lValue;
    MTH_tdxReal xHeight;
    unsigned long lCustomBits;
    struct tdstStandardGame_* hStdGame;
    enum tdeProcedureId_ eProcedureId=M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hNewSuperObjPerso);

    switch (eProcedureId)
    {
    case eProc_DisplayShadow:
        {
            hStdGame = M_GetMSHandle(hNewSuperObjPerso,StandardGame);
            lCustomBits = fn_ulStandardGameGetCustomBits(hStdGame);
            M_EvalNextParameter(&stValue);
            lValue = M_GetSetParam_lValue (&stValue);
            if (lValue)
            {

                lCustomBits |= GAM_C_CustBitActorHasShadow;
            }
            else
            {

                lCustomBits &= ~GAM_C_CustBitActorHasShadow;
            }
            fn_vStandardGameSetCustomBits(hStdGame,lCustomBits);
            break;
        }
        #if !defined(_AI_EXCLUDE_NEVER_USED_)

        case eProc_ChangeShadowHeight:
            M_EvalNextParameter(&stValue);
            xHeight = M_GetSetParam_xValue(&stValue);
            *fn_p_x3dDataGetSHWHeightFromSO(hNewSuperObjPerso) = xHeight;
            break;
        case eProc_ChangeShadowVector:
            M_EvalNextParameter(&stValue);
            MTH3D_M_vCopyVector(fn_p_st3dDataGetSHWDeformationVectorFromSO(hNewSuperObjPerso), &M_GetSetParam_stVectorValue(&stValue));
            break;
            #endif

        default :
        {
            return p_stTree;
        }
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetPrivilegeActivationZDx(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_    stParam;
    struct HIE_tdstSuperObject_  *hPerso;
    struct tdstCollSet_  *hCollSet;
    long                  lZoneNumber;
    enum tdeProcedureId_  eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);

    hCollSet = M_GetMSHandle(hPerso,CollSet);
    M_EvalNextParameter(&stParam);
    lZoneNumber = M_GetSetParam_lValue(&stParam);
    lZoneNumber--;

    switch (eProcedureId)
    {
    case eProc_ForceActivationZDD:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdd, hCollSet, (short)lZoneNumber, edmPriviligedActivated);
        break;
    case eProc_ForceActivationZDM:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdm, hCollSet, (short)lZoneNumber, edmPriviligedActivated);
        break;
    case eProc_ForceActivationZDR:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdr, hCollSet, (short)lZoneNumber, edmPriviligedActivated);
        break;
    case eProc_ForceActivationZDE:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZde, hCollSet, (short)lZoneNumber, edmPriviligedActivated);
        break;
    case eProc_ForceDesactivationZDE:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZde, hCollSet, (short)lZoneNumber, edmPriviligedDisactivated);
        break;
    case eProc_ForceDesactivationZDD:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdd, hCollSet, (short)lZoneNumber, edmPriviligedDisactivated);
        break;
    case eProc_ForceDesactivationZDM:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdm, hCollSet, (short)lZoneNumber, edmPriviligedDisactivated);
        break;
    case eProc_ForceDesactivationZDR:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdr, hCollSet, (short)lZoneNumber, edmPriviligedDisactivated);
        break;
    case eProc_LibereActivationZDD:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdd, hCollSet, (short)lZoneNumber, edmPriviligedDefault);
        break;
    case eProc_LibereActivationZDR:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdr, hCollSet, (short)lZoneNumber, edmPriviligedDefault);
        break;
    case eProc_LibereActivationZDM:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZdm, hCollSet, (short)lZoneNumber, edmPriviligedDefault);
        break;
    case eProc_LibereActivationZDE:
        CS_fn_vSetPrivilegedActivationZone(C_ucTypeZde, hCollSet, (short)lZoneNumber, edmPriviligedDefault);
        break;
    default:
        M_AIFatalError(E_uwAIFatalNotValidProcedure);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSetCollSetCollisionFlag( struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_				stParam;
	struct HIE_tdstSuperObject_*	hPerso;
	ACP_tdxBool                 bValue;
	enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstCollSet_* hCollSet;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hPerso);

	hCollSet = M_GetMSHandle(hPerso,CollSet);

	M_EvalNextParameter( &stParam );
	bValue = M_GetSetParam_lValue( &stParam );

	switch(eProcedureId)
	{
	case eProc_SetNoCollisionWithMap:
		fn_vCollSetSetCharacterNoCollisionWithMap( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithSecondCharact:
		fn_vCollSetSetCharacterNoCollisionWithSecondaryCharacter( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithMainCharact:
		fn_vCollSetSetCharacterNoCollisionWithMainCharacter( hCollSet, bValue );
		break;

	case eProc_SetNoCollisionWithOtherSectors:
		fn_vCollSetSetCharacterNoCollisionWithOtherSectors( hCollSet, bValue );
		break;

#if !defined(_AI_EXCLUDE_NEVER_USED_)
	case eProc_SetNoCollisionWithProjectile:
		fn_vCollSetSetCharacterNoCollisionWithProjectile( hCollSet, bValue );
		break;
#endif

	case eProc_SetNoCollisionZdeWithProjectile:
		fn_vCollSetSetCharacterNoCollisionZdeWithProjectile( hCollSet, bValue );
		break;

	default:

		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		return(p_stTree);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetComputationFrequency(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;
    unsigned char ucFrequency;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucFrequency = stParam.uDummy.uParam.ucValue;
    switch (eProcedureId) {
    case eProc_SetBrainComputeFrequency:
        fn_v3dDataSetBrainComputationFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_3dData, ucFrequency);
        break;
    case eProc_SetCollComputeFrequency:
        fn_vCollSetSetCollComputeFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_CollSet, ucFrequency);
        break;
    case eProc_SetLightComputeFrequency:
        fn_v3dDataSetLightComputationFrequency(((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_3dData, ucFrequency);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x28, 0);
        return p_stTree;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stActivationZDR(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    struct HIE_tdstSuperObject_* hPerso;
    unsigned int ulFlags;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    if (stParam.uDummy.uParam.lValue)
    { ulFlags = hPerso->ulFlags; hPerso->ulFlags = ulFlags & ~1; }
    else
    { ulFlags = hPerso->ulFlags; hPerso->ulFlags = ulFlags | 1; }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_LinkControl(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstDynam_* h_Dynam;
    struct DNM_stDynamics* pstDynamic;
    unsigned char bValue;
    unsigned int ulFlags;
    struct HIE_tdstSuperObject_* hPerso;
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hPerso);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    bValue = stParam.uDummy.uParam.ucValue;
    h_Dynam = ((struct tdstEngineObject_*)hPerso->hLinkedObject.p_stCharacter)->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    pstDynamic = fn_p_stDynamGetDynamics(h_Dynam);
    if (!pstDynamic)
        return p_stTree;
    if (bValue)
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags = pstDynamic->m_tdstDynamicsBaseBlock.ulFlags | 0x40000000;
    else
        pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags = pstDynamic->m_tdstDynamicsBaseBlock.ulFlags & ~0x40000000;
    pstDynamic->m_tdstDynamicsBaseBlock.ulFlags = ulFlags;
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl fn_p_stReadAnalogJoystickMario(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstGetSetParam_             stParam;
    enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_ * hCamera;
    MTH_tdxReal                 xAnalogForce = MTH_C_ZERO;
    MTH_tdxReal                 xTrueAnalogForce;
    MTH_tdxReal                 xOldAnalogForce;
    MTH_tdxReal                 xAngleRotation = MTH_C_ZERO;
    MTH_tdxReal                 xCenterValue;
    MTH_tdxReal                 xMinimumAngle;
    MTH_tdxReal                 xRotationSpeed;
    MTH_tdxReal                 xTmp;
    MTH_tdxReal                 xJoystickInertia;
    MTH_tdxReal                 xDt;
    struct MTH3D_tdstVector_            stJoyVector;
    struct MTH3D_tdstVector_            stSightVector;
    struct MTH3D_tdstVector_            stTmpV0, stTmpV1, stTmpV2;
    int                         iXValue, iYValue;
    int                         iDt, iDeltaFrame;
    int                         iRotationAsked, iMovementPlane, iComputeStrafeSector;
    unsigned char                        bWithKeyboard = 0;
    MTH_tdxReal                 xKeyboardInertia;
    MTH_tdxReal                 xKeyXValue = MTH_C_ZERO, xKeyYValue = MTH_C_ZERO;
    static MTH_tdxReal s_xPrevKeyXValue[16];
    static MTH_tdxReal s_xPrevKeyYValue[16];
    struct tdstCineinfo_        *hCineinfo;
    unsigned char               ucPadNumber;
    struct IPT_tdstEntryElement_        *hJoystickAxeX, *hJoystickAxeY;
    struct IPT_tdstEntryElement_        *hKeyUp, *hKeyDown, *hKeyLeft, *hKeyRight, *hKeySpeedUp;
    unsigned char               bCancelKeyboardInertia;
    signed char                 cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
    signed char                 cJoystickXcenter, cJoystickYcenter;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    GAM_fn_vCheckIfDebugCamera(&hCamera);
    hCineinfo = M_GetMSHandle(hCamera, Cineinfo);
    M_EvalNextParameter(&stParam);
    ucPadNumber = (unsigned char)MTH_M_xRealToLong(M_ReturnParam_xValue(&stParam));
    AI_g_ucLastMarioPadUsed = ucPadNumber;
    if (ucPadNumber > 15)
        ucPadNumber = 0;
    IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
    IPT_fn_vGetKeyboardAxesForPadNumber(ucPadNumber, &hKeyLeft, &hKeyRight, &hKeyUp, &hKeyDown, &hKeySpeedUp);
    IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
    IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
    IPT_fn_vGetCenterForPadNumber(ucPadNumber, &cJoystickXcenter, &cJoystickYcenter);
    bCancelKeyboardInertia = IPT_fn_bGetKeyboardCancelInertiaForPadNumber(ucPadNumber);
    M_EvalNextParameter(&stParam);
    xCenterValue = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    xMinimumAngle = MTH_M_xDegToRad(M_ReturnParam_xValue(&stParam));
    M_EvalNextParameter(&stParam);
    xRotationSpeed = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    xJoystickInertia = M_ReturnParam_xValue(&stParam);
    M_EvalNextParameter(&stParam);
    iMovementPlane = M_ReturnParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    iRotationAsked = M_GetSetParam_lValue(&stParam);
    M_EvalNextParameter(&stParam);
    iComputeStrafeSector = M_GetSetParam_lValue(&stParam);
    if (iMovementPlane)
    {
        iDt = g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime;
        iDeltaFrame = MTH_M_xRealToLong(
            MTH_M_xAdd(
                MTH_M_xDiv(
                    MTH_M_xLongToReal(iDt),
                    MTH_M_xMul(M_xGetFrameLength(g_stEngineStructure.stEngineTimer), MTH_M_xLongToReal(1000))
                ),
                MTH_C_Inv2
            )
        );
        if (hKeyUp    && IPT_fn_bIsValidated(hKeyUp))    { bWithKeyboard = 1; xKeyYValue = -100.0f; }
        if (hKeyDown  && IPT_fn_bIsValidated(hKeyDown))  { bWithKeyboard = 1; xKeyYValue += 100.0f; }
        if (hKeyRight && IPT_fn_bIsValidated(hKeyRight))
        {
            bWithKeyboard = 1;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                xKeyXValue = -100.0f;
            else
                xKeyXValue = 100.0f;
        }
        if (hKeyLeft  && IPT_fn_bIsValidated(hKeyLeft))
        {
            bWithKeyboard = 1;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                xKeyXValue += 100.0f;
            else
                xKeyXValue -= 100.0f;
        }
        if (bWithKeyboard)
        {
            if (hKeySpeedUp && IPT_fn_bIsValidated(hKeySpeedUp))
            {
                xKeyboardInertia = 0.95f;
                xKeyXValue *= 0.5f;
                xKeyYValue *= 0.5f;
            }
            else
                xKeyboardInertia = 0.6f;
            if (xKeyXValue != 0.0f && xKeyYValue != 0.0f)
            {
                xKeyXValue *= 0.70710677f;
                xKeyYValue *= 0.70710677f;
            }
            if (!bCancelKeyboardInertia)
            {
                switch (iDeltaFrame)
                {
                case 1:
                    xTmp = xKeyboardInertia;
                    break;
                case 2:
                    xTmp = MTH_M_xMul(xKeyboardInertia, xKeyboardInertia);
                    break;
                case 3:
                    xTmp = MTH_M_xMul(MTH_M_xMul(xKeyboardInertia, xKeyboardInertia), xKeyboardInertia);
                    break;
                default:
                    xTmp = MTH_M_xMul(xKeyboardInertia, xKeyboardInertia);
                    xTmp = MTH_M_xMul(xTmp, xTmp);
                    break;
                }
                xKeyXValue = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(s_xPrevKeyXValue[ucPadNumber], xKeyXValue), xTmp), xKeyXValue);
                xKeyYValue = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(s_xPrevKeyYValue[ucPadNumber], xKeyYValue), xTmp), xKeyYValue);
            }
            iXValue = (int)xKeyXValue;
            iYValue = (int)xKeyYValue;
        }
        else
        {
            if (hJoystickAxeX)
                iXValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX));
            else
                iXValue = 0;
            if (hJoystickAxeY)
                iYValue = MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY));
            else
                iYValue = 0;
            if (CAM_fn_bGetMirrorFlag(hCineinfo))
                iXValue = -iXValue;
        }
        s_xPrevKeyXValue[ucPadNumber] = xKeyXValue;
        s_xPrevKeyYValue[ucPadNumber] = xKeyYValue;
        if (iMovementPlane == 2)
        {
            xRotationSpeed = MTH_C_ZERO;
            iRotationAsked = 0;
        }
        if (!bWithKeyboard)
        {
            MTH_tdxReal xSquare;
            if ( (short) iYValue > cJoystickYmax )
                cJoystickYmax = (signed char) iYValue;
            else if ( (short) iYValue < cJoystickYmin )
                cJoystickYmin = (signed char) iYValue;
            if ( (short) iXValue > cJoystickXmax)      cJoystickXmax = (signed char)iXValue;
            else if ( (short) iXValue < cJoystickXmin ) cJoystickXmin = (signed char)iXValue;
            IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
            IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
            iXValue -= cJoystickXcenter;
            iYValue -= cJoystickYcenter;
            if (iXValue > 0)      iXValue = (iXValue * 100)  / ((int)cJoystickXmax - cJoystickXcenter);
            else if (iXValue < 0) iXValue = (iXValue * -100) / ((int)cJoystickXmin - cJoystickXcenter);
            if (iYValue > 0)      iYValue = (iYValue * 100)  / ((int)cJoystickYmax - cJoystickYcenter);
            else if (iYValue < 0) iYValue = (iYValue * -100) / ((int)cJoystickYmin - cJoystickYcenter);
            AI_PAD_lCurXValue = iXValue;
            AI_PAD_lCurYValue = iYValue;
            if (a_lCheatCodeVariable[CHEAT_CODE_RANDOM_PAD]) (*a_p_fnCheatCodeFonction[CHEAT_CODE_RANDOM_PAD])();
            if (a_lCheatCodeVariable[CHEAT_CODE_INVERT_PAD]) (*a_p_fnCheatCodeFonction[CHEAT_CODE_RANDOM_PAD])();
            if (AI_PAD_lCurXValue != iXValue) iXValue = AI_PAD_lCurXValue;
            if (AI_PAD_lCurYValue != iYValue) iYValue = AI_PAD_lCurYValue;
            xSquare = MTH_M_xLongToReal(iXValue * iXValue + iYValue * iYValue);
            if (MTH_M_bGreater(xSquare, MTH_M_xLongToReal(8100)))
            {
                xSquare = MTH_M_xSqrt(xSquare);
                iXValue = MTH_M_xRealToLong(MTH_M_xDiv(MTH_M_xLongToReal(iXValue * 100), xSquare));
                iYValue = MTH_M_xRealToLong(MTH_M_xDiv(MTH_M_xLongToReal(iYValue * 100), xSquare));
            }
        }
        stJoyVector.xX = MTH_M_xLongToReal(-iXValue);
        if ( iMovementPlane == 2 )
        {
            stJoyVector.xY = MTH_C_ZERO;
            stJoyVector.xZ = MTH_M_xLongToReal(-iYValue);
        }
        else
        {
            stJoyVector.xY = MTH_M_xLongToReal(iYValue);
            stJoyVector.xZ = MTH_C_ZERO;
        }
        xTrueAnalogForce = MTH3D_M_xNormVector(&stJoyVector);
        xOldAnalogForce = IPT_fn_xGetAnalogForceForPadNumber(ucPadNumber);
        if ( MTH_M_bLessEqual(xTrueAnalogForce, xCenterValue) )
        {
            xTrueAnalogForce = MTH_C_ZERO;
            iRotationAsked = 0;
            stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
        }
        if ( MTH_M_bGreaterZero(xJoystickInertia) )
        {
            switch (iDeltaFrame)
            {
            case 1:
                xTmp = xJoystickInertia;
                break;
            case 2:
                xTmp = MTH_M_xMul(xJoystickInertia, xJoystickInertia);
                break;
            case 3:
                xTmp = MTH_M_xMul(MTH_M_xMul(xJoystickInertia, xJoystickInertia), xJoystickInertia);
                break;
            default:
                xTmp = MTH_M_xMul(xJoystickInertia, xJoystickInertia);
                xTmp = MTH_M_xMul(xTmp, xTmp);
                break;
            }
            xAnalogForce = MTH_M_xAdd(MTH_M_xMul(MTH_M_xSub(xOldAnalogForce, xTrueAnalogForce), xTmp), xTrueAnalogForce);
            if ( MTH_M_bGreater(MTH_M_xSub(xAnalogForce, xTrueAnalogForce), xCenterValue) )
            {
                iRotationAsked = 0;
                stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
            }
        }
        else
            xAnalogForce = xTrueAnalogForce;
        if ( MTH_M_bGreaterEqual(xAnalogForce, xCenterValue) )
        {
            if (iMovementPlane == 2)
            {
                struct MTH3D_tdstVector_ stV1, stV2;
                MTH_tdxReal xDotX, xDotZ;
                struct MTH3D_tdstVector_ stCamV0, stCamV1, stCamV2;
                if ( ! MTH3D_M_bIsNullVector(&stJoyVector) )
                {
                    MTH3D_M_vNormalizeVector(&stJoyVector, &stJoyVector);
                    MTH3D_M_vMulScalarVector(&stJoyVector, xAnalogForce, &stJoyVector);
                }
                MAT_fn_vGetRotationVectors(p_SuperObjPerso->hGlobalMatrix, &stTmpV0, &stTmpV1, &stTmpV2);
                MAT_fn_vGetRotationVectors(hCamera->hGlobalMatrix, &stCamV0, &stCamV1, &stCamV2);
                xDotX = MTH3D_M_xDotProductVector(&stTmpV0, &stCamV0);
                xDotX = MTH_M_xMul(
                    MTH_M_xSign(xDotX),
                    MTH_M_xMin(
                        MTH_C_ONE,
                        MTH_M_xMul(
                            MTH_M_xFloatToReal(1.5f),
                            MTH_M_xDoubleToReal(pow(
                                MTH_M_xRealToDouble(MTH_M_xAbs(xDotX)),
                                0.3
                            )
                        )
                    )
                ));
                xDotZ = MTH3D_M_xDotProductVector(&stTmpV2, &stCamV2);
                xDotZ = MTH_M_xMul(
                    MTH_M_xSign(xDotZ),
                    MTH_M_xMin(
                        MTH_C_ONE,
                        MTH_M_xMul(
                            MTH_M_xFloatToReal(1.5f),
                            MTH_M_xDoubleToReal(pow(
                                MTH_M_xRealToDouble(MTH_M_xAbs(xDotZ)),
                                0.3
                            )
                        )
                    )
                ));
                MTH3D_M_vMulScalarVector(&stV1, MTH_M_xMul(xDotX, stJoyVector.xX), &stTmpV0);
                MTH3D_M_vMulScalarVector(&stV2, MTH_M_xMul(xDotZ, stJoyVector.xZ), &stTmpV2);
                MTH3D_M_vAddVector(&stJoyVector, &stV1, &stV2);
                xAngleRotation = MTH_C_ZERO ;
            }
            else
            {
                struct MTH3D_tdstVector_ stI, stJ, stK = { MTH_C_ZERO, MTH_C_ZERO, MTH_C_ONE };
                struct MTH3D_tdstMatrix_ stSystem;
                ACP_tdxBool bVectorToTargetIsNull;
                POS_fn_vGetTranslationVector(hCamera->hGlobalMatrix, &stI);
                POS_fn_vGetTranslationVector(p_SuperObjPerso->hGlobalMatrix, &stJ);
                MTH3D_M_vSubVector(&stJ, &stI, &stJ);
                if (MTH3D_M_bIsNullVector(&stJ))
                {
                    bVectorToTargetIsNull = TRUE;
                }
                else
                {
                    bVectorToTargetIsNull = FALSE;
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                }
                if (bVectorToTargetIsNull || (iYValue < 0) || MTH_M_bGreater(MTH_M_xAbs(stJ.xZ), MTH_M_xFloatToReal(0.8f)))
                {
                    MAT_fn_vGetRotationVectorBaseJ(hCamera->hGlobalMatrix, &stJ);
                    stJ.xZ = MTH_C_ZERO;
                    if (MTH3D_M_bIsNullVector(&stJ))
                    {
                        MAT_fn_vGetRotationVectorBaseK(hCamera->hGlobalMatrix, &stJ);
                        stJ.xZ = MTH_C_ZERO;
                    }
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&stI, &stJ, &stK);
                    MTH3D_M_vSetVectorsInMatrix(&stSystem, &stI, &stJ, &stK);
                    MTH3D_M_vMulMatrixVector(&stJoyVector, &stSystem, &stJoyVector);
                }
                else
                {
                    stJ.xZ = MTH_C_ZERO;
                    if (MTH3D_M_bIsNullVector(&stJ))
                    {
                        MAT_fn_vGetRotationVectorBaseK(hCamera->hGlobalMatrix, &stJ);
                        stJ.xZ = MTH_C_ZERO;
                        if (MTH3D_M_bIsNullVector(&stJ))
                        {
                            goto fin;
                        }
                    }
                    MTH3D_M_vNormalizeVector(&stJ, &stJ);
                    MTH3D_M_vCrossProductVectorWithoutBuffer(&stI, &stJ, &stK);
                    MTH3D_M_vSetVectorsInMatrix(&stSystem, &stI, &stJ, &stK);
                    MTH3D_M_vMulMatrixVector(&stJoyVector, &stSystem, &stJoyVector);
                }
                if (MTH3D_M_bIsNullVector(&stJoyVector))
                {
                    goto fin;
                }
                MTH3D_M_vNormalizeVector(&stJoyVector, &stJoyVector);
                MAT_fn_vGetRotationVectorBaseJ(p_SuperObjPerso->hGlobalMatrix, &stTmpV1);
                MTH3D_M_vNegVector(&stSightVector, &stTmpV1);
                stSightVector.xZ = MTH_C_ZERO;
                if (MTH3D_M_bIsNullVector(&stSightVector))
                {
                    goto fin;
                }
                MTH3D_M_vNormalizeVector(&stSightVector, &stSightVector);
                xTmp = MTH3D_M_xDotProductVector(&stSightVector, &stJoyVector);
                if (MTH_M_bGreater(xTmp, MTH_C_ONE))
                    xTmp = MTH_C_ONE;
                else if (MTH_M_bLess(xTmp, MTH_C_MinusONE))
                    xTmp = MTH_C_MinusONE;
                xAngleRotation = MTH_M_xACos(xTmp);
                xTmp = MTH_M_xSub(MTH_M_xMul(stSightVector.xX, stJoyVector.xY), MTH_M_xMul(stSightVector.xY, stJoyVector.xX));
                if (MTH_M_bLessZero(xTmp))
                    xAngleRotation = MTH_M_xNeg(xAngleRotation);
                MTH3D_M_vMulScalarVector(&stJoyVector, xAnalogForce, &stJoyVector);
                if ( iRotationAsked && MTH_M_bDifferentZero(xRotationSpeed) )
                {
                    MTH_tdxReal xDynamicRotation;
                    xDt = MTH_M_xMul(MTH_M_xLongToReal(iDt), MTH_M_xConstFloatToReal(0.0001f));
                    xDynamicRotation = MTH_M_xMul4(xDt, xRotationSpeed, xAngleRotation, xAnalogForce);
                    if ( MTH_M_bGreater(MTH_M_xAbs(xDynamicRotation), MTH_M_xAbs(xAngleRotation)) )
                        xDynamicRotation = xAngleRotation;
                    if ( MTH_M_bLessEqual(MTH_M_xAbs(xDynamicRotation), xMinimumAngle) )
                    {
                        xDynamicRotation = MTH_C_ZERO;
                    }
                    else
                    {
                        if MTH_M_bDifferentZero(xTrueAnalogForce)
                        {
                            if ( iRotationAsked == 1 )
                            {
                                struct tdstDynam_ *hDynam = M_GetMSHandle(p_SuperObjPerso,Dynam);
                                struct MAT_tdstTransformation_ *hGlobalMatrix = p_SuperObjPerso->hGlobalMatrix;
                                if ( hGlobalMatrix )
                                {
                                    struct MAT_tdstTransformation_ stTransform;
                                    MAT_fn_vSetZRotation(&stTransform, xDynamicRotation);
                                    MAT_fn_vComposeWithoutTranslation(hGlobalMatrix, &stTransform, hGlobalMatrix);
                                    HIE_fn_vComputeNewRelativeMatrix(p_SuperObjPerso);
                                    if ( hDynam && fn_p_stDynamGetDynamics(hDynam) )
                                    {
                                        MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hGlobalMatrix);
                                    }
                                }
                            }
                        }
                    }
                }
                xAngleRotation = MTH_M_xRadToDeg(xAngleRotation);
            }
            if ( iComputeStrafeSector )
            {
                if (iMovementPlane == 2)
                {
                    if ( iXValue > iYValue )
                    {
                        if ( iXValue > -iYValue )
                            iComputeStrafeSector = 2;
                        else
                            iComputeStrafeSector = 1;
                    }
                    else
                    {
                        if ( iXValue > -iYValue )
                            iComputeStrafeSector = 3;
                        else
                            iComputeStrafeSector = 4;
                    }
                }
                else
                {
                    MTH_tdxReal xAbsAngle = MTH_M_xAbs(xAngleRotation);
                    if ( MTH_M_bLessEqual(xAbsAngle, MTH_M_xConstFloatToReal(45.0f)) )
                    {
                        iComputeStrafeSector = 1;
                    }
                    else if ( MTH_M_bGreaterEqual(xAbsAngle, MTH_M_xConstFloatToReal(135.0f)) )
                    {
                        iComputeStrafeSector = 3;
                    }
                    else if ( MTH_M_bGreaterZero(xAngleRotation) )
                    {
                        iComputeStrafeSector = 4;
                    }
                    else
                    {
                        iComputeStrafeSector = 2;
                    }
                }
            }
        }
        else
        {
            iXValue = 0;
            iYValue = 0;
            stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
            xAngleRotation = MTH_C_ZERO;
            iComputeStrafeSector = 0;
        }
    }
    else
    {
        iXValue = 0;
        iYValue = 0;
        stJoyVector.xX = stJoyVector.xY = stJoyVector.xZ = MTH_C_ZERO;
        xAnalogForce = MTH_C_ZERO;
        xTrueAnalogForce = MTH_C_ZERO;
        xAngleRotation = MTH_C_ZERO;
        iComputeStrafeSector = 0;
    }
fin:
    IPT_fn_vSetAllOutputValueForPadNumber(ucPadNumber, &stJoyVector, (short)iXValue, (short)iYValue, xAnalogForce, xTrueAnalogForce, xAngleRotation, iComputeStrafeSector);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetAnalogJoystickAxes(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	struct tdstGetSetParam_ stParam;
	unsigned char ucPadNumber;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax, cJoystickXcenter, cJoystickYcenter;

	switch (eProcedureId)
	{
	case eProc_CancelKeyboardInertia:
		M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
		IPT_fn_vSetKeyboardCancelInertiaForPadNumber(ucPadNumber, 1);
		break;
	case eProc_GetPadCalibration:
		{
			struct AI_tdstMind_ *p_stMind;
			unsigned char ucVarId;
			unsigned short uwCenter;
			unsigned long ulBounds;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
			IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
			IPT_fn_vGetCenterForPadNumber(ucPadNumber, &cJoystickXcenter, &cJoystickYcenter);
			M_vEvalNextVarId(p_stMind, ucVarId);
			uwCenter = ((unsigned short)cJoystickYcenter << 8) + (unsigned short)cJoystickXcenter;
			M_Full_GetSetParam_Integer(&stParam, uwCenter);
			ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
			M_vEvalNextVarId(p_stMind, ucVarId);
			ulBounds = cJoystickXmin + (cJoystickXmax << 8) + (cJoystickYmin << 16) + (cJoystickYmax << 24);
			M_Full_GetSetParam_Integer(&stParam, ulBounds);
			ucVarId = fn_ucSetDsgVar(ucVarId, 0, p_stMind, &stParam);
		}
		break;
	case eProc_SetPadCalibration:
		{
			unsigned long ulBounds;
			unsigned short uwCenter;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			M_EvalNextParameter(&stParam);
			uwCenter = (unsigned short)M_GetSetParam_ulValue(&stParam);
			cJoystickXcenter = uwCenter & 0xFF;
			cJoystickYcenter = uwCenter >> 8;
			M_EvalNextParameter(&stParam);
			ulBounds = M_GetSetParam_ulValue(&stParam);
			cJoystickXmin = ulBounds & 0xFF;
			if (cJoystickXmin == 0)
				cJoystickXmin = -50;
			cJoystickXmax = (ulBounds >> 8) & 0xFF;
			if (cJoystickXmax == 0)
				cJoystickXmax = 50;
			cJoystickYmin = (ulBounds >> 16) & 0xFF;
			if (cJoystickYmin == 0)
				cJoystickYmin = -50;
			cJoystickYmax = (ulBounds >> 24) & 0xFF;
			if (cJoystickYmax == 0)
				cJoystickYmax = 50;
			if (cJoystickXcenter <= cJoystickXmin)
				cJoystickXcenter = cJoystickXmin + 1;
			if (cJoystickXcenter >= cJoystickXmax)
				cJoystickXcenter = cJoystickXmax - 1;
			if (cJoystickYcenter <= cJoystickYmin)
				cJoystickYcenter = cJoystickYmin + 1;
			if (cJoystickYcenter >= cJoystickYmax)
				cJoystickYcenter = cJoystickYmax - 1;
			IPT_fn_vSetCenterForPadNumber(ucPadNumber, cJoystickXcenter, cJoystickYcenter);
			IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
			IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
		}
		break;
	case eProc_SetAnalogJoystickAxes:
		{
			struct IPT_tdstEntryElement_ *hJoystickAxeX, *hJoystickAxeY;

			M_EvalNextParameter(&stParam);
			ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
			if (ucPadNumber > 15)
				ucPadNumber = 0;
			M_EvalNextParameter(&stParam);
			hJoystickAxeX = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
			M_EvalNextParameter(&stParam);
			hJoystickAxeY = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
			IPT_fn_vSetJoystickAxesForPadNumber(ucPadNumber, hJoystickAxeX, hJoystickAxeY);
		}
		break;
	default:
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInitKeyBoardDirections(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    struct IPT_tdstEntryElement_* hKeyUp;
    struct IPT_tdstEntryElement_* hKeyDown;
    struct IPT_tdstEntryElement_* hKeyLeft;
    struct IPT_tdstEntryElement_* hKeyRight;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyUp = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyDown = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyLeft = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hKeyRight = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyboardAxesForPadNumber(ucPadNumber, hKeyLeft, hKeyRight, hKeyUp, hKeyDown, (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stInitKeyBoardPadButton(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    unsigned char ucButtonNumber;
    struct IPT_tdstEntryElement_* hPadButton;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucButtonNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucButtonNumber > 16) ucButtonNumber = 0;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hPadButton = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    IPT_fn_vSetKeyAndPadButtonForPadNumber(ucPadNumber, ucButtonNumber, hPadButton, stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetCenterPosition(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    unsigned char ucPadNumber;
    struct IPT_tdstEntryElement_* hJoystickAxeX;
    struct IPT_tdstEntryElement_* hJoystickAxeY;
    signed char cJoystickXmin;
    signed char cJoystickXmax;
    signed char cJoystickYmin;
    signed char cJoystickYmax;
    signed char cJoystickXcenter;
    signed char cJoystickYcenter;
    int lX;
    int lY;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)((stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
    if (ucPadNumber > 15) ucPadNumber = 0;
    IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
    IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
    IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
    lX = hJoystickAxeX ? MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeX)) : 0;
    lY = hJoystickAxeY ? MTH_M_xRealToLong(IPT_fn_xGetAnalogicValue(hJoystickAxeY)) : 0;
    cJoystickXcenter = (signed char)lX;
    cJoystickYcenter = (signed char)lY;
    if (cJoystickXcenter >= cJoystickXmax) cJoystickXmax = cJoystickXcenter + 1;
    if (cJoystickXcenter <= cJoystickXmin) cJoystickXmin = cJoystickXcenter - 1;
    if (cJoystickYcenter >= cJoystickYmax) cJoystickYmax = cJoystickYcenter + 1;
    if (cJoystickYcenter <= cJoystickYmin) cJoystickYmin = cJoystickYcenter - 1;
    IPT_fn_vSetCenterForPadNumber(ucPadNumber, cJoystickXcenter, cJoystickYcenter);
    IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
    IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
    return p_stTree;
}

struct tdstNodeInterpret_ *fn_p_stSetMaximalValues(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucPadNumber;
	struct IPT_tdstEntryElement_ *hJoystickAxeX, *hJoystickAxeY;
	signed char cJoystickXmin, cJoystickXmax, cJoystickYmin, cJoystickYmax;
	long lX, lY;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	IPT_fn_vGetJoystickAxesForPadNumber(ucPadNumber, &hJoystickAxeX, &hJoystickAxeY);
	IPT_fn_vGetMinMaxAxeXForPadNumber(ucPadNumber, &cJoystickXmin, &cJoystickXmax);
	IPT_fn_vGetMinMaxAxeYForPadNumber(ucPadNumber, &cJoystickYmin, &cJoystickYmax);
	lX = hJoystickAxeX != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeX) : 0;
	lY = hJoystickAxeY != NULL ? (long)IPT_fn_xGetAnalogicValue(hJoystickAxeY) : 0;
	if ((short)lY > cJoystickYmax)
		cJoystickYmax = (signed char)lY;
	else if ((short)lY < cJoystickYmin)
		cJoystickYmin = (signed char)lY;
	if ((short)lX > cJoystickXmax)
		cJoystickXmax = (signed char)lX;
	else if ((short)lX < cJoystickXmin)
		cJoystickXmin = (signed char)lX;
	IPT_fn_vSetMinMaxAxeXForPadNumber(ucPadNumber, cJoystickXmin, cJoystickXmax);
	IPT_fn_vSetMinMaxAxeYForPadNumber(ucPadNumber, cJoystickYmin, cJoystickYmax);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_InputProcedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct IPT_tdstEntryElement_* IPT_xHandle;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stParam;

    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_PAD2_SetLongDescValue:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_xHandle = (struct IPT_tdstEntryElement_*)stParam.uDummy.uParam.lValue;
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        IPT_fn_vSetUniqueValueForHandle(IPT_xHandle, stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_st_PAD2_Procedure(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    unsigned char ucPadNumber;
    struct MTH3D_tdstVector_ stVector = { 0.0f, 0.0f, 0.0f };
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ucPadNumber = (unsigned char)stParam.uDummy.uParam.lValue;
    if (ucPadNumber > 15) ucPadNumber = 0;
    switch ((int)eProcedureId) {
    case eProc_PAD2_SetGlobalVector:
        MTH3D_M_vCopyVector(&stVector, &stParam.uDummy.uParam.stVectorValue);
        IPT_fn_vSetGlobalVectorForPadNumber(ucPadNumber, &stVector);
        break;
    case eProc_PAD2_SetHorizontalAxis:
        IPT_fn_vSetHAxisForPadNumber(ucPadNumber, (short)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetVerticalAxis:
        IPT_fn_vSetVAxisForPadNumber(ucPadNumber, (short)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetAnalogForce:
        IPT_fn_vSetAnalogForceForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetTrueAnalogForce:
        IPT_fn_vSetTrueAnalogForceForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetRotationAngle:
        IPT_fn_vSetRotationAngleForPadNumber(ucPadNumber, (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue);
        break;
    case eProc_PAD2_SetPadSector:
        IPT_fn_vSetSectorForPadNumber(ucPadNumber, stParam.uDummy.uParam.lValue);
        break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSelectDriver(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stSelectResolution(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stSetBooleanInArray(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_			stParam;
	enum tdeProcedureId_		eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
	unsigned char				ucArrayId;
	unsigned long				ulIndex;
	ACP_tdxBool					bState;
	struct AI_tdstMind_ *				p_stMind;

  M_vEvalNextVarId(p_stMind, ucArrayId);

	M_EvalNextParameter(&stParam);
	ulIndex = M_GetSetParam_lValue(&stParam);
	ulIndex--;

	M_EvalNextParameter(&stParam);
	bState = (M_GetSetParam_lValue(&stParam) ? TRUE : FALSE);

	switch(eProcedureId)
	{
	case eProc_SetBooleanInArray:
		{
			unsigned long	ulPos		= (ulIndex >> 5);
			unsigned long	ulBit		= (ulIndex & 31);

			if( fn_ucGetDsgVar(ucArrayId , (unsigned char)ulPos , p_stMind , &stParam) == C_VALID_GET )
			{
				unsigned ulValue = M_GetSetParam_lValue(&stParam);
				if(bState)
				{
					ulValue |= (1 << ulBit);
				}
				else
				{
					ulValue &= ~(1 << ulBit);
				}

				M_Full_GetSetParam_Integer(&stParam , ulValue);

				ucArrayId = fn_ucSetDsgVar(ucArrayId , (unsigned char)ulPos , p_stMind , &stParam);
			}
			break;
		}

	default:

		M_AIFatalError(E_uwAIFatalNotValidProcedure);
		break;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetDefaultFormatCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_		stParam;
    MTH_tdxReal			xCharWidth;
    MTH_tdxReal			xLineHeight;
    MTH_tdxReal			xCharZoom;

    M_EvalNextParameter( &stParam );
    xCharWidth = M_GetSetParam_xValue(&stParam );

    M_EvalNextParameter( &stParam );
    xLineHeight = M_GetSetParam_xValue(&stParam );

    M_EvalNextParameter( &stParam );
    xCharZoom = M_GetSetParam_xValue(&stParam );

    TFMT_vSetDefaultValuesCharacter(xCharWidth, xLineHeight,  xCharZoom);

    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stChangeBrightness(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    GLI_fn_vSetBrightness(stParam.uDummy.uParam.lValue);
    return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSetVideoOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    return fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
}

struct tdstNodeInterpret_* fn_p_stTemporalChangeSighting(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	struct HIE_tdstSuperObject_* hNewSuperObjPerso;
	struct MTH3D_tdstVector_ stVect;
	struct MTH3D_tdstVector_ stXvect;
	struct MTH3D_tdstVector_ stYvect;
	struct MTH3D_tdstVector_ stZvect;
	struct MTH3D_tdstVector_ stTmpV1;
	MTH_tdxReal xValue;
	MTH_tdxReal xScalar;
	MTH_tdxReal xTmp;
	MS_tdxHandleToDynam hDynam;
	unsigned long ulCurrentBits;
	struct MAT_tdstTransformation_* hMatrix;
	struct MTH3D_tdstVector_ stTmpV0;
	struct MTH3D_tdstVector_ stT;
	enum tdeProcedureId_ eProcedureId = M_eProcedureIdInterpret(p_stTree - 1);

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hNewSuperObjPerso);
	hMatrix = hNewSuperObjPerso->hGlobalMatrix;
	hDynam = M_GetMSHandle(hNewSuperObjPerso, Dynam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	stVect = M_GetSetParam_stVectorValue(&stParam);
	p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
	xValue = M_GetSetParam_xValue(&stParam);
	MAT_fn_vGetRotationVectorBaseJ(hMatrix, &stTmpV1);
	MTH3D_M_vNegVector(&stTmpV0, &stTmpV1);
	MTH3D_M_vSetBaseKVector(&stZvect);
	xValue = 1.0f - xValue;
	if (MTH_M_bEqualZero(xValue))
		xScalar = xValue;
	else
	{
		switch (MTH_M_xRealToLong((float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / (g_stEngineStructure.stEngineTimer.xFrameLength * 1000.0f) + 0.5f))
		{
		case 1:
			xScalar = xValue;
			break;
		case 2:
			xScalar = xValue * xValue;
			break;
		case 3:
			xScalar = xValue * xValue * xValue;
			break;
		case 4:
			xTmp = xValue * xValue;
			xScalar = xTmp * xTmp;
			break;
		case 5:
			xTmp = xValue * xValue;
			xScalar = xTmp * xTmp * xValue;
			break;
		default:
			xTmp = xValue * xValue * xValue;
			xScalar = xTmp * xTmp;
			break;
		}
	}
	MTH3D_M_vSubVector(&stT, &stTmpV0, &stVect);
	MTH3D_M_vMulScalarVector(&stT, xScalar, &stT);
	MTH3D_M_vAddVector(&stYvect, &stT, &stVect);
	stYvect.xZ = 0.0f;
	MTH3D_M_vQuickNormalizeVector(&stYvect, &stYvect);
	stXvect.xZ = 0.0f;
	stXvect.xY = stYvect.xX;
	stYvect.xX = MTH_M_xNeg(stYvect.xX);
	stYvect.xY = MTH_M_xNeg(stYvect.xY);
	stXvect.xX = stYvect.xY;
	MAT_fn_vSetRotationVectors(hMatrix, &stXvect, &stYvect, &stZvect);
	HIE_fn_vValidateGlobalMatrix(hNewSuperObjPerso);
	HIE_fn_vComputeNewRelativeMatrix(hNewSuperObjPerso);
	if (hNewSuperObjPerso->ulTypeOfLinkedObject != 2 || (((ulCurrentBits = fn_ulStandardGameGetCustomBitsSO(hNewSuperObjPerso)) & GAM_C_CustBitNeedModuleMatrices) && (!hDynam || (ulCurrentBits & GAM_C_CustBitNoMechanic))))
		HIE_fn_vRefreshHierarchy(hNewSuperObjPerso);
	if (hDynam && fn_p_stDynamGetDynamics(hDynam))
		MEC_vImposeRotationMatrix(fn_p_stDynamGetDynamics(hDynam), hMatrix);
	return p_stTree;
}

struct tdstNodeInterpret_* fn_p_stSHWSetShadowMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stParam;
    enum tdeProcedureId_ eProcedureId;
    struct tdstNodeInterpret_* p_stResult;
    eProcedureId = p_stTree[-1].uDummy.uId.eProcedureId;
    switch (eProcedureId) {
    case eProc_SetModifierModeNormal:
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeLight:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    case eProc_SetModifierModeRGB:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        p_stResult = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
        break;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
    return p_stResult;
}

struct tdstNodeInterpret_* fn_p_stSetAnalogJoystickAxes2(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
	struct tdstGetSetParam_ stParam;
	unsigned char ucPadNumber;
	struct IPT_tdstEntryElement_ *hJoystickAxeX, *hJoystickAxeY, *hJoystickAxeZ;

	M_EvalNextParameter(&stParam);
	ucPadNumber = (unsigned char)(M_GetSetParam_Type(&stParam) == E_vt_Float ? M_GetSetParam_xValue(&stParam) : (float)M_GetSetParam_lValue(&stParam));
	if (ucPadNumber > 15)
		ucPadNumber = 0;
	M_EvalNextParameter(&stParam);
	hJoystickAxeX = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeY = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	hJoystickAxeZ = (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam);
	M_EvalNextParameter(&stParam);
	IPT_fn_vSetJoystickAxesForPadNumber2(ucPadNumber, hJoystickAxeX, hJoystickAxeY, hJoystickAxeZ, (struct IPT_tdstEntryElement_*)M_GetSetParam_lValue(&stParam));
	return p_stTree;
}
