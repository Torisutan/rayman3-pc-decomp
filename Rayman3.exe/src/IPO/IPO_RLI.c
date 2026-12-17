#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "ISI.h"
#include "IPO.h"
#include "IPT.h"
#include "PO.h"

static __inline float IPO_fn_fGetPreviousRatio(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO)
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

static __inline int IPO_fn_bIsUpToDate(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO)
{
    if (_hIPO->ulLastTransitionID != IPO_g_ulCurrentTransitionID)
        return 0;
    if (_hIPO->fLastRatioUsed != IPO_g_fPreviousGlobalRatio)
        return 0;
    return 1;
}

__inline void IPO_fn_vInternalComputeRLI(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio)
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

    IPO_fn_vReInitIPO((struct HIE_tdstSuperObject_*)gp_stActualWorld);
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

char IPO_fn_bRLITransitionInProgress(void)
{
    return IPO_g_cTransitionInProgress;
}

void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking)
{
    IPO_g_cBlockingTransitions = _cBlocking;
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

struct PO_tdstPhysicalObject_* IPO_fn_hGetPhysicalObject(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject)
{
    return _hInstanciatedPhysicalObject->_hPhysicalObject;
}
