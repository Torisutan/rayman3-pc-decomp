#include "GLI.h"
#include "SPO.h"
#include "SCT.h"
#include "HMU.h"

#include "MTH.h"

#define MTH3D_M_xSqrVector( VectA)                                              \
                MTH_M_xAdd(                                                     \
                 MTH_M_xAdd(                                                    \
                        MTH_M_xSqr((VectA)->xX),                                \
            MTH_M_xSqr((VectA)->xY)                                             \
                           ),                                                   \
                MTH_M_xSqr((VectA)->xZ) )

extern unsigned char g_ucTableOfActiveLightsForChar[];

void GLI_vSetObjectLighted(struct GLI_tdstLight_ *p_stLight, unsigned char ucObjectLighted);

void GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)g_ucTableOfActiveLightsForChar, (int)_cValue, C_lMaxLightInViewport);
}

void __cdecl GLI_vSetLightActivityForChar(int iNum, unsigned char ucState)
{
    g_ucTableOfActiveLightsForChar[iNum] = ucState;
}

unsigned char GLI_bDoesLightAffectBV(struct GLI_tdstLight_ *p_stLight, struct MTH3D_tdstVector_ *p_stCenter, MTH_tdxReal xRadius)
{
    switch (p_stLight->lTypeOfLight)
    {
    case GLI_C_lParallelLight:
    case GLI_C_lAmbientLight:
        return TRUE;

    case GLI_C_lSphericalLight:
    case GLI_C_lHotSpotLight:
    case 7:
        {
            struct MTH3D_tdstVector_ stDist;
            struct MTH3D_tdstVector_ *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((struct MTH3D_tdstVector_ *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xFar, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    case GLI_C_lParallelLight_With_Limit:
        {
            struct MTH3D_tdstVector_ stDist;
            struct MTH3D_tdstVector_ *p_stPos;
            MTH_tdxReal xReach;

            p_stPos = ((struct MTH3D_tdstVector_ *)&p_stLight->stMatrix.stTransformMatrix.stCol_3);
            xReach = MTH_M_xAdd(p_stLight->xRadius, xRadius);
            MTH3D_M_vSubVector(&stDist, p_stCenter, p_stPos);
            return MTH_M_bLess(MTH3D_M_xSqrVector(&stDist), MTH_M_xSqr(xReach));
        }

    default:
        return TRUE;
    }
}

void GLI_vAddLightToViewport(struct GLD_tdstViewportAttributes_ *p_stVpt, struct GLI_tdstLight_ *p_stLight)
{
	if( gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport )
		return;
	gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = p_stLight;
}

void GLI_vPopLightsInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt , unsigned long lNbLightsToPop)
{
    gs_CurrentNumberOfLightInViewport -= lNbLightsToPop;
    if (gs_CurrentNumberOfLightInViewport < 0)
    {
        gs_CurrentNumberOfLightInViewport = 0;
    }
}

void __cdecl GLI_vClearListOfLightInViewport(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    gs_CurrentNumberOfLightInViewport = 0;
}

void GLI_xSetViewportLightsOnOff(unsigned char bOnOff)
{
    int i;

    for (i = 0; i < gs_CurrentNumberOfLightInViewport; i++)
        gs_aDEF_p_CurrentListOfLight[i]->bValid = bOnOff;
}

void GLI_xCreateLight(struct GLI_tdstLight_ **h_stLight, long lTypeOfThis)
{
    *h_stLight = (struct GLI_tdstLight_ *)HMU_fn_p_vMalloc(sizeof(struct GLI_tdstLight_), 0);
    if (*h_stLight != NULL)
    {
        (*h_stLight)->lTypeOfLight = (short)lTypeOfThis;
        MAT_fn_vSetIdentity(&(*h_stLight)->stMatrix);
        (*h_stLight)->b_lOnOff = 1;
        (*h_stLight)->stColor.xR = 0.8f;
        (*h_stLight)->stColor.xG = 0.8f;
        (*h_stLight)->stColor.xB = 0.8f;
        (*h_stLight)->stColor.xA = 0.8f;
        (*h_stLight)->bValid = 1;
        (*h_stLight)->bIsPainting = 0;
        GLI_vSetObjectLighted(*h_stLight, 3);
        (*h_stLight)->stBackgroundColor.xR = 0.0f;
        (*h_stLight)->stBackgroundColor.xG = 0.0f;
        (*h_stLight)->stBackgroundColor.xB = 0.0f;
        (*h_stLight)->stBackgroundColor.xA = 0.0f;
        (*h_stLight)->a3_xAttenuation[0] = 1.0f;
        (*h_stLight)->a3_xAttenuation[2] = 0.0f;
        (*h_stLight)->a3_xAttenuation[1] = 0.0f;
    }
}

void __cdecl GLI_vCopyLight(struct GLI_tdstLight_ *p_stLightDst, struct GLI_tdstLight_ *p_stLightSrc)
{
    memcpy(p_stLightDst, p_stLightSrc, sizeof(struct GLI_tdstLight_));
}

void GLI_vStoreLightForInit(struct GLI_tdstLight_ *p_stLight, unsigned int eUserFlags)
{
    SAI_fn_bInsertCharInTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bInsertCharInTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Min_Pos, sizeof(p_stLight->xInter_Min_Pos), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xInter_Max_Pos, sizeof(p_stLight->xInter_Max_Pos), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Min_Pos, sizeof(p_stLight->xExter_Min_Pos), eUserFlags);
    SAI_fn_bInsertArrayInTable(&p_stLight->xExter_Max_Pos, sizeof(p_stLight->xExter_Max_Pos), eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bInsertMTHRealInTable(&p_stLight->xIntensity_Max, eUserFlags);
}

void GLI_vRemoveLightForInit(struct GLI_tdstLight_ *p_stLight, unsigned int eUserFlags)
{
    SAI_fn_bRemoveValueFromTable(&p_stLight->b_lOnOff, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xFar, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xNear, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xLittleAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xBigAlpha, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xR, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xG, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xB, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->stColor.xA, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->ucObjectLighted, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xInter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Min_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xExter_Max_Pos, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Min, eUserFlags);
    SAI_fn_bRemoveValueFromTable(&p_stLight->xIntensity_Max, eUserFlags);
}

void GLI_xSetLightState(struct GLI_tdstLight_* p_stLight, long lOnOff)
{
    p_stLight->b_lOnOff = (lOnOff != 0);
}

void GLI_xGetLightState(struct GLI_tdstLight_ *p_stLight, long *pb_lOnOff)
{
    *pb_lOnOff = (p_stLight->b_lOnOff != 0);
}

void __cdecl GLI_xSetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    p_stLight->stColor = *p_stColor;
}

void __cdecl GLI_vFogGetColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stOutColor)
{

    *p_stOutColor = p_stLight->stColor;
}

