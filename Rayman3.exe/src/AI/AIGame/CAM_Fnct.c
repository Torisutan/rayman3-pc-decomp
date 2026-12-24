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

typedef struct tdstCineinfo_* MS_tdxHandleToCineinfo;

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
