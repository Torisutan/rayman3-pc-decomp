#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "GLI/Specif/VisuS_st.h"
#include "SCT.h"
#include "LDR/Specif/u_memory.h"

__inline unsigned int fn_ulFrameFromFloat(float xFrame);
__inline void MAT_fn_vSetTranslationSub(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB);

typedef signed short	tdxSShortQuater4[4];

float a4_xQuater1[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
struct MTH3D_tdstVector_ g_stTempoVector;

__inline unsigned int fn_ulFrameFromFloat(float xFrame)
{
    return (unsigned int)xFrame;
}

__inline void MAT_fn_vSetTranslationSub(struct MAT_tdstTransformation_* _hMatrix, struct MTH3D_tdstVector_* _p_stA, struct MTH3D_tdstVector_* _p_stB)
{
    struct MTH3D_tdstVector_ stTranslation;
    MTH3D_M_vSubVector(&stTranslation, _p_stA, _p_stB);
    MAT_M_vSetTranslation(_hMatrix, &stTranslation);
}

struct tdstEvent_* fn_p_GetEventsAddress(struct tdstAnim3d_* _p_stAnim3d)
{
    return _p_stAnim3d->d_stAnimEvent;
}

void fn_v_InterpolBetweenKeys(struct tdstKeyFrame_* _p_stKey1, struct tdstKeyFrame_* _p_stKey2, struct tdstChannel_* _p_stChannel, struct stInterpolatedPosition* _p_stResult, unsigned char _bHierarchized, float _xT)
{
    float a4_xQuatS1[4];
    float a4_xQuatS2[4];

    if ((_xT == 0.0f) || (_p_stKey1->uwNumOfQuatOri == _p_stKey2->uwNumOfQuatOri) || ((_p_stKey1->uwMask & 0x2000) == 0x2000))
    {
        if (!(_p_stKey1->uwMask & SEB_xMaskIdQuatOri))
        {
            fn_v_ExpandQuat(_p_stResult->stRot, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        }
        else
        {
            memcpy(_p_stResult->stRot, a4_xQuater1, sizeof(a4_xQuater1));
        }
    }
    else
    {
        fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatOri]);
        fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatOri]);
        fn_v_QuatSlerp(_p_stResult->stRot, a4_xQuatS1, a4_xQuatS2, _xT);
    }

    if ((_xT != 0.0f) || !(_p_stKey1->uwMask & SEB_xMaskIdScaleValues) || !(_p_stKey1->uwMask & 0x2000))
    {
        MTH3D_M_vLinearInterpolVector(&_p_stResult->stVecSca, &gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues], &gp_a3_xVectors[_p_stKey2->uwNumOfScaleValues], _xT);
        if ((_xT == 0.0f) || (_p_stKey1->uwMask & SEB_xMaskQuatSca))
        {
            if (_p_stKey1->uwMask & SEB_xMaskIdQuatSca)
            {
                memcpy(_p_stResult->stRotSca, a4_xQuater1, sizeof(a4_xQuater1));
            }
            else
            {
                fn_v_ExpandQuat(_p_stResult->stRotSca, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            }
        }
        else
        {
            fn_v_ExpandQuat(a4_xQuatS1, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            fn_v_ExpandQuat(a4_xQuatS2, gp_a4_xQuaternions[_p_stKey2->uwNumOfQuatSca]);
            fn_v_QuatSlerp(_p_stResult->stRotSca, a4_xQuatS1, a4_xQuatS2, _xT);
        }
    }
    else
    {
        if (!(_p_stKey1->uwMask & SEB_xMaskIdScaleValues))
        {
            fn_v_ExpandQuat(_p_stResult->stRotSca, gp_a4_xQuaternions[_p_stKey1->uwNumOfQuatSca]);
            _p_stResult->stVecSca = gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues];
        }
        else
        {
            memcpy(_p_stResult->stRotSca, a4_xQuater1, sizeof(a4_xQuater1));
            _p_stResult->stVecSca = gp_a3_xVectors[_p_stKey1->uwNumOfScaleValues];
        }
    }

    if ((_xT == 0.0f) || (_p_stKey1->uwNumOfPosition == _p_stKey2->uwNumOfPosition) || ((_p_stKey1->uwMask & 0x2000) == 0x2000))
    {
        _p_stResult->stPos = gp_a3_xVectors[_p_stKey1->uwNumOfPosition];
        MTH3D_M_vAddVector(&_p_stResult->stPos, &_p_stResult->stPos, &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos]);
    }
    else
    {
        MTH3D_M_vLinearInterpolVector(&_p_stResult->stPos, &gp_a3_xVectors[_p_stKey1->uwNumOfPosition], &gp_a3_xVectors[_p_stKey2->uwNumOfPosition], _xT);
        MTH3D_M_vAddVector(&_p_stResult->stPos, &_p_stResult->stPos, &gp_a3_xVectors[_p_stChannel->uwNumOfLocalPivotPos]);
    }
}

void fn_vUpdateFrame(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame)
{
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    struct tdstOnlyFrame_* p_stCurrentOnlyFrame;
    unsigned short uwNumOfSavedFrame;
    unsigned short uwFrameOffset;
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    unsigned short uwNumOfA3dGENERAL;
    struct tdstElement3d_* p_stCurrentElement3d;
    float a4_xQuatOri[4];
    unsigned short* p_CurrentFrameNumOfNTTO;
    struct tdstChannel_* p_stCurrentChannel;

    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vUpdateFrameForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, _uwFrame);
        return;
    }

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return;

    if ((_p_stFrame->p_stAnim == _p_stAnim3d) && (_p_stFrame->uwFrameNumber == _uwFrame))
        return;

    _p_stFrame->p_stAnim = _p_stAnim3d;
    _p_stFrame->uwFrameNumber = _uwFrame;
    _p_stFrame->ucMatrixUpdated = 0;

    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);
    uwFrameOffset = _uwFrame - p_stCurrentA3dGENERAL->uwStartFrame;
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwFrameOffset];
    uwNumOfSavedFrame = p_stCurrentOnlyFrame->uwNumOfSavedFrame;

    fn_vPushAllocModeAccordingToObject(_p_stSuperObject);

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        if (_p_stFrame->p_stAngularSpeedMatrix != NULL)
            HMU_fn_vFree(&_p_stFrame->p_stAngularSpeedMatrix, 1);
        _p_stFrame->p_stAngularSpeedMatrix = NULL;
    }
    else
    {
        if (_p_stFrame->p_stAngularSpeedMatrix == NULL)
            _p_stFrame->p_stAngularSpeedMatrix = (struct MTH3D_tdstMatrix_*)HMU_fn_p_vMalloc(sizeof(struct MTH3D_tdstMatrix_), 1);
        fn_v_ExpandQuat(a4_xQuatOri, gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])_p_stFrame->p_stAngularSpeedMatrix, a4_xQuatOri);
    }

    GAM_fn_vPopAllocMode();

    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid)
        _p_stFrame->p_stLinearSpeedVector = NULL;
    else
        _p_stFrame->p_stLinearSpeedVector = &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];

    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples != 0)
        _p_stFrame->stHierarchy.d_stCouples = &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    else
        _p_stFrame->stHierarchy.d_stCouples = NULL;

    _p_stFrame->stHierarchy.ulNbOfCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;
    _p_stFrame->stDeformation.ulNbOfDeformationLinks = p_stCurrentOnlyFrame->uwDeformationNb;

    if (p_stCurrentOnlyFrame->uwDeformationNb != 0)
        _p_stFrame->stDeformation.d_stDeformationLinks = &gp_stDeformations[p_stCurrentOnlyFrame->uwNumOfFirstDeformation];
    else
        _p_stFrame->stDeformation.d_stDeformationLinks = NULL;

    p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
        uwT_NTTO = *p_CurrentFrameNumOfNTTO;
        if (uwT_NTTO != 0xFFFF)
        {
            p_stCurrentElement3d->wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable;
            p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = 1;
            p_stCurrentElement3d->eTypeOfElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject;
            p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
            p_stCurrentElement3d->ucAnimLevel = 0;
        }
        else
        {
            p_stCurrentElement3d->wElement = 0xFFFF;
            p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = 1;
            p_stCurrentElement3d->eTypeOfElement = 2;
            p_stCurrentElement3d->ucTransparency = 0;
            p_stCurrentElement3d->ucAnimLevel = 0xFF;
        }
        p_stCurrentChannel++;
        p_stCurrentElement3d++;
    }
}

