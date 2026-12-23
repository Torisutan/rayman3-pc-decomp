#include "GLI.h"

#include "GAM.h"

void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stAmbient;
}

void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stColor;
}

void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stDiffuse;
}

void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed )
{
    if (bChromed != 0) {
        hMaterial->ulMaterialType &= (GLI_C_lAllIsEnable - GLI_C_lIsNotChromed);
    } else {
        hMaterial->ulMaterialType |= GLI_C_lIsNotChromed;
    }
}

long __cdecl GLI_lGetCurrentAnimatedTextureNumber( ACP_tdxHandleOfMaterial hMaterial )
{
    struct GLI_tdstAnimatedTextureNode_ *p_Node;
    long lNumber = 1;

    p_Node = hMaterial->p_stFistAnimatedTExtureNode;
    while (p_Node != hMaterial->p_stActualAnimatedTExtureNode)
    {
        lNumber ++;
        p_Node = p_Node->p_stNextDisplayNode ;
    }
    if (p_Node == hMaterial->p_stActualAnimatedTExtureNode)
        return lNumber;
    else
        return 0;
}
