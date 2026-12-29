#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "acp_base.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "HMU.h"
#include "LST.h"
#include "PLD.h"
#include "RND.h"
#include "VID.h"
#include "GLI.h"
#include "cdapfn.h"
#include "GLI/Specif/VisuS_st.h"

#include "POS.h"

static __inline struct tdstState_* fn_h3dDataGetFirstStateOfAction(struct tdst3dData_* h_3dData);

CDAPFN_DECLARE_GLOBAL(PLA_fn_vCreateAndInitHeaps);
void PLA_fn_vCreateAndInitHeaps(void);
CDAPFN_DEFINE_RECORDS(PLA_fn_vCreateAndInitHeaps);

struct stSwapInfo_ {
    struct GEO_tdstGeometricObject_ stGeoObjTemp;
    struct GEO_tdstGeometricObject_ stGeoObjTempSHW;
    union GEO_tduVSObject_ ax_pstGeoObjTemp[2];
    struct PO_tdstPhysicalObject_** pp_stPhysicalObject;
    struct PO_tdstPhysicalObject_* p_stPhysicalObject;
    struct PO_tdstPhysicalObject_ stPhysicalObject;
    struct GEO_tdstVisualSet_ stVisualSet;
    struct HIE_tdstSuperObject_* p_stSuperObject;
};

struct stDeformationMatricesInfo_ {
    unsigned char bUsed;
    struct MAT_tdstTransformation_ stMatrix;
    struct MAT_tdstTransformation_ stMatrixForNormalsInverted;
    struct MAT_tdstTransformation_ stMatrixForNormals;
};

static struct HIE_tdstSuperObject_* gp_stActorSO;

static unsigned int gulNumberOfChannels;

static unsigned int gulSwapAllocationIndex;

static unsigned int gulVectorAllocationIndex;

static struct stSwapInfo_ gax_stSwapInfo[256];

static struct MAT_tdstTransformation_* PLA_g_d_stMatrixHeap;

static unsigned int PLA_g_ulNbAllocInSupObjHeap;

static unsigned int PLA_g_ulCurrentPosInSupObjHeap;

static unsigned short PLA_g_a_wStateOfSupObjHeap[1024];

static struct HIE_tdstSuperObject_* PLA_g_d_stSupObjHeap;
int g_bAnimConstantSpeed = FALSE;
struct tdst3dData_* gh_st3dData = NULL;

#define PLA_M_vIsolateSupObj(_hSO) LST2_M_DynamicIsolate((_hSO));

#define MTH3D_M_vSetIdentityMatrix(_M) \
    { (_M)->stCol_0.xX = 1.0f; (_M)->stCol_0.xY = 0.0f; (_M)->stCol_0.xZ = 0.0f; \
      (_M)->stCol_1.xX = 0.0f; (_M)->stCol_1.xY = 1.0f; (_M)->stCol_1.xZ = 0.0f; \
      (_M)->stCol_2.xX = 0.0f; (_M)->stCol_2.xY = 0.0f; (_M)->stCol_2.xZ = 1.0f; }

#define MTH3D_M_vMulMatrixVectorWithoutBuffer(_VDst, _M, _VSrc) \
    { (_VDst)->xX = MTH3D_M_xDotRow((_M)->stCol_0.xX, (_VSrc)->xX, (_M)->stCol_1.xX, (_VSrc)->xY, (_M)->stCol_2.xX, (_VSrc)->xZ); \
      (_VDst)->xY = MTH3D_M_xDotRow((_M)->stCol_0.xY, (_VSrc)->xX, (_M)->stCol_1.xY, (_VSrc)->xY, (_M)->stCol_2.xY, (_VSrc)->xZ); \
      (_VDst)->xZ = MTH3D_M_xDotRow((_M)->stCol_0.xZ, (_VSrc)->xX, (_M)->stCol_1.xZ, (_VSrc)->xY, (_M)->stCol_2.xZ, (_VSrc)->xZ); }

struct HIE_tdstSuperObject_* CAM_fn_hGetActiveCamera(i);

#define PLA_M_hGetChannelMatrix(_uwChannel) \
    (gh_st3dData->hArrayOfChannels[_uwChannel].hZoomSupObject ? gh_st3dData->hArrayOfChannels[_uwChannel].hZoomSupObject->hGlobalMatrix : gh_st3dData->hArrayOfChannels[_uwChannel].hSupObject->hGlobalMatrix)
void FUN_0058ab20(struct MAT_tdstTransformation_* _hTransform, struct MTH3D_tdstMatrix_* _p_stRotation, struct MTH3D_tdstVector_* _p_stTranslation);

static struct stDeformationMatricesInfo_ DAT_005d2ce0[256];

void PLA_fn_vComputeNextFrame(struct HIE_tdstSuperObject_* p_stSuperObject);
void PLA_fn_vCreateAndInitHeaps(void);
struct HIE_tdstSuperObject_* PLA_fn_hFindNextFreeSupObj(void);
void __cdecl PLA_fn_vReleaseSuperObjectInHeap(struct HIE_tdstSuperObject_* _hSupObj);
void PLA_fn_vInitAllChildInHeapNewAnim( struct HIE_tdstSuperObject_* p_stSuperObject , struct tdstAnim3d_* p_stCurrentAnim, unsigned short _uwFrameNumber);
void PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
void PLA_fn_vRefreshGlobalMatrixUnderCharacter(struct HIE_tdstSuperObject_* _hSprObj);
unsigned char FUN_00457c40(struct HIE_tdstSuperObject_* p_stSuperObject);
struct tdstState_* fn_hMergeAnimForInterpolation(struct tdstAnim3d_* p_stPreviousAnim, unsigned short uwPreviousFrame, struct tdstState_* h_WantedState, unsigned short uwFirstFrameInWantedState, struct HIE_tdstSuperObject_* p_stSuperObject, unsigned int ulNbFramesForIntermAnim, float xNLParameter);

struct MTH3D_tdstVector_ stVectorStack[11000];
unsigned int PLA_g_ulMaxOccupationOfChannels;
unsigned int PLA_g_ulMaxOccupationOfSupObjHeap;
unsigned int g_Randomhandle;
struct stMorphData* gp_stMorphData;

__inline float MTH3D_M_xDotRow(float _xA0, float _xB0, float _xA1, float _xB1, float _xA2, float _xB2)
{
    float _xResult;
    _xResult = _xA0 * _xB0 + _xA1 * _xB1 + _xA2 * _xB2;
    return _xResult;
}

static __inline
struct tdstState_* fn_h3dDataGetFirstStateOfAction(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_FirstStateOfAction);
}

static __inline
struct tdstState_* fn_h3dDataGetWantedState(struct tdst3dData_* h_3dData)
{
	return(h_3dData->h_WantedState);
}

static __inline struct HIE_tdstSuperObject_ *HIE_fn_hGetElementFromSuperObjectTab(struct HIE_tdstSuperObject_ *_hTab, long _lIndex)
{
	return _hTab+_lIndex;
}

__inline struct tdstFrame3d_* PLA_fn_p_stGetFrame3d(struct tdst3dData_* h_3dData)
{
    return &h_3dData->stFrame3d;
}

__inline struct tdstAChannel_* PLA_fn_p_stGetChannel(struct tdst3dData_* h_3dData, unsigned char ucChannel)
{
    return &h_3dData->hArrayOfChannels[ucChannel];
}

void FUN_004545c0(void)
{
    memset(PLA_g_a_wStateOfSupObjHeap, 0, sizeof(PLA_g_a_wStateOfSupObjHeap));
}

float FUN_004545e0(struct HIE_tdstSuperObject_* p_stSuperObject1, struct HIE_tdstSuperObject_* p_stSuperObject2)
{
    struct MTH3D_tdstVector_* p_stPosition;
    struct MTH3D_tdstVector_ stPosition1;
    struct MTH3D_tdstVector_ stPosition2;

    p_stPosition = POS_fn_vGetTranslationVectorReadOnly(p_stSuperObject1->hGlobalMatrix);
    MTH3D_M_vCopyVector(&stPosition1, p_stPosition);
    p_stPosition = POS_fn_vGetTranslationVectorReadOnly(p_stSuperObject2->hGlobalMatrix);
    MTH3D_M_vCopyVector(&stPosition2, p_stPosition);
    MTH3D_M_vSubVector(&stPosition1, &stPosition1, &stPosition2);
    return (float)sqrt((double)(MTH_M_xAdd(MTH_M_xAdd(MTH_M_xSqr(stPosition1.xX), MTH_M_xSqr(stPosition1.xY)), MTH_M_xSqr(stPosition1.xZ))));
}

unsigned char PLA_bCheckDistForMorph(struct HIE_tdstSuperObject_* p_stActorSO)
{
    unsigned char i;
    float xResult;
    float xNorm;
    struct tdst3dData_* h_Current3dData;

    xResult = 3.402822e38f;
    h_Current3dData = p_stActorSO->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004545e0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoMorphing > xResult);
}

unsigned char PLA_bCheckDistForDEnv(struct HIE_tdstSuperObject_* p_stActorSO)
{
    unsigned char i;
    float xResult;
    float xNorm;
    struct tdst3dData_* h_Current3dData;

    xResult = 3.402822e38f;
    h_Current3dData = p_stActorSO->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004545e0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoDEnv > xResult);
}

unsigned char PLA_bCheckDistForInterpol(struct HIE_tdstSuperObject_* p_stActorSO)
{
    unsigned char i;
    float xResult;
    float xNorm;
    struct tdst3dData_* h_Current3dData;

    xResult = 3.402822e38f;
    h_Current3dData = p_stActorSO->hLinkedObject.p_stCharacter->h_3dData;
    for (i = 0; i < g_stEngineStructure.ucNumberOfPlayersInMultiMode; i++)
    {
        xNorm = FUN_004545e0(p_stActorSO, CAM_fn_hGetActiveCamera(i));
        if (xNorm < xResult)
            xResult = xNorm;
    }
    return (h_Current3dData->xDistNoInterpol > xResult);
}

int fn_iCompareMorphData(struct stMorphData* p_stFirstElement, struct stMorphData* p_stSecondElement)
{
    if (p_stFirstElement->uwChannelNumber < p_stSecondElement->uwChannelNumber)
        return -1;
    if (p_stFirstElement->uwChannelNumber > p_stSecondElement->uwChannelNumber)
        return 1;

    if (p_stFirstElement->uwFrameNumber < p_stSecondElement->uwFrameNumber)
        return -1;

    return p_stFirstElement->uwFrameNumber > p_stSecondElement->uwFrameNumber;
}

struct stMorphData* PLA_fn_p_stGetMorphData(struct tdstAnim3d_* p_stAnim, int uwChannel, unsigned short uwFrame)
{
    struct stMorphData stKey;
    struct tdstA3dGENERAL_ForTransitions_* p_stA3d;
    int i;
    struct tdstA3dGENERAL_* p_stA3dG;

    if (!p_stAnim->ucFlagMergeAnim)
    {
        stKey.uwFrameNumber = uwFrame;
        stKey.uwChannelNumber = uwChannel;
        p_stA3dG = fn_p_GetA3dGENERAL(p_stAnim->uwNumOfA3dGENERAL, uwFrame);
        return (struct stMorphData*)bsearch(&stKey, p_stAnim->d_stMorphDataArray, p_stA3dG->uwNumberOfMorphData, sizeof(struct stMorphData), (int (*)(const void*, const void*))fn_iCompareMorphData);
    }
    p_stA3d = fn_p_GetA3dGENERALForTransitions(p_stAnim->uwNumOfA3dGENERAL);
    for (i = 0; i < p_stA3d->uwNumberOfMorphData; i++)
    {
        if (p_stAnim->d_stMorphDataArray[i].uwChannelNumber == uwChannel && p_stAnim->d_stMorphDataArray[i].uwFrameNumber == uwFrame)
            return &p_stAnim->d_stMorphDataArray[i];
    }
    return NULL;
}

void PLA_fn_vStopCurrentMorphAnim(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    int i;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    p_stCurrentAnim = h_Current3dData->h_CurrentState->p_stAnim;

    if (p_stCurrentAnim && p_stCurrentAnim->d_stMorphDataArray && h_Current3dData->stFrame3d.p_stArrayOfElts3d)
    {
        for (i = 0; i < p_stCurrentAnim->ucMaxNumberOfElements; i++)
        {
            MOR_fn_xStopMorph(p_stSuperObject, h_Current3dData->stFrame3d.p_stArrayOfElts3d[i].ucChannelNumber);
        }
    }
}

