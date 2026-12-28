#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "PLD.h"
#include "POS.h"

struct CAM_tdstCameraConstants_ CAM_g_stCopyCameraConstants;
struct CAM_tdstCameraConstants_ CAM_g_stCameraConstants;

#define CAM_PROC_FP_HELPERS

#define CAM_M_vCopyWords(_d, _s) \
    { \
        int _iZ, _iY, _iX; \
        _iX = ((int*)(_s))[0]; \
        _iY = ((int*)(_s))[1]; \
        _iZ = ((int*)(_s))[2]; \
        ((int*)(_d))[2] = _iZ; \
        ((int*)(_d))[0] = _iX; \
        ((int*)(_d))[1] = _iY; \
    }

static __inline void MTH4D_fn_vCopy3DTo4DVector(struct MTH4D_tdstVector_* _p_stDest, struct MTH3D_tdstVector_* _p_stVector)
{
    MTH3D_M_vCopyVector((struct MTH3D_tdstVector_ *)_p_stDest, _p_stVector);
    _p_stDest->xW = 1.0f;
}

#define min(a,b)            (((a) < (b)) ? (a) : (b))
__inline float CAM_xAbs(float _xValue)
{
    float _xResult;
    _xResult = (float)fabs((double)(_xValue));
    return _xResult;
}

struct tdstNodeInterpret_ *CAM_fn_p_stUpdatePosition(
    struct HIE_tdstSuperObject_ *_hSuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
    struct tdstCineinfo_      *hCineinfo;
    struct CAM_tdstUpdateCamera_        stStruct;
    struct tdstDynam_         *h_Dynam;
    struct DNM_stDynamics            *p_stDynamics;

    enum tdeProcedureId_        eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct HIE_tdstSuperObject_         *hNewSuperObjPerso;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), _hSuperObjPerso, &hNewSuperObjPerso);

    hCineinfo = M_GetMSHandle(hNewSuperObjPerso, Cineinfo);

    CAM_fn_vSetLightComputation(hCineinfo, FALSE);

    CAM_fn_vSetCineinfoWorkFromCurrent(hCineinfo);
    CAM_fn_vInitCameraStructure(hNewSuperObjPerso,&stStruct);

    CAM_fn_vUpdateTargetPosition(hCineinfo);

    if( ((h_Dynam = M_GetMSHandle(stStruct.hCineinfoWork->hSuperObjectTargeted, Dynam)) == NULL) ||
        ((p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam)) == NULL)  )
    {
        return(p_stTree);
    }

    if (!DNM_M_bDynamicsIsInit(p_stDynamics))
        MEC_fn_vUpdateSpeed (stStruct.hCineinfoWork->hSuperObjectTargeted);

    if (!hCineinfo->bCanDoBestPos && DNM_M_bDynamicsIsActorMove(p_stDynamics))
    {
        hCineinfo->bCanDoBestPos = TRUE;
    }

    if (!MTH3D_M_bIsNullVector(MTH_M_p_stMoveGetLinear(DNM_M_p_stReportGetAbsoluteCurrPosition(DNM_M_p_stDynamicsGetReport(p_stDynamics)))))
    {
        CAM_fn_vRemindSpeed(hCineinfo,DNM_M_p_stReportGetAbsoluteCurrSpeed(DNM_M_p_stDynamicsGetReport(p_stDynamics)));
        CAM_fn_vRemindPos(stStruct.hCineinfo,DNM_M_p_stReportGetAbsoluteCurrPosition(DNM_M_p_stDynamicsGetReport(p_stDynamics)));
        CAM_fn_vRemindTime(stStruct.hCineinfo,M_xGetUsefulDeltaTimeInSeconds(g_stEngineStructure.stEngineTimer));
    }

    CAM_fn_vUpdateGeneralCamera(&stStruct);

    CAM_fn_vSendParametersToParsing(&stStruct);

    hCineinfo->ucVolIAFlags = 0;

    return (p_stTree);
}

void CAM_fn_vChangeARealParameter(struct tdstCineinfo_* _hCineInfo, float* _p_xInitialValue, float* _p_xCurrentValue, float* _p_xVisibilityValue, float* _p_xWorkValue, int _lTypeOfChange, int _lChangingMode, float _xValue)
{
    float xActualValue = 0.0f;

    if (_lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
        _p_xCurrentValue = _p_xWorkValue;
    }
    switch (_lChangingMode)
    {
    case -1:
        xActualValue = *_p_xInitialValue;
        break;
    case 0:
        if (_hCineInfo->ucVolIAFlags & 1)
            xActualValue = *_p_xWorkValue + _xValue;
        else
            xActualValue = *_p_xCurrentValue + _xValue;
        break;
    case 1:
        xActualValue = _xValue;
        break;
    }
    *_p_xCurrentValue = xActualValue;
    if (_lTypeOfChange != 1)
    {
        *_p_xVisibilityValue = xActualValue;
        *_p_xWorkValue = xActualValue;
    }
}

