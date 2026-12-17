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

#define CAM_PROC_FP_HELPERS

__inline void CAM_vSetTranslation(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stVector)
{
    if (_hMatrix->eType == MAT_eTransform_Identity)
        _hMatrix->eType = MAT_eTransform_Translation;
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xX = ((int*)_p_stVector)[0];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xY = ((int*)_p_stVector)[1];
    *(int*)&_hMatrix->stTransformMatrix.stCol_3.xZ = ((int*)_p_stVector)[2];
    _hMatrix->stTransformMatrix.stCol_3.xW = 1.0f;
}

__inline float CAM_xAbs(float _xValue)
{
    float _xResult;
    _xResult = (float)fabs((double)(_xValue));
    return _xResult;
}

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

void CAM_fn_vActivateCamera(struct tdstCineinfo_* _hCineInfo, int _lTypeOfChange, unsigned char _bActive)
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