void fn_vUpdateFrameMatrix(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, float _xFrame, unsigned char ucForceUpdate, struct tdstAChannel_* d_stChannelArray)
{
    unsigned short uwNumOfA3dGENERAL;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    struct tdstChannel_* p_stCurrentChannel;
    unsigned short uwNumOfSavedFrame;
    unsigned short uwFrameOffset;
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    unsigned char bHierarchized;
    float xNoInterpol;
    unsigned short* p_CurrentFrameNumOfNTTO;
    struct tdstKeyFrame_* p_stCurrentKeyFrame;
    struct tdstKeyFrame_* p_stOldKeyFrame;
    float xDT;
    float xTmp;

    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vUpdateFrameMatrixForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, _xFrame, ucForceUpdate, d_stChannelArray);
        return;
    }

    _p_stFrame->ucMatrixUpdated = 1;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, (int)_xFrame);
    uwFrameOffset = (unsigned short)(int)MTH_M_xRealToLong(_xFrame);
    uwFrameOffset -= p_stCurrentA3dGENERAL->uwStartFrame;
    if (uwFrameOffset >= _p_stAnim3d->uwNumberOfFrames)
        return;

    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwNumOfSavedFrame = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwFrameOffset].uwNumOfSavedFrame;

    if (!PLA_bCheckDistForInterpol((struct HIE_tdstSuperObject_*)_p_stSuperObject))
        xNoInterpol = 0.0f;
    else
        xNoInterpol = 1.0f;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stCurrentChannel->uwChannelNumber != SEB_Invalid) && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bControlledChannel && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bLipsChannel)
        {
            p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF + uwFrameOffset]];

            if (p_stOldKeyFrame->uwMask & SEB_xMaskLastKey)
            {
                if (p_stOldKeyFrame->uwMask & SEB_xTypeWrapLastKey)
                {
                    p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF]];
                    xDT = MTH_M_xDiv(MTH_M_xSub(_xFrame, MTH_M_xLongToReal(p_stOldKeyFrame->uwFrameNumber)), MTH_M_xLongToReal((p_stCurrentA3dGENERAL->uwNumberOfFrames + p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber)));
                }
                else
                {
                    xDT = 0.0f;
                    p_stCurrentKeyFrame = p_stOldKeyFrame;
                }
            }
            else
            {
                p_stCurrentKeyFrame = p_stOldKeyFrame + 1;
                if (p_stCurrentKeyFrame->uwFrameNumber == p_stOldKeyFrame->uwFrameNumber)
                    xDT = 0.0f;
                else
                    xDT = MTH_M_xDiv(MTH_M_xSub(_xFrame, MTH_M_xLongToReal(p_stOldKeyFrame->uwFrameNumber)), MTH_M_xLongToReal((p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber)));
            }

            if ((p_stOldKeyFrame->swInterpolationParameter != 0) && (xDT != 0.0f))
            {
                xTmp = 0.00012207031f * (float)p_stCurrentKeyFrame->swInterpolationParameter;
                xDT = xDT * (1.0f + xDT * xTmp - xTmp);
            }

            xDT *= xNoInterpol;
            bHierarchized = (gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject != SEB_Invalid) ? (unsigned char)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & SEB_xTypeHierarchized) : 0;
            fn_v_InterpolBetweenKeys(p_stOldKeyFrame, p_stCurrentKeyFrame, p_stCurrentChannel, &d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0], bHierarchized, xDT);

            d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 1.0f;
            d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ucNbInterpolatedPositions = 1;
        }
        p_stCurrentChannel++;
    }
}

struct MTH3D_tdstVector_* fn_p_stGetLinearSpeedVector(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame)
{
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;

    if (_p_stAnim3d->ucFlagMergeAnim)
        return fn_p_stGetLinearSpeedVectorForInterAnim(_p_stAnim3d, _uwFrame);
    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;
    {
        struct tdstOnlyFrame_* p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
        if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid)
            return NULL;
        return &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];
    }
}

struct MTH3D_tdstMatrix_ *__cdecl fn_p_stGetAngularSpeedMatrix(struct tdstAnim3d_ *_p_stAnim3d, unsigned short _uwFrame,
                                                       struct MTH3D_tdstMatrix_ *p_stMatrix)
{
    unsigned short uwNumOfA3dGENERAL;
    struct tdstA3dGENERAL_ *p_stCurrentA3dGENERAL;
    struct tdstOnlyFrame_ *p_stCurrentOnlyFrame;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, _uwFrame);

    _uwFrame -= p_stCurrentA3dGENERAL->uwStartFrame;

    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        return NULL;
    }
    else
    {
        float a4_xQuatOri[4];

        fn_v_ExpandQuat(a4_xQuatOri,gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);

        fn_v_QuatToMatrix((float (*)[3])(p_stMatrix), a4_xQuatOri);

        return p_stMatrix;
    }
}