void CAM_fn_vActivateCamera(struct tdstCineinfo_* _hCineInfo, int _lTypeOfChange, ACP_tdxBool _bActive)
{
    struct tdstInternalStructurCineinfo_* hCineInfoTest;
    struct tdstInternalStructurCineinfo_* param0;

    if (_lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
        param0 = _hCineInfo->hWork;
        hCineInfoTest = param0;
    }
    else
    {
        param0 = _hCineInfo->hCurrent;
        if (_hCineInfo->ucVolIAFlags & 1)
            hCineInfoTest = _hCineInfo->hWork;
        else
            hCineInfoTest = param0;
    }

    if (hCineInfoTest->bIsActive != _bActive)
    {
        param0->bIsActive = _bActive;
        if (_bActive == 0)
            param0->eTypeOfViewport = CAM_e_NoViewport;

        if (_lTypeOfChange != 1)
        {
            if (_bActive == 0)
            {
                _hCineInfo->hVisibility->eTypeOfViewport = CAM_e_NoViewport;
                _hCineInfo->hWork->eTypeOfViewport = CAM_e_NoViewport;
            }
            _hCineInfo->hVisibility->bIsActive = _bActive;
            _hCineInfo->hWork->bIsActive = _bActive;
        }
    }
}

void CAM_fn_vChangeAVectorParameter
(
	struct tdstCineinfo_*		_hCineInfo,
	struct MTH3D_tdstVector_			*_p_stInitialValue,
	struct MTH3D_tdstVector_			*_p_stCurrentValue,
	struct MTH3D_tdstVector_			*_p_stVisibilityValue,
	struct MTH3D_tdstVector_			*_p_stWorkValue,
	long						_lTypeOfChange,
	long						_lChangingMode,
	struct MTH3D_tdstVector_			*_p_stValue
)
{

	struct MTH3D_tdstVector_	stActualValue;

	MTH3D_M_vNullVector(&stActualValue);

	if (_lTypeOfChange == 1)
	{
		CAM_fn_vSetCineinfoWorkFromCurrent(_hCineInfo);
		_p_stCurrentValue = _p_stWorkValue;
	}

	switch(_lChangingMode)
	{
	case -1:
		MTH3D_M_vCopyVector(&stActualValue, _p_stInitialValue);
		break;
	case 0:
		if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
		{
			MTH3D_M_vAddVector(&stActualValue, _p_stWorkValue, _p_stValue);
		}
		else
		{
			MTH3D_M_vAddVector(&stActualValue, _p_stCurrentValue, _p_stValue);
		}
		break;
	case 1:
		MTH3D_M_vCopyVector(&stActualValue, _p_stValue);
		break;
	}

	MTH3D_M_vCopyVector(_p_stCurrentValue, &stActualValue);

	if (_lTypeOfChange != 1)
	{
		MTH3D_M_vCopyVector(_p_stVisibilityValue, &stActualValue);
		MTH3D_M_vCopyVector(_p_stWorkValue, &stActualValue);
	}
}

