#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "ISI.h"
#include "IPO.h"
#include "IPT.h"
#include "PO.h"

float *FUN_005874e0(void *_hISI, short _xNumISILOD, short _xNbVertexRLI);
ACP_tdxHandleToRadiosity ISI_fn_hCreateISI(ACP_tdxIndex xNbLOD);
struct ISI_tdstColor_ *ISI_fn_hCreateISILOD(ACP_tdxHandleToRadiosity hRLI, ACP_tdxIndex xLOD, ACP_tdxIndex xNbVertices);

unsigned char IPO_g_ucCurrentRadiosityIndex = 0;
unsigned char IPO_g_ucNextRadiosityIndex = 0;
unsigned char IPO_g_ucRadiosityIndexToReach = 0;
unsigned char IPO_g_ucRadiosityIndexToAdd = 0;
unsigned char IPO_g_ucNumberOfRLITables = 0;

void IPO_fn_vReInitIPO(struct HIE_tdstSuperObject_* _hSO);
void IPO_fn_vUpdateAllIPOAfterTransition(struct HIE_tdstSuperObject_* _hSO);
void IPO_fn_vInternalComputeRLI(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio);
void IPO_fn_vInternalComputeRLI_Normal(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio);
void IPO_fn_vInternalComputeRLI_Add(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio, float _fPreviousRatio);
static unsigned char IPO_fn_bIsUpToDate(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO);
static float IPO_fn_fGetPreviousRatio(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO);
void IPO_fn_vSetRadiosityFromIndex(struct IPO_tdstInstanciatedPhysicalObject_ *_hInstanciatedPhysicalObject, char _cRadiosityIndex);

struct PO_tdstPhysicalObject_* IPO_fn_hGetPhysicalObject(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject)
{
    return _hInstanciatedPhysicalObject->_hPhysicalObject;
}

void IPO_fn_vLevelReInitRLI(void)
{
    IPO_g_cBlockingTransitions = 1;

    IPO_g_cChangeMode = 0;

    IPO_g_ulCurrentTransitionID = 0;

    IPO_g_cTransitionInProgress = 0;

    IPO_g_ulChangeDuration = 0;

    IPO_g_ulCurrentTime = 0;

    IPO_g_fCurrentIncrementRatio = 0.0f;
    IPO_g_fCurrentGlobalRatio = 0.0f;
    IPO_g_fPreviousGlobalRatio = 0.0f;

    IPO_g_fIncrementByMilliSecond = 0.0f;

    IPO_g_ucCurrentRadiosityIndex = 0;
    IPO_g_ucNextRadiosityIndex = 0;
    IPO_g_ucRadiosityIndexToReach = 0;
    IPO_g_ucRadiosityIndexToAdd = 0;

    IPO_g_fAddWantedRatio = 0.0f;

    IPO_fn_vReInitIPO(gp_stActualWorld);
}

void IPO_fn_vReInitIPO(struct HIE_tdstSuperObject_* _hSO)
{
    struct IPO_tdstInstanciatedPhysicalObject_* hIPO;
    struct HIE_tdstSuperObject_* hChild;

    for (hChild = _hSO->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        IPO_fn_vReInitIPO(hChild);
    }

    if (_hSO->ulTypeOfLinkedObject == 0x20)
    {
        hIPO = _hSO->hLinkedObject.p_stInstanciatedPhysicalObject;

        if (hIPO->_hCurrentRadiosity)
        {
            IPO_fn_vSetRadiosityFromIndex(hIPO, 0);
            hIPO->fLastRatioUsed = 0.0f;
            hIPO->ulLastTransitionID = -1;
        }

        GLI_vResetVertexColorsForIPO(hIPO);
    }
}

unsigned char IPO_fn_ucGetRLITableIndex(char* _szRLITableName)
{
    int lI;

    for (lI = 0; lI < IPO_g_ucNumberOfRLITables; lI++)
    {
        if (IPO_g_a_szAdditionnalRLITables[lI] != NULL)
        {
            if (_stricmp(IPO_g_a_szAdditionnalRLITables[lI], _szRLITableName) == 0)
            {
                return (unsigned char)lI;
            }
        }
    }

    return 0xff;
}

char IPO_fn_bRLITransitionInProgress(void)
{
    return IPO_g_cTransitionInProgress;
}

void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking)
{
    IPO_g_cBlockingTransitions = _cBlocking;
}