void PLA_fn_vDoFrame(struct tdstAnim3d_* p_stCurrentAnim, float xCurrentFrame, struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdstElement3d_* p_stElt3d;
    struct tdstElement3d_* p_stElt3dStop;
    struct tdst3dData_* h_Current3dData;
    struct HIE_tdstSuperObject_* p_stTargetSO;
    struct tdstObjectsTableElement_* d_stCurrentObjectsTable;
    struct tdstObjectsTableElement_* p_stCurrentObjectsTableElement;
    short wElement;
    struct PO_tdstPhysicalObject_* hPhysicalObject;
    int i;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstAnim3d_* p_stActualAnim;
    unsigned short uwActualFrame;
    int iCameraChannel;
    float xCurrentFrameForMorph;
    struct tdstAChannel_* p_stLipsChannel;
    struct HIE_tdstSuperObject_* p_stSO_Child;
    short xMorphTaskIndex;
    struct stMorphData* p_stMorphDataKF2;
    struct CINE_tdstChannelLink_* hElement;
    struct HIE_tdstSuperObject_* hChild;
    struct tdstAChannel_* p_stChannel;
    struct stMorphData* p_stMorphDataKF1;
    float xTransparency;
    struct tdstFrame3d_* p_stFrame3d;

    iCameraChannel = -1;
    xCurrentFrameForMorph = xCurrentFrame;
    p_stLipsChannel = NULL;

    if (!p_stCurrentAnim->uwNumberOfFrames)
        return;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    d_stCurrentObjectsTable = h_Current3dData->h_CurrentObjectsTable->d_stObjectsTable;
    xTransparency = HIE_fn_fGetSuperObjectTransparenceLevel(p_stSuperObject);
    p_stFrame3d = PLA_fn_p_stGetFrame3d(h_Current3dData);

    fn_vUpdateFrame(p_stSuperObject, p_stFrame3d, p_stCurrentAnim, (unsigned short)MTH_M_xRealToLong(xCurrentFrame));

    hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn;
    i = 0;
    while (hSubAnimInUse)
    {
        fn_vUpdateFrameForSubAnim(p_stSuperObject, p_stFrame3d, hSubAnimInUse->p_stTheSubAnim->p_stSubAnim, (unsigned short)MTH_M_xRealToLong(hSubAnimInUse->xFrameNumber), (unsigned char)(i + 1));
        hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn;
        i++;
    }

    p_stElt3d = p_stFrame3d->p_stArrayOfElts3d;
    p_stElt3dStop = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;

    while (p_stElt3d != p_stElt3dStop)
    {
        if (p_stElt3d->ucChannelNumber == C_ucUnknownChannel)
        {
            p_stElt3d++;
            continue;
        }

        if (p_stElt3d->ucAnimLevel != 0)
        {
            LST2_M_DynamicGetElementNumber(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, p_stElt3d->ucAnimLevel - 1, i);
            if (!hSubAnimInUse)
            {
                p_stElt3d->ucAnimLevel = 0;
                p_stActualAnim = p_stCurrentAnim;
                uwActualFrame = (unsigned short)MTH_M_xRealToLong(xCurrentFrame);
            }
            else
            {
                p_stActualAnim = hSubAnimInUse->p_stTheSubAnim->p_stSubAnim;
                uwActualFrame = (unsigned short)MTH_M_xRealToLong(hSubAnimInUse->xFrameNumber);
                xCurrentFrameForMorph = hSubAnimInUse->xFrameNumber;
            }
        }
        else
        {
            p_stActualAnim = p_stCurrentAnim;
            uwActualFrame = (unsigned short)MTH_M_xRealToLong(xCurrentFrame);
        }

        p_stChannel = PLA_fn_p_stGetChannel(h_Current3dData, p_stElt3d->ucChannelNumber);

        if (p_stChannel->bLipsChannel)
            p_stLipsChannel = p_stChannel;

        p_stTargetSO = p_stChannel->hSupObject;

        if (p_stElt3d->eTypeOfElement == 0 && p_stElt3d->bf1ActiveStatus)
        {
            wElement = p_stElt3d->wElement;
            p_stCurrentObjectsTableElement = d_stCurrentObjectsTable + wElement;
            if (p_stCurrentObjectsTableElement->wTypeOfTarget != 0xFFFF)
            {
                if (p_stCurrentObjectsTableElement->p_stCustomZoom)
                {
                    if (!p_stChannel->hZoomSupObject)
                    {
                        p_stTargetSO->ulTypeOfLinkedObject = HIE_C_ulSuperObject;
                        p_stTargetSO->hLinkedObject.p_stSuperObject = NULL;
                        p_stSO_Child = PLA_fn_hFindNextFreeSupObj();
                        HIE_fn_vSuperObjectAddTail(p_stTargetSO, p_stSO_Child);
                        p_stChannel->hZoomSupObject = p_stSO_Child;
                    }
                    else
                        p_stSO_Child = p_stChannel->hZoomSupObject;
                    MAT_fn_vSetIdentity(p_stSO_Child->hLocalMatrix);
                    MAT_fn_vSetScale(p_stSO_Child->hLocalMatrix, p_stCurrentObjectsTableElement->p_stCustomZoom);
                    if (MTH_M_bLessZero(p_stCurrentObjectsTableElement->p_stCustomZoom->xX * (p_stCurrentObjectsTableElement->p_stCustomZoom->xY * p_stCurrentObjectsTableElement->p_stCustomZoom->xZ)))
                    {
                        p_stSO_Child->lDrawModeMask &= ~0x80000;
                    }
                    p_stTargetSO = p_stSO_Child;
                }
                else if (p_stChannel->hZoomSupObject)
                {
                    LST2_M_DynamicIsolate(p_stChannel->hZoomSupObject);
                    PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                    p_stChannel->hZoomSupObject = NULL;
                }

                if (!p_stActualAnim->d_stMorphDataArray)
                {
                    if (p_stElt3d->ucAnimLevel)
                        MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                    if (p_stCurrentObjectsTableElement->wTypeOfTarget == 0)
                    {
                        hPhysicalObject = fn_hGetMorphedObjectInChannel(fn_h3dDataGetMorphChannelList(h_Current3dData), p_stElt3d->ucChannelNumber);
                        if (!hPhysicalObject)
                            hPhysicalObject = (struct PO_tdstPhysicalObject_*)p_stCurrentObjectsTableElement->h_Target;
                        p_stTargetSO->ulTypeOfLinkedObject = hPhysicalObject ? HIE_C_ulPO : HIE_C_ulSuperObject;
                        p_stTargetSO->hLinkedObject.p_stPhysicalObject = hPhysicalObject;
                    }
                    else if (p_stCurrentObjectsTableElement->wTypeOfTarget == 4)
                    {
                        p_stTargetSO->ulTypeOfLinkedObject = p_stCurrentObjectsTableElement->h_Target ? HIE_C_ulPO_Mirror : HIE_C_ulSuperObject;
                        p_stTargetSO->hLinkedObject.p_Void = p_stCurrentObjectsTableElement->h_Target;
                    }
                }
                else
                {
                    if (p_stCurrentObjectsTableElement->wTypeOfTarget == 0)
                    {
                        p_stMorphDataKF1 = PLA_fn_p_stGetMorphData(p_stActualAnim, p_stElt3d->ucChannelNumber, uwActualFrame);
                        if (uwActualFrame + 1 < p_stActualAnim->uwNumberOfFrames)
                            p_stMorphDataKF2 = PLA_fn_p_stGetMorphData(p_stActualAnim, p_stElt3d->ucChannelNumber, uwActualFrame + 1);
                        else
                            p_stMorphDataKF2 = PLA_fn_p_stGetMorphData(p_stActualAnim, p_stElt3d->ucChannelNumber, uwActualFrame);

                        if (!p_stMorphDataKF1 || !PLA_bCheckDistForMorph(p_stSuperObject))
                        {
                            MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                            p_stTargetSO->ulTypeOfLinkedObject = p_stCurrentObjectsTableElement->h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject;
                            p_stTargetSO->hLinkedObject.p_Void = p_stCurrentObjectsTableElement->h_Target;
                        }
                        else if (((struct PO_tdstPhysicalObject_*)d_stCurrentObjectsTable[p_stMorphDataKF1->a_xIndexTargetMT[0]].h_Target)->_hVisualSet->xType == 0)
                        {
                            if ((p_stMorphDataKF1 && p_stMorphDataKF1->a_ucMorphingAmountMT[0] < 100) || (p_stMorphDataKF2 && p_stMorphDataKF2->a_ucMorphingAmountMT[0] < 100) || p_stMorphDataKF1->ucNbTarget > 1)
                            {
                                unsigned char uc;
                                float axRatio[10];
                                float xMorphingInterpolationRatio;
                                unsigned char ucAmount1;
                                unsigned char ucAmount2;
                                unsigned char uc2;
                                int bFound;

                                xMorphingInterpolationRatio = xCurrentFrameForMorph - (float)uwActualFrame;
                                for (uc = 0; uc < p_stMorphDataKF1->ucNbTarget; uc++)
                                {
                                    bFound = 0;
                                    for (uc2 = 0; p_stMorphDataKF2 && uc2 < p_stMorphDataKF2->ucNbTarget; uc2++)
                                    {
                                        if (p_stMorphDataKF1->a_xIndexTargetMT[uc] == p_stMorphDataKF2->a_xIndexTargetMT[uc2])
                                        {
                                            bFound = 1;
                                            break;
                                        }
                                    }
                                    ucAmount1 = p_stMorphDataKF1 ? p_stMorphDataKF1->a_ucMorphingAmountMT[uc] : 0;
                                    if (bFound && p_stMorphDataKF2)
                                        ucAmount2 = p_stMorphDataKF2->a_ucMorphingAmountMT[uc2];
                                    else
                                        ucAmount2 = 0;
                                    axRatio[uc] = ((float)ucAmount1 / 100.0f) * (1.0f - xMorphingInterpolationRatio);
                                    axRatio[uc] += ((float)ucAmount2 / 100.0f) * xMorphingInterpolationRatio;
                                }
                                xMorphTaskIndex = MOR_fn_xMorphing(p_stSuperObject, wElement, p_stMorphDataKF1->a_xIndexTargetMT, p_stMorphDataKF1->ucNbTarget, axRatio, p_stElt3d->ucChannelNumber, 4);
                                if (xMorphTaskIndex != -1)
                                {
                                    hPhysicalObject = MOR_fn_hGetMorphedObject(xMorphTaskIndex);
                                    p_stTargetSO->ulTypeOfLinkedObject = hPhysicalObject ? HIE_C_ulPO : HIE_C_ulSuperObject;
                                    p_stTargetSO->hLinkedObject.p_stPhysicalObject = hPhysicalObject;
                                }
                                else
                                {
                                    p_stTargetSO->ulTypeOfLinkedObject = p_stCurrentObjectsTableElement->h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject;
                                    p_stTargetSO->hLinkedObject.p_Void = p_stCurrentObjectsTableElement->h_Target;
                                }
                            }
                            else
                            {
                                MOR_fn_xStopMorph(p_stSuperObject, p_stElt3d->ucChannelNumber);
                                hPhysicalObject = (struct PO_tdstPhysicalObject_*)d_stCurrentObjectsTable[p_stMorphDataKF1->a_xIndexTargetMT[0]].h_Target;
                                p_stTargetSO->ulTypeOfLinkedObject = hPhysicalObject ? HIE_C_ulPO : HIE_C_ulSuperObject;
                                p_stTargetSO->hLinkedObject.p_stPhysicalObject = hPhysicalObject;
                            }
                        }
                        else
                        {
                            unsigned char uc;
                            float axRatio[10];
                            float xMorphingInterpolationRatio;
                            unsigned char ucAmount1;
                            unsigned char ucAmount2;
                            unsigned char uc2;
                            int bFound;

                            xMorphingInterpolationRatio = xCurrentFrameForMorph - (float)uwActualFrame;
                            for (uc = 0; uc < p_stMorphDataKF1->ucNbTarget; uc++)
                            {
                                bFound = 0;
                                for (uc2 = 0; p_stMorphDataKF2 && uc2 < p_stMorphDataKF2->ucNbTarget; uc2++)
                                {
                                    if (p_stMorphDataKF1->a_xIndexTargetMT[uc] == p_stMorphDataKF2->a_xIndexTargetMT[uc2])
                                    {
                                        bFound = 1;
                                        break;
                                    }
                                }
                                ucAmount1 = p_stMorphDataKF1 ? p_stMorphDataKF1->a_ucMorphingAmountMT[uc] : 0;
                                if (bFound && p_stMorphDataKF2)
                                    ucAmount2 = p_stMorphDataKF2->a_ucMorphingAmountMT[uc2];
                                else
                                    ucAmount2 = 0;
                                axRatio[uc] = ((float)ucAmount1 / 100.0f) * (1.0f - xMorphingInterpolationRatio);
                                axRatio[uc] += ((float)ucAmount2 / 100.0f) * xMorphingInterpolationRatio;
                            }
                            MOR_fn_xMorphing2(p_stSuperObject, wElement, p_stMorphDataKF1->a_xIndexTargetMT, p_stMorphDataKF1->ucNbTarget, axRatio, p_stElt3d->ucChannelNumber, 5);
                            p_stTargetSO->ulTypeOfLinkedObject = p_stCurrentObjectsTableElement->h_Target ? HIE_C_ulPO : HIE_C_ulSuperObject;
                            p_stTargetSO->hLinkedObject.p_Void = p_stCurrentObjectsTableElement->h_Target;
                        }
                    }
                    else if (p_stCurrentObjectsTableElement->wTypeOfTarget == 4)
                    {
                        p_stTargetSO->ulTypeOfLinkedObject = p_stCurrentObjectsTableElement->h_Target ? HIE_C_ulPO_Mirror : HIE_C_ulSuperObject;
                        p_stTargetSO->hLinkedObject.p_Void = p_stCurrentObjectsTableElement->h_Target;
                    }
                }
                p_stTargetSO->hVisualBoundingVolume = 0;
                p_stTargetSO->hCollideBoundingVolume = 0;
            }
            else
            {
                p_stTargetSO->ulTypeOfLinkedObject = HIE_C_ulSuperObject;
                p_stTargetSO->hLinkedObject.p_stSuperObject = NULL;
            }
        }
        else if (p_stElt3d->eTypeOfElement == 6)
        {
            p_stTargetSO->ulTypeOfLinkedObject = HIE_C_ulSuperObject;
            p_stTargetSO->hLinkedObject.p_stSuperObject = NULL;
            iCameraChannel = p_stElt3d->ucChannelNumber;
        }

        if (p_stElt3d->eTypeOfElement == 2 || p_stElt3d->eTypeOfElement == 3 || p_stElt3d->eTypeOfElement == 5 || !p_stElt3d->bf1ActiveStatus)
        {
            if (p_stChannel->hZoomSupObject)
            {
                LST2_M_DynamicIsolate(p_stChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                p_stChannel->hZoomSupObject = NULL;
            }
            p_stTargetSO->ulTypeOfLinkedObject = HIE_C_ulSuperObject;
            p_stTargetSO->hLinkedObject.p_stSuperObject = NULL;
        }
        else if ((p_stTargetSO->ulFlags & HIE_C_Flag_ModuleTransparency) != HIE_C_Flag_ModuleTransparency)
        {
            if ((p_stSuperObject->lDrawModeMask & 8) == 8)
            {
                if (p_stElt3d->ucTransparency == 0xFF)
                {
                    p_stTargetSO->fTransparenceLevel = xTransparency;
                    p_stTargetSO->lDrawModeMask |= 8;
                }
                else
                {
                    p_stTargetSO->fTransparenceLevel = (float)p_stElt3d->ucTransparency;
                    p_stTargetSO->lDrawModeMask &= ~8;
                }
            }
            else
            {
                p_stTargetSO->fTransparenceLevel = xTransparency;
            }
        }

        fn_vUpdateSPOFlagsOfChannelForActivation(p_stChannel->hZoomSupObject ? p_stChannel->hZoomSupObject : p_stChannel->hSupObject, p_stChannel->bActiveChannel);
        p_stElt3d++;
    }

    if (xCurrentFrame >= (float)p_stCurrentAnim->uwNumberOfFrames)
        xCurrentFrame = (float)p_stCurrentAnim->uwNumberOfFrames - 0.00001f;

    fn_vUpdateFrameMatrix(p_stSuperObject, p_stFrame3d, p_stCurrentAnim, xCurrentFrame, h_Current3dData->bAnimMatrixChanged, h_Current3dData->hArrayOfChannels);

    hSubAnimInUse = h_Current3dData->hForSubAnimInUseArray.hFirstElementDyn;
    i = 0;
    while (hSubAnimInUse)
    {
        fn_vUpdateFrameMatrixForSubAnim(p_stSuperObject, p_stFrame3d, hSubAnimInUse->p_stTheSubAnim->p_stSubAnim, hSubAnimInUse->xFrameNumber, h_Current3dData->hArrayOfChannels, (unsigned char)(i + 1), hSubAnimInUse->bMerge);
        hSubAnimInUse = hSubAnimInUse->hNextBrotherDyn;
        i++;
    }

    fn_vComputeFinalFrameMatrix(p_stSuperObject, p_stCurrentAnim, xCurrentFrame);

    h_Current3dData->bAnimMatrixChanged = 0;

    if (h_Current3dData->h_CurrentCineActor)
    {
        p_stElt3d = p_stFrame3d->p_stArrayOfElts3d;
        p_stElt3dStop = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;
        while (p_stElt3d != p_stElt3dStop)
        {
            hElement = h_Current3dData->h_CurrentCineActor->hChannelLink.hFirstElementDyn;
            while (hElement)
            {
                if (hElement->lIndexOfChannel == p_stElt3d->ucChannelNumber && hElement->hSPOLinked)
                {
                    hChild = h_Current3dData->hArrayOfChannels[p_stElt3d->ucChannelNumber].hSupObject;
                    HIE_fn_vUpdateGlobalMatrix(hElement->hSPOLinked);
                    HIE_fn_vUpdateGlobalMatrix(hChild);
                    *hElement->hSPOLinked->hGlobalMatrix = *hChild->hGlobalMatrix;
                    HIE_fn_vComputeNewRelativeMatrix(hElement->hSPOLinked);
                }
                hElement = hElement->hNextBrotherDyn;
            }
            p_stElt3d++;
        }
    }

    if (p_stLipsChannel)
        fn_vPlayNewLipsSynchro(p_stLipsChannel, h_Current3dData->h_Family);

    if (iCameraChannel >= 0)
    {
        hChild = p_stSuperObject->hFirstElementDyn;
        while (hChild)
        {
            hChild->hFatherDyn = p_stSuperObject;
            PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
            hChild = hChild->hNextBrotherDyn;
        }
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix = *h_Current3dData->hArrayOfChannels[(unsigned short)iCameraChannel].hSupObject->hGlobalMatrix;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xX /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xY /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stTransformMatrix.stCol_0.xZ /= g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.stScaleVector.xX;
        g_stEngineStructure.stCineManager->gp_stFixedCameraMatrix.eType = 5;
        g_stEngineStructure.stCineManager->gp_stSPOHandleCamera = p_stSuperObject;
    }
    else
    {
        PLA_fn_vRefreshGlobalMatrixUnderCharacter(p_stSuperObject);
    }
}

unsigned char PLA_fn_bSkipCurrentFrame(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstState_* p_stCurrentState;
    struct tdstAnim3d_* p_stCurrentAnim;
    unsigned short NbFramesSLME;
    int lStartTime;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    p_stCurrentState = h_Current3dData->h_CurrentState;
    if (p_stCurrentState == NULL)
        return 1;
    p_stCurrentAnim = p_stCurrentState->p_stAnim;
    if (p_stCurrentAnim == NULL)
        return 0;
    if (!h_Current3dData->ucFrameRate)
        return 1;

    fn_vChangeStorageBank(h_Current3dData->h_Family->ucStorageBank);
    h_Current3dData->ucUserEventFlags = 0;

    if (h_Current3dData->lLastComputeFrame == 0)
    {
        lStartTime = h_Current3dData->ulStartTime + g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - g_stEngineStructure.stEngineTimer.ulPauseTime;
        if (lStartTime < 0)
            lStartTime = 1;
        h_Current3dData->ulStartTime = lStartTime;
        h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
    h_Current3dData->lLastComputeFrame = HIE_gs_lCurrentFrame;

    NbFramesSLME = h_Current3dData->uwNbEngineFrameSinceLastMechEvent;
    if (NbFramesSLME != 0xffff)
    {
        NbFramesSLME++;
        h_Current3dData->uwNbEngineFrameSinceLastMechEvent = NbFramesSLME;
    }

    if (h_Current3dData->bSkipCurrentFrame)
    {
        if (!h_Current3dData->bDiscreetSpeed)
        {
            if (fn_p_stGetLinearSpeedVector(p_stCurrentAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData)))
                fn_vTransferSpeedInformationPLA_DNM(p_stSuperObject, fn_x3dDataGetLastFrame(h_Current3dData));
        }
        h_Current3dData->bSkipCurrentFrame = 0;
        return 1;
    }
    return 0;
}

void PLA_fn_vRefreshFrameNumber(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    float xNbFrames;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    {

        struct tdstState_* h_CurrentState = h_Current3dData->h_CurrentState;

        if (!h_CurrentState)
            return;
        p_stCurrentAnim = h_CurrentState->p_stAnim;
        if (!p_stCurrentAnim)
            return;
        if (!h_Current3dData->ucFrameRate)
            return;

        if (g_bAnimConstantSpeed)
            xNbFrames = h_Current3dData->xCurrentFrame + 1.0f;
        else
            xNbFrames = (float)h_Current3dData->ucFrameRate * (float)(unsigned int)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime) / 1000.0f;

        if (xNbFrames >= (float)p_stCurrentAnim->uwNumberOfFrames)
        {
            h_Current3dData->ulTimeDelay = MTH_M_xRealToLong((float)(unsigned int)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1000.0f * ((float)p_stCurrentAnim->uwNumberOfFrames / (float)h_Current3dData->ucFrameRate) - (float)(unsigned int)h_Current3dData->ulStartTime);
            xNbFrames = (float)(p_stCurrentAnim->uwNumberOfFrames - 1);
        }
        else
        {
            h_Current3dData->ulTimeDelay = 0;
        }

        if (p_stCurrentAnim->uwNumberOfFrames == 1 && !h_Current3dData->bStateJustModified && fn_hGetNextStateInState(h_CurrentState) == h_CurrentState)
        {
            h_Current3dData->bSkipCurrentFrame = 1;
            h_Current3dData->xCurrentFrame = 0.0f;
        }
        else
        {
            h_Current3dData->xCurrentFrame = xNbFrames;
        }

        if ((unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames)
            h_Current3dData->ucFlagEndOfAnim = 1;

        if (!h_Current3dData->ucRepeatAnimation && (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames && !fn_hGetNextStateInState(h_CurrentState))
            h_Current3dData->ucFlagEndState = 1;
    }
}

unsigned char PLA_fn_bDoAnimPlayerForCharacter(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned char bNoDisplay, unsigned char _bHandleSkippedEventsIfRelevant)
{
    struct tdst3dData_* h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    struct tdstState_* p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
    struct tdstAnim3d_* p_stCurrentAnim;
    unsigned char bDidChangeState;
    float xAddFrames = 0.0f;
    float xAddFrames2;
    struct tdstSubAnimInUse_* hSubAnimInUse;
    struct tdstSubAnimInUse_* hNextSubAnim;
    struct tdstA3dGENERAL_* p_stCurrentA3dGENERAL;
    unsigned char ucStateSpeed;
    struct tdstEvent_* p_stEvent;
    int i;
    unsigned char ucEventCount;
    unsigned int ulAddFrame;
    int lValue;
    unsigned char bBTLevel;
    unsigned int ulAnimLength;

    if (p_stCurrentState == NULL)
    {
        return 0;
    }

    fn_vChangeStorageBank(h_Current3dData->h_Family->ucStorageBank);

    p_stCurrentAnim = p_stCurrentState->p_stAnim;
    if (p_stCurrentAnim == NULL)
    {
        struct tdstState_* h_WantedState;

        PLA_fn_vComputeNextFrame(p_stSuperObject);
        h_WantedState = h_Current3dData->h_WantedState;
        if (fn_h3dDataGetCurrentState(h_Current3dData) != h_WantedState)
        {
            h_Current3dData->h_CurrentState = h_WantedState;
            fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);
        }
        return 1;
    }

    if (!p_stCurrentAnim->ucFlagMergeAnim)
    {
        p_stCurrentA3dGENERAL = fn_p_GetA3dGENERAL(p_stCurrentAnim->uwNumOfA3dGENERAL, 0);
        if (p_stCurrentA3dGENERAL->uwNumberOfMorphData > 0)
            p_stCurrentAnim->d_stMorphDataArray = (struct stMorphData*)gp_stMorphData + p_stCurrentA3dGENERAL->uwNumOfFirstMorphData;
        else
            p_stCurrentAnim->d_stMorphDataArray = NULL;
    }

    if (fn_uw3dDataGetCurrentFrame(h_Current3dData) == p_stCurrentAnim->uwNumberOfFrames || h_Current3dData->ucFlagModifState == 1)
    {
        if (h_Current3dData->ucFlagModifState == 0)
        {
            fn_vPlayLastEventsBeforeRestart(p_stSuperObject);
        }
        else
        {
            fn_vDesInitAllEvents(p_stSuperObject, h_Current3dData->h_WantedState, 1);
        }

        if (h_Current3dData->ucRepeatAnimation > 0 && h_Current3dData->ucFlagModifState == 0)
        {
            if (g_bAnimConstantSpeed)
                xAddFrames2 = h_Current3dData->xCurrentFrame + 1.0f;
            else
                xAddFrames2 = 0.001f * (float)(h_Current3dData->ucFrameRate * h_Current3dData->ulTimeDelay);
            ulAnimLength = (unsigned int)xAddFrames2;
            xAddFrames2 = (float)(ulAnimLength % p_stCurrentAnim->uwNumberOfFrames) + xAddFrames2 - (float)ulAnimLength;
            lValue = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (int)(1000.0f * xAddFrames2 / (float)h_Current3dData->ucFrameRate);
            if (lValue < 0)
                lValue = 0;
            h_Current3dData->ulStartTime = lValue;
            h_Current3dData->xCurrentFrame = xAddFrames2;
            h_Current3dData->xLastFrame = -1.0f;
            h_Current3dData->ucRepeatAnimation--;
        }
        else
        {
            struct tdstState_* h_NextState;

            if (h_Current3dData->ucFlagModifState == 0)
                h_Current3dData->h_WantedState = fn_hGetNextStateInState(fn_h3dDataGetCurrentState(h_Current3dData));

            h_NextState = h_Current3dData->h_WantedState;
            if (fn_h3dDataGetCurrentState(h_Current3dData) != h_NextState && h_Current3dData->ucFlagModifState == 0)
                fn_vDesInitAllEvents(p_stSuperObject, NULL, 0);

            if (g_stEngineStructure.stCineManager != NULL && g_stEngineStructure.stCineManager->gp_stSPOHandleCamera == p_stSuperObject)
                g_stEngineStructure.stCineManager->gp_stSPOHandleCamera = NULL;

            if (h_Current3dData->ucFlagModifState)
            {
                LST2_M_DynamicForEachMovingElementOf(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnim, i)
                {
                    if (hSubAnimInUse->bStop)
                    {
                        fn_vPlayLastSubEventsBeforeRestart(p_stSuperObject, hSubAnimInUse);
                        LST2_M_DynamicIsolate(hSubAnimInUse);
                        HMU_fn_vFree((void**)&hSubAnimInUse, 1);
                    }
                }
            }

            bDidChangeState = p_stCurrentState != h_NextState || h_Current3dData->ucFlagModifState == 1;
            if (bDidChangeState)
            {
                if (p_stCurrentAnim->ucMaxNumberOfElements != h_NextState->p_stAnim->ucMaxNumberOfElements || h_Current3dData->stFrame3d.p_stArrayOfElts3d == NULL || h_Current3dData->wSizeOfArrayOfElts3d != h_NextState->p_stAnim->ucMaxNumberOfElements)
                {
                    bBTLevel = 0;
                    if (PLD_fn_bIsInFix(M_GetEngineObject(p_stSuperObject)) && !GAM_fn_bIsEngineInFixMode())
                    {
                        GAM_fn_vSetEngineInFixMode();
                        bBTLevel = 1;
                    }
                    fn_vAllocArrayOfElts3d(h_Current3dData, h_NextState->p_stAnim->ucMaxNumberOfElements);
                    if (bBTLevel)
                        GAM_fn_vSetEngineInLevelMode();
                }

                h_Current3dData->stFrame3d.p_stAnim = NULL;

                if (p_stCurrentState->p_stAnim->ucFlagMergeAnim == 1 && h_NextState != p_stCurrentState)
                {
                    bBTLevel = 0;
                    if (PLD_fn_bIsInFix(M_GetEngineObject(p_stSuperObject)) && !GAM_fn_bIsEngineInFixMode())
                    {
                        GAM_fn_vSetEngineInFixMode();
                        bBTLevel = 1;
                    }
                    xAddFrames = (float)fn_uwGetFrameInNextAnimForIntermAnim(p_stCurrentState->p_stAnim);
                    fn_vDeleteIntermediateAnimation(p_stCurrentState->p_stAnim);
                    fn_h_TmpStateFree(p_stCurrentState);
                    if (bBTLevel)
                        GAM_fn_vSetEngineInLevelMode();
                }

                MOR_fn_vRemoveMorph2(p_stSuperObject);

                h_Current3dData->h_CurrentState = h_NextState;
                fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);

                p_stCurrentState = fn_h3dDataGetCurrentState(h_Current3dData);
                p_stCurrentAnim = fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim;
                ucStateSpeed = fn_scGetSpeedInState(fn_h3dDataGetCurrentState(h_Current3dData));

                if (_bHandleSkippedEventsIfRelevant)
                {
                    fn_vInitAllEvents(p_stSuperObject, 0);
                    p_stEvent = fn_p_GetEventsAddress(p_stCurrentAnim, 0, fn_h3dDataGetCurrentObjectsTable(h_Current3dData));
                    if (p_stEvent)
                    {
                        for (i = 0; i < p_stCurrentAnim->ucNumberOfEvents && p_stEvent->uwFrameNumber <= MTH_M_xRealToLong(h_Current3dData->xForcedFrame); i++, p_stEvent++)
                        {
                            if (GAM_fn_ucGetTypeOfEvent(p_stEvent) == 0)
                            {
                                ucEventCount = GAM_fn_ucGetFirstCallOfEvent(p_stEvent);
                                h_Current3dData->d_ucEventActivation[i] = (ucEventCount != 0) ? ucEventCount : 1;
                            }
                        }
                    }
                }
                else
                {
                    fn_vInitAllEvents(p_stSuperObject, (unsigned short)MTH_M_xRealToLong(h_Current3dData->xForcedFrame));
                }
                fn_v3dDataSetFrameRate(h_Current3dData, ucStateSpeed);
            }
            else
            {
                ucStateSpeed = h_Current3dData->ucFrameRate;
            }

            if (g_bAnimConstantSpeed)
                xAddFrames2 = h_Current3dData->xCurrentFrame + 1.0f;
            else
                xAddFrames2 = xAddFrames + 0.001f * (float)(ucStateSpeed * h_Current3dData->ulTimeDelay);

            if (p_stCurrentState->h_NextState)
            {
                if (xAddFrames2 > 0.0f)
                {
                    ulAnimLength = (unsigned int)xAddFrames2;
                    xAddFrames2 = (float)(ulAnimLength % p_stCurrentAnim->uwNumberOfFrames) + xAddFrames2 - (float)ulAnimLength;
                }
                if (xAddFrames2 >= (float)p_stCurrentAnim->uwNumberOfFrames)
                    xAddFrames2 = (float)(p_stCurrentAnim->uwNumberOfFrames - 1);
            }
            else
            {
                if (xAddFrames2 >= (float)p_stCurrentAnim->uwNumberOfFrames)
                    xAddFrames2 = (float)(p_stCurrentAnim->uwNumberOfFrames - 1);
            }

            if (bDidChangeState)
                h_Current3dData->bStateJustModified = 1;

            if (h_Current3dData->xForcedFrame != 0.0f)
            {
                xAddFrames2 = h_Current3dData->xForcedFrame;
                h_Current3dData->xForcedFrame = 0.0f;
            }
            else
            {
                lValue = h_Current3dData->ulTimePreviousFrame - h_Current3dData->ulTimeDelay - (int)(1000.0f * xAddFrames / (float)h_Current3dData->ucFrameRate);
                if (lValue <= 0)
                    lValue = 0;
                h_Current3dData->ulStartTime = lValue;
                h_Current3dData->xLastFrame = -1.0f;
            }
            h_Current3dData->xCurrentFrame = xAddFrames2;

            h_Current3dData->ucRepeatAnimation = p_stCurrentState->ucRepeatAnimation;
            h_Current3dData->ucFlagEndState = 0;
            h_Current3dData->ucFlagModifState = 0;
            h_Current3dData->h_WantedState = p_stCurrentState;
        }
    }

    LST2_M_DynamicForEachMovingElementOf(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, hNextSubAnim, i)
    {
        hSubAnimInUse->xFrameNumber = MTH_M_xMul((float)(g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - hSubAnimInUse->ulStartFrame) / 1000.0f, ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims));
        if (hSubAnimInUse->xFrameNumber >= (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames)
        {
            if (hSubAnimInUse->ulLoop)
            {
                hSubAnimInUse->ulLoop--;
                fn_vPlayLastSubEventsBeforeRestart(p_stSuperObject, hSubAnimInUse);
                if (hSubAnimInUse->ulLoop == 0)
                {
                    unsigned char bBTLevel;

                    LST2_M_DynamicIsolate(hSubAnimInUse);
                    bBTLevel = 0;
                    if (PLD_fn_bIsInFix(M_GetEngineObject(p_stSuperObject)) && !GAM_fn_bIsEngineInFixMode())
                    {
                        if (GAM_fn_bIsEngineInTransitionMode())
                            bBTLevel = 2;
                        else
                            bBTLevel = 1;
                        GAM_fn_vSetEngineInFixMode();
                    }
                    HMU_fn_vFree((void**)&hSubAnimInUse, 1);
                    if (bBTLevel == 1)
                        GAM_fn_vSetEngineInLevelMode();
                    else if (bBTLevel == 2)
                        GAM_fn_vSetEngineInTransitionMode();
                }
                else
                {
                    hSubAnimInUse->xFrameNumber = fn_xRModulus(hSubAnimInUse->xFrameNumber, (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames);
                    ulAddFrame = MTH_M_xRealToLong(1000.0f * ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames / ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims)));
                    while (hSubAnimInUse->ulStartFrame + ulAddFrame <= g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
                        hSubAnimInUse->ulStartFrame += ulAddFrame;
                }
            }
            else
            {
                hSubAnimInUse->xFrameNumber = fn_xRModulus(hSubAnimInUse->xFrameNumber, (float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames);
                lValue = MTH_M_xRealToLong(1000.0f * ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->uwNumberOfFrames / ((float)hSubAnimInUse->p_stTheSubAnim->p_stSubAnim->ucFrameRate * g_fGlobalAccelerationFactorForAnims)));
                while (hSubAnimInUse->ulStartFrame + lValue <= g_stEngineStructure.stEngineTimer.ulCurrentTimerCount)
                    hSubAnimInUse->ulStartFrame += lValue;
            }
        }
    }

    if (!bNoDisplay)
    {
        PLA_fn_vInitAllChildInHeapNewAnim(p_stSuperObject, p_stCurrentAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData));
        PLA_fn_vDoFrame(p_stCurrentAnim, fn_x3dDataGetCurrentFrame(h_Current3dData), p_stSuperObject);
    }

    if (!_bHandleSkippedEventsIfRelevant)
        fn_vPlayEventsSinceLastOneNoLoop(p_stSuperObject);

    LST2_M_DynamicForEachElementOf(&h_Current3dData->hForSubAnimInUseArray, hSubAnimInUse, i)
        fn_vPlaySubEventsSinceLastOneNoLoop(p_stSuperObject, hSubAnimInUse);

    fn_vTransferSpeedInformationPLA_DNM(p_stSuperObject, fn_x3dDataGetLastFrame(h_Current3dData));
    PLA_fn_vComputeNextFrame(p_stSuperObject);
    return 1;
}