struct tdstNodeInterpret_* CAM_fn_p_stChangeVectorParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    int lChangingMode;
    int lTypeOfChange;
    struct tdstGetSetParam_ stValue;
    struct MTH3D_tdstVector_* p_stValue;
    struct MTH3D_tdstVector_* p_stInitialValue;
    struct MTH3D_tdstVector_* p_stCurrentValue;
    struct MTH3D_tdstVector_* p_stVisibilityValue;
    struct MTH3D_tdstVector_* p_stWorkValue;
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    p_stValue = (struct MTH3D_tdstVector_*)&stValue;

    switch (eProcedureId)
    {
    case eProc_Cam_ChangeShiftTarget:
        p_stInitialValue = &hCineInfo->hInit->stShiftTarget;
        p_stCurrentValue = &hCineInfo->hCurrent->stShiftTarget;
        p_stVisibilityValue = &hCineInfo->hVisibility->stShiftTarget;
        p_stWorkValue = &hCineInfo->hWork->stShiftTarget;
        break;
    case eProc_Cam_ChangeShiftPos:
        p_stInitialValue = &hCineInfo->hInit->stShiftPos;
        p_stCurrentValue = &hCineInfo->hCurrent->stShiftPos;
        p_stVisibilityValue = &hCineInfo->hVisibility->stShiftPos;
        p_stWorkValue = &hCineInfo->hWork->stShiftPos;
        break;
    default:
        return p_stTree;
    }
    CAM_fn_vChangeAVectorParameter(hCineInfo, p_stInitialValue, p_stCurrentValue, p_stVisibilityValue, p_stWorkValue, lTypeOfChange, lChangingMode, p_stValue);

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stChangeRealParameter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    float xValue;
    int lChangingMode;
    int lTypeOfChange;
    struct tdstGetSetParam_ stValue;
    float* p_xInitialValue;
    float* p_xCurrentValue;
    float* p_xVisibilityValue;
    float* p_xWorkValue;
    enum tdeProcedureId_ eProcedureId;

    p_xInitialValue = NULL;
    p_xCurrentValue = NULL;
    p_xVisibilityValue = NULL;
    p_xWorkValue = NULL;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xValue = stValue.uDummy.uParam.xValue;
    switch ((int)eProcedureId)
    {
    case 0x23c:
        p_xInitialValue = &hCineInfo->hInit->xDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMin;
        p_xWorkValue = &hCineInfo->hWork->xDistMin;
        break;
    case 0x23d:
        p_xInitialValue = &hCineInfo->hInit->xDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xDistMax;
        p_xWorkValue = &hCineInfo->hWork->xDistMax;
        break;
    case 0x23e:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMin;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMin;
        break;
    case 0x23f:
        p_xInitialValue = &hCineInfo->hInit->xBoundDistMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xBoundDistMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xBoundDistMax;
        p_xWorkValue = &hCineInfo->hWork->xBoundDistMax;
        break;
    case 0x240:
        p_xInitialValue = &hCineInfo->hInit->xAngleAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleAlpha;
        break;
    case 0x241:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftAlpha;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftAlpha;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftAlpha;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftAlpha;
        break;
    case 0x242:
        p_xInitialValue = &hCineInfo->hInit->xAngleTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleTheta;
        break;
    case 0x243:
        p_xInitialValue = &hCineInfo->hInit->xAngleShiftTheta;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngleShiftTheta;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngleShiftTheta;
        p_xWorkValue = &hCineInfo->hWork->xAngleShiftTheta;
        break;
    case 0x244:
        p_xInitialValue = &hCineInfo->hInit->xLinearSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearSpeed;
        break;
    case 0x245:
        p_xInitialValue = &hCineInfo->hInit->xLinearIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearIncreaseSpeed;
        break;
    case 0x246:
        p_xInitialValue = &hCineInfo->hInit->xLinearDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xLinearDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xLinearDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xLinearDecreaseSpeed;
        break;
    case 0x247:
        p_xInitialValue = &hCineInfo->hInit->xAngularSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularSpeed;
        break;
    case 0x248:
        p_xInitialValue = &hCineInfo->hInit->xAngularIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularIncreaseSpeed;
        break;
    case 0x249:
        p_xInitialValue = &hCineInfo->hInit->xAngularDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xAngularDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xAngularDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xAngularDecreaseSpeed;
        break;
    case 0x24a:
        p_xInitialValue = &hCineInfo->hInit->xTargetSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetSpeed;
        break;
    case 0x24b:
        p_xInitialValue = &hCineInfo->hInit->xTargetIncreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetIncreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetIncreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetIncreaseSpeed;
        break;
    case 0x24c:
        p_xInitialValue = &hCineInfo->hInit->xTargetDecreaseSpeed;
        p_xCurrentValue = &hCineInfo->hCurrent->xTargetDecreaseSpeed;
        p_xVisibilityValue = &hCineInfo->hVisibility->xTargetDecreaseSpeed;
        p_xWorkValue = &hCineInfo->hWork->xTargetDecreaseSpeed;
        break;
    case 0x24d:
        p_xInitialValue = &hCineInfo->hInit->xFocal;
        p_xCurrentValue = &hCineInfo->hCurrent->xFocal;
        p_xVisibilityValue = &hCineInfo->hVisibility->xFocal;
        p_xWorkValue = &hCineInfo->hWork->xFocal;
        break;
    case 0x24e:
        p_xInitialValue = &hCineInfo->hInit->xZMin;
        p_xCurrentValue = &hCineInfo->hCurrent->xZMin;
        p_xVisibilityValue = &hCineInfo->hVisibility->xZMin;
        p_xWorkValue = &hCineInfo->hWork->xZMin;
        break;
    case 0x24f:
        p_xInitialValue = &hCineInfo->hInit->xZMax;
        p_xCurrentValue = &hCineInfo->hCurrent->xZMax;
        p_xVisibilityValue = &hCineInfo->hVisibility->xZMax;
        p_xWorkValue = &hCineInfo->hWork->xZMax;
        break;
    }
    CAM_fn_vChangeARealParameter(hCineInfo, p_xInitialValue, p_xCurrentValue, p_xVisibilityValue, p_xWorkValue, lTypeOfChange, lChangingMode, xValue);
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stChangeTgtPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct tdstInternalStructurCineinfo_* hCineInfoCurrent;
    struct HIE_tdstSuperObject_* hCamera;
    struct HIE_tdstSuperObject_* hNewSuperObjectTargeted;
    int lChangingMode;
    int lTypeOfChange;
    struct tdstGetSetParam_ stValue;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hNewSuperObjectTargeted = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);

    if (lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(hCineInfo);
        hCineInfoCurrent = hCineInfo->hWork;
    }
    else
    {
        hCineInfoCurrent = hCineInfo->hCurrent;
    }

    switch (lChangingMode)
    {
    case -1:
        hNewSuperObjectTargeted = hCineInfo->hInit->hSuperObjectTargeted;
        break;

    case 0:
        hNewSuperObjectTargeted = NULL;
        break;

    case 1:
        break;
    }

    hCineInfoCurrent->hSuperObjectTargeted = hNewSuperObjectTargeted;
    if (lTypeOfChange != 1)
    {
        hCineInfo->hVisibility->hSuperObjectTargeted = hNewSuperObjectTargeted;
        hCineInfo->hWork->hSuperObjectTargeted = hNewSuperObjectTargeted;
    }

    CAM_fn_vUpdateTargetPosition(hCineInfo);

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stChangeSecondTgtPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    float xRatio;
    struct tdstInternalStructurCineinfo_* hCineInfoCurrent;
    struct HIE_tdstSuperObject_* hNewSuperObjectTargeted;
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstGetSetParam_ stValue;
    int lChangingMode;
    int lTypeOfChange;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hNewSuperObjectTargeted = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    xRatio = stValue.uDummy.uParam.xValue;
    if (hCineInfo->ucPerIAFlags & 2)
    {
        CAM_fn_vSetCineinfoCurrentFromVisibility(hCineInfo);
        if (hCineInfo->ucVolIAFlags & 1)
            CAM_fn_vSetCineinfoWorkFromVisibility(hCineInfo);
    }
    if (lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(hCineInfo);
        hCineInfoCurrent = hCineInfo->hWork;
    }
    else
    {
        hCineInfoCurrent = hCineInfo->hCurrent;
    }
    switch (lChangingMode)
    {
    case -1:
        hNewSuperObjectTargeted = hCineInfo->hInit->hSuperObjectTargeted;
        break;
    case 0:
        hNewSuperObjectTargeted = NULL;
        break;
    case 1:
        break;
    }
    hCineInfoCurrent->hSecondSuperObjectTargeted = hNewSuperObjectTargeted;
    if (lTypeOfChange != 1)
    {
        hCineInfo->hVisibility->hSecondSuperObjectTargeted = hNewSuperObjectTargeted;
        hCineInfo->hWork->hSecondSuperObjectTargeted = hNewSuperObjectTargeted;
    }
    hCineInfo->xApexRatio = xRatio;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stChangeChannel(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct tdstInternalStructurCineinfo_* hCineInfoCurrent;
    int lChangingMode;
    int lTypeOfChange;
    char cChannelNumber;
    struct tdstGetSetParam_ stValue;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    cChannelNumber = stValue.uDummy.uParam.cValue;
    if (lTypeOfChange == 1)
    {
        CAM_fn_vSetCineinfoWorkFromCurrent(hCineInfo);
        hCineInfoCurrent = hCineInfo->hWork;
    }
    else
    {
        hCineInfoCurrent = hCineInfo->hCurrent;
    }
    switch (lChangingMode)
    {
    case -1:
        cChannelNumber = hCineInfo->hInit->cChannel;
        break;
    case 0:
        cChannelNumber = -1;
        break;
    case 1:
        break;
    }
    hCineInfoCurrent->cChannel = cChannelNumber;
    if (lTypeOfChange != 1)
    {
        hCineInfo->hVisibility->cChannel = cChannelNumber;
        hCineInfo->hWork->cChannel = cChannelNumber;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl CAM_fn_p_stActivate(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{

    struct tdstCineinfo_*  hCineInfo;
    struct HIE_tdstSuperObject_    *hCamera;
    struct tdstGetSetParam_      stValue;
    ACP_tdxBool             bActive;
    long                    lTypeOfChange;
    long                    lValue;
    enum tdeProcedureId_    eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

    M_EvalNextParameter(&stValue);
    lTypeOfChange = M_GetSetParam_lValue(&stValue);

    M_EvalNextParameter(&stValue);
    lValue = M_GetSetParam_lValue(&stValue);
    if(lValue == 0)
        bActive = FALSE;
    else
        bActive = TRUE;

    CAM_fn_vActivateCamera(hCineInfo, lTypeOfChange, bActive);

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stAssociateViewport(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    int lViewport;
    int lDeactived;
    struct tdstCineinfo_* hNewCineInfo;
    struct tdstCineinfo_* hOldCineInfo;
    struct HIE_tdstSuperObject_* hNewCamera;
    struct HIE_tdstSuperObject_* hOldCamera;

    hNewCineInfo = NULL;
    hOldCineInfo = NULL;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lViewport = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lDeactived = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    hNewCamera = fn_h_StandardGameGetSuperObject(stValue.uDummy.uParam.p_stEngObjValue->h_StandardGame);
    hOldCamera = CAM_fn_hGetActiveCamera(lViewport);
    if (hNewCamera == hOldCamera)
        return p_stTree;
    if ((lViewport > CAM_Nb_Viewport) || (lViewport == CAM_e_NoViewport))
        return p_stTree;
    {
        if (hNewCamera != NULL)
            hNewCineInfo = hNewCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (hOldCamera != NULL)
            hOldCineInfo = hOldCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
        if (hNewCamera != NULL)
        {
            CAM_fn_vActivateCamera(hNewCineInfo, 0, 1);
            hNewCineInfo->hWork->eTypeOfViewport = lViewport;
            CAM_fn_vAssignCameraToAViewport(lViewport, hNewCamera);
            hNewCineInfo->hCurrent->eTypeOfViewport = lViewport;
            hNewCineInfo->hVisibility->eTypeOfViewport = lViewport;
            GAM_fn_vChangeCharacterForMicro(hNewCamera);
        }
        if (hOldCamera != NULL)
        {
            if (g_stEngineStructure.h_StdCamCaracter != hOldCamera)
            {
                if (lDeactived == 1)
                    CAM_fn_vActivateCamera(hOldCineInfo, 0, 0);
                hOldCineInfo->hCurrent->eTypeOfViewport = -1;
                hOldCineInfo->hVisibility->eTypeOfViewport = -1;
                hOldCineInfo->hWork->eTypeOfViewport = -1;
            }
        }
    }
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stSetIAFlags(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    int lTypeOfChange;
    int lChangingMode;
    unsigned short uwFlag;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stValue;

    uwFlag = 0;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    switch (eProcedureId)
    {
    case 0x255:
        uwFlag = hCineInfo->hInit->uwIAFlags;
        break;
    case 0x256:
        uwFlag = 0x1;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x1)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x257:
        uwFlag = 0x2;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x2)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x258:
        uwFlag = 0x4;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x4)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x259:
        uwFlag = 0x8;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x8)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x25a:
        uwFlag = 0x10;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x10)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x25b:
        uwFlag = 0x20;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x20)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x25c:
        uwFlag = 0x40;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x40)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x25d:
        uwFlag = 0x80;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwIAFlags & 0x80)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwIAFlags, &hCineInfo->hVisibility->uwIAFlags, &hCineInfo->hWork->uwIAFlags, lTypeOfChange, lChangingMode, uwFlag);
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stSetDNMFlags(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    int lTypeOfChange;
    int lChangingMode;
    unsigned short uwFlag;
    enum tdeProcedureId_ eProcedureId;
    struct tdstGetSetParam_ stValue;

    uwFlag = 0;
    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lTypeOfChange = stValue.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    lChangingMode = stValue.uDummy.uParam.lValue;
    switch (eProcedureId)
    {
    case 0x25e:
        uwFlag = hCineInfo->hInit->uwDNMFlags;
        break;
    case 0x25f:
        uwFlag = 0x1;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x1)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x260:
        uwFlag = 0x2;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x2)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x261:
        uwFlag = 0x4;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x4)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x262:
        uwFlag = 0x8;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x8)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x263:
        uwFlag = 0x10;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x10)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x264:
        uwFlag = 0x20;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x20)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x265:
        uwFlag = 0x80;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x80)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x266:
        uwFlag = 0x40;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x40)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    case 0x267:
        uwFlag = 0x100;
        if (lChangingMode == -1)
        {
            if (hCineInfo->hInit->uwDNMFlags & 0x100)
                lChangingMode = 1;
            else
                lChangingMode = 0;
        }
        break;
    }
    CAM_fn_vSetResetInternalFlag(hCineInfo, &hCineInfo->hCurrent->uwDNMFlags, &hCineInfo->hVisibility->uwDNMFlags, &hCineInfo->hWork->uwDNMFlags, lTypeOfChange, lChangingMode, uwFlag);
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stShowInfo(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstGetSetParam_ stValue;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    switch (stValue.uDummy.uParam.lValue)
    {
    case 0: hCineInfo->ucPerIAFlags &= 0xFE; break;
    case 1: hCineInfo->ucPerIAFlags |= 1; break;
    }
    return p_stTree;
}