void IPO_fn_vSetChangeOfRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, char _cIncrementOrJump)
{
    if (IPO_g_ucNumberOfRLITables == 0)
        return;

    if ((_cIndexToReach >= IPO_g_ucNumberOfRLITables) || (_cIndexToReach < 0))
        return;

    if (IPO_g_cBlockingTransitions && IPO_g_cTransitionInProgress)
        return;

    if (_cIncrementOrJump == 0)
        IPO_g_ucRadiosityIndexToReach = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + _cIndexToReach) % IPO_g_ucNumberOfRLITables);
    else
        IPO_g_ucRadiosityIndexToReach = (unsigned char)_cIndexToReach;

    if (_ulChangeDuration == 0)
    {
        IPO_g_ucNextRadiosityIndex = IPO_g_ucRadiosityIndexToReach;
        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_ucCurrentRadiosityIndex = IPO_g_ucRadiosityIndexToReach;
        IPO_g_fCurrentGlobalRatio = 1.0f;
    }
    else
    {
        IPO_g_ucNextRadiosityIndex = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + 1) % IPO_g_ucNumberOfRLITables);

        IPO_g_ulChangeDuration = _ulChangeDuration;
        IPO_g_ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1;

        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_fCurrentGlobalRatio = 0.0f;

        if (IPO_g_ucRadiosityIndexToReach > IPO_g_ucCurrentRadiosityIndex)
            IPO_g_fIncrementByMilliSecond = (float)(IPO_g_ucRadiosityIndexToReach - IPO_g_ucCurrentRadiosityIndex) / (float)_ulChangeDuration;
        else
            IPO_g_fIncrementByMilliSecond = (float)(IPO_g_ucRadiosityIndexToReach + (IPO_g_ucNumberOfRLITables - IPO_g_ucCurrentRadiosityIndex)) / (float)_ulChangeDuration;

        if (IPO_g_fIncrementByMilliSecond == 0.0f)
            IPO_g_fIncrementByMilliSecond = 1e-9f;
    }

    IPO_g_cTransitionInProgress = 1;
    IPO_g_cChangeMode = 1;
    IPO_g_ulCurrentTransitionID++;
}

void IPO_fn_vSetAddRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, float _fFinalRatio)
{
    if (IPO_g_ucNumberOfRLITables == 0)
        return;

    if ((_cIndexToReach >= IPO_g_ucNumberOfRLITables) || (_cIndexToReach < 0))
        return;

    if (IPO_g_cBlockingTransitions && IPO_g_cTransitionInProgress)
        return;

    if (_fFinalRatio == 0.0f)
        return;

    IPO_g_ucRadiosityIndexToAdd = (unsigned char)_cIndexToReach;
    IPO_g_fAddWantedRatio = _fFinalRatio;
    if (_ulChangeDuration == 0)
    {
        IPO_g_fCurrentGlobalRatio = _fFinalRatio;
        IPO_g_fIncrementByMilliSecond = 0.0f;
    }
    else
    {
        IPO_g_ulChangeDuration = _ulChangeDuration;
        IPO_g_ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount - 1;
        IPO_g_fCurrentIncrementRatio = 0.0f;
        IPO_g_fCurrentGlobalRatio = 0.0f;
        IPO_g_fIncrementByMilliSecond = _fFinalRatio / (float)_ulChangeDuration;
        if (IPO_g_fIncrementByMilliSecond == 0.0f)
            IPO_g_fIncrementByMilliSecond = 1e-9f;
    }

    IPO_g_cTransitionInProgress = 1;
    IPO_g_cChangeMode = 2;
    IPO_g_ulCurrentTransitionID++;
}