struct MTH3D_tdstVector_* fn_p_stGetLinearSpeedVectorForInterAnim(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame)
{
    struct tdstA3dGENERAL_ForTransitions_* p_stCurrentA3dGENERAL;
    struct tdstA3dGENERAL_* p_stPreviousA3dGeneral;
    struct tdstA3dGENERAL_* p_stNextA3dGeneral;
    struct tdstOnlyFrame_* p_stPreviousOnlyFrame;
    struct tdstOnlyFrame_* p_stCurrentOnlyFrame;
    float fRatio;
    unsigned short uwNumOfA3dGENERAL;
    struct MTH3D_tdstVector_ stPreviousSpeed;
    struct MTH3D_tdstVector_ stNextSpeed;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return NULL;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stCurrentA3dGENERAL->uwPrevious, p_stCurrentA3dGENERAL->uwPreviousFrame);
    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stCurrentA3dGENERAL->uwNext, 0);

    p_stPreviousOnlyFrame = &gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stCurrentA3dGENERAL->uwPreviousFrame];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stNextA3dGeneral->uwNumOfFirstOnlyFrame];

    fRatio = (float)_uwFrame / (float)_p_stAnim3d->uwNumberOfFrames;
    if (fRatio != 0.0f)
        fRatio = fRatio * ((1.0f + fRatio * p_stCurrentA3dGENERAL->xNLParameter) - p_stCurrentA3dGENERAL->xNLParameter);

    if ((p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid) || (p_stCurrentA3dGENERAL->uwNoSpeed != 0))
        memset(&stNextSpeed, 0, sizeof(stNextSpeed));
    else
        memcpy(&stNextSpeed, &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector], sizeof(stNextSpeed));

    if ((p_stPreviousOnlyFrame->uwNumOfSpeedVector == SEB_Invalid) || (p_stCurrentA3dGENERAL->uwNoSpeed != 0))
        memset(&stPreviousSpeed, 0, sizeof(stPreviousSpeed));
    else
        memcpy(&stPreviousSpeed, &gp_a3_xVectors[p_stPreviousOnlyFrame->uwNumOfSpeedVector], sizeof(stPreviousSpeed));

    MTH3D_M_vSubVector(&g_stTempoVector, &stNextSpeed, &stPreviousSpeed);
    MTH3D_M_vMulScalarVector(&g_stTempoVector, fRatio, &g_stTempoVector);
    MTH3D_M_vAddVector(&g_stTempoVector, &stPreviousSpeed, &g_stTempoVector);

    return &g_stTempoVector;
}

void fn_vUpdateFrameForInterAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame)
{
    float a4_xQuatOri[4];
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    struct tdstElement3d_* p_stCurrentElement3d;
    unsigned short* p_CurrentFrameNumOfNTTO;
    unsigned short uwNumOfA3dGENERAL;
    struct tdstA3dGENERAL_ForTransitions_* p_stA3dGENERAL;
    struct tdstA3dGENERAL_* p_stPreviousA3dGeneral;
    struct tdstOnlyFrame_* p_stCurrentOnlyFrame;
    struct tdstChannel_* p_stCurrentChannel;
    unsigned short uwNumOfSavedFrame;
    extern struct tdstA3dGENERAL_ForTransitions_* fn_p_GetA3dGENERALForTransitions(unsigned short);

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        return;

    if ((_p_stFrame->p_stAnim == _p_stAnim3d) && (_p_stFrame->uwFrameNumber == _uwFrame))
        return;

    _p_stFrame->p_stAnim = _p_stAnim3d;
    _p_stFrame->uwFrameNumber = _uwFrame;
    _p_stFrame->ucMatrixUpdated = 0;

    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwPrevious, p_stA3dGENERAL->uwPreviousFrame);
    p_stCurrentChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stA3dGENERAL->uwPreviousFrame];
    uwNumOfSavedFrame = p_stCurrentOnlyFrame->uwNumOfSavedFrame;

    if ((p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid) || (p_stA3dGENERAL->uwNoSpeed != 0))
    {
        if (_p_stFrame->p_stAngularSpeedMatrix != NULL)
            HMU_fn_vFree(&_p_stFrame->p_stAngularSpeedMatrix, 1);
        _p_stFrame->p_stAngularSpeedMatrix = NULL;
    }
    else
    {
        if (_p_stFrame->p_stAngularSpeedMatrix == NULL)
            _p_stFrame->p_stAngularSpeedMatrix = (struct MTH3D_tdstMatrix_*)HMU_fn_p_vMalloc(sizeof(struct MTH3D_tdstMatrix_), 1);
        fn_v_ExpandQuat(a4_xQuatOri, gp_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);
        fn_v_QuatToMatrix((float (*)[3])_p_stFrame->p_stAngularSpeedMatrix, a4_xQuatOri);
    }

    if ((p_stCurrentOnlyFrame->uwNumOfSpeedVector == SEB_Invalid) || (p_stA3dGENERAL->uwNoSpeed != 0))
        _p_stFrame->p_stLinearSpeedVector = NULL;
    else
        _p_stFrame->p_stLinearSpeedVector = &gp_a3_xVectors[p_stCurrentOnlyFrame->uwNumOfSpeedVector];

    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples != 0)
        _p_stFrame->stHierarchy.d_stCouples = &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    else
        _p_stFrame->stHierarchy.d_stCouples = NULL;

    _p_stFrame->stHierarchy.ulNbOfCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;
    _p_stFrame->stDeformation.ulNbOfDeformationLinks = p_stCurrentOnlyFrame->uwDeformationNb;

    if (p_stCurrentOnlyFrame->uwDeformationNb != 0)
        _p_stFrame->stDeformation.d_stDeformationLinks = &gp_stDeformations[p_stCurrentOnlyFrame->uwNumOfFirstDeformation];
    else
        _p_stFrame->stDeformation.d_stDeformationLinks = NULL;

    p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwNumOfSavedFrame];
        uwT_NTTO = *p_CurrentFrameNumOfNTTO;
        if (uwT_NTTO != 0xFFFF)
        {
            p_stCurrentElement3d->wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable;
            p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = 1;
            p_stCurrentElement3d->eTypeOfElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject;
            p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
            p_stCurrentElement3d->ucAnimLevel = 0;
        }
        else
        {
            p_stCurrentElement3d->wElement = 0xFFFF;
            p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
            p_stCurrentElement3d->bf1ActiveStatus = 1;
            p_stCurrentElement3d->eTypeOfElement = 2;
            p_stCurrentElement3d->ucTransparency = 0;
            p_stCurrentElement3d->ucAnimLevel = 0xFF;
        }
        p_stCurrentChannel++;
        p_stCurrentElement3d++;
    }
}