struct tdstNodeInterpret_ *__cdecl CAM_fn_p_stChangeConstants(struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{

    struct tdstCineinfo_*		hCineInfo;
	struct HIE_tdstSuperObject_			*hCamera;
	register long				lMode;
	MTH_tdxReal					xVal;

	struct tdstGetSetParam_			stValue;
    enum tdeProcedureId_		eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    int iValue;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hCamera);

	M_EvalNextParameter(&stValue);
	lMode = M_GetSetParam_lValue(&stValue);

	M_EvalNextParameter(&stValue);
	xVal = M_GetSetParam_xValue(&stValue);

	if (lMode == 39)
	{
		hCineInfo = M_GetMSHandle(hCamera, Cineinfo);
		iValue = MTH_M_xRealToLong(xVal);
		if(iValue & 0x0002)
		{
			hCineInfo->ucVolIAFlags &= ~(C_VolIAFlags_CurrentAlreadyCopiedInWork);
			CAM_g_stCameraConstants.wFlags &= ~iValue;
			return p_stTree;
		}
		else
		{
			CAM_g_stCameraConstants.wFlags |= iValue;
			return p_stTree;
		}
	}

	if (lMode < 17)
	{

		*( ((MTH_tdxReal*)(&CAM_g_stCameraConstants.xRayCameraSphereToGo1)) + (lMode-1)) = xVal;
		return p_stTree;
	}
	if (lMode < 23)
	{

		iValue = MTH_M_xRealToLong(xVal);
		*( ((short*)(&CAM_g_stCameraConstants.xNumRayCameraCanGo)) + (lMode-17)) = ((short)iValue);
		return p_stTree;
	}
	if (lMode < 30)
	{

		return p_stTree;
	}
	if (lMode < 39)
	{

		*( ((MTH_tdxReal*)(&CAM_g_stCameraConstants.xDynSpeed_LinearFactNorm)) + (lMode-30)) = xVal;
		return p_stTree;
	}
	if (lMode == 40)
	{

		iValue = MTH_M_xRealToLong(xVal);
		CAM_g_stCameraConstants.wFlags &= ~((short) iValue);
		return p_stTree;
	}
	if (lMode < 44)
	{

		*( ((MTH_tdxReal*)(&CAM_g_stCameraConstants.xBaseCutAngle)) + (lMode-41)) = xVal;
		return p_stTree;
	}
	if (lMode == 44)
	{
		hCineInfo = M_GetMSHandle(hCamera, Cineinfo);
		hCineInfo -> bCanDoBestPos = xVal ? TRUE : FALSE;
		return p_stTree;
	}
	return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stConstants(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    enum tdeProcedureId_ eProcedureId;

    eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;
    switch (eProcedureId)
    {
    case eProc_Cam_SaveConstants:
        CAM_memcpy(&CAM_g_stCopyCameraConstants, &CAM_g_stCameraConstants, sizeof(struct CAM_tdstCameraConstants_));
        break;
    case eProc_Cam_RestoreConstants:
        CAM_memcpy(&CAM_g_stCameraConstants, &CAM_g_stCopyCameraConstants, sizeof(struct CAM_tdstCameraConstants_));
        break;
    }

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stSetForce(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_          *hCineInfo;
    struct HIE_tdstSuperObject_             *hCamera;
    long                            lChangingMode;
    long                            lTypeOfChange;
    struct tdstGetSetParam_              stValue;
    unsigned short                  uwFlag = 0;
    enum tdeProcedureId_            eProcedureId = M_eProcedureIdInterpret(p_stTree-1);
    struct MTH3D_tdstVector_                *p_stValue, stTempVector;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

    M_EvalNextParameter(&stValue);
    lTypeOfChange = M_GetSetParam_lValue(&stValue);

    M_EvalNextParameter(&stValue);
    lChangingMode = M_GetSetParam_lValue(&stValue);

    M_EvalNextParameter(&stValue);
    p_stValue = &M_GetSetParam_stVertexValue(&stValue);
    MTH3D_M_vCopyVector(&stTempVector, p_stValue);

    switch (eProcedureId)
    {
        case eProc_Cam_ForceTarget:

            if(lChangingMode == 1)
            {
                MTH3D_M_vCopyVector(&hCineInfo->stForceTarget, p_stValue);
            }
            uwFlag = C_IAFlags_TargetIsAlreadyComputed;
            break;
        case eProc_Cam_ForcePosition:

            if(lChangingMode == 1)
            {
                MTH3D_M_vCopyVector(&hCineInfo->stForcePosition, p_stValue);
            }
            uwFlag = C_IAFlags_PositionIsAlreadyComputed;
            break;
        case eProc_Cam_ForceRefAxis:

            M_EvalNextParameter(&stValue);
            p_stValue = &M_GetSetParam_stVertexValue(&stValue);

            if(lChangingMode == 1)
            {
                MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisY, &stTempVector);
                MTH3D_M_vCopyVector(&hCineInfo->stForceRefAxisZ, p_stValue);
            }
            uwFlag = C_IAFlags_RefAxisIsAlreadyComputed;
            break;
        default :
            break;
    }

    CAM_fn_vSetResetInternalFlag
    (
        hCineInfo,
        &(hCineInfo->hCurrent->uwIAFlags),
        &(hCineInfo->hVisibility->uwIAFlags),
        &(hCineInfo->hWork->uwIAFlags),
        lTypeOfChange,
        lChangingMode,
        uwFlag
    );

    return (p_stTree);
}

struct tdstNodeInterpret_* CAM_fn_p_stReset(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    CAM_fn_vInitCompleteCineinfo(hCamera->hLinkedObject.p_stCharacter->h_Cineinfo);

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stForceBestPos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstCineinfo_* hCineinfo;
    struct CAM_tdstUpdateCamera_ stStruct;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);
    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    if (!hCineinfo->bCanDoBestPos)
    {
        MTH3D_M_vCopyVector(&hCineinfo->stForcePosition, &hCamera->hGlobalMatrix->stTransformMatrix.stCol_3);
        CAM_fn_vSetResetInternalFlag(hCineinfo, &hCineinfo->hCurrent->uwIAFlags, &hCineinfo->hVisibility->uwIAFlags, &hCineinfo->hWork->uwIAFlags, 1, 1, 0x2000);
        return p_stTree;
    }
    CAM_fn_vSetCineinfoWorkFromCurrent(hCineinfo);
    CAM_fn_vInitCameraStructure(hCamera, &stStruct);
    cRefAxisIsAlreadyComputed = (stStruct.hCineinfoWork->uwIAFlags & 0x4000) ? 1 : 0;
    cNoDynChangeTheta = (stStruct.hCineinfoWork->uwIAFlags & 0x20) ? 1 : 0;
    cCanTestStatic = 1;
    CAM_fn_vComputeReferencePoint(&stStruct);
    CAM_fn_vComputeTarget(&stStruct);
    CAM_fn_vComputeRealWantedPos(&stStruct);
    CAM_fn_vComputeMovePosWithDynTheta(&stStruct);
    if (stStruct.hCineinfoCurrent->hSuperObjectTargeted == NULL)
        return p_stTree;
    CAM_fn_vForceFailureVisibility(&stStruct);
    CAM_fn_vComputeFailureVisibility(&stStruct);
    stStruct.hCineinfoWork->uwDNMFlags |= 5;
    if (!fn_bIsTransitionInProgress())
        hCineinfo->bCanDoBestPos = 0;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stForceNormalState(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    if (hCineinfo->ucPerIAFlags & 2)
        CAM_fn_vSetCineinfoCurrentFromVisibility(hCineinfo);

    hCineinfo->ucPerIAFlags &= ~8;
    hCineinfo->eState = 0;

    return p_stTree;
}

struct tdstNodeInterpret_ *CAM_fn_p_stForceMovingOnRail(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{

	struct HIE_tdstSuperObject_*	hCamera;
    struct tdstCineinfo_*		hCineinfo;
 	struct CAM_tdstUpdateCamera_		stStruct;
	long						lCurrentIndex;
	long						lNbWp;
	struct WP_tdstWayPoint_*				hWayPoint;
	struct WP_tdstWayPoint_*				hNextWayPoint =  NULL;
	struct WP_tdstWayPoint_*				hPreviousWayPoint = NULL;
	struct WP_tdstWayPoint_*				hOldPreviousWayPoint = NULL;
	struct tdstMSWay_*			h_MSWay;
	struct MTH3D_tdstVector_			stTargetPosition;
	struct MTH3D_tdstVector_			stWpPosition;
	struct MTH3D_tdstVector_			stPreviousWpPosition;
	struct MTH3D_tdstVector_			stOldPreviousWpPosition;
	struct MTH3D_tdstVector_			stNextWpPosition;
	struct MTH3D_tdstVector_			stWantedPosition;

	MTH_tdxReal					xDistMin, xDistMax, xDistCurrent, xDistWanted = 0;
	MTH_tdxReal					xDist1, xDist2, xDist3;
	char						cCas = 0;
	ACP_tdxBool					bWantedPositionIsAlreadyComputed = FALSE;
	enum tdeProcedureId_		eProcedureId = M_eProcedureIdInterpret(p_stTree-1);

	static long					lSens = 1;

	fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId),p_SuperObjPerso,&hCamera);

	hCineinfo = M_GetMSHandle(hCamera, Cineinfo);

	h_MSWay = M_GetMSHandle(hCamera, MSWay);
	if ( h_MSWay == NULL)
	    return (p_stTree);

	CAM_fn_vSetCineinfoWorkFromCurrent(hCineinfo);
	CAM_fn_vInitCameraStructure(hCamera, &stStruct);

	 xDistMin = hCineinfo->hWork->xDistMin;
	 xDistMax = hCineinfo->hWork->xDistMax;

	 if (MTH_M_bEqual(xDistMin, xDistMax))
		cCas = 1;

 	POS_fn_vGetTranslationVector(HIE_fn_hGetSuperObjectMatrix(hCineinfo->hWork->hSuperObjectTargeted), &stTargetPosition);

	xDistCurrent = MTH3D_M_xVectorGap(&stStruct.stCurrentCameraPos, &stTargetPosition);

	if (cCas)
	{
		if (!MTH_M_bEqualWithEpsilon(xDistMin, xDistCurrent, MTH_M_xConstFloatToReal(0.1f)))
			xDistWanted = xDistMin;
		else
		{	MTH3D_M_vCopyVector(&stWantedPosition, &stStruct.stCurrentCameraPos);
			bWantedPositionIsAlreadyComputed = TRUE;
		}
	}
	else
	{
		if (MTH_M_bLess(xDistCurrent, xDistMin))
			xDistWanted = xDistMin;
		else
		{
			if (MTH_M_bGreater(xDistCurrent, xDistMax))
				xDistWanted = xDistMax;
			else
			{	MTH3D_M_vCopyVector(&stWantedPosition, &stStruct.stCurrentCameraPos);
				xDistWanted = xDistMax;
				bWantedPositionIsAlreadyComputed = TRUE;
			}
		}
	}

	MTH3D_M_vCopyVector(&stWantedPosition, &stStruct.stCurrentCameraPos);
	if (!bWantedPositionIsAlreadyComputed)
	{
		CAM_fn_vComputeReferencePoint(&stStruct);

		lCurrentIndex = MSWay_fn_lGetCurrentIndexInPath(h_MSWay);
		hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex);

		lNbWp = MSWay_fn_lGetNumberWayPointInPath(h_MSWay);

		WP_fnv_WayPoint_GetVertex(hWayPoint, &stWpPosition);

		if (CAM_fn_bEqualVectorWithEpsilon(&stWpPosition, &stStruct.stCurrentCameraPos, WP_fnx_WayPoint_GetRadius(hWayPoint)))

		{
			hPreviousWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex-1);
			if (hPreviousWayPoint)
				WP_fnv_WayPoint_GetVertex(hPreviousWayPoint, &stOldPreviousWpPosition);
			else
				MTH3D_M_vCopyVector(&stOldPreviousWpPosition, &stWpPosition);

			hWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex+1);
			MTH3D_M_vCopyVector(&stPreviousWpPosition, &stWpPosition);

			if (hWayPoint)
				WP_fnv_WayPoint_GetVertex(hWayPoint, &stWpPosition);

			xDist1= Cam_fn_xComputeProjectionRail(&stStruct.stTargetedPersoPos, &stPreviousWpPosition, &stOldPreviousWpPosition);

			xDist2 = Cam_fn_xComputeProjectionRail(&stStruct.stTargetedPersoPos, &stPreviousWpPosition, &stWpPosition);

			if (xDist1 <= xDist2)
			{
				lSens = -1;
				MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, -1);

				Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stPreviousWpPosition, &stOldPreviousWpPosition,xDistWanted);
			}
			else
			{

				lSens = 1;
				MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, 1);
				Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stWpPosition,&stPreviousWpPosition,xDistWanted);
			}
		}

		else
		{

			hPreviousWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex-lSens);
			if (hPreviousWayPoint)
				WP_fnv_WayPoint_GetVertex(hPreviousWayPoint, &stPreviousWpPosition);
			else
			{
				hPreviousWayPoint = hWayPoint;
				MTH3D_M_vCopyVector(&stPreviousWpPosition, &stWpPosition);
			}

			xDist1 = Cam_fn_xComputeProjectionRail(&stStruct.stTargetedPersoPos, &stPreviousWpPosition, &stWpPosition);

			hOldPreviousWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex - (2*lSens));
			if (hOldPreviousWayPoint)
				WP_fnv_WayPoint_GetVertex(hOldPreviousWayPoint, &stOldPreviousWpPosition);
			else
			{
				hOldPreviousWayPoint = hPreviousWayPoint;
				MTH3D_M_vCopyVector(&stOldPreviousWpPosition, &stPreviousWpPosition);
			}

			xDist2 = Cam_fn_xComputeProjectionRail(&stStruct.stTargetedPersoPos, &stPreviousWpPosition, &stOldPreviousWpPosition);

			hNextWayPoint = MSWay_fn_hGetWayPointOfPath (h_MSWay,lCurrentIndex+lSens);
			if (hNextWayPoint)
			{
				WP_fnv_WayPoint_GetVertex(hNextWayPoint, &stNextWpPosition);
			}
			else
			{
				hNextWayPoint = hWayPoint;
				MTH3D_M_vCopyVector(&stNextWpPosition, &stWpPosition);
			}

			xDist3 = Cam_fn_xComputeProjectionRail(&stStruct.stTargetedPersoPos, &stNextWpPosition, &stWpPosition);

			if (xDist3 <= xDist1)
			{
				if (xDist3 <= xDist2)
				{
					MTH3D_M_vCopyVector(&stWantedPosition, &stWpPosition);
				}
				else
				{
					if (xDist1 <= xDist2)
					{
						Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stWpPosition,&stPreviousWpPosition,xDistWanted);
					}
					else
					{
						if (CAM_fn_bEqualVectorWithEpsilon(&stPreviousWpPosition, &stStruct.stCurrentCameraPos, WP_fnx_WayPoint_GetRadius(hPreviousWayPoint)))
						{
							Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stPreviousWpPosition,&stOldPreviousWpPosition,xDistWanted);
							lSens = -lSens;
							MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, lSens);
						}
						else
						{
							MTH3D_M_vCopyVector(&stWantedPosition, &stPreviousWpPosition);
						}
					}
				}
			}
			else
			{
				if (xDist1 <= xDist2)
				{
					Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stWpPosition,&stPreviousWpPosition,xDistWanted);
				}
				else
				{
					if (CAM_fn_bEqualVectorWithEpsilon(&stPreviousWpPosition, &stStruct.stCurrentCameraPos, WP_fnx_WayPoint_GetRadius(hPreviousWayPoint)))
					{
						lSens = -lSens;
						MSWay_fn_lIncrementCurrentIndexInPath(h_MSWay, lSens);
						Cam_fn_vComputeMovingOnRail(&stStruct,&stWantedPosition,&stPreviousWpPosition,&stOldPreviousWpPosition,xDistWanted);
					}
					else
					{
						MTH3D_M_vCopyVector(&stWantedPosition, &stPreviousWpPosition);
					}
				}
			}
		}
	}

	MTH3D_M_vCopyVector(&hCineinfo->stForcePosition, &stWantedPosition);
	CAM_fn_vSetResetInternalFlag
	(
		hCineinfo,
		&(hCineinfo->hCurrent->uwIAFlags),
		&(hCineinfo->hVisibility->uwIAFlags),
		&(hCineinfo->hWork->uwIAFlags),
		1,
		1,
		C_IAFlags_PositionIsAlreadyComputed
	);

    return (p_stTree);
}