void IPO_fn_vFrameInitForRLITables(void)
{
    unsigned int ulCurrentTime;
    unsigned int lDelta;
    float fDelta;

    if (IPO_g_cTransitionInProgress)
    {
        ulCurrentTime = g_stEngineStructure.stEngineTimer.ulCurrentTimerCount; lDelta = (int)(ulCurrentTime - IPO_g_ulCurrentTime); fDelta = lDelta >= 0 ? (float)lDelta : (float)((int)((unsigned int)lDelta >> 1) | (lDelta & 1)) + (float)((int)((unsigned int)lDelta >> 1) | (lDelta & 1)); IPO_g_fCurrentIncrementRatio = IPO_g_fIncrementByMilliSecond * fDelta;
        IPO_g_fPreviousGlobalRatio = IPO_g_fCurrentGlobalRatio;
        IPO_g_fCurrentGlobalRatio = IPO_g_fCurrentGlobalRatio + IPO_g_fCurrentIncrementRatio;
        if (IPO_g_cChangeMode == 1)
        {
            if (IPO_g_fCurrentGlobalRatio > 1.0f)
                IPO_g_fCurrentGlobalRatio = 1.0f;
        }
        else if (IPO_g_cChangeMode == 2)
        {
            if (IPO_g_fAddWantedRatio >= 0.0f)
            {
                if (IPO_g_fCurrentGlobalRatio > IPO_g_fAddWantedRatio)
                {
                    IPO_g_fCurrentGlobalRatio = IPO_g_fAddWantedRatio;
                }
            }
            else if (IPO_g_fAddWantedRatio <= 0.0f)
            {
                if (IPO_g_fCurrentGlobalRatio < IPO_g_fAddWantedRatio)
                {
                    IPO_g_fCurrentGlobalRatio = IPO_g_fAddWantedRatio;
                }
            }
        }
        else
        {
            IPO_g_cTransitionInProgress = 0;
        }
        IPO_g_ulCurrentTime = ulCurrentTime;
    }
}

void IPO_fn_vFrameEndForRLITables(void)
{
    char cMustEndTransition;

    if (IPO_g_cTransitionInProgress)
    {
        cMustEndTransition = 0;
        if (IPO_g_cChangeMode == 1)
        {
            if (IPO_g_fCurrentGlobalRatio >= 1.0f)
            {
                IPO_g_ucCurrentRadiosityIndex = IPO_g_ucNextRadiosityIndex;
                if (IPO_g_ucCurrentRadiosityIndex == IPO_g_ucRadiosityIndexToReach)
                {
                    cMustEndTransition = 1;
                }
                else
                {
                    IPO_g_fCurrentGlobalRatio = 0.0f;
                    IPO_g_fCurrentIncrementRatio = 0.0f;
                    IPO_g_ucNextRadiosityIndex = (unsigned char)((IPO_g_ucCurrentRadiosityIndex + 1) % (unsigned char)IPO_g_ucNumberOfRLITables);
                }
            }
        }
        else if (IPO_g_cChangeMode == 2)
        {
            cMustEndTransition = (IPO_g_fAddWantedRatio > 0.0f && IPO_g_fCurrentGlobalRatio >= IPO_g_fAddWantedRatio) || (IPO_g_fAddWantedRatio < 0.0f && IPO_g_fCurrentGlobalRatio <= IPO_g_fAddWantedRatio);
        }
        else
        {
            cMustEndTransition = 1;
        }
        if (cMustEndTransition)
        {
            IPO_g_fPreviousGlobalRatio = IPO_g_fCurrentGlobalRatio;
            IPO_fn_vUpdateAllIPOAfterTransition(gp_stActualWorld);
            IPO_g_cChangeMode = 0;
            IPO_g_fCurrentIncrementRatio = 0.0f;
            IPO_g_fCurrentGlobalRatio = 0.0f;
            IPO_g_cTransitionInProgress = 0;
        }
    }
}

void IPO_fn_vUpdateAllIPOAfterTransition(struct HIE_tdstSuperObject_* _hSO)
{
    struct IPO_tdstInstanciatedPhysicalObject_* hIPO;
    struct HIE_tdstSuperObject_* hChild;

    for (hChild = _hSO->hFirstElementDyn; hChild != NULL; hChild = hChild->hNextBrotherDyn)
    {
        IPO_fn_vUpdateAllIPOAfterTransition(hChild);
    }

    if (_hSO->ulTypeOfLinkedObject == 0x20)
    {
        hIPO = _hSO->hLinkedObject.p_stInstanciatedPhysicalObject;

        if (!IPO_fn_bIsUpToDate(hIPO))
            IPO_fn_vInternalComputeRLI(hIPO, IPO_g_fCurrentGlobalRatio);
    }
}

void IPO_fn_vComputeRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO)
{
    if (IPO_g_cTransitionInProgress)
    {
        IPO_fn_vInternalComputeRLI(_hIPO, IPO_g_fCurrentGlobalRatio);
    }
}

