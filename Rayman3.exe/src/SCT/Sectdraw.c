#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MAT.h"
#include "COL.h"
#include "MTH.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "LST.h"
#include "GLI/Specif/light_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "PLD.h"
#include "SHW.h"
#include "SPO.h"
#include "ago.h"

static int bNotCreateDefaultMaterial;

#define SECT_M_vSendDynamicLightsOfASector(_p_stVpt, _hSectorObject) \
    { struct SECT_tdstListOfDNMLights_* hPrevDNMLightsElement = NULL; struct SECT_tdstListOfDNMLights_* hDNMLightsElement; for (hDNMLightsElement = (_hSectorObject)->stListOfDNMLights.hFirstElementDyn; hDNMLightsElement; hDNMLightsElement = hDNMLightsElement->hNextBrotherDyn) { if (hDNMLightsElement == hPrevDNMLightsElement) break; GLI_vAddLightToViewport(_p_stVpt, hDNMLightsElement->hDNMLights); hPrevDNMLightsElement = hDNMLightsElement; } }

#define SCT_M_lInOutMin(d) (((d) < 0.0f) ? 1 : -1)

#define SCT_M_lInOutMax(d) (((d) < 0.0f) ? -1 : 1)

void SECT_fn_vSendDynamicLightsOfASector(_p_stVpt, _hSectorObject)
struct GLD_tdstViewportAttributes_* _p_stVpt;
struct SECT_tdstSector_* _hSectorObject;
{
    struct SECT_tdstListOfDNMLights_* hPrevDNMLightsElement;
    struct SECT_tdstListOfDNMLights_* hDNMLightsElement;

    hPrevDNMLightsElement = NULL;
    for (hDNMLightsElement = _hSectorObject->stListOfDNMLights.hFirstElementDyn; hDNMLightsElement; hDNMLightsElement = hDNMLightsElement->hNextBrotherDyn)
    {
        if (hDNMLightsElement == hPrevDNMLightsElement)
            break;
        GLI_vAddLightToViewport(_p_stVpt, hDNMLightsElement->hDNMLights);
        hPrevDNMLightsElement = hDNMLightsElement;
    }
}

void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector)
{
    struct SECT_tdstSector_* hSectorObject;
    struct SECT_tdstListOfSOSectorsInGraphicInteraction_* hGraphicInteractionChild;
    short xI;

    hSectorObject = _hSprObjSector->hLinkedObject.p_stSector;
    SECT_M_vSendDynamicLightsOfASector(_p_stVpt, hSectorObject);
    if (!fn_bIsTransitionInProgress())
    {
        hGraphicInteractionChild = hSectorObject->stListOfSectorsInGraphicInteraction.hFirstElementSLk;
        for (xI = 0; xI < hSectorObject->stListOfSectorsInGraphicInteraction.lNumberOfElementsSLk; xI++, hGraphicInteractionChild = hGraphicInteractionChild->hNextBrotherSLk)
        {
            SECT_M_vSendDynamicLightsOfASector(_p_stVpt, hGraphicInteractionChild->hPointerOfSectorSO->hLinkedObject.p_stSector);
        }
    }
}

void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector)
{
    struct GLI_tdstLight_* hStaticLight;
    short xI;
    struct SECT_tdstSector_* hSectorObject;
    struct GEO_tdstColor_ stColor;
    struct SECT_tdstListOfStaticLights_* hStaticLightsElement;

    if (GLI_cGlobalFogIsOn)
    {
        GLI_vFogOn();
        return;
    }
    hSectorObject = _hSprObjSector->hLinkedObject.p_stSector;
    for (hStaticLightsElement = hSectorObject->stListOfStaticLights.hFirstElementSLk, xI = 0; xI < hSectorObject->stListOfStaticLights.lNumberOfElementsSLk; xI++, hStaticLightsElement = hStaticLightsElement->hNextBrotherSLk)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        if (GLI_lGetLightType(hStaticLight) == 6)
        {
            GLI_vFogOn();
            GLI_xGetLightColor(hStaticLight, &stColor);
            GLI_vSetFog2(GLI_fn_xFogGetBlendNear(hStaticLight), GLI_fn_xFogGetNear(hStaticLight), GLI_fn_xFogGetBlendFar(hStaticLight), GLI_fn_xFogGetFar(hStaticLight), GLI_fn_xFogGetInfinite(hStaticLight), &stColor);
            return;
        }
    }
    GLI_vFogOff();
}

