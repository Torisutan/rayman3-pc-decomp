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

CDAPFN_DECLARE_GLOBAL(PLA_fn_vCreateAndInitHeaps);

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

#define PLA_M_vIsolateSupObj(_hSO) LST2_M_DynamicIsolate((_hSO));

#define MTH3D_M_vSetIdentityMatrix(_M) \
    { (_M)->stCol_0.xX = 1.0f; (_M)->stCol_0.xY = 0.0f; (_M)->stCol_0.xZ = 0.0f; \
      (_M)->stCol_1.xX = 0.0f; (_M)->stCol_1.xY = 1.0f; (_M)->stCol_1.xZ = 0.0f; \
      (_M)->stCol_2.xX = 0.0f; (_M)->stCol_2.xY = 0.0f; (_M)->stCol_2.xZ = 1.0f; }

#define MTH3D_M_vMulMatrixVectorWithoutBuffer(_VDst, _M, _VSrc) \
    { (_VDst)->xX = MTH3D_M_xDotRow((_M)->stCol_0.xX, (_VSrc)->xX, (_M)->stCol_1.xX, (_VSrc)->xY, (_M)->stCol_2.xX, (_VSrc)->xZ); \
      (_VDst)->xY = MTH3D_M_xDotRow((_M)->stCol_0.xY, (_VSrc)->xX, (_M)->stCol_1.xY, (_VSrc)->xY, (_M)->stCol_2.xY, (_VSrc)->xZ); \
      (_VDst)->xZ = MTH3D_M_xDotRow((_M)->stCol_0.xZ, (_VSrc)->xX, (_M)->stCol_1.xZ, (_VSrc)->xY, (_M)->stCol_2.xZ, (_VSrc)->xZ); }

#define MTH3D_M_vCopyMatrix(_MDst, _MSrc) \
    { MTH3D_M_vCopyVector(&(_MDst)->stCol_0, &(_MSrc)->stCol_0); \
      MTH3D_M_vCopyVector(&(_MDst)->stCol_1, &(_MSrc)->stCol_1); \
      MTH3D_M_vCopyVector(&(_MDst)->stCol_2, &(_MSrc)->stCol_2); }

#define MTH3D_M_vMulMatrixMatrix(_MDst, _MA, _MB) \
    { MTH3D_M_vMulMatrixVectorWithoutBuffer(&Mtemp.stCol_0, _MA, &(_MB)->stCol_0); \
      MTH3D_M_vMulMatrixVectorWithoutBuffer(&Mtemp.stCol_1, _MA, &(_MB)->stCol_1); \
      MTH3D_M_vMulMatrixVectorWithoutBuffer(&Mtemp.stCol_2, _MA, &(_MB)->stCol_2); \
      MTH3D_M_vCopyMatrix(_MDst, &Mtemp); }

struct HIE_tdstSuperObject_* CAM_fn_hGetActiveCamera(i);

int fn_iCompareMorphData(struct stMorphData* p_stFirstElement, struct stMorphData* p_stSecondElement);
void PLA_fn_vCreateAndInitHeaps(void);
void PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(struct HIE_tdstSuperObject_* _hSprObj);
unsigned char FUN_00457c40(struct HIE_tdstSuperObject_* p_stSuperObject);

typedef struct tdst3dData_* MS_tdxHandleTo3dData;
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

static __inline void PLA_fn_vReleaseSupObjInHeap(struct HIE_tdstSuperObject_* p_stSO)
{
    GLI_vCleanDispTemporaryDataSPO(p_stSO);
    if (p_stSO != PLA_g_d_stSupObjHeap + 1024)
        PLA_g_a_wStateOfSupObjHeap[p_stSO - PLA_g_d_stSupObjHeap] = 0;
    PLA_g_ulNbAllocInSupObjHeap--;
}

__inline struct tdstFrame3d_* PLA_fn_p_stGetFrame3d(struct tdst3dData_* h_3dData)
{
    return &h_3dData->stFrame3d;
}

__inline struct tdstAChannel_* PLA_fn_p_stGetChannel(struct tdst3dData_* h_3dData, unsigned char ucChannel)
{
    return &h_3dData->hArrayOfChannels[ucChannel];
}

