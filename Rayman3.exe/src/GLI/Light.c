#include "GLI.h"
#include "SPO.h"
#include "SCT.h"
#include "HMU.h"

#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_DrawList.h"
#include "MTH.h"

__inline long GLI_fn_bLightTouchesObject(struct GLI_tdstLight_ *p_stLight);

extern unsigned char g_ucTableOfActiveLightsForChar[];
extern unsigned char DAT_0063bebc;

unsigned char FUN_00492730(void);
void FUN_00494e50(void);
void FUN_00494f60(struct GLI_tdstLight_ *p_stLight);
void FUN_00494f90(unsigned long ulColor);
MTH_tdxReal MAT_fn_xGetMaxScale(struct MAT_tdstTransformation_ *_hTransform);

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

__inline long GLI_fn_bLightTouchesObject(struct GLI_tdstLight_ *p_stLight)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct MTH3D_tdstVector_ stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vSubVector(&stVector, &p_stLight->stMatrix.stTransformMatrix.stCol_3, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) - p_stGlobals->stRadiusOfCurrentBoundingSphere > p_stLight->xFar)
        return 0;
    return 1;
}

long __fastcall FUN_00496930(struct GLI_tdstLight_ *p_stLight)
{
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct MTH3D_tdstVector_ stVector;

    if (p_stGlobals->stRadiusOfCurrentBoundingSphere == 0.0f)
        return 1;
    MTH3D_M_vCopyVector(&stVector, &p_stLight->stMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stVector, &stVector, &p_stGlobals->stCenterOfCurrentBoundingSphere);
    if (MTH3D_M_xNormVector(&stVector) < p_stLight->xFar + p_stGlobals->stRadiusOfCurrentBoundingSphere)
        return 1;
    return 0;
}

void FUN_004969f0(struct GLI_tdstLight_ *p_stLight, void *p_vUnknown, struct GEO_tdstColor_ *p_stColor)
{
    switch (p_stLight->ucIsAlpha)
    {
    case 1:
        p_stColor->xA += p_stLight->stColor.xA;
        return;
    case 0:
        p_stColor->xA += p_stLight->stColor.xA;
    case 2:
        if (FUN_00492730())
        {
            p_stColor->xR += p_stLight->stColor.xR * 0.5f;
            p_stColor->xG += p_stLight->stColor.xG * 0.5f;
            p_stColor->xB += p_stLight->stColor.xB * 0.5f;
        }
        else
        {
            p_stColor->xR += p_stLight->stColor.xR;
            p_stColor->xG += p_stLight->stColor.xG;
            p_stColor->xB += p_stLight->stColor.xB;
        }
    }
}

MTH_tdxReal FUN_00496120(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstGeometricObject_ *p_stObj)
{
    struct MTH3D_tdstVector_ stPos, stDist;
    MTH_tdxReal xNear, xFar, xCoef, xScale, xDist;
    MTH_tdxReal xResult;

    MTH3D_M_vCopyVector(&stPos, &p_stLight->stMatrix.stTransformMatrix.stCol_3);
    MTH3D_M_vSubVector(&stDist, &GLI_BIG_GLOBALS->stCenterOfCurrentBoundingSphere, &stPos);
    xNear = MTH_M_xSqr(p_stLight->xNear);
    xFar = MTH_M_xSqr(p_stLight->xFar);
    if (xNear != xFar)
        xCoef = 1.0f / (xFar - xNear);
    else
        xCoef = 1.0f;
    xScale = MAT_fn_xGetMaxScale(GLI_BIG_GLOBALS->gs_st_CurrentMatrix);
    xResult = 0.0f;
    if ((xDist = stDist.xX * stDist.xX) < xFar)
    {
        if ((xDist += stDist.xY * stDist.xY) < xFar)
        {
            xDist += stDist.xZ * stDist.xZ;
            if (xDist < xNear)
                xResult = xDist != 0.0f ? xScale : 1.0f;
            else if (xDist < xFar)
                xResult = (xFar - xDist) * xCoef * xScale;
        }
    }
    return xResult;
}