void fn_vUpdateFrameMatrixForInterAnim(void *_p_stSuperObject, struct tdstFrame3d_ *_p_stFrame, struct tdstAnim3d_ *_p_stAnim3d, float _xFrame, unsigned char ucForceUpdate, struct tdstAChannel_ *d_stChannelArray)
{
    struct tdstKeyFrame_ OldKeyFrame2;
    struct tdstKeyFrame_ CurrentKeyFrame2;
    struct tdstA3dGENERAL_ForTransitions_ *p_stA3dGENERAL;
    struct tdstA3dGENERAL_ *p_stPreviousA3dGeneral;
    struct tdstA3dGENERAL_ *p_stNextA3dGeneral;
    struct tdstChannel_ *p_stPreviousChannel;
    struct tdstChannel_ *p_stNextChannel;
    unsigned short uwPreviousT_NTTO;
    unsigned short uwCnt1;
    unsigned short *p_PreviousFrameNumOfNTTO;
    struct tdstKeyFrame_ *p_stPreviousKeyFrame;
    struct tdstKeyFrame_ *p_stNextKeyFrame;
    struct tdstKeyFrame_ *p_stCurrentKeyFrame;
    struct tdstKeyFrame_ *p_stOldKeyFrame;
    ACP_tdxBool bHierarchized;
    float xDT;
    unsigned short uwNumOfA3dGENERAL;
    struct tdstAChannel_ *p_stAChannel;
    fn_vUpdateFrameForInterAnim(_p_stSuperObject, _p_stFrame, _p_stAnim3d, (unsigned short)_xFrame);
    if (_p_stFrame->ucMatrixUpdated && !ucForceUpdate)
        return;
    _p_stFrame->ucMatrixUpdated = 1;
    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwPrevious, p_stA3dGENERAL->uwPreviousFrame);
    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwNext, p_stA3dGENERAL->uwNextFrame);
    p_stPreviousChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    uwPreviousT_NTTO = gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stA3dGENERAL->uwPreviousFrame].uwNumOfSavedFrame;
    p_stNextChannel = &gp_stChannels[p_stNextA3dGeneral->uwNumOfFirstChannel];
    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stPreviousChannel->uwChannelNumber != 0xFFFF) && !d_stChannelArray[p_stPreviousChannel->uwChannelNumber].bControlledChannel && !d_stChannelArray[p_stPreviousChannel->uwChannelNumber].bLipsChannel)
        {
            p_stAChannel = &d_stChannelArray[p_stPreviousChannel->uwChannelNumber];
            p_PreviousFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stPreviousChannel->uwNumOfFirstFrame + uwPreviousT_NTTO];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF + p_stA3dGENERAL->uwPreviousFrame]];
            if (p_stOldKeyFrame->uwMask & 0x80)
            {
                if (p_stOldKeyFrame->uwMask & 0x200)
                    p_stPreviousKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF]];
                else
                    p_stPreviousKeyFrame = p_stOldKeyFrame;
            }
            else
                p_stPreviousKeyFrame = p_stOldKeyFrame;
            p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF + p_stA3dGENERAL->uwNextFrame]];
            if (p_stCurrentKeyFrame->uwMask & 0x80)
            {
                if (p_stCurrentKeyFrame->uwMask & 0x200)
                    p_stNextKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stNextChannel->ulNumOfFirstFrameKF]];
                else
                    p_stNextKeyFrame = p_stCurrentKeyFrame;
            }
            else
                p_stNextKeyFrame = p_stCurrentKeyFrame;
            xDT = _xFrame / _p_stAnim3d->uwNumberOfFrames;
            if (xDT != 0.0f)
                xDT = xDT * (1.0f + xDT * p_stA3dGENERAL->xNLParameter - p_stA3dGENERAL->xNLParameter);
            if (gp_stNTTO[*p_PreviousFrameNumOfNTTO].uwTypeOfObject != (unsigned short)0xFFFF)
                bHierarchized = (ACP_tdxBool)(gp_stNTTO[*p_PreviousFrameNumOfNTTO].uwTypeOfObject & 0x0800);
            else
                bHierarchized = FALSE;
            memcpy(&OldKeyFrame2, p_stPreviousKeyFrame, sizeof(struct tdstKeyFrame_));
            memcpy(&CurrentKeyFrame2, p_stNextKeyFrame, sizeof(struct tdstKeyFrame_));
            OldKeyFrame2.uwMask = 0x380;
            CurrentKeyFrame2.uwMask = 0x380;
            fn_v_InterpolBetweenKeys(&OldKeyFrame2, &CurrentKeyFrame2, p_stPreviousChannel, &p_stAChannel->ax_InterpolatedPositions[0], bHierarchized, xDT);
            d_stChannelArray[p_stPreviousChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 1.0f;
            d_stChannelArray[p_stPreviousChannel->uwChannelNumber].ucNbInterpolatedPositions = 1;
        }
        p_stPreviousChannel++;
        p_stNextChannel++;
    }
}

struct tdstCouple_* fn_p_stGetHierarchy(struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned int* p_ulNewNbCouples)
{
    struct tdstOnlyFrame_* p_stCurrentOnlyFrame;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;

    if (_uwFrame >= _p_stAnim3d->uwNumberOfFrames)
        _uwFrame = _p_stAnim3d->uwNumberOfFrames - 1;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(_p_stAnim3d->uwNumOfA3dGENERAL, _uwFrame);
    p_stCurrentOnlyFrame = &gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];
    *p_ulNewNbCouples = p_stCurrentOnlyFrame->uwHierarchyNbCouples;
    if (p_stCurrentOnlyFrame->uwHierarchyNbCouples)
        return &gp_stHierarchies[p_stCurrentOnlyFrame->uwNumOfFirstHierarchyCouple];
    return NULL;
}

struct tdstAnim3d_* fn_p_stCreateIntermediateAnimation(struct tdstAnim3d_* p_stPreviousAnim, struct tdstAnim3d_* p_stNextAnim, unsigned short uwPreviousFrame, unsigned short uwNextFrame, unsigned int ulNumberOfFramesForIntermAnim, float xNLParameter)
{
    unsigned short uwNumOfA3dGENERAL;
    unsigned short* p_NextFrameNumOfNTTO;
    unsigned short* p_CurrentFrameNumOfNTTO;
    unsigned short uwCnt2;
    unsigned short uwCnt1;
    int iNbMorphTask;
    unsigned short uwT_NextNTTO;
    unsigned short uwT_CurrentNTTO;
    struct tdstChannel_* p_stNextChannel;
    struct tdstChannel_* p_stCurrentChannel;
    struct stMorphData ax_stTempoMorphArray[64];
    struct tdstA3dGENERAL_* p_stNextA3dGENERAL;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    struct tdstA3dGENERAL_ForTransitions_* p_stA3dGENERAL;
    struct tdstAnim3d_* p_stNewAnim;
    extern struct tdstA3dGENERAL_ForTransitions_* fn_p_stFindFreeMergeA3dGeneral(unsigned short*);

    if (p_stPreviousAnim->ucFlagMergeAnim == TRUE)
        return NULL;

