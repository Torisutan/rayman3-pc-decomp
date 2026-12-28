#include "GLI.h"
#include <stdlib.h>
#include <string.h>

struct tdstFogParams_ GLI_ga_stFogTable[GLI_C_lMaxFog];
struct tdstFogParams_* GLI_gp_stCurrentFog = GLI_ga_stFogTable;
struct tdstFogParams_* GLI_gp_stLastFog = GLI_ga_stFogTable + GLI_C_lMaxFog;

extern char g_bForceWhiteFog;

char GLI_cGlobalFogIsOn = 0;

void GLI_vSetFog2(MTH_tdxReal xBlendStart, MTH_tdxReal xDepthStart, MTH_tdxReal xBlendEnd,
                  MTH_tdxReal xDepthEnd, MTH_tdxReal xInfinite, struct GEO_tdstColor_ *p_stFogColor)
{
    struct tdstFogParams_ *p_stSlot;

    if (g_bForceWhiteFog)
    {
        GLI_gp_stCurrentFog->stColor.xR = 1.0f;
        GLI_gp_stCurrentFog->stColor.xG = 1.0f;
        GLI_gp_stCurrentFog->stColor.xB = 1.0f;
        GLI_gp_stCurrentFog->stColor.xA = 1.0f;
        xDepthEnd = (rand() / (float)RAND_MAX) * 40.0f + 60.0f;
        xDepthStart = 0.0f;
        xBlendStart = 10.0f;
        xBlendEnd = (rand() / (float)RAND_MAX) * 55.0f + 150.0f;
    }
    else
        GLI_gp_stCurrentFog->stColor = *p_stFogColor;

    if (xDepthEnd < xDepthStart) {
        GLI_gp_stCurrentFog->xDepthStart = xDepthEnd;
        GLI_gp_stCurrentFog->xDepthEnd = xDepthStart;
    } else {
        GLI_gp_stCurrentFog->xDepthStart = xDepthStart;
        GLI_gp_stCurrentFog->xDepthEnd = xDepthEnd;
    }
    if (xInfinite < GLI_gp_stCurrentFog->xDepthEnd) {
        GLI_gp_stCurrentFog->xInfinite = xDepthEnd;
    } else {
        GLI_gp_stCurrentFog->xInfinite = xInfinite;
    }

    if (xBlendStart < 0.0f) {
        xBlendStart = 0.0f;
    } else if (xBlendStart > 255.0f) {
        xBlendStart = 255.0f;
    }
    if (xBlendEnd < 0.0f) {
        xBlendEnd = 0.0f;
    } else if (xBlendEnd > 255.0f) {
        xBlendEnd = 255.0f;
    }
    GLI_gp_stCurrentFog->xBlendStart = xBlendStart;
    GLI_gp_stCurrentFog->xBlendEnd = xBlendEnd;

    for (p_stSlot = GLI_ga_stFogTable; p_stSlot < GLI_gp_stCurrentFog; p_stSlot++) {
        if (memcmp(GLI_gp_stCurrentFog, p_stSlot, sizeof(struct tdstFogParams_)) == 0) {
            GLI_BIG_GLOBALS->p_stActiveFog = p_stSlot;
            return;
        }
    }

    GLI_BIG_GLOBALS->p_stActiveFog = GLI_gp_stCurrentFog;
    GLI_gp_stCurrentFog++;
    if (GLI_gp_stCurrentFog == GLI_gp_stLastFog)
        GLI_gp_stCurrentFog = GLI_ga_stFogTable;
}

void GLI_vFogOn(void)
{
    GLI_BIG_GLOBALS->xFogIsOn = 1;
}

void __cdecl GLI_vFogOff(void)
{

    GLI_BIG_GLOBALS->p_stLastComputedFog = 0;

    GLI_BIG_GLOBALS->p_stActiveFog = 0;

    GLI_BIG_GLOBALS->xFogIsOn = 0;
}