void FUN_00496290(struct GLI_tdstLight_ **d_p_stLights, struct GEO_tdstGeometricObject_ *p_stObj, long lNbLights, long lUnknown)
{
    long i;
    long bAmbient = 0;
    unsigned long ulNbNotAmbient = 0;
    struct GLI_tdstLight_ **p_p_stLight;
    struct GLI_tdstInternalGlobalValuesFor3dEngine_ *p_stGlobals = GLI_BIG_GLOBALS;
    struct GEO_tdstColor_ *p_stColor = &p_stGlobals->GLI_aDEF_stColorsRLIA;
    long a50_bNotAmbient[50];
    long bAllLights = (p_stObj->ulUnknown58 & 0x40) == 0x40;

    MAT_fn_vApplyOnVertex(&p_stGlobals->stCenterOfCurrentBoundingSphere, p_stGlobals->gs_st_CurrentMatrix, &p_stGlobals->p_stObj->xBoudingSphereCenter);
    p_stGlobals->stRadiusOfCurrentBoundingSphere = MAT_fn_xGetMaxScale(p_stGlobals->gs_st_CurrentMatrix) * p_stGlobals->p_stObj->xBoudingSphereRadius;
    p_stGlobals->lClippingModeMask = 0;
    p_stColor->xR = 0.0f;
    p_stColor->xG = 0.0f;
    p_stColor->xB = 0.0f;
    p_stColor->xA = 1.0f;
    for (p_p_stLight = d_p_stLights, i = 0; i < lNbLights; i++, p_p_stLight++)
    {
        a50_bNotAmbient[i] = 0;
        if ((*p_p_stLight)->b_lOnOff && (*p_p_stLight)->bValid && g_ucTableOfActiveLightsForChar[i] && ((*p_p_stLight)->ucObjectLighted & 2) == 2)
        {
            if ((*p_p_stLight)->lTypeOfLight == GLI_C_lSphericalLight)
            {
                struct MTH3D_tdstVector_ stPos, stDist;
                MTH_tdxReal xNear, xFar, xCoef, xScale, xDist, xIntensity;

                MTH3D_M_vCopyVector(&stPos, &(*p_p_stLight)->stMatrix.stTransformMatrix.stCol_3);
                MTH3D_M_vSubVector(&stDist, &p_stGlobals->stCenterOfCurrentBoundingSphere, &stPos);
                xNear = MTH_M_xSqr((*p_p_stLight)->xNear);
                xFar = MTH_M_xSqr((*p_p_stLight)->xFar);
                if (xNear != xFar)
                    xCoef = 1.0f / (xFar - xNear);
                else
                    xCoef = 1.0f;
                xScale = MAT_fn_xGetMaxScale(p_stGlobals->gs_st_CurrentMatrix);
                if ((xDist = stDist.xX * stDist.xX) < xFar)
                {
                    if ((xDist += stDist.xY * stDist.xY) < xFar)
                    {
                        xDist += stDist.xZ * stDist.xZ;
                        if (xDist < xNear)
                            xIntensity = xDist != 0.0f ? xScale : 1.0f;
                        else if (xDist < xFar)
                            xIntensity = (xFar - xDist) * xCoef * xScale;
                        else
                            continue;
                        (*p_p_stLight)->stColor.xR *= xIntensity;
                        (*p_p_stLight)->stColor.xG *= xIntensity;
                        (*p_p_stLight)->stColor.xB *= xIntensity;
                        if ((*p_p_stLight)->ucIsAlpha != 2)
                            (*p_p_stLight)->stColor.xA *= xIntensity;
                        if ((*p_p_stLight)->bIsPainting)
                        {
                            (*p_p_stLight)->lTypeOfLight = GLI_C_lAmbientLight;
                            (*p_p_stLight)->bIsPainting = 0;
                            a50_bNotAmbient[i] = 0;
                        }
                        else
                        {
                            (*p_p_stLight)->lTypeOfLight = GLI_C_lParallelLight;
                            (*p_p_stLight)->stMatrix.stTransformMatrix.stCol_2.xX = stDist.xX;
                            (*p_p_stLight)->stMatrix.stTransformMatrix.stCol_2.xY = stDist.xY;
                            (*p_p_stLight)->stMatrix.stTransformMatrix.stCol_2.xZ = stDist.xZ;
                            ulNbNotAmbient++;
                            a50_bNotAmbient[i] = 1;
                        }
                    }
                }
            }
            else if ((*p_p_stLight)->lTypeOfLight != GLI_C_lAmbientLight)
            {
                a50_bNotAmbient[i] = 1;
                ulNbNotAmbient++;
            }
        }
    }
    FUN_00494e50();
    for (p_p_stLight = d_p_stLights, i = 0; i < lNbLights; i++, p_p_stLight++)
    {
        if ((*p_p_stLight)->b_lOnOff && (*p_p_stLight)->bValid && (g_ucTableOfActiveLightsForChar[i] || bAllLights))
        {
            switch ((*p_p_stLight)->lTypeOfLight)
            {
            case GLI_C_lAmbientLight:
                bAmbient = 1;
                FUN_004969f0(*p_p_stLight, p_stObj, p_stColor);
                break;
            case 8:
                if (FUN_00492730())
                    break;
            case GLI_C_lSphericalLight:
                if (GLI_fn_bLightTouchesObject(*p_p_stLight))
                    FUN_00494f60(*p_p_stLight);
                break;
            case 7:
            {
                MTH_tdxReal xIntensity;

                xIntensity = FUN_00496120(*p_p_stLight, p_stObj);
                if (xIntensity != 0.0f)
                {
                    (*p_p_stLight)->stBackgroundColor.xR = (*p_p_stLight)->stColor.xR * xIntensity;
                    (*p_p_stLight)->stBackgroundColor.xG = (*p_p_stLight)->stColor.xG * xIntensity;
                    (*p_p_stLight)->stBackgroundColor.xB = (*p_p_stLight)->stColor.xB * xIntensity;
                    (*p_p_stLight)->stBackgroundColor.xA = (*p_p_stLight)->stColor.xA * xIntensity;
                    FUN_00494f60(*p_p_stLight);
                }
                break;
            }
            case GLI_C_lParallelLight:
                FUN_00494f60(*p_p_stLight);
                break;
            case GLI_C_lHotSpotLight:
                if (FUN_00496930(*p_p_stLight))
                    FUN_00494f60(*p_p_stLight);
                break;
            }
        }
    }
    if (DAT_0063bebc)
        FUN_00494f90(0xffffffff);
    else if (bAmbient)
    {
        if (ulNbNotAmbient && (p_stColor->xR < 0.0f || p_stColor->xG < 0.0f || p_stColor->xB < 0.0f))
        {
            struct GEO_tdstColor_ stShare;
            MTH_tdxReal xInv = 1.0f / ulNbNotAmbient;

            stShare.xR = xInv * p_stColor->xR;
            stShare.xG = xInv * p_stColor->xG;
            stShare.xB = xInv * p_stColor->xB;
            stShare.xA = xInv * p_stColor->xA;
            p_stColor->xR = 0.0f;
            p_stColor->xG = 0.0f;
            p_stColor->xB = 0.0f;
            p_stColor->xA = 1.0f;
            for (p_p_stLight = d_p_stLights, i = 0; i < lNbLights; i++, p_p_stLight++)
            {
                if ((*p_p_stLight)->b_lOnOff && (*p_p_stLight)->bValid && g_ucTableOfActiveLightsForChar[i] && a50_bNotAmbient[i])
                {
                    (*p_p_stLight)->stColor.xR += stShare.xR;
                    (*p_p_stLight)->stColor.xG += stShare.xG;
                    (*p_p_stLight)->stColor.xB += stShare.xB;
                    (*p_p_stLight)->stColor.xA += stShare.xA;
                }
            }
        }
        FUN_00494f90(GLI_M_ulColorOfBytes(0xFF, (p_stColor->xR < 1.0f ? p_stColor->xR : 1.0f) * 255.0f, (p_stColor->xG < 1.0f ? p_stColor->xG : 1.0f) * 255.0f, (p_stColor->xB < 1.0f ? p_stColor->xB : 1.0f) * 255.0f));
    }
}
