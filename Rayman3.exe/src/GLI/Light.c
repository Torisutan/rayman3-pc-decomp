#include "GLI.h"

#include "SPO.h"

#include "SCT.h"

extern unsigned char g_ucTableOfActiveLightsForChar[];

void GLI_vResetTableOfActiveLightsForChar(char _cValue)
{
    memset((void *)g_ucTableOfActiveLightsForChar, (int)_cValue, C_lMaxLightInViewport);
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

void __cdecl GLI_xSetLightColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
    p_stLight->stColor = *p_stColor;
}

void __cdecl GLI_vFogGetColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stOutColor)
{

    *p_stOutColor = p_stLight->stColor;
}

void __cdecl GLI_xGetLightBackgroundColor(struct GLI_tdstLight_ *p_stLight, struct GEO_tdstColor_ *p_stColor)
{
	*p_stColor = p_stLight->stBackgroundColor;
	return;
}