void PLA_fn_vComputeNextFrame(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    float xNextFrameNumber;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    {

        struct tdstState_* h_CurrentState = h_Current3dData->h_CurrentState;

        if (!h_CurrentState)
            return;
        p_stCurrentAnim = h_CurrentState->p_stAnim;
        if (!p_stCurrentAnim)
            return;

        h_Current3dData->xLastFrame = fn_x3dDataGetCurrentFrame(h_Current3dData);

        if (g_bAnimConstantSpeed)
            xNextFrameNumber = h_Current3dData->xCurrentFrame + 1.0f;
        else
            xNextFrameNumber = (float)(h_Current3dData->ucFrameRate * (g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime)) / 1000.0f;

        if (xNextFrameNumber >= (float)p_stCurrentAnim->uwNumberOfFrames)
        {
            if (!h_Current3dData->ucFlagEndOfAnim)
            {
                h_Current3dData->ulTimeDelay = MTH_M_xRealToLong((float)g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (float)h_Current3dData->ulStartTime - 1000.0f * (float)p_stCurrentAnim->uwNumberOfFrames / (float)h_Current3dData->ucFrameRate);
                xNextFrameNumber = (float)p_stCurrentAnim->uwNumberOfFrames;
            }
            else
            {
                h_Current3dData->ulTimeDelay = 0;
                h_Current3dData->ulStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
                xNextFrameNumber = 0.0f;
            }
        }
        else
        {
            h_Current3dData->ulTimeDelay = 0;
        }

        if (p_stCurrentAnim->uwNumberOfFrames == 1 && !h_Current3dData->bStateJustModified && fn_hGetNextStateInState(h_CurrentState) == h_CurrentState)
        {
            h_Current3dData->bSkipCurrentFrame = 1;
            h_Current3dData->xCurrentFrame = 0.0f;
        }
        else
        {
            h_Current3dData->xCurrentFrame = xNextFrameNumber;
        }

        h_Current3dData->ucFlagEndOfAnim = (unsigned char)(xNextFrameNumber >= (float)p_stCurrentAnim->uwNumberOfFrames);

        if (!h_Current3dData->ucRepeatAnimation && (unsigned short)MTH_M_xRealToLong(h_Current3dData->xCurrentFrame) == p_stCurrentAnim->uwNumberOfFrames && !fn_hGetNextStateInState(h_CurrentState))
            h_Current3dData->ucFlagEndState = 1;

        h_Current3dData->bStateJustModified = 0;
        h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }
}