struct tdstNodeInterpret_* CAM_fn_p_stCameraMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    g_stEngineStructure.cCameraMode = (char)stValue.uDummy.uParam.lValue;

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stCameraSetTransparencyFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    struct tdstGetSetParam_ stValue;
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeProcedureId_ eProcedureId = (p_stTree - 1)->uDummy.uId.eProcedureId;

    fn_vGetUltraOperatorPerso(fn_ucGetProcedureUltraOperator(eProcedureId), p_SuperObjPerso, &hCamera);

    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);

    CAM_fn_vSetTransparencyFlag(hCineinfo, stValue.uDummy.uParam.ucValue);

    return p_stTree;
}

struct tdstNodeInterpret_ *CAM_fn_p_stUpdatePosition2(struct HIE_tdstSuperObject_ *_hSuperObjPerso, struct tdstNodeInterpret_ *p_stTree)
{
	struct tdstCineinfo_ *hCineinfo;
	struct tdstDynam_ *hDynam;
	struct MTH3D_tdstVector_ stVertical, stHorizontal, stSight;
	struct MAT_tdstTransformation_ *hLocal, *hGlobal;

	hCineinfo = M_GetMSHandle(_hSuperObjPerso, Cineinfo);
	hLocal = _hSuperObjPerso->hLocalMatrix;
	hGlobal = _hSuperObjPerso->hGlobalMatrix;

