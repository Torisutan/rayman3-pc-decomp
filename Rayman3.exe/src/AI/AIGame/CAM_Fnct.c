#include <stddef.h>
#include "MTH.h"
#include "AI.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"
#include "AI/AIBase/AIMacros.h"
#include "SPO.h"

#include "GLI.h"

void GLI_xSerialLinearOp(long lNbPoints, struct MTH3D_tdstVector_* a_stSource, struct GLI_tdstAligned3DVector_* a_stDest, void* p_stMatrix);
void GLI_xSerialProjection(void* p_stCamera, long lNbPoints, struct GLI_tdstAligned3DVector_* a_stSource, struct GLI_tdstAligned3DVector_* a_stDest);

MTH_tdxReal __cdecl CAM_fn_xGetARealParameter
(
    struct tdstCineinfo_       *_hCineInfo,
    MTH_tdxReal                *_p_xInitialValue,
    MTH_tdxReal                *_p_xCurrentValue,
    MTH_tdxReal                *_p_xWorkValue,
    MTH_tdxReal                *_p_xVisValue,
    long                        _lCurrentValue
)
{
    MTH_tdxReal         xValue = MTH_C_ZERO;

    if (_lCurrentValue == 1)
    {
        if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            xValue = *_p_xWorkValue;
        else
            xValue = *_p_xCurrentValue;
    }
    else if (_lCurrentValue == -1)
    {
        xValue = *_p_xInitialValue;
    }
    else
    {
        if (_hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            xValue = *_p_xVisValue;
        else
            xValue = *_p_xCurrentValue;
    }

    return xValue;
}

struct MTH3D_tdstVector_ *__cdecl CAM_fn_p_stGetAVectorParameter
(
    struct tdstCineinfo_       *_hCineInfo,
    struct MTH3D_tdstVector_           *_p_stInitialValue,
    struct MTH3D_tdstVector_           *_p_stCurrentValue,
    struct MTH3D_tdstVector_           *_p_stWorkValue,
    struct MTH3D_tdstVector_           *_p_stVisValue,
    long                        _lCurrentValue
)
{
    struct MTH3D_tdstVector_ *p_stValue = NULL;

    if (_lCurrentValue == 1)
    {
        if (_hCineInfo->ucVolIAFlags & C_VolIAFlags_CurrentAlreadyCopiedInWork)
            p_stValue = _p_stWorkValue;
        else
            p_stValue = _p_stCurrentValue;
    }
    else if (_lCurrentValue == -1)
    {
        p_stValue = _p_stInitialValue;
    }
    else
    {
        if (_hCineInfo->ucPerIAFlags & C_PerIAFlags_VisibilityCopied)
            p_stValue = _p_stVisValue;
        else
            p_stValue = _p_stCurrentValue;
    }

    return p_stValue;
}

struct tdstNodeInterpret_ *__cdecl CAM_fn_p_stGetVectorParameter(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_        *hCamera;
    struct tdstCineinfo_*      hCineInfo;
    long                        lCurrentValue;
    struct MTH3D_tdstVector_           *p_stInitialValue = NULL;
    struct MTH3D_tdstVector_           *p_stCurrentValue = NULL;
    struct MTH3D_tdstVector_           *p_stWorkValue = NULL;
    struct MTH3D_tdstVector_           *p_stVisValue = NULL;
    enum tdeFuncId_             eFuncId = M_eFuncIdInterpret(p_stTree-1);

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

    M_EvalNextParameter(p_stValue);
    lCurrentValue = M_GetSetParam_lValue(p_stValue);

    switch(eFuncId)
    {
        case eFct_Cam_GetShiftTarget:
            p_stInitialValue = &(hCineInfo->hInit->stShiftTarget);
            p_stCurrentValue = &(hCineInfo->hCurrent->stShiftTarget);
            p_stWorkValue = &(hCineInfo->hWork->stShiftTarget);
            p_stVisValue = &(hCineInfo->hVisibility->stShiftTarget);
            break;
        case eFct_Cam_GetShiftPos:
            p_stInitialValue = &(hCineInfo->hInit->stShiftPos);
            p_stCurrentValue = &(hCineInfo->hCurrent->stShiftPos);
            p_stWorkValue = &(hCineInfo->hWork->stShiftPos);
            p_stVisValue = &(hCineInfo->hVisibility->stShiftPos);
            break;
        default:
            break;
    }

    M_Full_GetSetParam_p_stVertex
    (
        p_stValue,
        CAM_fn_p_stGetAVectorParameter
        (
            hCineInfo,
            p_stInitialValue,
            p_stCurrentValue,
            p_stWorkValue,
            p_stVisValue,
            lCurrentValue
        )
    );

    return(p_stTree);
}

struct tdstNodeInterpret_ *__cdecl CAM_fn_p_stGetRealParameter(
    struct HIE_tdstSuperObject_ *p_SuperObjPerso, struct tdstNodeInterpret_ *p_stTree, struct tdstGetSetParam_ *p_stValue)
{
    struct HIE_tdstSuperObject_ *hCamera;
    struct tdstCineinfo_* hCineInfo;
    long                 lCurrentValue;
    MTH_tdxReal         *p_xInitialValue = NULL;
    MTH_tdxReal         *p_xCurrentValue = NULL;
    MTH_tdxReal         *p_xWorkValue = NULL;
    MTH_tdxReal         *p_xVisValue = NULL;
    enum tdeFuncId_      eFuncId = M_eFuncIdInterpret(p_stTree-1);

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

    hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

	M_EvalNextParameter(p_stValue);
    lCurrentValue = M_GetSetParam_lValue(p_stValue);

    switch (eFuncId)
    {
    case eFct_Cam_GetDistMin:
        p_xInitialValue = &(hCineInfo->hInit->xDistMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xDistMin);
        p_xWorkValue = &(hCineInfo->hWork->xDistMin);
        p_xVisValue = &(hCineInfo->hVisibility->xDistMin);
        break;
    case eFct_Cam_GetDistMax:
        p_xInitialValue = &(hCineInfo->hInit->xDistMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xDistMax);
        p_xWorkValue = &(hCineInfo->hWork->xDistMax);
        p_xVisValue = &(hCineInfo->hVisibility->xDistMax);
        break;
    case eFct_Cam_GetBoundDistMin:
        p_xInitialValue = &(hCineInfo->hInit->xBoundDistMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xBoundDistMin);
        p_xWorkValue = &(hCineInfo->hWork->xBoundDistMin);
        p_xVisValue = &(hCineInfo->hVisibility->xBoundDistMin);
        break;
    case eFct_Cam_GetBoundDistMax:
        p_xInitialValue = &(hCineInfo->hInit->xBoundDistMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xBoundDistMax);
        p_xWorkValue = &(hCineInfo->hWork->xBoundDistMax);
        p_xVisValue = &(hCineInfo->hVisibility->xBoundDistMax);
        break;
    case eFct_Cam_GetAngleAlpha:
        p_xInitialValue = &(hCineInfo->hInit->xAngleAlpha);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleAlpha);
        p_xWorkValue = &(hCineInfo->hWork->xAngleAlpha);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleAlpha);
        break;
    case eFct_Cam_GetAngleShiftAlpha:
        p_xInitialValue = &(hCineInfo->hInit->xAngleShiftAlpha);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleShiftAlpha);
        p_xWorkValue = &(hCineInfo->hWork->xAngleShiftAlpha);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleShiftAlpha);
        break;
    case eFct_Cam_GetAngleTheta:
        p_xInitialValue = &(hCineInfo->hInit->xAngleTheta);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleTheta);
        p_xWorkValue = &(hCineInfo->hWork->xAngleTheta);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleTheta);
        break;
    case eFct_Cam_GetAngleShiftTheta:
        p_xInitialValue = &(hCineInfo->hInit->xAngleShiftTheta);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngleShiftTheta);
        p_xWorkValue = &(hCineInfo->hWork->xAngleShiftTheta);
        p_xVisValue = &(hCineInfo->hVisibility->xAngleShiftTheta);
        break;
    case eFct_Cam_GetLinearSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearSpeed);
        break;
    case eFct_Cam_GetLinearIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearIncreaseSpeed);
        break;
    case eFct_Cam_GetLinearDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xLinearDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xLinearDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xLinearDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xLinearDecreaseSpeed);
        break;
    case eFct_Cam_GetAngularSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularSpeed);
        break;
    case eFct_Cam_GetAngularIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularIncreaseSpeed);
        break;
    case eFct_Cam_GetAngularDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xAngularDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xAngularDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xAngularDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xAngularDecreaseSpeed);
        break;
    case eFct_Cam_GetTargetSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetSpeed);
        break;
    case eFct_Cam_GetTargetIncreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetIncreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetIncreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetIncreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetIncreaseSpeed);
        break;
    case eFct_Cam_GetTargetDecreaseSpeed:
        p_xInitialValue = &(hCineInfo->hInit->xTargetDecreaseSpeed);
        p_xCurrentValue = &(hCineInfo->hCurrent->xTargetDecreaseSpeed);
        p_xWorkValue = &(hCineInfo->hWork->xTargetDecreaseSpeed);
        p_xVisValue = &(hCineInfo->hVisibility->xTargetDecreaseSpeed);
        break;
    case eFct_Cam_GetFocal:
        p_xInitialValue = &(hCineInfo->hInit->xFocal);
        p_xCurrentValue = &(hCineInfo->hCurrent->xFocal);
        p_xWorkValue = &(hCineInfo->hWork->xFocal);
        p_xVisValue = &(hCineInfo->hVisibility->xFocal);
        break;
    case eFct_Cam_GetZMin:
        p_xInitialValue = &(hCineInfo->hInit->xZMin);
        p_xCurrentValue = &(hCineInfo->hCurrent->xZMin);
        p_xWorkValue = &(hCineInfo->hWork->xZMin);
        p_xVisValue = &(hCineInfo->hVisibility->xZMin);
        break;
    case eFct_Cam_GetZMax:
        p_xInitialValue = &(hCineInfo->hInit->xZMax);
        p_xCurrentValue = &(hCineInfo->hCurrent->xZMax);
        p_xWorkValue = &(hCineInfo->hWork->xZMax);
        p_xVisValue = &(hCineInfo->hVisibility->xZMax);
        break;
    default:
        break;
    }

	M_Full_GetSetParam_Float
	(
		p_stValue,
		CAM_fn_xGetARealParameter
		(
			hCineInfo,
			p_xInitialValue,
			p_xCurrentValue,
			p_xWorkValue,
			p_xVisValue,
			lCurrentValue
		)
	);
	return(p_stTree);
}