void PLA_fn_vInitMatrixHeap(void)
{
    unsigned long i;


    for (i = 0; i < __PLA_NB_MAX_SUPOBJ__ + 1; i++)
    {
        MAT_fn_vSetIdentity(&PLA_g_d_stMatrixHeap[i]);
    }
}

void PLA_fn_vCreateMatrixHeap(void)
{
    PLA_g_d_stMatrixHeap = (struct MAT_tdstTransformation_*)HMU_fn_p_vMalloc((__PLA_NB_MAX_SUPOBJ__ + 1) * sizeof(struct MAT_tdstTransformation_), 0);
}

void PLA_fn_vInitSupObjHeap(void)
{
    struct MAT_tdstTransformation_* p_stMatrix;
    struct HIE_tdstSuperObject_* p_stSO;
    struct HIE_tdstSuperObject_* p_stSOStop;


    p_stMatrix = PLA_g_d_stMatrixHeap;
    p_stSO = PLA_g_d_stSupObjHeap;
    p_stSOStop = p_stSO + __PLA_NB_MAX_SUPOBJ__ + 1;
    while (p_stSO != p_stSOStop)
    {
        p_stSO->hFatherDyn = NULL;
        p_stSO->hLocalMatrix = p_stMatrix;
        p_stMatrix++;
        p_stSO++;
    }

    PLA_g_ulCurrentPosInSupObjHeap = 0L;
    PLA_g_ulNbAllocInSupObjHeap = 0L;
}

void __cdecl PLA_fn_vCreateSupObjHeap(void)
{

    PLA_g_d_stSupObjHeap = HIE_fn_p_stCreateSuperObjectTab(__PLA_NB_MAX_SUPOBJ__ + 1);
    g_Randomhandle = 0;
}

void PLA_fn_vInitHeaps(void)
{
    PLA_fn_vInitMatrixHeap();
    PLA_fn_vInitSupObjHeap();
}

void CDAPFN0506_X_PLA_fn_vCreateAndInitHeaps(void)
{
    CDAPFN_ENDMARK_X(PLA_fn_vCreateAndInitHeaps);
}

void PLA_fn_vCreateAndInitHeaps(void)
{

    PLA_fn_vCreateMatrixHeap();
    PLA_fn_vCreateSupObjHeap();
    PLA_fn_vInitMatrixHeap();
    PLA_fn_vInitSupObjHeap();
    PLA_g_ulMaxOccupationOfSupObjHeap = 0L;
    PLA_g_ulMaxOccupationOfChannels = 0L;
    CDAPFN_ENDMARK(PLA_fn_vCreateAndInitHeaps);
}

struct HIE_tdstSuperObject_* PLA_fn_hFindNextFreeSupObj(void)
{
    struct HIE_tdstSuperObject_* p_stSO_Child;

    PLA_g_ulNbAllocInSupObjHeap++;

    if (PLA_g_ulNbAllocInSupObjHeap >= 1024L)
    {
        p_stSO_Child = PLA_g_d_stSupObjHeap + 1024;
    }
    else
    {
        while (PLA_g_a_wStateOfSupObjHeap[PLA_g_ulCurrentPosInSupObjHeap] != 0)
        {
            PLA_g_ulCurrentPosInSupObjHeap++;
            if (PLA_g_ulCurrentPosInSupObjHeap == 1024L)
                PLA_g_ulCurrentPosInSupObjHeap = 0;
        }
        PLA_g_a_wStateOfSupObjHeap[PLA_g_ulCurrentPosInSupObjHeap] = 1;
        p_stSO_Child = PLA_g_d_stSupObjHeap; p_stSO_Child += PLA_g_ulCurrentPosInSupObjHeap;
    }

    p_stSO_Child->lDrawModeMask = -1;
    p_stSO_Child->ulFlags = 0;

    if (PLA_g_ulMaxOccupationOfSupObjHeap < PLA_g_ulNbAllocInSupObjHeap)
        PLA_g_ulMaxOccupationOfSupObjHeap++;

    LST2_M_DynamicIsolate(p_stSO_Child);
    p_stSO_Child->ulTypeOfLinkedObject = 1; p_stSO_Child->hLinkedObject.p_stSuperObject = NULL;

    return p_stSO_Child;
}

void __cdecl PLA_fn_vReleaseSuperObjectInHeap(struct HIE_tdstSuperObject_* _hSupObj)
{
	long lPos;

#ifdef _DEBUG


	if (_hSupObj != HIE_fn_hGetElementFromSuperObjectTab(PLA_g_d_stSupObjHeap,__PLA_LIM_SUPOBJ_ALLOC__))
	{
		lPos = HIE_fn_hGetIndexFromSuperObjectTabAndElement(PLA_g_d_stSupObjHeap, _hSupObj);
		assert(lPos >= 0 && lPos < __PLA_LIM_SUPOBJ_ALLOC__ && PLA_g_a_wStateOfSupObjHeap[lPos] != 0) ;
		PLA_g_a_wStateOfSupObjHeap[lPos] = 0;
	}

#else

	if (_hSupObj != HIE_fn_hGetElementFromSuperObjectTab(PLA_g_d_stSupObjHeap,__PLA_NB_MAX_SUPOBJ__))
	{
		lPos = HIE_fn_hGetIndexFromSuperObjectTabAndElement(PLA_g_d_stSupObjHeap, _hSupObj);

		PLA_g_a_wStateOfSupObjHeap[lPos] = 0;
	}

#endif

	PLA_g_ulNbAllocInSupObjHeap--;
}