void IPO_fn_vInternalComputeRLI(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio)
{
    if (IPO_g_cChangeMode == 1)
    {
        IPO_fn_vInternalComputeRLI_Normal(_hIPO, _fRatio);

        _hIPO->fLastRatioUsed = IPO_g_fCurrentGlobalRatio;
        _hIPO->ulLastTransitionID = IPO_g_ulCurrentTransitionID;

        GLI_vResetVertexColorsForIPO(_hIPO);
    }
    else if (IPO_g_cChangeMode == 2)
    {
        IPO_fn_vInternalComputeRLI_Add(_hIPO, _fRatio, IPO_fn_fGetPreviousRatio(_hIPO));

        _hIPO->fLastRatioUsed = IPO_g_fCurrentGlobalRatio;
        _hIPO->ulLastTransitionID = IPO_g_ulCurrentTransitionID;

        GLI_vResetVertexColorsForIPO(_hIPO);
    }
}

void IPO_fn_vInternalComputeRLI_Normal(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio)
{
    float* p_fUV_LM2;
    float* p_fUV_LM1;
    float* p_fUV_LM;
    struct ISI_tdstColor_* p_tdstColorResult;
    struct ISI_tdstColor_* p_tdstUsedColor2;
    struct ISI_tdstColor_* p_tdstUsedColor1;
    struct ISI_tdstColor_* p_tdstColor2;
    struct ISI_tdstColor_* p_tdstColor1;
    short xNumberOfVerticesInCurrent;
    short xNumberOfVertices2;
    short xNumberOfVertices1;
    short xNumberOfVerticesToUse;
    short xCurrentVertex;
    float fOtherRatio;

    fOtherRatio = 1.0f - _fRatio;

    if (_hIPO->_hCurrentRadiosity == NULL)
        return;

    p_tdstColorResult = ISI_fn_dGetVertexRLI(_hIPO->_hCurrentRadiosity);
    if (_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex])
        p_tdstColor1 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex]);
    else
        p_tdstColor1 = NULL;
    if (_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex])
        p_tdstColor2 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex]);
    else
        p_tdstColor2 = NULL;

    xNumberOfVerticesInCurrent = ISI_fn_xGetNbVertexRLILOD(_hIPO->_hCurrentRadiosity, 0);
    if (_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex])
        xNumberOfVertices1 = ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex], 0);
    else
        xNumberOfVertices1 = xNumberOfVerticesInCurrent;
    if (_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex])
        xNumberOfVertices2 = ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex], 0);
    else
        xNumberOfVertices2 = xNumberOfVerticesInCurrent;
    xNumberOfVerticesToUse = (xNumberOfVertices1 < xNumberOfVertices2) ? xNumberOfVertices1 : xNumberOfVertices2;

    p_fUV_LM1 = (float*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[IPO_g_ucCurrentRadiosityIndex], 0);
    p_fUV_LM2 = (float*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[IPO_g_ucNextRadiosityIndex], 0);
    p_fUV_LM = (float*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->_hCurrentRadiosity, 0);

    for (xCurrentVertex = 0; xCurrentVertex < xNumberOfVerticesToUse; xCurrentVertex++)
    {
        if (p_tdstColor1 == NULL)
            p_tdstUsedColor1 = &IPO_g_tdstBlack;
        else
            p_tdstUsedColor1 = &p_tdstColor1[xCurrentVertex];
        if (p_tdstColor2 == NULL)
            p_tdstUsedColor2 = &IPO_g_tdstBlack;
        else
            p_tdstUsedColor2 = &p_tdstColor2[xCurrentVertex];

        p_tdstColorResult[xCurrentVertex].xRed = (short)(fOtherRatio * (float)p_tdstUsedColor1->xRed + _fRatio * (float)p_tdstUsedColor2->xRed);
        p_tdstColorResult[xCurrentVertex].xGreen = (short)(fOtherRatio * (float)p_tdstUsedColor1->xGreen + _fRatio * (float)p_tdstUsedColor2->xGreen);
        p_tdstColorResult[xCurrentVertex].xBlue = (short)(fOtherRatio * (float)p_tdstUsedColor1->xBlue + _fRatio * (float)p_tdstUsedColor2->xBlue);
        p_tdstColorResult[xCurrentVertex].xAlpha = (short)(fOtherRatio * (float)p_tdstUsedColor1->xAlpha + _fRatio * (float)p_tdstUsedColor2->xAlpha);

        p_fUV_LM[xCurrentVertex] = fOtherRatio * p_fUV_LM1[xCurrentVertex] + _fRatio * p_fUV_LM2[xCurrentVertex];
    }

    if (xNumberOfVerticesInCurrent > xNumberOfVerticesToUse)
    {
        for (xCurrentVertex = xNumberOfVerticesToUse; xCurrentVertex < xNumberOfVerticesInCurrent; xCurrentVertex++)
        {
            p_tdstColorResult[xCurrentVertex].xRed = 0;
            p_tdstColorResult[xCurrentVertex].xGreen = 0;
            p_tdstColorResult[xCurrentVertex].xBlue = 0;
            p_tdstColorResult[xCurrentVertex].xAlpha = 0;
            p_fUV_LM[xCurrentVertex] = 0.5f;
        }
    }
}