int SCT_fn_lSendSectorToViewportStatic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask)
{
    struct SECT_tdstSector_* hSectorObject;
    struct MTH3D_tdstVector_* p_stBdvMinPoint;
    struct MTH3D_tdstVector_* p_stBdvMaxPoint;
    struct MTH3D_tdstVector_* p_stBorderMinPoint;
    struct MTH3D_tdstVector_* p_stBorderMaxPoint;
    int lCullingResult;
    struct COL_tdstParallelBox_* hParallelBox;
    int lMinInOut;
    int lMaxInOut;

    hSectorObject = _hSprObjSector->hLinkedObject.p_stSector;
    SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);
    hParallelBox = (struct COL_tdstParallelBox_*)_hSprObjSector->hVisualBoundingVolume;
    p_stBorderMinPoint = SECT_fn_p_stGetMinPointInBorder(hSectorObject);
    p_stBorderMaxPoint = SECT_fn_p_stGetMaxPointInBorder(hSectorObject);
    if (hParallelBox)
    {
        p_stBdvMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
        p_stBdvMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);
        lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBdvMinPoint, p_stBdvMaxPoint, 0);
        {
        struct MTH3D_tdstVector_ stMinDiff;
        struct MTH3D_tdstVector_ stMaxDiff;
        MTH3D_M_vSubVector(&stMinDiff, p_stBorderMinPoint, p_stBdvMinPoint);
        MTH3D_M_vSubVector(&stMaxDiff, p_stBorderMaxPoint, p_stBdvMaxPoint);
        if (!(SCT_M_xAbs(SCT_M_xAbs(stMinDiff.xX) + SCT_M_xAbs(stMinDiff.xY) + SCT_M_xAbs(stMinDiff.xZ)) < 0.01f
           && SCT_M_xAbs(SCT_M_xAbs(stMaxDiff.xX) + SCT_M_xAbs(stMaxDiff.xY) + SCT_M_xAbs(stMaxDiff.xZ)) < 0.01f))
        {
            lMinInOut = SCT_M_lInOutMin(stMinDiff.xZ) + (SCT_M_lInOutMin(stMinDiff.xX) + SCT_M_lInOutMin(stMinDiff.xY));
            if (lMinInOut == -3 || lMinInOut == 3)
                lMaxInOut = SCT_M_lInOutMax(stMaxDiff.xZ) + (SCT_M_lInOutMax(stMaxDiff.xX) + SCT_M_lInOutMax(stMaxDiff.xY));
            else
                lMaxInOut = 0;
            if (lMinInOut != lMaxInOut)
            {
                if (!lCullingResult)
                    lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, 0);
            }
            else if (lMinInOut > 0)
            {
                lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, 0);
            }
        }
        }
        if (lCullingResult || (unsigned char)((_hSprObjSector->ulFlags & 0x800) >> 10))
        {
            HIE_fn_vSendStaticWorldToViewport(_p_stVpt, _hSprObjSector, _lDrawMask, lCullingResult);
        }
    }
    else
    {
        lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, 0);
    }
    return lCullingResult;
}