void __cdecl PLA_fn_vUpdateTransparencyForModules(struct HIE_tdstSuperObject_ *p_stSuperObject)
{
    struct tdst3dData_*  h_Current3dData;
    struct tdstAChannel_         *p_stChannel;
    struct HIE_tdstSuperObject_  *p_stTargetSO;
    MTH_tdxReal           fTransparence = HIE_fn_fGetSuperObjectTransparenceLevel(p_stSuperObject);
    register ACP_tdxBool  bPersoTransparencyActive = (ACP_tdxBool)((HIE_fn_lGetSuperObjectDrawMask(p_stSuperObject) & GLI_C_lIsNotGrided) == GLI_C_lIsNotGrided);

    h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    p_stChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
    while (p_stChannel)
    {

        p_stTargetSO = p_stChannel->hSupObject;


        if ((HIE_fn_SO_ulGetFlags(p_stTargetSO) & HIE_C_Flag_ModuleTransparency) != HIE_C_Flag_ModuleTransparency)
        {
            HIE_fn_vSetSuperObjectTransparenceLevel(p_stTargetSO, fTransparence);

            if (bPersoTransparencyActive)
            {

                HIE_fn_vSetSuperObjectDrawMask(p_stTargetSO, HIE_fn_lGetSuperObjectDrawMask(p_stTargetSO) | GLI_C_lIsNotGrided);
            }
        }
        p_stChannel = p_stChannel->p_stNextActiveChannel;
    }
}

void PLA_fn_vInitAllChildInHeapNewAnim( struct HIE_tdstSuperObject_* p_stSuperObject
                                         ,  struct tdstAnim3d_* p_stCurrentAnim,
                                         unsigned short _uwFrameNumber)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstFrame3d_         *p_stCurrentFrame3d;
    struct tdstElement3d_       *p_stElt3d;
    struct tdstElement3d_       *p_stStopElt3d;
    struct tdstAChannel_* p_stNewChannel;
    unsigned long               ulNextChannelNumber;
    struct tdstCouple_* p_stNewCouples, *p_stOldCouples;
    struct tdstAChannel_* hChannelArray;
    struct tdstAChannel_* p_stLastFrameChannel;
    struct tdstAChannel_* p_stLastFrameChannelForLink;
    int bHieChanged;
    if (p_stCurrentAnim->uwNumberOfFrames == 0)
        return;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    hChannelArray = h_Current3dData->hArrayOfChannels;
    p_stCurrentFrame3d = &h_Current3dData->stFrame3d;
    p_stOldCouples = h_Current3dData->p_stCurrentHieCouples;
    fn_vUpdateFrame(p_stSuperObject,p_stCurrentFrame3d,p_stCurrentAnim,_uwFrameNumber);
    p_stElt3d = p_stCurrentFrame3d->p_stArrayOfElts3d;
    p_stNewCouples = p_stCurrentFrame3d->stHierarchy.d_stCouples;
    if (hChannelArray == NULL)
    {
        if (PLD_fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
            GAM_fn_vSetEngineInFixMode();
        fn_vInitCSOList(&hChannelArray,h_Current3dData->ulNumberOfChannels);
        if (PLD_fn_bIsInFix(M_GetEngineObject(p_stSuperObject)))
            GAM_fn_vSetEngineInLevelMode();
        h_Current3dData->hArrayOfChannels = hChannelArray;
        h_Current3dData->hFirstActiveChannel = NULL;
    }
    if (p_stOldCouples != p_stNewCouples)
    {
        unsigned long   i;
        struct tdstCouple_*  p_stBackupOldCouples=p_stOldCouples;
        bHieChanged = 1;
        if (p_stOldCouples)
        {
            i = h_Current3dData->wCurrentHieNbCouples;
            while (i--)
            {
                hChannelArray[p_stOldCouples->wChild].p_stFatherChannel = NULL;
                p_stOldCouples++;
            }
        }
        i = p_stCurrentFrame3d->stHierarchy.ulNbOfCouples;
        h_Current3dData->p_stCurrentHieCouples = p_stNewCouples;
        h_Current3dData->wCurrentHieNbCouples = i;
        while (i--)
        {
            hChannelArray[p_stNewCouples->wChild].p_stFatherChannel = hChannelArray + p_stNewCouples->wFather;
            p_stNewCouples++;
        }
    }
    else
    {
        bHieChanged = 0;
    }
    p_stStopElt3d = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;
    if (p_stElt3d == p_stStopElt3d)
    {
        p_stNewChannel = NULL;
    }
    else
    {
        ulNextChannelNumber = p_stElt3d->ucChannelNumber;
        p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
    }
    p_stLastFrameChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
    p_stLastFrameChannelForLink = NULL;
    while (p_stNewChannel || p_stLastFrameChannel)
    {
        if (p_stNewChannel == p_stLastFrameChannel)
        {
            if (bHieChanged)
            {
                if (p_stLastFrameChannel->p_stFatherChannel)
                {
                    if (p_stLastFrameChannel->p_stFatherChannel->hSupObject == NULL)
                    {
                        p_stLastFrameChannel->p_stFatherChannel->hSupObject = PLA_fn_hFindNextFreeSupObj();
                    }
                    HIE_fn_vSuperObjectAddTail(p_stLastFrameChannel->p_stFatherChannel->hSupObject,p_stLastFrameChannel->hSupObject);
                }
                else
                {
                    HIE_fn_vSuperObjectAddTail(p_stSuperObject,p_stLastFrameChannel->hSupObject);
                }
            }
            p_stLastFrameChannelForLink = p_stLastFrameChannel;
            p_stLastFrameChannel = p_stLastFrameChannel->p_stNextActiveChannel;
            p_stElt3d++;
            if (p_stElt3d == p_stStopElt3d)
            {
                p_stNewChannel = NULL;
            }
            else
            {
                ulNextChannelNumber = p_stElt3d->ucChannelNumber;
                p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
            }
        }
        else if (p_stLastFrameChannel == NULL || (p_stNewChannel != NULL && p_stLastFrameChannel > p_stNewChannel))
        {
            if (p_stNewChannel->hSupObject == NULL)
            {
                p_stNewChannel->hSupObject =  PLA_fn_hFindNextFreeSupObj();
            }
            if (p_stNewChannel->p_stFatherChannel)
            {
                if (p_stNewChannel->p_stFatherChannel->hSupObject == NULL)
                {
                    p_stNewChannel->p_stFatherChannel->hSupObject = PLA_fn_hFindNextFreeSupObj();
                }
                HIE_fn_vSuperObjectAddTail(p_stNewChannel->p_stFatherChannel->hSupObject,p_stNewChannel->hSupObject);
            }
            else
            {
                HIE_fn_vSuperObjectAddTail(p_stSuperObject,p_stNewChannel->hSupObject);
            }
            if (p_stLastFrameChannelForLink)
            {
                p_stNewChannel->p_stNextActiveChannel = p_stLastFrameChannelForLink->p_stNextActiveChannel;
                p_stLastFrameChannelForLink->p_stNextActiveChannel = p_stNewChannel;
            }
            else
            {
                p_stNewChannel->p_stNextActiveChannel = fn_h3dDataGetFirstActiveChannel(h_Current3dData);
                h_Current3dData->hFirstActiveChannel = p_stNewChannel;
            }
            p_stLastFrameChannelForLink = p_stNewChannel;
            p_stElt3d++;
            if (p_stElt3d == p_stStopElt3d)
            {
                p_stNewChannel = NULL;
            }
            else
            {
                ulNextChannelNumber = p_stElt3d->ucChannelNumber;
                p_stNewChannel = (ulNextChannelNumber == C_ucUnknownChannel) ? NULL : hChannelArray + ulNextChannelNumber;
            }
        }
        else if (p_stNewChannel == NULL || p_stLastFrameChannel < p_stNewChannel)
        {
            if (p_stLastFrameChannel->hZoomSupObject)
            {
                LST2_M_DynamicIsolate(p_stLastFrameChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stLastFrameChannel->hZoomSupObject);
                p_stLastFrameChannel->hZoomSupObject = NULL;
            }
            LST2_M_DynamicIsolate(p_stLastFrameChannel->hSupObject);
            PLA_fn_vReleaseSuperObjectInHeap(p_stLastFrameChannel->hSupObject);
            p_stLastFrameChannel->hSupObject = NULL;
            if (p_stLastFrameChannelForLink)
            {
                p_stLastFrameChannelForLink->p_stNextActiveChannel = p_stLastFrameChannel->p_stNextActiveChannel;
            }
            else
            {
                h_Current3dData->hFirstActiveChannel = p_stLastFrameChannel->p_stNextActiveChannel;
            }
            p_stLastFrameChannel = p_stLastFrameChannel->p_stNextActiveChannel;
        }
    }

    p_stElt3d = p_stCurrentFrame3d->p_stArrayOfElts3d;
    p_stStopElt3d = p_stElt3d + p_stCurrentAnim->ucMaxNumberOfElements;
    for (; p_stElt3d != p_stStopElt3d; p_stElt3d++)
        p_stElt3d->ucAnimLevel = 0;
}

void PLA_fn_vDesInitAllChildOfCharacter(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstEngineObject_* p_stObject)
{
    struct tdst3dData_* h_Current3dData;
    struct tdstAChannel_* p_stChannel;
    struct tdstAnim3d_* p_stCurrentAnim = NULL;
    struct tdstAChannel_* hArray;

    if (p_stObject == NULL)
        return;

    h_Current3dData = p_stObject->h_3dData;

    if (fn_h3dDataGetCurrentState(h_Current3dData))
        p_stCurrentAnim = fn_h3dDataGetCurrentState(h_Current3dData)->p_stAnim;

    p_stChannel = h_Current3dData->hFirstActiveChannel;
    hArray = h_Current3dData->hArrayOfChannels;
    if (hArray)
    {
        while (p_stChannel)
        {

            if (p_stSuperObject && p_stCurrentAnim && p_stCurrentAnim->d_stMorphDataArray)
                MOR_fn_xStopMorph(p_stSuperObject, (short)(p_stChannel - hArray));


            if (p_stChannel->hZoomSupObject)
            {
                LST2_M_DynamicIsolate(p_stChannel->hZoomSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hZoomSupObject);
                p_stChannel->hZoomSupObject = NULL;
            }

            if (p_stChannel->hSupObject)
            {
                LST2_M_DynamicIsolate(p_stChannel->hSupObject);
                PLA_fn_vReleaseSuperObjectInHeap(p_stChannel->hSupObject);
                p_stChannel->hSupObject = NULL;
            }
            p_stChannel = p_stChannel->p_stNextActiveChannel;
        }
    }
    h_Current3dData->bSkipCurrentFrame = FALSE;

    if (p_stSuperObject)
        fn_vDesInitAllEvents(p_stSuperObject, NULL, TRUE);


    fn_vFreeCSOList(&hArray);
    h_Current3dData->hArrayOfChannels = NULL;
    h_Current3dData->hFirstActiveChannel = NULL;

    fn_vFreeArrayOfElts3d(h_Current3dData);

    h_Current3dData->stFrame3d.p_stAnim = NULL;
    if (h_Current3dData->stFrame3d.p_stAngularSpeedMatrix)
    {
        HMU_fn_vFree((void**)&h_Current3dData->stFrame3d.p_stAngularSpeedMatrix, 1);
        h_Current3dData->stFrame3d.p_stAngularSpeedMatrix = NULL;
    }
    h_Current3dData->p_stCurrentHieCouples = NULL;
    h_Current3dData->wCurrentHieNbCouples = 0;
    h_Current3dData->ucFlagModifState = TRUE;
    h_Current3dData->bSkipCurrentFrame = FALSE;
    if (p_stSuperObject)
        fn_vRemoveAllSubAnimations(p_stSuperObject);
}

void PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(struct HIE_tdstSuperObject_* _hSprObj)
{
    struct HIE_tdstSuperObject_* hChild;

    if ((_hSprObj->ulTypeOfLinkedObject & 0x19) == 0) { return; }
    MAT_fn_vCompose(_hSprObj->hGlobalMatrix, _hSprObj->hFatherDyn->hGlobalMatrix, _hSprObj->hLocalMatrix);
    for (hChild = _hSprObj->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn) {
        hChild->hFatherDyn = _hSprObj;
        if (hChild->hNextBrotherDyn && hChild->hNextBrotherDyn == hChild->hPrevBrotherDyn) {
            hChild->hNextBrotherDyn = NULL;
            hChild->hPrevBrotherDyn = NULL;
        }
        PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
    }
}

void PLA_fn_vRefreshGlobalMatrixUnderCharacter(struct HIE_tdstSuperObject_* _hSprObj)
{
    unsigned int lResult;
    struct HIE_tdstSuperObject_* hChild;
    if ((lResult = fn_ulStandardGameGetCustomBitsSO(_hSprObj) & 2) || FUN_00457c40(_hSprObj)) {
        hChild = _hSprObj->hFirstElementDyn;
        while (hChild != NULL) {
            hChild->hFatherDyn = _hSprObj;
            PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
            hChild = hChild->hNextBrotherDyn;
        }
    }
}

__inline unsigned int PLA_fn_ulFrameTime(unsigned int ulStartTime, float xFrame, struct tdstState_* h_State)
{
    return (unsigned int)((float)ulStartTime + 1000.0f * xFrame / (float)fn_scGetSpeedInState(h_State));
}