void IPO_fn_vInternalComputeRLI_Add(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio, float _fPreviousRatio)
{
    short xNumberOfVerticesToUse;
    short xNumberOfVerticesInSource;
    short xNumberOfVerticesInCurrent;
    short xCurrentVertex;
    struct ISI_tdstColor_* p_tdstColor2;
    struct ISI_tdstColor_* p_tdstColor1;

    if (_hIPO->_hCurrentRadiosity == NULL)
        return;

    if (_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd] == NULL)
        return;

    p_tdstColor1 = ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd]);

    xNumberOfVerticesInCurrent = ISI_fn_xGetNbVertexRLILOD(_hIPO->_hCurrentRadiosity, 0);
    xNumberOfVerticesInSource = ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[IPO_g_ucRadiosityIndexToAdd], 0);

    xNumberOfVerticesToUse = (xNumberOfVerticesInCurrent <= xNumberOfVerticesInSource) ? xNumberOfVerticesInCurrent : xNumberOfVerticesInSource;

    p_tdstColor2 = ISI_fn_dGetVertexRLI(_hIPO->_hCurrentRadiosity);

    for (xCurrentVertex = 0; xCurrentVertex < xNumberOfVerticesToUse; xCurrentVertex++)
    {
        p_tdstColor2[xCurrentVertex].xRed = p_tdstColor2[xCurrentVertex].xRed - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xRed);
        p_tdstColor2[xCurrentVertex].xRed = p_tdstColor2[xCurrentVertex].xRed + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xRed);

        p_tdstColor2[xCurrentVertex].xGreen = p_tdstColor2[xCurrentVertex].xGreen - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xGreen);
        p_tdstColor2[xCurrentVertex].xGreen = p_tdstColor2[xCurrentVertex].xGreen + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xGreen);

        p_tdstColor2[xCurrentVertex].xBlue = p_tdstColor2[xCurrentVertex].xBlue - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xBlue);
        p_tdstColor2[xCurrentVertex].xBlue = p_tdstColor2[xCurrentVertex].xBlue + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xBlue);

        p_tdstColor2[xCurrentVertex].xAlpha = p_tdstColor2[xCurrentVertex].xAlpha - (short)(_fPreviousRatio * (float)p_tdstColor1[xCurrentVertex].xAlpha);
        p_tdstColor2[xCurrentVertex].xAlpha = p_tdstColor2[xCurrentVertex].xAlpha + (short)(_fRatio * (float)p_tdstColor1[xCurrentVertex].xAlpha);
    }
}

static unsigned char IPO_fn_bIsUpToDate(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO)
{
    if (_hIPO->ulLastTransitionID != IPO_g_ulCurrentTransitionID)
        return 0;
    if (_hIPO->fLastRatioUsed != IPO_g_fPreviousGlobalRatio)
        return 0;
    return 1;
}

static float IPO_fn_fGetPreviousRatio(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO)
{
    if (IPO_g_cChangeMode == 2)
    {
        if (_hIPO->ulLastTransitionID != IPO_g_ulCurrentTransitionID)
            return 0.0f;
        else
            return _hIPO->fLastRatioUsed;
    }
    else if (IPO_g_cChangeMode == 1)
        return 0.0f;
    return 0.0f;
}

