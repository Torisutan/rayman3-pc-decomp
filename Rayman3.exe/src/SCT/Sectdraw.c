#include <stddef.h>
#include <malloc.h>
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
#include "GLI/Specif/PC_ShadowVol.h"

#define HIE_C_Flag_ulCheckVisibleChildren		0x00000800
#define SCT_PC_C_xBorderEpsilon 0.01f

static int bNotCreateDefaultMaterial = 1;

#define SECT_M_vSendDynamicLightsOfASector(_p_stVpt, _hSectorObject) \
    { struct SECT_tdstListOfDNMLights_* hPrevDNMLightsElement = NULL; struct SECT_tdstListOfDNMLights_* hDNMLightsElement; for (hDNMLightsElement = (_hSectorObject)->stListOfDNMLights.hFirstElementDyn; hDNMLightsElement; hDNMLightsElement = hDNMLightsElement->hNextBrotherDyn) { if (hDNMLightsElement == hPrevDNMLightsElement) break; GLI_vAddLightToViewport(_p_stVpt, hDNMLightsElement->hDNMLights); hPrevDNMLightsElement = hDNMLightsElement; } }

#define SCT_M_lInOutMin(d) (((d) < 0.0f) ? 1 : -1)

#define SCT_M_lInOutMax(d) (((d) < 0.0f) ? -1 : 1)