unsigned char PLA_fn_bSetNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_WantedState, unsigned char _bForce, unsigned char _bHandleSkippedEventsIfRelevant, unsigned char _bIgnoreTransitions, unsigned int ulNbFrameForIntermAnim, float xNLParameter, unsigned char bProportionnal)
{
    struct tdstState_* h_CurrentState;
    struct tdst3dData_* h_Current3dData;
    struct tdstState_* h_ResultState;
    struct tdstTransition_* h_Transition;
    unsigned short uwFirstFrameInTargetState;
    float xFirstFrameInTargetState;
    int lNewStartTime;
    float xForcedFrame;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;

    if (h_WantedState == h_Current3dData->h_FirstStateOfAction && !_bForce)
        return 1;

    if (!_bIgnoreTransitions)
    {
        h_Transition = fn_hIfExistTransitionalWithTargetState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);

        if (!h_Transition)
        {
            h_CurrentState = h_Current3dData->h_CurrentState;
            if (ulNbFrameForIntermAnim > 0 && h_CurrentState != h_WantedState && PLA_bCheckDistForInterpol(p_stSuperObject) && !h_CurrentState->p_stAnim->ucFlagMergeAnim)
            {
                uwFirstFrameInTargetState = 0;
                xFirstFrameInTargetState = 0.0f;
                if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState))
                    return 0;
                if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == 1)
                    return 0;

                if (bProportionnal == 1)
                {
                    xFirstFrameInTargetState = fn_x3dDataGetCurrentFrame(h_Current3dData);
                    xFirstFrameInTargetState *= (float)h_WantedState->p_stAnim->uwNumberOfFrames;
                    xFirstFrameInTargetState /= (float)h_CurrentState->p_stAnim->uwNumberOfFrames;
                    uwFirstFrameInTargetState = MTH_M_xRealToLong(xFirstFrameInTargetState) + ulNbFrameForIntermAnim;
                    if (uwFirstFrameInTargetState >= h_WantedState->p_stAnim->uwNumberOfFrames)
                        uwFirstFrameInTargetState = uwFirstFrameInTargetState % h_WantedState->p_stAnim->uwNumberOfFrames;
                }
                else if (bProportionnal == 2)
                {
                    float xCurrentFrame = h_Current3dData->xCurrentFrame;
                    xFirstFrameInTargetState = 1.0f - xCurrentFrame / (float)h_CurrentState->p_stAnim->uwNumberOfFrames;
                    xFirstFrameInTargetState *= (float)h_WantedState->p_stAnim->uwNumberOfFrames;
                    uwFirstFrameInTargetState = MTH_M_xRealToLong(xFirstFrameInTargetState) + ulNbFrameForIntermAnim;
                    if (uwFirstFrameInTargetState >= h_WantedState->p_stAnim->uwNumberOfFrames)
                        uwFirstFrameInTargetState = uwFirstFrameInTargetState % h_WantedState->p_stAnim->uwNumberOfFrames;
                }

                h_ResultState = fn_hMergeAnimForInterpolation(h_CurrentState->p_stAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData), h_WantedState, uwFirstFrameInTargetState, p_stSuperObject, ulNbFrameForIntermAnim, xNLParameter);

                if (!h_ResultState)
                {
                    if (bProportionnal)
                    {
                        if (xFirstFrameInTargetState > (float)(h_WantedState->p_stAnim->uwNumberOfFrames - 1))
                            xFirstFrameInTargetState = (float)(h_WantedState->p_stAnim->uwNumberOfFrames - 1);
                        h_Current3dData->xForcedFrame = xFirstFrameInTargetState;

                        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime;
                        lNewStartTime *= h_WantedState->p_stAnim->uwNumberOfFrames;
                        lNewStartTime /= h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
                        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - lNewStartTime;
                        if (lNewStartTime < 0)
                            lNewStartTime = 0;
                        h_Current3dData->ulStartTime = lNewStartTime;

                        h_Current3dData->xLastFrame = xFirstFrameInTargetState;

                        h_Current3dData->ulTimePreviousFrame = PLA_fn_ulFrameTime(h_Current3dData->ulStartTime, xFirstFrameInTargetState, h_WantedState);
                    }
                    h_ResultState = h_WantedState;
                }
            }
            else
            {
                if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState))
                    return 0;
                if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == 1)
                    return 0;
                h_ResultState = h_WantedState;
            }
        }
        else
        {
            h_ResultState = fn_hGetStateToGoInTransition(h_Transition);
        }
    }
    else
    {
        h_ResultState = h_WantedState;
        h_Transition = NULL;
    }

    PLA_fn_vStopCurrentMorphAnim(p_stSuperObject);

    if (h_Transition && fn_ucGetLinkingTypeInTransition(h_Transition) == 1)
    {
        xForcedFrame = fn_x3dDataGetCurrentFrame(h_Current3dData);
        xForcedFrame *= (float)h_ResultState->p_stAnim->uwNumberOfFrames;
        xForcedFrame /= (float)h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
        if (MTH_M_xRealToLong(xForcedFrame) >= h_ResultState->p_stAnim->uwNumberOfFrames)
            xForcedFrame = (float)(h_ResultState->p_stAnim->uwNumberOfFrames - 1);

        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - h_Current3dData->ulStartTime;
        lNewStartTime *= h_ResultState->p_stAnim->uwNumberOfFrames;
        lNewStartTime /= h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
        lNewStartTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - lNewStartTime;
        if (lNewStartTime < 0)
            lNewStartTime = 0;
        h_Current3dData->ulStartTime = lNewStartTime;

        h_Current3dData->xForcedFrame = xForcedFrame;
        h_Current3dData->xLastFrame = xForcedFrame;

        h_Current3dData->ulTimePreviousFrame = PLA_fn_ulFrameTime(h_Current3dData->ulStartTime, xForcedFrame, h_ResultState);
    }
    else
    {
        h_Current3dData->ulTimeDelay = 0;
        h_Current3dData->xCurrentFrame = 0.0f;
        h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount;
    }

    h_Current3dData->bSkipCurrentFrame = 0;
    h_Current3dData->uwNbEngineFrameSinceLastMechEvent = 0xFFFF;
    h_Current3dData->h_StateInLastFrame = h_Current3dData->h_CurrentState;
    h_Current3dData->h_WantedState = h_ResultState;
    h_Current3dData->h_FirstStateOfAction = h_WantedState;
    h_Current3dData->ucFlagModifState = 1;

    if (h_ResultState->p_stAnim)
        h_Current3dData->ucFlagEndOfAnim = (MTH_M_xRealToLong(h_Current3dData->xForcedFrame) == h_ResultState->p_stAnim->uwNumberOfFrames);

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, 0, _bHandleSkippedEventsIfRelevant);

    return 1;
}

ACP_tdxBool PLA_fn_bSetNewStateWithRandom(struct HIE_tdstSuperObject_ *p_stSuperObject,
                                                  struct tdstState_* h_WantedState)
{
    struct tdst3dData_*  h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    struct tdstState_      *h_ResultState = NULL;
    struct tdstAnim3d_           *p_stNextAnim;
    unsigned short        uwFrameNumber;
    struct tdstTransition_ *h_Transition;

    if (h_WantedState == fn_h3dDataGetFirstStateOfAction(h_Current3dData)) return (TRUE);

    h_Transition = fn_hIfExistTransitionalWithTargetState(
        fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);

    if (h_ResultState == NULL)
    {
        if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState)) return (FALSE);
        if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState) return (FALSE);
        else h_ResultState = h_WantedState;
    }
    else h_ResultState = fn_hGetStateToGoInTransition(h_Transition);


    fn_v3dDataSetNbEngineFrameSinceLastMechEvent(h_Current3dData, LME_INVALID);

    fn_v3dDataSetStartTime(h_Current3dData, 0);

    fn_v3dDataSetStateInLastFrame(h_Current3dData, fn_h3dDataGetCurrentState(h_Current3dData));
    h_ResultState->p_stAnim->ucFlagMergeAnim = 0;
    fn_v3dDataSetWantedState(h_Current3dData, h_ResultState);
    fn_v3dDataSetFirstStateOfAction(h_Current3dData, h_WantedState);
    fn_v3dDataSetFlagModifState(h_Current3dData, TRUE);

    p_stNextAnim = fn_h3dDataGetWantedState(h_Current3dData)->p_stAnim;
    uwFrameNumber = (unsigned char)RND_fn_lGetLongRandomValue((long)g_Randomhandle, 0,
                                                              p_stNextAnim->uwNumberOfFrames - 1);
    fn_v3dDataSetForcedFrame(h_Current3dData, uwFrameNumber);
    fn_v3dDataSetLastFrame(h_Current3dData, uwFrameNumber - 1);
    fn_v3dDataSetTimeDelay(h_Current3dData, 0);
    fn_v3dDataSetTimePreviousFrame(h_Current3dData, g_stEngineStructure.stEngineTimer.ulCurrentTimerCount);

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, FALSE, FALSE);

    return (TRUE);
}

void PLA_fn_vSetCurrFrame(struct HIE_tdstSuperObject_* p_stSuperObject, short _wFrame)
{
    int lValue;
    unsigned short uwMaxFrame;
    struct tdst3dData_* h_Current3dData;
    unsigned char ucFrameRate;
    unsigned char ucFrameRate2;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    uwMaxFrame = h_Current3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
    ucFrameRate2 = h_Current3dData->ucFrameRate;
    ucFrameRate = ucFrameRate2;

    if (_wFrame == -32768)
    {
        _wFrame = (short)RND_fn_ulGetUnsignedLongRandomValue(g_Randomhandle, 0, uwMaxFrame - 1);
    }
    else if (_wFrame < 0)
    {
        _wFrame = 0;
    }
    else if (_wFrame >= uwMaxFrame)
    {
        _wFrame = uwMaxFrame - 1;
    }

    h_Current3dData->xForcedFrame = (float)_wFrame;
    h_Current3dData->xLastFrame = (float)(_wFrame - 1);
    h_Current3dData->ucFlagModifState = 1;
    h_Current3dData->h_WantedState = h_Current3dData->h_CurrentState;
    h_Current3dData->ucFlagEndOfAnim = 0;
    h_Current3dData->ucFlagEndState = 0;

    if (!ucFrameRate2)
    {
        ucFrameRate = (unsigned char)fn_scGetSpeedInState(h_Current3dData->h_CurrentState);
        fn_v3dDataSetFrameRate(h_Current3dData, ucFrameRate);
    }

    lValue = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - (_wFrame * 1000) / ucFrameRate;
    if (lValue < 0)
        lValue = 0;
    h_Current3dData->ulStartTime = lValue;
    h_Current3dData->ulTimePreviousFrame = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1000 / ucFrameRate;

    PLA_fn_bDoAnimPlayerForCharacter(p_stSuperObject, 0, 0);

    fn_v3dDataSetFrameRate(h_Current3dData, ucFrameRate2);
}

unsigned short PLA_fn_uwGetNbFrameInCurrAnim(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    return p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState->p_stAnim->uwNumberOfFrames;
}

int PLA_fn_vInitNewState(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_State)
{
    unsigned char bBTLevel;
    struct tdst3dData_* h_Current3dData;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    if (h_Current3dData->h_Family->hForStateArray.hFirstElementSLk == NULL)
    {
        return 0;
    }
    h_Current3dData->ucFlagEndState = 0;
    h_Current3dData->ucFlagModifState = 1;
    h_Current3dData->xCurrentFrame = 0.0f;
    h_Current3dData->xLastFrame = -1.0f;
    h_Current3dData->h_WantedState = h_State;
    if (h_State->p_stAnim != NULL)
    {
        bBTLevel = 0;
        if (fn_bIsInFix(p_stSuperObject->ulTypeOfLinkedObject != 2 ? NULL : p_stSuperObject->hLinkedObject.p_stCharacter) && !GAM_fn_bIsEngineInFixMode())
        {
            GAM_fn_vSetEngineInFixMode();
            bBTLevel = 1;
        }
        fn_vAllocArrayOfElts3d(h_Current3dData, h_State->p_stAnim->ucMaxNumberOfElements);
        if (bBTLevel)
        {
            GAM_fn_vSetEngineInLevelMode();
        }
    }
    else
    {
        fn_vFreeArrayOfElts3d(h_Current3dData);
    }
    h_Current3dData->h_CurrentState = h_State;
    fn_vUpdateCurrentActivationForCharacter(p_stSuperObject);
    h_Current3dData->h_FirstStateOfAction = h_State;
    fn_v3dDataSetFrameRate(h_Current3dData, (unsigned char)fn_scGetSpeedInState(h_State));
    if (h_State->p_stAnim != NULL)
    {
        fn_vInitAllEvents(p_stSuperObject, 0);
    }
    return 1;
}

BOOL PLA_fn_bTestNewState(struct HIE_tdstSuperObject_ *p_stSuperObject,
                                  struct tdstState_* h_WantedState)
{
    struct tdst3dData_*  h_Current3dData = M_GetMSHandle(p_stSuperObject, 3dData);
    struct tdstTransition_* h_Transition;

    if (h_WantedState == fn_h3dDataGetFirstStateOfAction(h_Current3dData))
        return TRUE;

    h_Transition = fn_hIfExistTransitionalWithTargetState(
                       fn_h3dDataGetWantedState(h_Current3dData), h_WantedState);

    if (h_Transition == NULL)
    {
        if (fn_hIfExistProhibitedState(fn_h3dDataGetWantedState(h_Current3dData), h_WantedState))
            return FALSE;
        if (fn_h3dDataGetWantedState(h_Current3dData)->ucTransitionStatusFlag == C_ucProhibitedState)
            return FALSE;
    }

    return TRUE;
}

int PLA_fn_bTestCurrentAction(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* h_FirstStateOfAction)
{
    return h_FirstStateOfAction == p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_FirstStateOfAction;
}

struct MTH3D_tdstVector_* PLA_fn_stGetLinearSpeedVector(struct HIE_tdstSuperObject_* p_stSuperObject, float xLastFrame)
{
    int i;
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    short wLastFrame;
    int iFramePassed;
    static struct MTH3D_tdstVector_ stSpeedVector;
    struct MTH3D_tdstVector_* p_stVector;
    float xRatio;
    float xInvFramePassed;

    wLastFrame = (short)xLastFrame;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;

    p_stCurrentAnim = h_Current3dData->h_CurrentState->p_stAnim;

    if (p_stCurrentAnim != NULL)
    {
        if (h_Current3dData->bDiscreetSpeed)
        {
            MTH3D_M_vFillVector(&stSpeedVector, MTH_C_ZERO);

            for (i = wLastFrame + 2; i <= fn_uw3dDataGetCurrentFrame(h_Current3dData); i++)
            {
                p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)i);
                if (p_stVector != NULL)
                {
                    MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, p_stVector);
                }
            }

            p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)(wLastFrame + 1));
            xRatio = 1.0 - (xLastFrame - (float)wLastFrame);
            if (p_stVector != NULL && xRatio > 0.0)
            {
                struct MTH3D_tdstVector_ stCopy;
                MTH3D_M_vCopyVector(&stCopy, p_stVector);
                MTH3D_M_vMulScalarVector(&stCopy, xRatio, &stCopy);
                MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, &stCopy);
            }

            p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)(fn_uw3dDataGetCurrentFrame(h_Current3dData) + 1));
            xRatio = fn_x3dDataGetCurrentFrame(h_Current3dData) - (float)fn_uw3dDataGetCurrentFrame(h_Current3dData);
            if (p_stVector != NULL && xRatio > 0.0)
            {
                struct MTH3D_tdstVector_ stCopy;
                MTH3D_M_vCopyVector(&stCopy, p_stVector);
                MTH3D_M_vMulScalarVector(&stCopy, xRatio, &stCopy);
                MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, &stCopy);
            }

            xInvFramePassed = 1.0f / ((float)g_stEngineStructure.stEngineTimer.ulUsefulDeltaTime / 1000.0f);
            MTH3D_M_vMulScalarVector(&stSpeedVector, xInvFramePassed, &stSpeedVector);
        }
        else
        {
            iFramePassed = 1;
            p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, fn_uw3dDataGetCurrentFrame(h_Current3dData));
            if (p_stVector != NULL)
            {
                MTH3D_M_vCopyVector(&stSpeedVector, p_stVector);
            }
            else
            {
                MTH3D_M_vFillVector(&stSpeedVector, MTH_C_ZERO);
            }

            for (i = wLastFrame + 1; i < fn_uw3dDataGetCurrentFrame(h_Current3dData); i++, iFramePassed++)
            {
                p_stVector = fn_p_stGetLinearSpeedVector(p_stCurrentAnim, (unsigned short)i);
                if (p_stVector != NULL)
                {
                    MTH3D_M_vAddVector(&stSpeedVector, &stSpeedVector, p_stVector);
                }
            }

            xInvFramePassed = 1.0f / (float)iFramePassed;
            MTH3D_M_vMulScalarVector(&stSpeedVector, xInvFramePassed, &stSpeedVector);

            MTH3D_M_vMulScalarVector(&stSpeedVector, (float)h_Current3dData->ucFrameRate, &stSpeedVector);
        }
        return &stSpeedVector;
    }

    return NULL;
}