void SCT_fn_vSendSectorToViewportDynamic(struct MTH3D_tdstVector_* _p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_* _p_stVpt, struct HIE_tdstSuperObject_* _hSprObjSector, int _lDrawMask, int _lCullingResult)
{
    short xI;
    short xNbLights;
    struct GLI_tdstLight_* hStaticLight;
    struct SECT_tdstListOfStaticLights_* hStaticLightsElement;
    struct SECT_tdstSector_* hSectorObject = _hSprObjSector->hLinkedObject.p_stSector;
    struct SECT_tdstListOfSOCharacters_* hCharacter;
    struct HIE_tdstSuperObject_* hCharacterSO;
    int lDrawmaskOfCharacter;
    unsigned int ulCustomBits;

    if (!fn_bIsTransitionInProgress() || _hSprObjSector->xTransition)
    {
    GLIPS2_vPrepareDisplay(_p_stVpt);
    HIE_fn_vStartPS2MatStack();
    if (_lCullingResult || g_bInGameMenu)
    {
    GLI_vResetTableOfActiveLightsForChar(1);
    xNbLights = 0;
    SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);
    if (((unsigned int)_lDrawMask & 0x8000) && (_hSprObjSector->lDrawModeMask & 0x8000))
    {
        struct SECT_tdstSector_* hLightSector = _hSprObjSector->hLinkedObject.p_stSector;
        hStaticLightsElement = hLightSector->stListOfStaticLights.hFirstElementSLk;
        for (xI = 0; xI < hLightSector->stListOfStaticLights.lNumberOfElementsSLk; xI++)
        {
            hStaticLight = hStaticLightsElement->hStaticLights;
            if (GLI_ucGetObjectLighted(hStaticLight) & 2)
            {
                GLI_vAddLightToViewport(_p_stVpt, hStaticLight);
                xNbLights++;
            }
            hStaticLightsElement = hStaticLightsElement->hNextBrotherSLk;
        }
    }
    GEO_vSetZFar(fn_xGetSectorZFar(_hSprObjSector));
    GEO_vSetZFarTransparencyZone(0.0f);
    LST2_M_DynamicForEachElementOf(&hSectorObject->stListOfCharacters, hCharacter, xI)
    {
        hCharacterSO = hCharacter->hPointerOfCharacter;
        lDrawmaskOfCharacter = hCharacterSO->lDrawModeMask;
        ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hCharacterSO);
        GEO_xReinitZFarTransparencyLevel();
        if ((!g_bInGameMenu || (ulCustomBits & 0x100000)) && (lDrawmaskOfCharacter & 0x200000))
        {
            g_bDisplayingActors = 1;
            g_pActorBeingDisplayed = hCharacterSO;
            HIE_fn_vSendCharacterToViewportPS2(_p_stVpt, hCharacterSO, lDrawmaskOfCharacter & _lDrawMask, _lCullingResult);
            g_bDisplayingActors = 0;
            g_pActorBeingDisplayed = NULL;
            if ((ulCustomBits & 0x100) && !fn_bIsTransitionInProgress())
            {
                SCT_vClearCop0Register24();
                SHW_fn_vDrawShadow(_p_stVpt, hCharacterSO, _hSprObjSector, _lDrawMask);
                SCT_vClearCop0Register24Sync();
            }
        }
    }
    if (xNbLights)
        GLI_vPopLightsInViewport(0, xNbLights);
    }
    }
}

void SECT_fn_vAddSectorInList(struct HIE_tdstSuperObject_* _hSectorSO)
{
    struct SECT_tdstSector_* hSector = _hSectorSO->hLinkedObject.p_stSector;

    if (!hSector->ucInList)
    {

        if (SECT_g_hActiveSectorList_Tail)
        {

            SECT_g_hActiveSectorList_Tail->hLinkedObject.p_stSector->h_NextSectorInList = _hSectorSO;
            hSector->h_PreviousSectorInList = SECT_g_hActiveSectorList_Tail;

            SECT_g_hActiveSectorList_Tail = _hSectorSO;
        }
        else
        {
            SECT_g_hActiveSectorList_Head = SECT_g_hActiveSectorList_Tail = _hSectorSO;
            hSector->h_PreviousSectorInList = NULL;
        }

        hSector->h_NextSectorInList = NULL;
        hSector->ucInList = 1;
        SECT_g_uwActiveSectorList_NumberOfElements++;
    }
}

short SECT_fn_xSendStaticLightsToViewportForChar(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector)
{
    short xNotAdd = 0;
    struct SECT_tdstSector_* hSectorObject = (struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    struct SECT_tdstListOfStaticLights_* hStaticLightsElement;
    struct GLI_tdstLight_ *hStaticLight;
    unsigned char ucLighted;
    ACP_tdxIndex xI;

    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        ucLighted = GLI_ucGetObjectLighted(hStaticLight);
        if (ucLighted & 2)
        {
            GLI_vAddLightToViewport(_p_stVpt, hStaticLight);
            xNotAdd++;
        }
        if (ucLighted & 4)
            fn_vReinitEngineClock(hStaticLight);
    }
    return xNotAdd;
}

__inline float SCT_M_xAbs(float x)
{
    float r = x;
    r = (float)fabs((double)(r));
    return r;
}