	CAM_fn_vSetLightComputation(hCineinfo, TRUE);
	CAM_fn_vSetCineinfoWorkFromCurrent(hCineinfo);

	POS_fn_vSetTranslationVector(hLocal, &hCineinfo->stForcePosition);
	if (hGlobal->eType == MAT_eTransform_Identity)
		hGlobal->eType = MAT_eTransform_Translation;
	MTH4D_fn_vCopy3DTo4DVector(&hGlobal->stTransformMatrix.stCol_3, &hCineinfo->stForcePosition);

	MTH3D_M_vCopyVector(&stVertical, &hCineinfo->stForceRefAxisZ);
	if (MTH3D_M_bIsNullVector(&stVertical))
	{
		stVertical.xX = stVertical.xY = 0.0f;
		stVertical.xZ = 1.0f;
	}
	MTH3D_M_vSubVector(&stSight, &hCineinfo->stForceTarget, &hCineinfo->stForcePosition);
	if (!MTH3D_M_bIsNullVector(&stSight))
	{
		MTH3D_M_vNormalizeVector(&stSight, &stSight);
	}
	else
	{
		stSight.xX = 1.0f;
		stSight.xY = stSight.xZ = 0.0f;
	}
	MTH3D_M_vCrossProductVectorWithoutBuffer(&stHorizontal, &stVertical, &stSight);
	MTH3D_M_vNormalizeVector(&stHorizontal, &stHorizontal);
	MTH3D_M_vCrossProductVectorWithoutBuffer(&stVertical, &stSight, &stHorizontal);
	MTH3D_M_vNegVector(&stSight, &stSight);
	MAT_fn_vSetRotationVectors(hLocal, &stHorizontal, &stSight, &stVertical);
	MTH3D_M_vSetVectorElements(&stSight, 0.0f, -1.0f, 0.0f);
	MAT_fn_vRotateAroundAxisNoTranslation(hLocal, &stSight, MTH_M_xDegToRad(hCineinfo->hCurrent->xAngleShiftAlpha));
	*hGlobal = *hLocal;

	hDynam = M_GetMSHandle(_hSuperObjPerso, Dynam);
	if ((hDynam != NULL) && (fn_p_stDynamGetDynamics(hDynam) != NULL))
	{
		DNM_M_vDynamicsSetInit(fn_p_stDynamGetDynamics(hDynam), TRUE);
	}
	fn_vSectInfoInitForSingleCharacter(_hSuperObjPerso, (struct MTH3D_tdstVector_ *)&hGlobal->stTransformMatrix.stCol_3);
	return p_stTree;
}