struct MTH3D_tdstMatrix_* PLA_fn_stGetAngularSpeedMatrix(struct HIE_tdstSuperObject_* p_stSuperObject, float xLastFrame)
{
    static struct MTH3D_tdstMatrix_ stSpeedMatrix;
    struct tdst3dData_* h_Current3dData;
    struct tdstAnim3d_* p_stCurrentAnim;
    int i;
    unsigned char bSpeedMatrix;
    unsigned short uwLastFrame;
    struct MTH3D_tdstMatrix_ stMatrix;

    bSpeedMatrix = 0;
    uwLastFrame = (unsigned short)xLastFrame;

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;

    p_stCurrentAnim = h_Current3dData->h_CurrentState->p_stAnim;

    if (p_stCurrentAnim != NULL && uwLastFrame != 0xFFFF)
    {
        MTH3D_M_vSetIdentityMatrix(&stSpeedMatrix);
        for (i = uwLastFrame + 1; i <= fn_uw3dDataGetCurrentFrame(h_Current3dData); i++)
        {
            if (fn_p_stGetAngularSpeedMatrix(p_stCurrentAnim, (unsigned short)i, &stMatrix))
            {
                MTH3D_M_vMulMatrixMatrix(&stSpeedMatrix, &stSpeedMatrix, &stMatrix);
                bSpeedMatrix = 1;
            }
        }
    }

    return bSpeedMatrix ? &stSpeedMatrix : NULL;
}

int PLA_fn_bTestIfEndOfAction(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdst3dData_* param0;
    param0 = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    if (param0->ucFlagEndState != 0) {
        if (param0->h_CurrentState == param0->h_WantedState)
            return 1;
    }
    return 0;
}

int PLA_fn_bTestIfEndOfAnim(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    return p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->ucFlagEndOfAnim != 0;
}

int PLA_fn_bTestIfActorIsInSmoothAnim(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    struct tdstState_* pState;
    pState = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData->h_CurrentState;
    if (pState == 0)
        return 0;
    return pState->p_stAnim->ucFlagMergeAnim;
}

unsigned char FUN_00457c40(struct HIE_tdstSuperObject_* p_stSuperObject)
{
    if (p_stSuperObject->ulTypeOfLinkedObject == HIE_C_ulActor)
        {
        unsigned char bMorph = M_GetMSHandle(p_stSuperObject,3dData)->stFrame3d.stDeformation.ulNbOfDeformationLinks != 0;
        return bMorph;
    }
    return 0;
}

void FUN_00457c60(struct GEO_tdstGeometricObject_* p_stGeoObj, char* a_cModifiedPoint)
{
    char a_cComputedNormal[5000];
    struct MTH3D_tdstVector_* p_stNormal;
    struct MTH3D_tdstVector_* p_stEndNormal;
    struct MTH3D_tdstVector_* d_stNormals = p_stGeoObj->d_stListOfPointsNormals;
    struct GEO_tdstElementIndexedTriangles_* p_stElement;
    struct GEO_tdstTripledIndex_* p_stFace;
    struct GEO_tdstTripledIndex_* p_stEndFace;
    struct MTH3D_tdstVector_ stNormal;
    short xElement;
    int i;
    int a, b, c;

    if (p_stGeoObj->xNbPoints == 0)
        return;

    memset(a_cComputedNormal, 0, p_stGeoObj->xNbPoints);

    for (xElement = 0; xElement < p_stGeoObj->xNbElements; xElement++)
    {
        if (p_stGeoObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_*)p_stGeoObj->d_stListOfElements[xElement];
            p_stFace = p_stElement->d_stListOfFacesTripled;
            p_stEndFace = p_stFace + p_stElement->xNbFaces;
            for (; p_stFace < p_stEndFace; p_stFace++)
            {
                if (a_cModifiedPoint[p_stFace->a3_xIndex[0]] || a_cModifiedPoint[p_stFace->a3_xIndex[1]] || a_cModifiedPoint[p_stFace->a3_xIndex[2]])
                {
                    if (!a_cComputedNormal[p_stFace->a3_xIndex[0]])
                    {
                        MTH3D_M_vFillVector(&d_stNormals[p_stFace->a3_xIndex[0]], MTH_C_ZERO);
                        a_cComputedNormal[p_stFace->a3_xIndex[0]] = 1;
                    }
                    if (!a_cComputedNormal[p_stFace->a3_xIndex[1]])
                    {
                        MTH3D_M_vFillVector(&d_stNormals[p_stFace->a3_xIndex[1]], MTH_C_ZERO);
                        a_cComputedNormal[p_stFace->a3_xIndex[1]] = 1;
                    }
                    if (!a_cComputedNormal[p_stFace->a3_xIndex[2]])
                    {
                        MTH3D_M_vFillVector(&d_stNormals[p_stFace->a3_xIndex[2]], MTH_C_ZERO);
                        a_cComputedNormal[p_stFace->a3_xIndex[2]] = 1;
                    }
                }
            }
        }
    }

    for (xElement = 0; xElement < p_stGeoObj->xNbElements; xElement++)
    {
        if (p_stGeoObj->d_xListOfElementsTypes[xElement] == GEO_C_xElementIndexedTriangles)
        {
            p_stElement = (struct GEO_tdstElementIndexedTriangles_*)p_stGeoObj->d_stListOfElements[xElement];
            p_stFace = p_stElement->d_stListOfFacesTripled;
            p_stEndFace = p_stFace + p_stElement->xNbFaces;
            for (; p_stFace < p_stEndFace; p_stFace++)
            {
                a = p_stFace->a3_xIndex[0];
                b = p_stFace->a3_xIndex[1];
                c = p_stFace->a3_xIndex[2];
                if (a_cModifiedPoint[a] || a_cModifiedPoint[b] || a_cModifiedPoint[c])
                {
                    GEO_xComputeNormalWeightedBySurf(&stNormal, &p_stGeoObj->d_stListOfPoints[a], &p_stGeoObj->d_stListOfPoints[b], &p_stGeoObj->d_stListOfPoints[c]);
                    if (!MTH3D_M_bIsNullVector(&stNormal))
                    {
                        MTH3D_M_vAddVector(&d_stNormals[a], &d_stNormals[a], &stNormal);
                        MTH3D_M_vAddVector(&d_stNormals[b], &d_stNormals[b], &stNormal);
                        MTH3D_M_vAddVector(&d_stNormals[c], &d_stNormals[c], &stNormal);
                    }
                }
            }
        }
    }

    p_stNormal = p_stGeoObj->d_stListOfPointsNormals;
    p_stEndNormal = p_stNormal + p_stGeoObj->xNbPoints;
    for (i = 0; p_stNormal < p_stEndNormal; p_stNormal++, i++)
    {
        if (a_cComputedNormal[i])
        {
            if (MTH3D_M_bIsNullVector(p_stNormal))
            {
                p_stNormal->xX = MTH_C_ZERO;
                p_stNormal->xY = MTH_C_ZERO;
                p_stNormal->xZ = MTH_C_ONE;
            }
            else
            {
                MTH3D_M_vQuickNormalizeVector(p_stNormal, p_stNormal);
            }
        }
    }
}

void FUN_00458090(struct stSwapInfo_* p_stSwapInfo, struct PO_tdstPhysicalObject_** pp_stPhysicalObject, struct HIE_tdstSuperObject_* p_stSuperObject)
{
    p_stSwapInfo->pp_stPhysicalObject = pp_stPhysicalObject;
    p_stSwapInfo->p_stPhysicalObject = *pp_stPhysicalObject;
    p_stSwapInfo->p_stSuperObject = p_stSuperObject;
    p_stSwapInfo->stPhysicalObject = **pp_stPhysicalObject;
    p_stSwapInfo->stPhysicalObject._hVisualSet = &p_stSwapInfo->stVisualSet;
    p_stSwapInfo->stVisualSet = *(*pp_stPhysicalObject)->_hVisualSet;
    p_stSwapInfo->stVisualSet.xNbLodDefinitions = 1;
    p_stSwapInfo->ax_pstGeoObjTemp[0].p_stGeometricObject = &p_stSwapInfo->stGeoObjTemp;
    p_stSwapInfo->ax_pstGeoObjTemp[1].p_stGeometricObject = &p_stSwapInfo->stGeoObjTempSHW;
    p_stSwapInfo->stVisualSet.d_p_stLodDefinitions = p_stSwapInfo->ax_pstGeoObjTemp;
    p_stSwapInfo->stGeoObjTemp = *(*pp_stPhysicalObject)->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject;
    *pp_stPhysicalObject = &p_stSwapInfo->stPhysicalObject;
}

void FUN_00458120(struct stSwapInfo_* p_stSwapInfo, unsigned int ulNbVertices, int bWithShadow)
{
    memcpy(p_stSwapInfo->stGeoObjTemp.d_stListOfPoints, p_stSwapInfo->p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->d_stListOfPoints, ulNbVertices * sizeof(struct MTH3D_tdstVector_));
    if (bWithShadow)
        memcpy(p_stSwapInfo->stGeoObjTemp.d_stListOfPointsNormals, p_stSwapInfo->p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->d_stListOfPointsNormals, ulNbVertices * sizeof(struct MTH3D_tdstVector_));
}

void FUN_00458190(unsigned int ulNbVertices, struct MTH3D_tdstVector_** d_stListOfPoints, struct MTH3D_tdstVector_** d_stListOfPointsNormals, int bWithShadow)
{
    *d_stListOfPoints = &stVectorStack[gulVectorAllocationIndex];
    gulVectorAllocationIndex += ulNbVertices;
    if (bWithShadow)
    {
        *d_stListOfPointsNormals = &stVectorStack[gulVectorAllocationIndex];
        gulVectorAllocationIndex += ulNbVertices;
    }
}

struct stSwapInfo_* FUN_004581e0(void)
{
    return &gax_stSwapInfo[gulSwapAllocationIndex++];
}

void FUN_00458200(struct stSwapInfo_* p_stSwapInfo, struct PO_tdstPhysicalObject_** pp_stPhysicalObject)
{
    *pp_stPhysicalObject = &p_stSwapInfo->stPhysicalObject;
}

void fn_vPutBackOldGeometricObjectsBeforeAnimPlayer(void)
{
    unsigned int ulCount;

    for (ulCount = 0; ulCount < gulSwapAllocationIndex; ulCount++)
    {
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->d_stListOfEdgesDI = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0].p_stGeometricObject->d_stListOfEdgesDI;
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->xNbEdgesDI = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0].p_stGeometricObject->xNbEdgesDI;
        gax_stSwapInfo[ulCount].p_stPhysicalObject->_hVisualSet->d_p_stLodDefinitions[0].p_stGeometricObject->bIsStatic = gax_stSwapInfo[ulCount].stVisualSet.d_p_stLodDefinitions[0].p_stGeometricObject->bIsStatic;
        *gax_stSwapInfo[ulCount].pp_stPhysicalObject = gax_stSwapInfo[ulCount].p_stPhysicalObject;
    }
}

void fn_vClearPlayanimTempGeometricObjects(void)
{
    gulSwapAllocationIndex = 0;
    gulVectorAllocationIndex = 0;
}

struct GEO_tdstElementDeformationSetInfo_* PLA_fn_hGetDeformationSetInfo(struct GEO_tdstGeometricObject_* p_stGeoObj)
{
    short xIndex;

    for (xIndex = 0; xIndex < p_stGeoObj->xNbElements; xIndex++)
    {
        if (p_stGeoObj->d_xListOfElementsTypes[xIndex] == 13)
            return ((struct GEO_tdstElementDeformationSetInfo_**)p_stGeoObj->d_stListOfElements)[xIndex];
    }
    return NULL;
}

void fn_vGetDeformationInfoForChannel(unsigned int ulChannelNumber, struct tdstPLA_Deformation_* p_stDeformation)
{
    unsigned int ulIndex;
    struct tdstPLA_DeformationLink_* p_stLink;

    p_stDeformation->d_stDeformationLinks = NULL;
    p_stDeformation->ulNbOfDeformationLinks = 0;

    for (ulIndex = 0; ulIndex < gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks; ulIndex++)
    {
        p_stLink = &gh_st3dData->stFrame3d.stDeformation.d_stDeformationLinks[ulIndex];
        if (ulChannelNumber == p_stLink->wChannel1)
        {
            p_stDeformation->d_stDeformationLinks = p_stLink;
            for (; ulIndex < gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks; ulIndex++)
            {
                if (gh_st3dData->stFrame3d.stDeformation.d_stDeformationLinks[ulIndex].wChannel1 == ulChannelNumber)
                    p_stDeformation->ulNbOfDeformationLinks++;
                else
                    return;
            }
            continue;
        }
        if (p_stLink->wChannel1 > ulChannelNumber)
            return;
    }
}