void IPO_fn_vSetRadiosityFromIndex(struct IPO_tdstInstanciatedPhysicalObject_ *_hInstanciatedPhysicalObject, char _cRadiosityIndex)
{
    struct ISI_tdstColor_ *p_tdstColor;
    float *p_fLMU;
    short xCurrentIndex;
    short iNumberOfVerticesInSourceRLI;
    short iNumberOfVerticesInCurrentRLI;

    if ((_cRadiosityIndex < IPO_g_ucNumberOfRLITables) && (_cRadiosityIndex >= 0))
    {
        if (_hInstanciatedPhysicalObject->a_hRadiosity == NULL)
            return;
        if (_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex])
        {
            iNumberOfVerticesInCurrentRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0);
            iNumberOfVerticesInSourceRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0);
            if (iNumberOfVerticesInCurrentRLI <= iNumberOfVerticesInSourceRLI)
            {
                memcpy(ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->_hCurrentRadiosity), ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex]), iNumberOfVerticesInCurrentRLI * sizeof(struct ISI_tdstColor_));
                memcpy((void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0), (void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0), iNumberOfVerticesInCurrentRLI * sizeof(float));
            }
            else
            {
                p_tdstColor = ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->_hCurrentRadiosity);
                p_fLMU = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0);
                memcpy(ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->_hCurrentRadiosity), ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex]), iNumberOfVerticesInSourceRLI * sizeof(struct ISI_tdstColor_));
                memcpy((void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0), (void *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->a_hRadiosity[_cRadiosityIndex], 0), iNumberOfVerticesInSourceRLI * sizeof(float));
                for (xCurrentIndex = iNumberOfVerticesInSourceRLI; xCurrentIndex < iNumberOfVerticesInCurrentRLI; xCurrentIndex++)
                {
                    p_tdstColor[xCurrentIndex].xRed = 0;
                    p_tdstColor[xCurrentIndex].xGreen = 0;
                    p_tdstColor[xCurrentIndex].xBlue = 0;
                    p_tdstColor[xCurrentIndex].xAlpha = 0;
                    p_fLMU[xCurrentIndex] = 0.5f;
                }
            }
        }
        else
        {
            iNumberOfVerticesInCurrentRLI = ISI_fn_xGetNbVertexRLILOD(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0);
            p_fLMU = (float *)ISI_fn_dGetVertexRLILODLightMapU(_hInstanciatedPhysicalObject->_hCurrentRadiosity, 0);
            p_tdstColor = ISI_fn_dGetVertexRLI(_hInstanciatedPhysicalObject->_hCurrentRadiosity);
            for (xCurrentIndex = 0; xCurrentIndex < iNumberOfVerticesInCurrentRLI; xCurrentIndex++)
            {
                p_tdstColor[xCurrentIndex].xRed = 0;
                p_tdstColor[xCurrentIndex].xGreen = 0;
                p_tdstColor[xCurrentIndex].xBlue = 0;
                p_tdstColor[xCurrentIndex].xAlpha = 0;
                p_fLMU[xCurrentIndex] = 0.5f;
            }
        }
    }
}

unsigned char FUN_00504dd0(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, unsigned char _ucIndex)
{

    if (_ucIndex == 0)
    {
        if (_hIPO->a_hRadiosity == NULL)
            _hIPO->a_hRadiosity = (ACP_tdxHandleToRadiosity*)HMU_fn_p_vMalloc(sizeof(ACP_tdxHandleToRadiosity), 0);
        if (_hIPO->a_hRadiosity[0] == NULL)
        {
            _hIPO->a_hRadiosity[0] = (ACP_tdxHandleToRadiosity)ISI_fn_hCreateISI(1);
            ISI_fn_hCreateISILOD(_hIPO->a_hRadiosity[0], 0, ISI_fn_xGetNbVertexRLILOD(_hIPO->_hCurrentRadiosity, 0));
            FUN_005874e0(_hIPO->a_hRadiosity[0], 0, ISI_fn_xGetNbVertexRLILOD(_hIPO->_hCurrentRadiosity, 0));
            if (IPO_g_ucNumberOfRLITables < 1)
                IPO_g_ucNumberOfRLITables = 1;
        }
        memcpy(ISI_fn_dGetVertexRLI(_hIPO->a_hRadiosity[0]), ISI_fn_dGetVertexRLI(_hIPO->_hCurrentRadiosity), ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[0], 0) * sizeof(struct ISI_tdstColor_));
        memcpy((void*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->a_hRadiosity[0], 0), (void*)ISI_fn_dGetVertexRLILODLightMapU(_hIPO->_hCurrentRadiosity, 0), ISI_fn_xGetNbVertexRLILOD(_hIPO->a_hRadiosity[0], 0) * sizeof(float));
        return 1;
    }
    return 0;
}