__inline float SCT_M_xAbs(float x)
{
    float r = x;
    r = (float)fabs((double)(r));
    return r;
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

void SCT_fn_vInitMaterialForGoThrough(void)
{
    bNotCreateDefaultMaterial = 1;
}

void SECT_fn_vSendDynamicLightsOfASector(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct SECT_tdstSector_* _hSectorObject, long _lCullingResult)
{
    struct SECT_tdstListOfDNMLights_* hElement;
    struct SECT_tdstListOfDNMLights_* hPrev = NULL;
    unsigned char ucLighted;

    for (hElement = _hSectorObject->stListOfDNMLights.hFirstElementDyn; hElement && hElement != hPrev; hPrev = hElement, hElement = hElement->hNextBrotherDyn)
    {
        ucLighted = GLI_ucGetObjectLighted(hElement->hDNMLights);
        if (ucLighted & 2)
            GLI_vAddLightToViewport(_p_stVpt, hElement->hDNMLights);
        if (ucLighted & 4)
            fn_vReinitEngineClock(hElement->hDNMLights);
    }
}

void SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector)
{
	struct SECT_tdstSector_*									hSectorObject;
	struct SECT_tdstListOfSOSectorsInGraphicInteraction_*	hGraphicInteractionChild;
	ACP_tdxIndex												xI;

	hSectorObject = (struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	SECT_fn_vSendDynamicLightsOfASector(_p_stVpt, hSectorObject, GEO_C_lCullingOut);

	if (!fn_bIsTransitionInProgress())
	{

		LST2_M_StaticForEachElementOf(&hSectorObject->stListOfSectorsInGraphicInteraction, hGraphicInteractionChild, xI)
		{
			SECT_fn_vSendDynamicLightsOfASector(_p_stVpt,
				(struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(hGraphicInteractionChild->hPointerOfSectorSO),
				GEO_C_lCullingOut);
		}
		FUN_00592110(_p_stVpt);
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

void SECT_fn_vSendFogToViewport(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector)
{
    struct SECT_tdstSector_* hSectorObject;
    struct SECT_tdstListOfStaticLights_* hStaticLightsElement;
    struct GEO_tdstColor_ stColor;
    ACP_tdxIndex xI;
    struct GLI_tdstLight_ *hStaticLight;

    if (GLI_cGlobalFogIsOn)
    {
        GLI_vFogOn();
        return;
    }
    hSectorObject = (struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
    LST2_M_StaticForEachElementOf(&hSectorObject->stListOfStaticLights, hStaticLightsElement, xI)
    {
        hStaticLight = hStaticLightsElement->hStaticLights;
        if (GLI_lGetLightType(hStaticLight) == 6)
        {
            GLI_xGetLightColor(hStaticLight, &stColor);
            GLI_vSetFog2(GLI_fn_xFogGetBlendNear(hStaticLight), GLI_fn_xFogGetNear(hStaticLight), GLI_fn_xFogGetBlendFar(hStaticLight), GLI_fn_xFogGetFar(hStaticLight), GLI_fn_xFogGetInfinite(hStaticLight), &stColor);
            GLI_vFogOn();
            return;
        }
    }
    GLI_vFogOff();
}

long SCT_fn_lSendSectorToViewportStatic(struct MTH3D_tdstVector_ *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt,
                                        struct HIE_tdstSuperObject_ *_hSprObjSector, long _lDrawMask)
{
	struct SECT_tdstSector_*			hSectorObject;
	struct MTH3D_tdstVector_						*p_stBdvMinPoint;
	struct MTH3D_tdstVector_						*p_stBdvMaxPoint;
	struct MTH3D_tdstVector_						*p_stBorderMinPoint;
	struct MTH3D_tdstVector_						*p_stBorderMaxPoint;
	long									lCullingResult = GEO_C_lCullingOut;
	struct MTH3D_tdstVector_						stDeltaMin, stDeltaMax;

	hSectorObject =(struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);

	{
		void * hParallelBox = (void *) _hSprObjSector->hVisualBoundingVolume;

		p_stBorderMinPoint = SECT_fn_p_stGetMinPointInBorder(hSectorObject);
		p_stBorderMaxPoint = SECT_fn_p_stGetMaxPointInBorder(hSectorObject);

		if ( hParallelBox )
		{

			p_stBdvMinPoint = COL_fn_pGetMinPointOfParallelBox(hParallelBox);
			p_stBdvMaxPoint = COL_fn_pGetMaxPointOfParallelBox(hParallelBox);

			lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBdvMinPoint, p_stBdvMaxPoint, GEO_C_lCullingOut);

			MTH3D_M_vSubVector(&stDeltaMin, p_stBorderMinPoint, p_stBdvMinPoint);
			MTH3D_M_vSubVector(&stDeltaMax, p_stBorderMaxPoint, p_stBdvMaxPoint);

			if (!(MTH_M_bIsNullWithEpsilon(MTH3D_M_xNorm1Vector(&stDeltaMin), SCT_PC_C_xBorderEpsilon) &&
				  MTH_M_bIsNullWithEpsilon(MTH3D_M_xNorm1Vector(&stDeltaMax), SCT_PC_C_xBorderEpsilon)))
			{
				long lMinInOut, lMaxInOut;

				lMinInOut = (MTH_M_bLessZero(stDeltaMin.xX) ? 1 : -1) + (MTH_M_bLessZero(stDeltaMin.xY) ? 1 : -1) + (MTH_M_bLessZero(stDeltaMin.xZ) ? 1 : -1);
				if ( (lMinInOut == -3) || (lMinInOut == 3) )
				{

					lMaxInOut = (MTH_M_bLessZero(stDeltaMax.xX) ? -1 : 1) + (MTH_M_bLessZero(stDeltaMax.xY) ? -1 : 1) + (MTH_M_bLessZero(stDeltaMax.xZ) ? -1 : 1);
				}
				else
				{
					lMaxInOut = 0;
				}

				if ( lMinInOut != lMaxInOut )
				{
					if (lCullingResult == GEO_C_lCullingOut)
						lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
				}
				else if ( lMinInOut > 0 )
				{
					lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
				}
			}
			if ( (lCullingResult != GEO_C_lCullingOut) || (unsigned char)((_hSprObjSector->ulFlags & HIE_C_Flag_ulCheckVisibleChildren) >> 10) )
			{

				HIE_fn_vSendStaticWorldToViewport(_p_stVpt, _hSprObjSector, _lDrawMask, lCullingResult);
			}

		}
		else
		{

			lCullingResult = GEO_lCullingBox(_p_stVpt, p_stBorderMinPoint, p_stBorderMaxPoint, GEO_C_lCullingOut);
		}
	}
	return lCullingResult;
}

void SCT_fn_vSendSectorToViewportDynamic(struct MTH3D_tdstVector_ *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector, long _lDrawMask, long _lCullingResult)
{
	ACP_tdxIndex xI, xNbLights;
	struct SECT_tdstSector_* hSectorObject = (struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);
	struct SECT_tdstListOfSOCharacters_* hCharacter;
	struct HIE_tdstSuperObject_* hCharacterSO;
	long lDrawmaskOfCharacter;
	unsigned long ulCustomBits;

	if (!fn_bIsTransitionInProgress() || _hSprObjSector->xTransition)
	{
		if ((_lCullingResult != GEO_C_lCullingOut) || g_bInGameMenu)
		{
			GLI_vResetTableOfActiveLightsForChar(1);
			xNbLights = 0;

			SECT_fn_vSendFogToViewport(_p_stVpt, _hSprObjSector);

			if ((_lDrawMask & GLI_C_lIsUseStaticLights) && (HIE_fn_lGetSuperObjectDrawMask(_hSprObjSector) & GLI_C_lIsUseStaticLights))
				xNbLights = SECT_fn_xSendStaticLightsToViewportForChar(_p_stVpt, _hSprObjSector, _lCullingResult);

			GEO_vSetZFar(fn_xGetSectorZFar(_hSprObjSector));
			GEO_vSetZFarTransparencyZone(MTH_C_ZERO);

			LST2_M_DynamicForEachElementOf(&(hSectorObject->stListOfCharacters), hCharacter, xI)
			{
				hCharacterSO = hCharacter->hPointerOfCharacter;
				lDrawmaskOfCharacter = HIE_fn_lGetSuperObjectDrawMask(hCharacterSO);
				ulCustomBits = fn_ulStandardGameGetCustomBitsSO(hCharacterSO);
				GEO_xReinitZFarTransparencyLevel();

				if ((!g_bInGameMenu) || (ulCustomBits & GAM_C_CustBitUnfreezable))
				{
					if (lDrawmaskOfCharacter & GLI_C_lDrawNothing)
					{
						unsigned char bSaved = GLI_g_bDynShadowIsOn;

						HIE_fn_vSendCharacterToViewport(_p_stVpt, hCharacterSO, lDrawmaskOfCharacter & _lDrawMask, _lCullingResult);
						GLI_g_bDynShadowIsOn = bSaved;
						SHW_fn_vDrawShadow(_p_stVpt, hCharacterSO, _hSprObjSector, _lDrawMask);
					}
				}
			}

			if (xNbLights)
				GLI_vPopLightsInViewport(_p_stVpt, (unsigned long)xNbLights);
		}
	}
}

void SCT_fn_vSendSectorWhereIAmToViewport(struct MTH3D_tdstVector_ *_p_stAbsolutePositionOfCamera, struct GLD_tdstViewportAttributes_ *_p_stVpt, struct HIE_tdstSuperObject_ *_hSprObjSector, long _lDrawMask)
{
	ACP_tdxIndex												xI;
	struct SECT_tdstSector_*									hSectorObject;
	struct SECT_tdstListOfSOSectorsInGraphicInteraction_*	hGraphicInteractionChild;
	long														*a_lCullingResultArray;

	hSectorObject = (struct SECT_tdstSector_*)HIE_fn_hGetSuperObjectObject(_hSprObjSector);

	GLI_vSetModifierIntensity(hSectorObject->lModifierMulIntensity, hSectorObject->lModifierAddIntensity);

	a_lCullingResultArray = alloca(sizeof(long) * (LST2_M_StaticGetNumberOfElements(&(hSectorObject->stListOfSectorsInGraphicInteraction)) +1 ));

	SECT_fn_vSendDynamicLightsFromWhereIAmToViewport(_p_stVpt, _hSprObjSector);
	HIE_fn_bInitCameraMatrixStack(_p_stVpt);

	if (!g_bInGameMenu)
	{

		a_lCullingResultArray[0] = SCT_fn_lSendSectorToViewportStatic(_p_stAbsolutePositionOfCamera,_p_stVpt,_hSprObjSector,_lDrawMask);

	}

	if (!g_bInGameMenu && !fn_bIsTransitionInProgress())
	{

		LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfSectorsInGraphicInteraction),hGraphicInteractionChild,xI)
		{

			if ( !( (g_stEngineStructure.cCameraMode != C_CamModeLook) && (hGraphicInteractionChild->cDisplayMode == C_SECT_ModeLookOnly) ) )
			{

				a_lCullingResultArray[xI+1] = SCT_fn_lSendSectorToViewportStatic(_p_stAbsolutePositionOfCamera,_p_stVpt,hGraphicInteractionChild->hPointerOfSectorSO,_lDrawMask);
			}
		}
	}

	SCT_fn_vSendSectorToViewportDynamic(_p_stAbsolutePositionOfCamera,_p_stVpt,_hSprObjSector,_lDrawMask,a_lCullingResultArray[0]);

	if (!fn_bIsTransitionInProgress())
	{

		LST2_M_StaticForEachElementOf(&(hSectorObject->stListOfSectorsInGraphicInteraction),hGraphicInteractionChild,xI)
		{

			if ((g_bInGameMenu) || ( !( (g_stEngineStructure.cCameraMode != C_CamModeLook) && (hGraphicInteractionChild->cDisplayMode == C_SECT_ModeLookOnly) ) ))
			{
				SCT_fn_vSendSectorToViewportDynamic(_p_stAbsolutePositionOfCamera,
													_p_stVpt,
													hGraphicInteractionChild->hPointerOfSectorSO,
													_lDrawMask,
													a_lCullingResultArray[xI+1]);
			}
		}
	}

	GLI_vClearListOfLightInViewport(_p_stVpt);
}