void FUN_00458360(struct GEO_tdstGeometricObject_* p_stGeoObj, unsigned int ulNbVertices, unsigned short uwChannel, struct tdstPLA_Deformation_* p_stDeformation, struct GEO_tdstElementDeformationSetInfo_* p_stDeformationSetInfo, int bWithShadow)
{
    char a_cModifiedPoint[5000];
    struct MAT_tdstTransformation_ stInvMatrix;
    struct MAT_tdstTransformation_ stNeutralMatrix;
    struct MTH3D_tdstVector_ stSum;
    struct MTH3D_tdstVector_ stPoint;
    struct MTH3D_tdstVector_* p_stTemp = &stPoint;
    struct MTH3D_tdstVector_* p_stSum = &stSum;
    unsigned int ulMatrix;
    struct MTH3D_tdstVector_* p_stPoint;
    struct GEO_tdstDeformationVertex_* p_stVertex;
    struct GEO_tdstDeformationInfluence_* p_stInfluence;
    unsigned int i, j;
    unsigned int ulLink;
    int lRemainingInfluence;
    MTH_tdxReal xInfluence;

    memset(a_cModifiedPoint, 0, p_stGeoObj->xNbPoints);

    MAT_fn_vFastInvert(&stInvMatrix, PLA_M_hGetChannelMatrix(uwChannel));

    ulLink = 0;
    for (i = 0; i < p_stDeformationSetInfo->ucNumberOfLinks; i++)
    {
        MAT_fn_vSetIdentity(&DAT_005d2ce0[i].stMatrix);
        if (p_stDeformation->d_stDeformationLinks[p_stDeformation->ulNbOfDeformationLinks - 1].wBorder1 < i)
        {
            DAT_005d2ce0[i].bUsed = 0;
        }
        else if (p_stDeformation->d_stDeformationLinks[ulLink].wBorder1 != i)
        {
            DAT_005d2ce0[i].bUsed = 0;
        }
        else
        {
            MAT_fn_vCompose(&DAT_005d2ce0[i].stMatrixForNormals, &stInvMatrix, PLA_M_hGetChannelMatrix(p_stDeformation->d_stDeformationLinks[ulLink].wChannel2));
            if (p_stDeformationSetInfo->p_stBorderTable[i].uwNumberOfVertices > 0)
                MAT_fn_vFastInvert(&DAT_005d2ce0[i].stMatrixForNormalsInverted, &DAT_005d2ce0[i].stMatrixForNormals);
            FUN_0058ab20(&stNeutralMatrix, &p_stDeformationSetInfo->p_stBorderTable[i].stLinkNeutralOrientation, &p_stDeformationSetInfo->p_stBorderTable[i].stLinkNeutralPosition);
            MAT_fn_vCompose(&DAT_005d2ce0[i].stMatrix, &DAT_005d2ce0[i].stMatrixForNormals, &stNeutralMatrix);
            DAT_005d2ce0[i].bUsed = 1;
            ulLink++;
        }
    }

    for (i = 0; i < (unsigned int)p_stDeformationSetInfo->xNumberOfDeformationVertex; i++)
    {
        p_stVertex = &p_stDeformationSetInfo->p_stDeformationVertexTable[i];
        if ((unsigned int)p_stVertex->xVertexIndex >= ulNbVertices)
            break;
        a_cModifiedPoint[p_stVertex->xVertexIndex] = 1;
        p_stPoint = &p_stGeoObj->d_stListOfPoints[p_stVertex->xVertexIndex];
        if (p_stVertex->ucNumberOfInfluences == 1 && p_stVertex->p_stInfluenceTable->uwInfluence == 0xFFFF)
        {
            ulMatrix = p_stVertex->p_stInfluenceTable->ucLinkNumber - 1;
            if (DAT_005d2ce0[ulMatrix].bUsed)
                MAT_fn_vApplyOnVertex(p_stPoint, &DAT_005d2ce0[ulMatrix].stMatrix, p_stPoint);
        }
        else
        {
            MTH3D_M_vFillVector(p_stSum, MTH_C_ZERO);
            lRemainingInfluence = 0xFFFF;
            for (j = 0; j < p_stVertex->ucNumberOfInfluences; j++)
            {
                p_stInfluence = &p_stVertex->p_stInfluenceTable[j];
                ulMatrix = p_stInfluence->ucLinkNumber - 1;
                if (DAT_005d2ce0[ulMatrix].bUsed)
                {
                    lRemainingInfluence -= p_stInfluence->uwInfluence;
                    MAT_fn_vApplyOnVertex(&stPoint, &DAT_005d2ce0[ulMatrix].stMatrix, p_stPoint);
                    xInfluence = MTH_M_xLongToReal(p_stInfluence->uwInfluence) / 65535.0f;
                    MTH3D_M_vMulAddVector(p_stSum, xInfluence, p_stTemp, p_stSum);
                }
            }
            xInfluence = MTH_M_xLongToReal(lRemainingInfluence) / 65535.0f;
            MTH3D_M_vMulAddVector(p_stPoint, xInfluence, p_stPoint, p_stSum);
        }
    }

    if (bWithShadow)
        FUN_00457c60(p_stGeoObj, a_cModifiedPoint);
}

void fn_vComputeGeometricJobs(struct HIE_tdstSuperObject_* p_stActorSO)
{
    struct GEO_tdstElementDeformationSetInfo_* p_stDeformationSetInfo;
    unsigned char bWithShadow;
    struct HIE_tdstSuperObject_* p_stWorkSO;
    struct PO_tdstPhysicalObject_** pp_stPhysicalObject;
    unsigned int ulNbVertices;
    unsigned short uwCurrentChannel;
    unsigned char bDeformationInAnim;
    short xMorphTask;
    struct GEO_tdstGeometricObject_* p_GeoObjToChange;
    struct PO_tdstPhysicalObject_* hPhysicalObject;
    unsigned int index;
    unsigned int Found;
    struct tdstPLA_Deformation_ stDeformation;
    struct stSwapInfo_* p_stSwapInfo;

    uwCurrentChannel = 0;
    bWithShadow = (p_stActorSO->ulFlags & 0x200000) ? 1 : 0;
    gp_stActorSO = p_stActorSO;
    gh_st3dData = p_stActorSO->hLinkedObject.p_stCharacter->h_3dData;
    gulNumberOfChannels = gh_st3dData->ulNumberOfChannels;

    if (gh_st3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks && PLA_bCheckDistForDEnv(p_stActorSO))
        bDeformationInAnim = 1;
    else
        bDeformationInAnim = 0;

    if (MOR_fn_bIsCharacterMorphed(p_stActorSO) || bDeformationInAnim)
    {
        while (1)
        {
            p_GeoObjToChange = NULL;
            if (uwCurrentChannel >= gulNumberOfChannels)
                break;
            if (gh_st3dData->hArrayOfChannels[uwCurrentChannel].hZoomSupObject)
                p_stWorkSO = gh_st3dData->hArrayOfChannels[uwCurrentChannel].hZoomSupObject;
            else if (gh_st3dData->hArrayOfChannels[uwCurrentChannel].hSupObject)
                p_stWorkSO = gh_st3dData->hArrayOfChannels[uwCurrentChannel].hSupObject;
            else
            {
                uwCurrentChannel++;
                continue;
            }

            xMorphTask = MOR_fn_xGetMorphTaskIndex(p_stActorSO, uwCurrentChannel);
            if (xMorphTask != -1)
            {
                MOR_fn_vDoMorph(xMorphTask);
                hPhysicalObject = MOR_fn_hGetMorphedObject(xMorphTask);
                p_stWorkSO->hLinkedObject.p_stPhysicalObject = hPhysicalObject;
                p_stWorkSO->ulTypeOfLinkedObject = hPhysicalObject ? 8 : 1;
                p_GeoObjToChange = hPhysicalObject->_hVisualSet->d_p_stLodDefinitions->p_stGeometricObject;
            }

            if (p_stWorkSO->ulTypeOfLinkedObject != 8)
            {
                uwCurrentChannel++;
                continue;
            }

            pp_stPhysicalObject = &p_stWorkSO->hLinkedObject.p_stPhysicalObject;
            Found = 0;
            index = 0;
            while (!Found && index < gulSwapAllocationIndex)
            {
                if (gax_stSwapInfo[index].p_stSuperObject == p_stActorSO && gax_stSwapInfo[index].pp_stPhysicalObject == pp_stPhysicalObject)
                    Found++;
                else
                    index++;
            }

            if (Found)
            {
                FUN_00458200(&gax_stSwapInfo[index], pp_stPhysicalObject);
                GLI_vApplyChangesToObjectVertices(&gax_stSwapInfo[index].stGeoObjTemp, bWithShadow);
                uwCurrentChannel++;
                continue;
            }

            ulNbVertices = (*pp_stPhysicalObject)->_hVisualSet->d_p_stLodDefinitions->p_stGeometricObject->xNbPoints;
            p_stDeformationSetInfo = PLA_fn_hGetDeformationSetInfo((*pp_stPhysicalObject)->_hVisualSet->d_p_stLodDefinitions->p_stGeometricObject);

            if (p_stDeformationSetInfo)
            {
                fn_vGetDeformationInfoForChannel(uwCurrentChannel, &stDeformation);
                if (stDeformation.ulNbOfDeformationLinks)
                {
                    p_stSwapInfo = FUN_004581e0();
                    FUN_00458090(p_stSwapInfo, pp_stPhysicalObject, p_stActorSO);
                    FUN_00458190(ulNbVertices, &p_stSwapInfo->stGeoObjTemp.d_stListOfPoints, &p_stSwapInfo->stGeoObjTemp.d_stListOfPointsNormals, bWithShadow);
                    FUN_00458120(p_stSwapInfo, ulNbVertices, bWithShadow);
                    FUN_00458360(&p_stSwapInfo->stGeoObjTemp, ulNbVertices, uwCurrentChannel, &stDeformation, p_stDeformationSetInfo, bWithShadow);
                    p_GeoObjToChange = &p_stSwapInfo->stGeoObjTemp;
                }
            }

            if (p_GeoObjToChange)
                GLI_vApplyChangesToObjectVertices(p_GeoObjToChange, bWithShadow);
            uwCurrentChannel++;
        }
    }

}

struct tdstState_* fn_hMergeAnimForInterpolation(struct tdstAnim3d_* p_stPreviousAnim, unsigned short uwPreviousFrame, struct tdstState_* h_WantedState, unsigned short uwFirstFrameInWantedState, struct HIE_tdstSuperObject_* p_stSuperObject, unsigned int ulNbFramesForIntermAnim, float xNLParameter)
{
    struct tdstState_* h_Result;
    unsigned char bBTLevel;
    struct tdstAnim3d_* p_stNextAnim;
    struct tdstAnim3d_* p_stIntermediateAnim;
    unsigned int ulNewNbCouples;
    struct tdst3dData_* h_Current3dData;
    struct tdstCouple_* p_stNewCouples;

    p_stNextAnim = h_WantedState->p_stAnim;

    if (p_stPreviousAnim->ucMaxNumberOfElements != p_stNextAnim->ucMaxNumberOfElements || p_stNextAnim->ucMaxNumberOfElements < 2)
    {
        return NULL;
    }

    h_Current3dData = p_stSuperObject->hLinkedObject.p_stCharacter->h_3dData;
    {

        struct tdstCouple_* p_stCurrentCouples = h_Current3dData->p_stCurrentHieCouples;

        p_stNewCouples = fn_p_stGetHierarchy(p_stNextAnim, 0, &ulNewNbCouples);

        if (p_stCurrentCouples && !p_stNewCouples)
        {
            return NULL;
        }
        if (!p_stCurrentCouples && p_stNewCouples)
        {
            return NULL;
        }
        if (ulNewNbCouples != h_Current3dData->wCurrentHieNbCouples)
        {
            return NULL;
        }
        if (p_stCurrentCouples && p_stNewCouples)
        {
            if (memcmp(p_stCurrentCouples, p_stNewCouples, h_Current3dData->wCurrentHieNbCouples * sizeof(struct tdstCouple_)))
            {
                return NULL;
            }
        }
    }

    if (uwPreviousFrame >= p_stPreviousAnim->uwNumberOfFrames)
        uwPreviousFrame = p_stPreviousAnim->uwNumberOfFrames - 1;
    if (fn_bTestSamePosition(p_stPreviousAnim, p_stNextAnim, uwPreviousFrame, uwFirstFrameInWantedState))
    {
        return NULL;
    }

    bBTLevel = 0;
    if (fn_bIsInFix(p_stSuperObject->ulTypeOfLinkedObject != 2 ? NULL : p_stSuperObject->hLinkedObject.p_stCharacter) && !GAM_fn_bIsEngineInFixMode())
    {
        GAM_fn_vSetEngineInFixMode();
        bBTLevel = 1;
    }
    p_stIntermediateAnim = fn_p_stCreateIntermediateAnimation(p_stPreviousAnim, p_stNextAnim, uwPreviousFrame, uwFirstFrameInWantedState, ulNbFramesForIntermAnim, xNLParameter);
    if (bBTLevel)
    {
        GAM_fn_vSetEngineInLevelMode();
    }
    if (!p_stIntermediateAnim)
    {
        return NULL;
    }

    bBTLevel = 0;
    if (fn_bIsInFix(p_stSuperObject->ulTypeOfLinkedObject != 2 ? NULL : p_stSuperObject->hLinkedObject.p_stCharacter) && !GAM_fn_bIsEngineInFixMode())
    {
        GAM_fn_vSetEngineInFixMode();
        bBTLevel = 1;
    }
    h_Result = fn_h_TmpStateAlloc();
    if (!h_Result)
    {
        fn_vDeleteIntermediateAnimation(p_stIntermediateAnim);
        if (bBTLevel)
        {
            GAM_fn_vSetEngineInLevelMode();
        }
        return NULL;
    }
    if (bBTLevel)
    {
        GAM_fn_vSetEngineInLevelMode();
    }

    h_Result->p_stAnim = p_stIntermediateAnim;
    h_Result->h_NextState = h_WantedState;
    h_Result->scSpeedAnim = h_Result->p_stAnim->ucFrameRate;
    h_Result->h_LinkedMechanicsIdCard = h_Current3dData->h_CurrentState->h_LinkedMechanicsIdCard;
    h_Result->p_stAnim->ucFlagMergeAnim = 1;

    return h_Result;
}

void ANI_fn_vFreeze(struct HIE_tdstSuperObject_* hSuperObjPerso)
{
    struct tdst3dData_* h_Current3dData;

    h_Current3dData = hSuperObjPerso->hLinkedObject.p_stCharacter->h_3dData;
    if (h_Current3dData->ucFrameRate != 0) {
        fn_v3dDataSetFrameRate(h_Current3dData, 0);
    }
}