void GLI_xSetLightMatrix(struct GLI_tdstLight_ *p_stLight, struct MAT_tdstTransformation_ *p_stMatrix)
{
    p_stLight->stMatrix = *p_stMatrix;
}

void GLI_vSetLightNearFar(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xNear, MTH_tdxReal xFar)
{
    p_stLight->xNear = xNear;
    p_stLight->xFar = xFar;
    if (p_stLight->lTypeOfLight == 2)
    {
        p_stLight->a3_xAttenuation[0] = 1.0f;
        if (xFar > 0.0f)
            p_stLight->a3_xAttenuation[2] = 40.0f / (xFar * xFar);
        else
            p_stLight->a3_xAttenuation[2] = 10000.0f;
        p_stLight->a3_xAttenuation[1] = (xFar - xNear) * p_stLight->a3_xAttenuation[2];
    }
}

void GLI_vGetLightNearFar(struct GLI_tdstLight_* p_stLight, float* p_xNear, float* p_xFar)
{

    *p_xNear = p_stLight->xNear;
    *p_xFar = p_stLight->xFar;
}

void __cdecl GLI_vSetLightAlphas(struct GLI_tdstLight_ *p_stLight, MTH_tdxReal xLittleAlpha, MTH_tdxReal xBigAlpha)
{
    p_stLight->xLittleAlpha = xLittleAlpha;
    p_stLight->xBigAlpha = xBigAlpha;
    p_stLight->xLittleTangent = (float)tan(xLittleAlpha * 0.5f);
    p_stLight->xBigTangent = (float)tan(xBigAlpha    * 0.5f);
}

void GLI_vGetLightAlphas(struct GLI_tdstLight_* p_stLight, float* p_xLittleAlpha, float* p_xBigAlpha)
{

    *p_xLittleAlpha = p_stLight->xLittleAlpha;
    *p_xBigAlpha = p_stLight->xBigAlpha;
}

unsigned short GLI_lGetLightType(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->lTypeOfLight;
}

void GLI_vSetLightType(struct GLI_tdstLight_* p_stLight, unsigned short lNewType)
{
    p_stLight->lTypeOfLight = lNewType;
}

void __cdecl GLI_xGetLightBackgroundColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
	*p_stColor = p_stLight->stBackgroundColor;
	return;
}

unsigned char GLI_ucGetObjectLighted(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->ucObjectLighted;
}

void GLI_vSetObjectLighted(struct GLI_tdstLight_ *p_stLight, unsigned char ucObjectLighted)
{
    p_stLight->ucObjectLighted = ucObjectLighted;
}

float GLI_fn_xFogGetInfinite(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xLittleAlpha;
}

float GLI_fn_xFogGetBlendNear(struct GLI_tdstLight_* p_stLight)
{
    return p_stLight->xBigAlpha;
}

MTH_tdxReal GLI_fn_xFogGetBlendFar(struct GLI_tdstLight_ *p_stLight)
{
    return p_stLight->xIntensity_Min;
}