    uwNumOfA3dGENERAL = p_stPreviousAnim->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, uwPreviousFrame);
    uwNumOfA3dGENERAL = p_stNextAnim->uwNumOfA3dGENERAL;
    p_stNextA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, uwNextFrame);

    p_stNewAnim = (struct tdstAnim3d_*)HMU_fn_p_vMalloc(sizeof(struct tdstAnim3d_), 1);
    if (p_stNewAnim == NULL)
        return NULL;

    p_stNewAnim->uwNumberOfFrames = ulNumberOfFramesForIntermAnim;
    p_stNewAnim->ucFrameRate = p_stPreviousAnim->ucFrameRate;
    p_stNewAnim->ucMaxNumberOfElements = p_stPreviousAnim->ucMaxNumberOfElements;
    p_stNewAnim->d_stAnimEvent = NULL;
    p_stNewAnim->ucNumberOfEvents = 0;

    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_CurrentNTTO = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwPreviousFrame].uwNumOfSavedFrame;
    p_stNextChannel = &gp_stChannels[p_stNextA3dGENERAL->uwNumOfFirstChannel];
    uwT_NextNTTO = gp_stOnlyFrames[p_stNextA3dGENERAL->uwNumOfFirstOnlyFrame + uwNextFrame].uwNumOfSavedFrame;

    iNbMorphTask = 0;
    for (uwCnt1 = 0; (uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels) && (iNbMorphTask < 64); uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_CurrentNTTO];
        p_NextFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stNextChannel->uwNumOfFirstFrame + uwT_NextNTTO];
        if (((unsigned char)gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject == 0) && ((unsigned char)gp_stNTTO[*p_NextFrameNumOfNTTO].uwTypeOfObject == 0)
            && (gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable != gp_stNTTO[*p_NextFrameNumOfNTTO].ucNumberInTable))
        {
            for (uwCnt2 = 0; (uwCnt2 < ulNumberOfFramesForIntermAnim) && (iNbMorphTask < 64); uwCnt2++)
            {
                ax_stTempoMorphArray[iNbMorphTask].ucNbTarget = 1;
                ax_stTempoMorphArray[iNbMorphTask].a_xIndexTargetMT[0] = gp_stNTTO[*p_NextFrameNumOfNTTO].ucNumberInTable;
                ax_stTempoMorphArray[iNbMorphTask].a_ucMorphingAmountMT[0] = (uwCnt2 * 100) / ulNumberOfFramesForIntermAnim;
                ax_stTempoMorphArray[iNbMorphTask].uwChannelNumber = uwCnt1;
                ax_stTempoMorphArray[iNbMorphTask].uwFrameNumber = uwCnt2;
                iNbMorphTask++;
            }
        }
        p_stCurrentChannel++;
        p_stNextChannel++;
    }

    if (iNbMorphTask == 0)
    {
        p_stNewAnim->d_stMorphDataArray = NULL;
    }
    else
    {
        p_stNewAnim->d_stMorphDataArray = (struct stMorphData*)HMU_fn_p_vMalloc(iNbMorphTask * sizeof(struct stMorphData), 1);
        if (p_stNewAnim->d_stMorphDataArray != NULL)
            memcpy(p_stNewAnim->d_stMorphDataArray, ax_stTempoMorphArray, iNbMorphTask * sizeof(struct stMorphData));
    }

    p_stNewAnim->ucFlagMergeAnim = 1;
    p_stA3dGENERAL = fn_p_stFindFreeMergeA3dGeneral(&p_stNewAnim->uwNumOfA3dGENERAL);
    if (p_stA3dGENERAL != NULL)
    {
        p_stA3dGENERAL->uwPrevious = p_stPreviousAnim->uwNumOfA3dGENERAL;
        p_stA3dGENERAL->uwNext = p_stNextAnim->uwNumOfA3dGENERAL;
        p_stA3dGENERAL->uwPreviousFrame = uwPreviousFrame;
        p_stA3dGENERAL->uwNextFrame = uwNextFrame;
        p_stA3dGENERAL->uwNumberOfMorphData = iNbMorphTask;
        p_stA3dGENERAL->uwNoSpeed = g_bNoSpeedForIntermAnim;
        p_stA3dGENERAL->xNLParameter = xNLParameter;
        return p_stNewAnim;
    }
    return NULL;
}

void fn_vDeleteIntermediateAnimation(struct tdstAnim3d_* p_stTempoAnim)
{
    fn_vReleaseMergeA3dGeneral(p_stTempoAnim->uwNumOfA3dGENERAL);
    if (p_stTempoAnim->d_stMorphDataArray != NULL)
        HMU_fn_vFree(&p_stTempoAnim->d_stMorphDataArray, 1);
    HMU_fn_vFree(&p_stTempoAnim, 1);
}

unsigned short fn_uwGetFrameInNextAnimForIntermAnim(struct tdstAnim3d_* p_stTempoAnim)
{
    struct tdstA3dGENERAL_ForTransitions_* p_stA3dGENERAL;
    extern struct tdstA3dGENERAL_ForTransitions_* fn_p_GetA3dGENERALForTransitions(unsigned short);
    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(p_stTempoAnim->uwNumOfA3dGENERAL);
    return p_stA3dGENERAL->uwNextFrame;
}