struct tdstNodeInterpret_* CAM_fn_p_stGetTargetedSuperObject(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lCurrentValue;
    struct HIE_tdstSuperObject_* param0;
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    lCurrentValue = p_stValue->uDummy.uParam.lValue;
    if (lCurrentValue == 1)
    {
        if (hCineInfo->ucVolIAFlags & 1)
            param0 = hCineInfo->hWork->hSuperObjectTargeted;
        else
            param0 = hCineInfo->hCurrent->hSuperObjectTargeted;
    }
    else if (lCurrentValue == -1)
    {
        param0 = hCineInfo->hInit->hSuperObjectTargeted;
    }
    else
    {
        if (hCineInfo->ucPerIAFlags & 2)
            param0 = hCineInfo->hVisibility->hSuperObjectTargeted;
        else
            param0 = hCineInfo->hCurrent->hSuperObjectTargeted;
    }
    p_stValue->uDummy.uParam.p_stEngObjValue = param0 == 0 ? 0 : (param0->ulTypeOfLinkedObject != 2 ? 0 : param0->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;

    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetTypeOfViewport(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    int lCurrentValue;
    int lTypeOfViewport;
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    lCurrentValue = p_stValue->uDummy.uParam.lValue;
    if (lCurrentValue == 1)
    {
        if (hCineInfo->ucVolIAFlags & 1)
            lTypeOfViewport = hCineInfo->hWork->eTypeOfViewport;
        else
            lTypeOfViewport = hCineInfo->hCurrent->eTypeOfViewport;
    }
    else if (lCurrentValue == -1)
    {
        lTypeOfViewport = hCineInfo->hInit->eTypeOfViewport;
    }
    else
    {
        if (hCineInfo->ucPerIAFlags & 2)
            lTypeOfViewport = hCineInfo->hVisibility->eTypeOfViewport;
        else
            lTypeOfViewport = hCineInfo->hCurrent->eTypeOfViewport;
    }
    p_stValue->uDummy.uParam.lValue = lTypeOfViewport; p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetSectorCameraType(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstSectInfo_* hSectInfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hSectInfo = hCamera->hLinkedObject.p_stCharacter->h_SectInfo;
    p_stValue->uDummy.uParam.lValue = fn_cGetSectorCameraType(fn_h_SectInfoGetCurrentSector(hSectInfo));
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetCameraOfViewport(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;
    switch (eFuncId)
    {
    case eFct_Cam_GetCameraOfViewport:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        p_stValue->uDummy.uParam.p_stEngObjValue = CAM_fn_hGetActiveCamera(p_stValue->uDummy.uParam.lValue) == 0 ? 0 : (CAM_fn_hGetActiveCamera(p_stValue->uDummy.uParam.lValue)->ulTypeOfLinkedObject != 2 ? 0 : CAM_fn_hGetActiveCamera(p_stValue->uDummy.uParam.lValue)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        return p_stTree;
    case eFct_Cam_GetMainCamera:
        p_stValue->uDummy.uParam.p_stEngObjValue = CAM_fn_hGetActiveCamera(0) == 0 ? 0 : (CAM_fn_hGetActiveCamera(0)->ulTypeOfLinkedObject != 2 ? 0 : CAM_fn_hGetActiveCamera(0)->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
        return p_stTree;
    default:
        fn_vOnAIErm_M_UpdateLastError(0x27, 0);
        return p_stTree;
    }
}

struct tdstNodeInterpret_ *CAM_fn_p_stComputeTargetWithTgtPerso
(
	struct HIE_tdstSuperObject_*	p_SuperObjPerso,
	struct tdstNodeInterpret_			*p_stTree,
	struct tdstGetSetParam_				*p_stValue
)
{

	struct HIE_tdstSuperObject_*	hCamera;
	struct tdstCineinfo_*		hCineInfo;
	struct CAM_tdstUpdateCamera_		stStruct;
	enum tdeFuncId_				eFuncId = M_eFuncIdInterpret(p_stTree-1);
	unsigned short				uwMemoFlags;

	fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId),p_SuperObjPerso,&hCamera);

	hCineInfo = M_GetMSHandle(hCamera, Cineinfo);

	CAM_fn_vSetCineinfoWorkFromCurrent(hCineInfo);
	CAM_fn_vInitCameraStructure(hCamera, &stStruct);

	if(stStruct.hCineinfoCurrent->hSuperObjectTargeted == NULL)
	{
		M_Full_GetSetParam_p_stVertex
		(
			p_stValue,
			NULL
		);
		return (p_stTree);
	}

	uwMemoFlags = stStruct.hCineinfoWork->uwIAFlags;
	stStruct.hCineinfoWork->uwIAFlags |= C_IAFlags_NoDynamicTarget;
	stStruct.hCineinfoWork->uwIAFlags &= ~C_IAFlags_TargetIsAlreadyComputed;

	CAM_fn_vComputeReferencePoint(&stStruct);
	CAM_fn_vComputeTarget(&stStruct);

	stStruct.hCineinfoWork->uwIAFlags = uwMemoFlags;

	M_Full_GetSetParam_p_stVertex
	(
		p_stValue,
		&stStruct.stCptPos.stTarget
	);
	return(p_stTree);
}

struct tdstNodeInterpret_* CAM_fn_p_stComputeCurrentTarget(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct DNM_stParsingDatas* p_stParsingDatas;
    struct tdstDynam_* h_Dynam;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    h_Dynam = hCamera->hLinkedObject.p_stCharacter->h_Dynam;
    if (!h_Dynam)
        return p_stTree;
    p_stParsingDatas = fn_p_stDynamGetParsingDatas(h_Dynam);
    if (!p_stParsingDatas)
        return p_stTree;

    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &p_stParsingDatas->stVector);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetBestPos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct MTH3D_tdstVector_ stVec;
    struct CAM_tdstUpdateCamera_ stStruct;
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    if (!hCineinfo->bCanDoBestPos)
    {
        MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &hCamera->hGlobalMatrix->stTransformMatrix.stCol_3);
        p_stValue->eType = E_vt_Vector;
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
    if (stStruct.hCineinfoCurrent->hSuperObjectTargeted == 0)
        return p_stTree;
    CAM_fn_vForceFailureVisibility(&stStruct);
    if (stStruct.hCineinfo->eState == 2)
    {
        MTH3D_M_vCopyVector(&stVec, &stStruct.hCineinfo->stLastFailedWanted);
        hCineinfo->bCanDoBestPos = 0;
    }
    else
    {
        stVec.xX = 0.0f; stVec.xY = 0.0f; stVec.xZ = 0.0f;
    }
    stStruct.hCineinfo->eState = 0;
    MTH3D_M_vCopyVector(&p_stValue->uDummy.uParam.stVectorValue, &stVec);
    p_stValue->eType = E_vt_Vector;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetSetTransparencyFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hCamera;
    enum tdeFuncId_ eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stValue->uDummy.uParam.lValue = CAM_fn_ucGetTransparencyFlag(hCineinfo);
    p_stValue->eType = E_vt_Integer;
    return p_stTree;
}

struct tdstNodeInterpret_* CAM_fn_p_stGetSetMirrorFlag(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    enum tdeFuncId_ eFuncId;
    unsigned char bValue;
    struct tdstCineinfo_* hCineinfo;
    struct HIE_tdstSuperObject_* hCamera;

    eFuncId = (p_stTree - 1)->uDummy.uId.eFuncId;

    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);

    hCineinfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;

    switch (eFuncId)
    {
    case eFct_Cam_SetMirrorFlag:
        p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
        bValue = p_stValue->uDummy.uParam.ucValue;
        CAM_fn_vSetMirrorFlag(hCineinfo, bValue);
        p_stValue->uDummy.uParam.lValue = (long)bValue; p_stValue->eType = E_vt_Integer;

        p_stValue->uDummy.uParam.ucValue = bValue; return p_stTree;

    case eFct_Cam_GetMirrorFlag:
        bValue = CAM_fn_bGetMirrorFlag(hCineinfo);
        p_stValue->uDummy.uParam.lValue = (long)bValue; p_stValue->eType = E_vt_Integer;
        return p_stTree;
    }

    return p_stTree;
}

void fn_vGetViewportCoordinates(struct MTH3D_tdstVector_* pDestination2D, struct MTH3D_tdstVector_* pWorldPoint, struct GLD_tdstViewportAttributes_* _p_stViewport)
{
    struct GLI_tdstAligned3DVector_ stRotated;
    struct GLI_tdstAligned3DVector_ stProjected;
    struct GLI_tdstCamera_* p_stCamera;
    float xRatioX;
    float xRatioY;

    p_stCamera = ((struct GLI_tdstSpecificAttributesFor3D_*)_p_stViewport->p_vSpecificToXD)->p_stCam;
    GLI_xSerialLinearOp(1, pWorldPoint, &stRotated, &p_stCamera->stMatrix);
    GLI_xSerialProjection(p_stCamera, 1, &stRotated, &stProjected);
    if (_p_stViewport->dwHeightInPercent != 0 && _p_stViewport->dwWidthInPercent != 0)
    {
        xRatioY = (float)(_p_stViewport->dwHeightInPercent / _p_stViewport->dwWidthInPercent);
        xRatioX = 1.0f / xRatioY;
        if (xRatioY < 1.0f)
            xRatioY = 1.0f;
        if (xRatioX < 1.0f)
            xRatioX = 1.0f;
    }
    else
    {
        xRatioY = 1.0f;
        xRatioX = 1.0f;
    }
    pDestination2D->xX = (stProjected.xX - _p_stViewport->dwLeftInPixForClip) / _p_stViewport->dwWidth * xRatioX * 100.0f;
    pDestination2D->xY = (stProjected.xY - _p_stViewport->dwTopInPixForClip) / _p_stViewport->dwHeight * xRatioY * 100.0f;
    pDestination2D->xZ = stProjected.xZ;
}

struct tdstNodeInterpret_* CAM_fn_p_GetViewportCoordinates(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct GLD_tdstViewportAttributes_* _p_stViewport;
    struct MTH3D_tdstVector_ vWorldPoint;
    struct MTH3D_tdstVector_ st2DVertex;
    struct tdstCineinfo_* hCineInfo;
    struct HIE_tdstSuperObject_* hCamera;
    struct tdstGetSetParam_ stValue;
    enum tdeFuncId_ eFuncId;

    eFuncId = M_eFuncIdInterpret(p_stTree - 1);
    fn_vGetUltraOperatorPerso(fn_ucGetFunctionUltraOperator(eFuncId), p_SuperObjPerso, &hCamera);
    hCineInfo = hCamera->hLinkedObject.p_stCharacter->h_Cineinfo;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stValue);
    _p_stViewport = &g_stEngineStructure.a_stViewportAttr[hCineInfo->hCurrent->eTypeOfViewport];
    vWorldPoint.xX = M_GetSetParam_stVectorValue(&stValue).xX;
    vWorldPoint.xY = M_GetSetParam_stVectorValue(&stValue).xY;
    vWorldPoint.xZ = M_GetSetParam_stVectorValue(&stValue).xZ;
    fn_vGetViewportCoordinates(&st2DVertex, &vWorldPoint, _p_stViewport);
    MTH3D_M_vCopyVector(&M_GetSetParam_stVectorValue(p_stValue), &st2DVertex); M_GetSetParam_Type(p_stValue) = E_vt_Vector;
    return p_stTree;
}
