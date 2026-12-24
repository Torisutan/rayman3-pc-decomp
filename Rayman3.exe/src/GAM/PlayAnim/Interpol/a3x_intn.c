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

typedef signed short	tdxSShortQuater4[4];
extern	tdxSShortQuater4			*p_a4_xQuaternions;
extern	struct tdstOnlyFrame_				*p_stOnlyFrames;

void fn_vUpdateFrameForInterAnim(void* _p_stSuperObject, struct tdstFrame3d_* _p_stFrame, struct tdstAnim3d_* _p_stAnim3d, unsigned short _uwFrame);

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

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == 0xFFFF)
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

    if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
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
        if (p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF)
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

    p_stCurrentOnlyFrame = &p_stOnlyFrames[p_stCurrentA3dGENERAL->uwNumOfFirstOnlyFrame + _uwFrame];

    if (p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == SEB_Invalid)
    {
        return NULL;
    }
    else
    {
        float a4_xQuatOri[4];

        fn_v_ExpandQuat(a4_xQuatOri,p_a4_xQuaternions[p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat]);

        fn_v_QuatToMatrix((float (*)[3])(p_stMatrix), a4_xQuatOri);

        return p_stMatrix;
    }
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

    if ((p_stCurrentOnlyFrame->uwNumOfAngularSpeedQuat == 0xFFFF) || (p_stA3dGENERAL->uwNoSpeed != 0))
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

    if ((p_stCurrentOnlyFrame->uwNumOfSpeedVector == 0xFFFF) || (p_stA3dGENERAL->uwNoSpeed != 0))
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