int fn_bTestSamePosition(struct tdstAnim3d_* p_stPreviousAnim, struct tdstAnim3d_* p_stNextAnim, unsigned short uwPreviousFrame, unsigned short uwNextFrame)
{
    unsigned int* p_stCurrentFrameKF;
    struct tdstA3dGENERAL_* p_stPreviousA3dGeneral;
    struct tdstA3dGENERAL_* p_stNextA3dGeneral;
    struct tdstChannel_* p_stPreviousChannel;
    struct tdstChannel_* p_stCurrentChannel;
    struct tdstKeyFrame_* p_stOldKeyFrame;
    struct tdstKeyFrame_* p_stNewKeyFrame;
    struct tdstKeyFrame_* p_stPreviousKeyFrame;
    struct tdstKeyFrame_* p_stNextKeyFrame;
    struct tdstKeyFrame_* a256_p_stPrevKeyFrames[256];
    struct tdstKeyFrame_* a256_p_stNextKeyFrames[256];
    unsigned short uwCnt1;

    memset(a256_p_stPrevKeyFrames, 0, sizeof(a256_p_stPrevKeyFrames));
    memset(a256_p_stNextKeyFrames, 0, sizeof(a256_p_stNextKeyFrames));

    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stPreviousAnim->uwNumOfA3dGENERAL, uwPreviousFrame);
    p_stPreviousChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (p_stPreviousChannel->uwChannelNumber != SEB_Invalid)
        {
            p_stCurrentFrameKF = &gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF + uwPreviousFrame];
            p_stOldKeyFrame = &gp_stKeyFrames[*p_stCurrentFrameKF];
            if (p_stOldKeyFrame->uwMask & SEB_xMaskLastKey)
            {
                if (p_stOldKeyFrame->uwMask & SEB_xTypeWrapLastKey)
                    p_stPreviousKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stPreviousChannel->ulNumOfFirstFrameKF]];
                else
                    p_stPreviousKeyFrame = p_stOldKeyFrame;
            }
            else
                p_stPreviousKeyFrame = p_stOldKeyFrame;
            a256_p_stPrevKeyFrames[uwCnt1] = p_stPreviousKeyFrame;
        }
        p_stPreviousChannel++;
    }

    p_stNextA3dGeneral = fn_p_GetA3dGENERAL(p_stNextAnim->uwNumOfA3dGENERAL, uwNextFrame);
    p_stCurrentChannel = &gp_stChannels[p_stNextA3dGeneral->uwNumOfFirstChannel];
    for (uwCnt1 = 0; uwCnt1 < p_stNextA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (p_stCurrentChannel->uwChannelNumber != SEB_Invalid)
        {
            p_stCurrentFrameKF = &gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF + uwNextFrame];
            p_stNewKeyFrame = &gp_stKeyFrames[*p_stCurrentFrameKF];
            if (p_stNewKeyFrame->uwMask & SEB_xMaskLastKey)
            {
                if (p_stNewKeyFrame->uwMask & SEB_xTypeWrapLastKey)
                    p_stNextKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF]];
                else
                    p_stNextKeyFrame = p_stNewKeyFrame;
            }
            else
                p_stNextKeyFrame = p_stNewKeyFrame;
            a256_p_stNextKeyFrames[uwCnt1] = p_stNextKeyFrame;
        }
        p_stCurrentChannel++;
    }

    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (memcmp(&gp_a3_xVectors[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfPosition], &gp_a3_xVectors[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfPosition], sizeof(struct MTH3D_tdstVector_)))
            return 0;
        if (memcmp(&gp_a4_xQuaternions[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfQuatOri], &gp_a4_xQuaternions[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfQuatOri], 8))
            return 0;
        if (memcmp(&gp_a3_xVectors[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfScaleValues], &gp_a3_xVectors[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfScaleValues], sizeof(struct MTH3D_tdstVector_)) ||
            memcmp(&gp_a4_xQuaternions[a256_p_stPrevKeyFrames[uwCnt1]->uwNumOfQuatSca], &gp_a4_xQuaternions[a256_p_stNextKeyFrames[uwCnt1]->uwNumOfQuatSca], 8))
            return 0;
    }

    return 1;
}

void fn_vUpdateFrameForSubAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame, unsigned char _ucAnimLevel)
{
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    struct tdstChannel_* p_stCurrentChannel;
    unsigned short uwT_NTTO;
    unsigned short uwCnt1;
    unsigned short uwCnt2;
    struct tdstElement3d_* p_stCurrentElement3d;
    unsigned short* p_CurrentFrameNumOfNTTO;

    uwCnt1 = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwCnt1, _uwFrame);
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_NTTO = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame].uwNumOfSavedFrame;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; p_stCurrentChannel++, uwCnt1++)
    {
        p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];
        p_stCurrentElement3d = _p_stFrame->p_stArrayOfElts3d;
        for (uwCnt2 = 0; uwCnt2 < _p_stFrame->p_stAnim->ucMaxNumberOfElements; uwCnt2++)
        {
            if (p_stCurrentElement3d[uwCnt2].ucChannelNumber == p_stCurrentChannel->uwChannelNumber)
            {
                if (*p_CurrentFrameNumOfNTTO != 0xFFFF)
                {
                    p_stCurrentElement3d = &p_stCurrentElement3d[uwCnt2];
                    p_stCurrentElement3d->wElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucNumberInTable;
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject;
                    p_stCurrentElement3d->ucTransparency = gp_stNTTO[*p_CurrentFrameNumOfNTTO].ucTransparency;
                    p_stCurrentElement3d->ucAnimLevel = _ucAnimLevel;
                }
                else
                {
                    p_stCurrentElement3d = &p_stCurrentElement3d[uwCnt2];
                    p_stCurrentElement3d->wElement = 0xFFFF;
                    p_stCurrentElement3d->ucChannelNumber = p_stCurrentChannel->uwChannelNumber;
                    p_stCurrentElement3d->bf1ActiveStatus = 1;
                    p_stCurrentElement3d->eTypeOfElement = 2;
                    p_stCurrentElement3d->ucTransparency = 0;
                    p_stCurrentElement3d->ucAnimLevel = 0xFF;
                }
                break;
            }
        }
    }
}

void fn_vUpdateFrameMatrixForSubAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, float _xFrame, struct tdstAChannel_* d_stChannelArray, unsigned char _ucAnimLevel, unsigned char bMergeWithMainAnim)
{
    unsigned short uwFrame;
    unsigned short uwNumOfA3dGENERAL;
    struct tdstChannel_* p_stCurrentChannel;
    struct tdstKeyFrame_* p_stCurrentKeyFrame;
    float xDT;
    unsigned short* p_CurrentFrameNumOfNTTO;
    unsigned short uwT_NTTO;
    float xTmp;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    unsigned short uwCnt1;
    struct tdstKeyFrame_* p_stOldKeyFrame;
    unsigned char bHierarchized;

    uwFrame = (unsigned short)fn_ulFrameFromFloat(_xFrame);
    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, MTH_M_xRealToLong(_xFrame));
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_NTTO = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwFrame].uwNumOfSavedFrame;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stCurrentChannel->uwChannelNumber != SEB_Invalid) && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bControlledChannel && !d_stChannelArray[p_stCurrentChannel->uwChannelNumber].bLipsChannel)
        {
            p_CurrentFrameNumOfNTTO = &gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO];
            p_stOldKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF + uwFrame]];

            if (p_stOldKeyFrame->uwMask & SEB_xMaskLastKey)
            {
                if (p_stOldKeyFrame->uwMask & SEB_xTypeWrapLastKey)
                {
                    p_stCurrentKeyFrame = &gp_stKeyFrames[gp_FramesKFIndex[p_stCurrentChannel->ulNumOfFirstFrameKF]];
                    xDT = MTH_M_xDiv(MTH_M_xSub(_xFrame, MTH_M_xLongToReal(p_stOldKeyFrame->uwFrameNumber)), MTH_M_xLongToReal(p_stCurrentA3dGENERAL->uwNumberOfFrames + p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
                }
                else
                {
                    xDT = 0.0f;
                    p_stCurrentKeyFrame = p_stOldKeyFrame;
                }
            }
            else
            {
                p_stCurrentKeyFrame = p_stOldKeyFrame + 1;
                if (p_stCurrentKeyFrame->uwFrameNumber == p_stOldKeyFrame->uwFrameNumber)
                    xDT = 0.0f;
                else
                    xDT = MTH_M_xDiv(MTH_M_xSub(_xFrame, MTH_M_xLongToReal(p_stOldKeyFrame->uwFrameNumber)), MTH_M_xLongToReal(p_stCurrentKeyFrame->uwFrameNumber - p_stOldKeyFrame->uwFrameNumber));
            }

            if ((p_stOldKeyFrame->swInterpolationParameter != 0) && (xDT != 0.0f))
            {
                xTmp = 0.00012207031f * (float)p_stCurrentKeyFrame->swInterpolationParameter;
                xDT = xDT * (1.0f + xDT * xTmp - xTmp);
            }

            bHierarchized = (gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject != SEB_Invalid) ? (unsigned char)(gp_stNTTO[*p_CurrentFrameNumOfNTTO].uwTypeOfObject & SEB_xTypeHierarchized) : (unsigned char)0;

            if (!PLA_bCheckDistForInterpol((struct HIE_tdstSuperObject_*)_p_stSuperObject))
                xDT = 0.0f;

            fn_v_InterpolBetweenKeys(p_stOldKeyFrame, p_stCurrentKeyFrame, p_stCurrentChannel, &d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1], bHierarchized, xDT);

            if (bMergeWithMainAnim & 1)
            {
                switch (uwFrame)
                {
                case 0:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.8f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.2f;
                break;
                case 1:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.6f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.4f;
                break;
                case 2:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.4f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.6f;
                break;
                case 3:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.2f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.8f;
                break;
                default:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.0f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 1.0f;
                break;
                }
            }

            if (bMergeWithMainAnim & 2)
            {
                switch (_p_stAnim3d->uwNumberOfFrames - uwFrame)
                {
                case 1:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.8f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.2f;
                break;
                case 2:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.6f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.4f;
                break;
                case 3:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.4f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.6f;
                break;
                case 4:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.2f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 0.8f;
                break;
                default:
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.0f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 1.0f;
                break;
                }
            }

            if (bMergeWithMainAnim == 0)
            {
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[0].xPercent = 0.0f;
                d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ax_InterpolatedPositions[1].xPercent = 1.0f;
            }

            d_stChannelArray[p_stCurrentChannel->uwChannelNumber].ucNbInterpolatedPositions = 2;
        }
        p_stCurrentChannel++;
    }
}

int fn_v_MergePositions(struct tdstChannel_* p_stChannel, struct tdstAChannel_* p_stCurrentChannel, unsigned char bHierarchized)
{
    float xRatio;
    struct MTH3D_tdstVector_ stVector;
    struct MTH3D_tdstVector_ stVector2;
    float a4_xQuat[4];
    struct MAT_tdstTransformation_ stTempTransform;
    unsigned char i;

    if (p_stCurrentChannel->ucNbInterpolatedPositions == 1)
        MAT_fn_vInitTransformationWithNormQuaternion(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->ax_InterpolatedPositions[0].stRot);
    else if (p_stCurrentChannel->ax_InterpolatedPositions[0].xPercent == 0.0f)
        MAT_fn_vInitTransformationWithNormQuaternion(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->ax_InterpolatedPositions[1].stRot);
    else
    {
        fn_v_QuatSlerp(a4_xQuat, p_stCurrentChannel->ax_InterpolatedPositions[0].stRot, p_stCurrentChannel->ax_InterpolatedPositions[1].stRot, p_stCurrentChannel->ax_InterpolatedPositions[1].xPercent);
        MAT_fn_vInitTransformationWithNormQuaternion(p_stCurrentChannel->hSupObject->hLocalMatrix, a4_xQuat);
    }

    if (p_stCurrentChannel->ucNbInterpolatedPositions == 1)
    {
        if (!(MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xX, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xY, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xZ, 1.0f, 0.005f)))
        {
            if (MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xX, p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xY, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xX, p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xZ, 0.005f))
                MAT_fn_vZoom(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xX);
            else if (MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[0], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[1], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[2], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[3], 1.0f, 0.005f))
                MAT_fn_vSetScale(p_stCurrentChannel->hSupObject->hLocalMatrix, &p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca);
            else
            {
                MAT_fn_vInitTransformationWithNonDiagonalScale(&stTempTransform, &p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca, p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca);
                MAT_fn_vCompose(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->hSupObject->hLocalMatrix, &stTempTransform);
            }
        }
    }
    else if (p_stCurrentChannel->ax_InterpolatedPositions[0].xPercent == 0.0f)
    {
        if (!(MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xX, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xY, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xZ, 1.0f, 0.005f)))
        {
            if (MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xX, p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xY, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xX, p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xZ, 0.005f))
                MAT_fn_vZoom(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xX);
            else if (MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[0], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[1], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[2], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[3], 1.0f, 0.005f))
                MAT_fn_vSetScale(p_stCurrentChannel->hSupObject->hLocalMatrix, &p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca);
            else
            {
                MAT_fn_vInitTransformationWithNonDiagonalScale(&stTempTransform, &p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca, p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca);
                MAT_fn_vCompose(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->hSupObject->hLocalMatrix, &stTempTransform);
            }
        }
    }
    else
    {
        stVector.xX = p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xX * p_stCurrentChannel->ax_InterpolatedPositions[0].xPercent + p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xX * p_stCurrentChannel->ax_InterpolatedPositions[1].xPercent;
        stVector.xY = p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xY * p_stCurrentChannel->ax_InterpolatedPositions[0].xPercent + p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xY * p_stCurrentChannel->ax_InterpolatedPositions[1].xPercent;
        stVector.xZ = p_stCurrentChannel->ax_InterpolatedPositions[0].stVecSca.xZ * p_stCurrentChannel->ax_InterpolatedPositions[0].xPercent + p_stCurrentChannel->ax_InterpolatedPositions[1].stVecSca.xZ * p_stCurrentChannel->ax_InterpolatedPositions[1].xPercent;
        if (!(MTH_M_bEqualWithEpsilon(stVector.xX, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(stVector.xY, 1.0f, 0.005f) && MTH_M_bEqualWithEpsilon(stVector.xZ, 1.0f, 0.005f)))
        {
            if (MTH_M_bEqualWithEpsilon(stVector.xX, stVector.xY, 0.005f) && MTH_M_bEqualWithEpsilon(stVector.xX, stVector.xZ, 0.005f))
                MAT_fn_vZoom(p_stCurrentChannel->hSupObject->hLocalMatrix, stVector.xX);
            else if (MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[0], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[1], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[2], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca[3], 1.0f, 0.005f)
                  && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[0], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[1], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[2], 0.0f, 0.005f) && MTH_M_bEqualWithEpsilon(p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca[3], 1.0f, 0.005f))
                MAT_fn_vSetScale(p_stCurrentChannel->hSupObject->hLocalMatrix, &stVector);
            else
            {
                fn_v_QuatSlerp(a4_xQuat, p_stCurrentChannel->ax_InterpolatedPositions[0].stRotSca, p_stCurrentChannel->ax_InterpolatedPositions[1].stRotSca, p_stCurrentChannel->ax_InterpolatedPositions[1].xPercent);
                MAT_fn_vInitTransformationWithNonDiagonalScale(&stTempTransform, &stVector, a4_xQuat);
                MAT_fn_vCompose(p_stCurrentChannel->hSupObject->hLocalMatrix, p_stCurrentChannel->hSupObject->hLocalMatrix, &stTempTransform);
            }
        }
    }

    memset(&stVector, 0, sizeof(stVector));
    for (i = 0; i < p_stCurrentChannel->ucNbInterpolatedPositions; i++)
    {
        xRatio = p_stCurrentChannel->ax_InterpolatedPositions[i].xPercent;
        if (xRatio > 0.0f)
        {
            stVector.xX += p_stCurrentChannel->ax_InterpolatedPositions[i].stPos.xX * xRatio;
            stVector.xY += p_stCurrentChannel->ax_InterpolatedPositions[i].stPos.xY * xRatio;
            stVector.xZ += p_stCurrentChannel->ax_InterpolatedPositions[i].stPos.xZ * xRatio;
        }
    }

    if (!bHierarchized)
    {
        MAT_fn_vApplyOnVector(&stVector2, p_stCurrentChannel->hSupObject->hLocalMatrix, &gp_a3_xVectors[p_stChannel->uwNumOfLocalPivotPos]);
        MAT_fn_vSetTranslationSub(p_stCurrentChannel->hSupObject->hLocalMatrix, &stVector, &stVector2);
    }
    else
    {
        struct MAT_tdstTransformation_* hMatrix = p_stCurrentChannel->hSupObject->hLocalMatrix;
        MAT_M_vSetTranslation(hMatrix, &stVector);
    }
}

