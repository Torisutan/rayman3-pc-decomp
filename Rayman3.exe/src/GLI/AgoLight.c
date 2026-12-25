#include <stddef.h>
#include "GLI.h"
#include "SPO.h"
#include "SCT.h"
#include "MTH.h"
#include "MAT.h"
#include "ago.h"
#include "GLI/Specif/light_st.h"

#define AGO_C_ulMaxLights 8

unsigned int AGO_g_ulNbLights = 0;
static unsigned int DAT_0077d040 = 0;
struct GLI_tdstLight_ AGO_g_pLightList[AGO_C_ulMaxLights];

void TestAddAGOLight(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stPosition, struct GEO_tdstColor_ *_p_stColor, float _xFar)
{
    struct MAT_tdstTransformation_ stMatrix;
    unsigned int ulLight;

    if (AGO_g_CurrentFrame != DAT_0077d040)
    {
        DAT_0077d040 = AGO_g_CurrentFrame;
        ulLight = AGO_g_ulNbLights = 0;
    }
    else
    {
        ulLight = AGO_g_ulNbLights;
        if (ulLight >= AGO_C_ulMaxLights)
            return;
    }
    MAT_fn_vSetIdentity(&stMatrix);
    MAT_fn_vTranslate(&stMatrix, _p_stPosition);
    GLI_xSetLightMatrix(&AGO_g_pLightList[ulLight], &stMatrix);
    _p_stColor->xR = MTH_M_xSqr(_p_stColor->xR / 255.0f) * 510.0f;
    _p_stColor->xG = MTH_M_xSqr(_p_stColor->xG / 255.0f) * 510.0f;
    _p_stColor->xB = MTH_M_xSqr(_p_stColor->xB / 255.0f) * 510.0f;
    AGO_g_pLightList[ulLight].stColor.xR = _p_stColor->xR;
    AGO_g_pLightList[ulLight].stColor.xG = _p_stColor->xG;
    AGO_g_pLightList[ulLight].stColor.xB = _p_stColor->xB;
    AGO_g_pLightList[ulLight].xFar = _xFar;
    AGO_g_pLightList[ulLight].lTypeOfLight = 8;
    AGO_g_pLightList[ulLight].ucObjectLighted = 1;
    AGO_g_pLightList[ulLight].b_lOnOff = 1;
    AGO_g_ulNbLights++;
}

void FUN_00592110(struct GLD_tdstViewportAttributes_ *_p_stVpt)
{
    unsigned int i;

    for (i = 0; i < AGO_g_ulNbLights; i++)
        GLI_vAddLightToViewport(_p_stVpt, &AGO_g_pLightList[i]);
}

void FUN_00592150(struct GLD_tdstViewportAttributes_ *_p_stVpt, struct MTH3D_tdstVector_ *_p_stAmbientColor, struct MTH3D_tdstVector_ *_p_stDirection, struct MTH3D_tdstVector_ *_p_stColor)
{
    static struct GLI_tdstLight_ stAmbientLight;
    static struct GLI_tdstLight_ stParallelLight;

    stAmbientLight.lTypeOfLight = GLI_C_lAmbientLight;
    MAT_fn_vSetIdentity(&stAmbientLight.stMatrix);
    stAmbientLight.b_lOnOff = 1;
    stAmbientLight.stColor.xR = _p_stAmbientColor->xX;
    stAmbientLight.stColor.xG = _p_stAmbientColor->xY;
    stAmbientLight.stColor.xB = _p_stAmbientColor->xZ;
    stAmbientLight.stColor.xA = 0.0f;
    stAmbientLight.stZBuffer.p_stZBufferMap = 0;
    stAmbientLight.bValid = 1;
    stAmbientLight.bIsPainting = 0;
    stAmbientLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&stAmbientLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &stAmbientLight;
    stParallelLight.lTypeOfLight = GLI_C_lParallelLight;
    MAT_fn_vSetIdentity(&stParallelLight.stMatrix);
    stParallelLight.stMatrix.stTransformMatrix.stCol_2.xX = _p_stDirection->xX;
    stParallelLight.stMatrix.stTransformMatrix.stCol_2.xY = _p_stDirection->xY;
    stParallelLight.stMatrix.stTransformMatrix.stCol_2.xZ = _p_stDirection->xZ;
    stParallelLight.b_lOnOff = 1;
    stParallelLight.stColor.xR = _p_stColor->xX;
    stParallelLight.stColor.xG = _p_stColor->xY;
    stParallelLight.stColor.xB = _p_stColor->xZ;
    stParallelLight.stColor.xA = 0.0f;
    stParallelLight.stZBuffer.p_stZBufferMap = 0;
    stParallelLight.bValid = 1;
    stParallelLight.bIsPainting = 0;
    stParallelLight.bCreatesShadows = 0;
    GLI_vSetObjectLighted(&stParallelLight, 2);
    if (gs_CurrentNumberOfLightInViewport == C_lMaxLightInViewport)
        return;
    gs_aDEF_p_CurrentListOfLight[gs_CurrentNumberOfLightInViewport++] = &stParallelLight;
}