__inline struct stMorphData* PLA_fn_p_stGetMorphData(struct tdstAnim3d_* p_stAnim, int uwChannel, unsigned short uwFrame)
{
    struct stMorphData stKey;
    struct tdstA3dGENERAL_ForTransitions_* p_stA3d;
    int i;

    if (!p_stAnim->ucFlagMergeAnim)
    {
        stKey.uwChannelNumber = uwChannel;
        stKey.uwFrameNumber = uwFrame;
        return (struct stMorphData*)bsearch(&stKey, p_stAnim->d_stMorphDataArray, fn_p_GetA3dGENERAL(p_stAnim->uwNumOfA3dGENERAL, uwFrame)->uwNumberOfMorphData, sizeof(struct stMorphData), (int (*)(const void*, const void*))fn_iCompareMorphData);
    }
    p_stA3d = fn_p_GetA3dGENERALForTransitions(p_stAnim->uwNumOfA3dGENERAL);
    for (i = 0; i < p_stA3d->uwNumberOfMorphData; i++)
    {
        if (p_stAnim->d_stMorphDataArray[i].uwChannelNumber == uwChannel && p_stAnim->d_stMorphDataArray[i].uwFrameNumber == uwFrame)
            return &p_stAnim->d_stMorphDataArray[i];
    }
    return NULL;
}

static __inline unsigned char PLA_fn_uDeformHelperForDoFrame(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (_hSprObj->ulTypeOfLinkedObject == 2) {
        if (_hSprObj->hLinkedObject.p_stCharacter->h_3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks != 0) { return 1; } else { return 0; }
    }
    return 0;
}

__inline void PLA_fn_vRefreshGlobalMatrixUnderCharacterInline(struct HIE_tdstSuperObject_* _hSprObj)
{
    unsigned int lResult;
    struct HIE_tdstSuperObject_* hChild;
    if ((lResult = fn_ulStandardGameGetCustomBitsSO(_hSprObj) & 2) || PLA_fn_uDeformHelperForDoFrame(_hSprObj)) {
        hChild = _hSprObj->hFirstElementDyn;
        while (hChild != NULL) {
            hChild->hFatherDyn = _hSprObj;
            PLA_fn_vRefreshGlobalMatrixOfAnimsHierarchy(hChild);
            hChild = hChild->hNextBrotherDyn;
        }
    }
}

static __inline unsigned char PLA_fn_uDeformHelper(struct HIE_tdstSuperObject_* _hSprObj)
{
    if (_hSprObj->ulTypeOfLinkedObject == 2) {
        if (_hSprObj->hLinkedObject.p_stCharacter->h_3dData->stFrame3d.stDeformation.ulNbOfDeformationLinks != 0) { return 1; } else { return 0; }
    }
    return 0;
}

__inline unsigned int PLA_fn_ulFrameTime(unsigned int ulStartTime, float xFrame, struct tdstState_* h_State)
{
    return (unsigned int)((float)ulStartTime + 1000.0f * xFrame / (float)fn_scGetSpeedInState(h_State));
}

__inline void PLA_fn_vStopCurrentMorphAnimInline(struct HIE_tdstSuperObject_* p_stSuperObject)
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

__inline float MTH3D_M_xDotRow(float _xA0, float _xB0, float _xA1, float _xB1, float _xA2, float _xB2)
{
    float _xResult;
    _xResult = _xA0 * _xB0 + _xA1 * _xB1 + _xA2 * _xB2;
    return _xResult;
}

__inline void PLA_fn_vAllocTempVertices(struct GEO_tdstGeometricObject_* p_stGeoObj, unsigned int ulNbVertices, int bWithShadow)
{
    unsigned int ulSize = (ulNbVertices + 3) & ~3;

    p_stGeoObj->d_stListOfPoints = &stVectorStack[gulVectorAllocationIndex];
    gulVectorAllocationIndex += ulSize;
    if (bWithShadow)
    {
        p_stGeoObj->d_stListOfPointsNormals = &stVectorStack[gulVectorAllocationIndex];
        gulVectorAllocationIndex += ulSize;
    }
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