void fn_vComputeFinalFrameMatrix(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstAnim3d_* _p_stAnim3d, float _xFrame)
{
    unsigned short uwNumOfA3dGENERAL;
    unsigned short uwCnt1;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    struct tdstChannel_* p_stCurrentChannel;
    struct tdstAChannel_* hArrayOfChannels;
    unsigned short uwT_NTTO;
    unsigned char bHierarchized;

    extern void fn_vComputeFinalFrameMatrixForInterAnim(struct HIE_tdstSuperObject_*, struct tdstAnim3d_*, float);

    uwT_NTTO = (unsigned short)fn_ulFrameFromFloat(_xFrame);
    if (uwT_NTTO >= _p_stAnim3d->uwNumberOfFrames)
        return;

    if (_p_stAnim3d->ucFlagMergeAnim)
    {
        fn_vComputeFinalFrameMatrixForInterAnim(p_stSuperObject, _p_stAnim3d, _xFrame);
        return;
    }

    hArrayOfChannels = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(uwNumOfA3dGENERAL, 0);
    p_stCurrentChannel = &gp_stChannels[p_stCurrentA3dGENERAL->uwNumOfFirstChannel];
    uwT_NTTO = gp_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + uwT_NTTO].uwNumOfSavedFrame;

    for (uwCnt1 = 0; uwCnt1 < p_stCurrentA3dGENERAL->uwNumberOfChannels; uwCnt1++)
    {
        if ((p_stCurrentChannel->uwChannelNumber != SEB_Invalid) && !hArrayOfChannels[p_stCurrentChannel->uwChannelNumber].bControlledChannel && !hArrayOfChannels[p_stCurrentChannel->uwChannelNumber].bLipsChannel)
        {
            bHierarchized = (gp_stNTTO[gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO]].uwTypeOfObject != SEB_Invalid) ? (unsigned char)(gp_stNTTO[gp_FramesNumOfNTTO[p_stCurrentChannel->uwNumOfFirstFrame + uwT_NTTO]].uwTypeOfObject & SEB_xTypeHierarchized) : 0;

            fn_v_MergePositions(p_stCurrentChannel, &hArrayOfChannels[p_stCurrentChannel->uwChannelNumber], bHierarchized);
        }
        p_stCurrentChannel++;
    }
}
void fn_vComputeFinalFrameMatrixForInterAnim(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstAnim3d_* _p_stAnim3d)
{
    struct tdstA3dGENERAL_ForTransitions_* p_stA3dGENERAL;
    struct tdstA3dGENERAL_* p_stPreviousA3dGeneral;
    struct tdstChannel_* p_stPreviousChannel;
    unsigned short uwNumOfA3dGENERAL;
    unsigned short uwPreviousT_NTTO;
    unsigned short uwCnt1;
    unsigned char bHierarchized;
    struct tdstAChannel_* hArrayOfChannels;

    hArrayOfChannels = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->hArrayOfChannels;

    uwNumOfA3dGENERAL = _p_stAnim3d->uwNumOfA3dGENERAL;
    p_stA3dGENERAL = fn_p_GetA3dGENERALForTransitions(uwNumOfA3dGENERAL);
    p_stPreviousA3dGeneral = fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwPrevious, p_stA3dGENERAL->uwPreviousFrame);
    fn_p_GetA3dGENERAL(p_stA3dGENERAL->uwNext, p_stA3dGENERAL->uwNextFrame);
    p_stPreviousChannel = &gp_stChannels[p_stPreviousA3dGeneral->uwNumOfFirstChannel];
    uwPreviousT_NTTO = gp_stOnlyFrames[p_stPreviousA3dGeneral->uwNumOfFirstOnlyFrame + p_stA3dGENERAL->uwPreviousFrame].uwNumOfSavedFrame;

    for (uwCnt1 = 0; uwCnt1 < p_stPreviousA3dGeneral->uwNumberOfChannels; uwCnt1++)
    {
        if (p_stPreviousChannel->uwChannelNumber != SEB_Invalid && !hArrayOfChannels[p_stPreviousChannel->uwChannelNumber].bControlledChannel && !hArrayOfChannels[p_stPreviousChannel->uwChannelNumber].bLipsChannel)
        {
            bHierarchized = (gp_stNTTO[gp_FramesNumOfNTTO[p_stPreviousChannel->uwNumOfFirstFrame + uwPreviousT_NTTO]].uwTypeOfObject != SEB_Invalid) ? (unsigned char)(gp_stNTTO[gp_FramesNumOfNTTO[p_stPreviousChannel->uwNumOfFirstFrame + uwPreviousT_NTTO]].uwTypeOfObject & SEB_xTypeHierarchized) : 0;

            fn_v_MergePositions(p_stPreviousChannel, &hArrayOfChannels[p_stPreviousChannel->uwChannelNumber], bHierarchized);
        }
        p_stPreviousChannel++;
    }
}
