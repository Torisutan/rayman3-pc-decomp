#include "GLI.h"
#include "GAM.h"

void __cdecl GLI_xSetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stAmbient = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialAmbientCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stAmbient;
}

void __cdecl GLI_xSetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stColor = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialColor( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stColor;
}

void __cdecl GLI_xSetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	hMaterial->stDiffuse = *p_stColor;
	hMaterial->ulCoefChangeCounter++;
}

void __cdecl GLI_xGetMaterialDiffuseCoef( ACP_tdxHandleOfMaterial hMaterial, struct GEO_tdstColor_ *p_stColor )
{
	*p_stColor = hMaterial->stDiffuse;
}

void __cdecl GLI_xGetMaterialType( ACP_tdxHandleOfMaterial hMaterial, unsigned long *xMType )
{
	*xMType = hMaterial->ulMaterialType;
}

void __cdecl GLI_vSetMaterialAsChromed ( ACP_tdxHandleOfMaterial hMaterial , long bChromed )
{
    if (bChromed != 0) {
        hMaterial->ulMaterialType &= (GLI_C_lAllIsEnable - GLI_C_lIsNotChromed);
    } else {
        hMaterial->ulMaterialType |= GLI_C_lIsNotChromed;
    }
}

void __cdecl GLI_xSetMaterialTextureDecalage( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	if (bSwitch)
	{
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[0] = fUSpeed;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = hMaterial->a_stMultiMaterial[0].a2_fDynamicTrans[1] = fVSpeed;
		if ((fUSpeed != MTH_C_ZERO) || (fVSpeed != MTH_C_ZERO))
			hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
	}
}

void __cdecl GLI_xGetMaterialTextureScrollingCoef(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, long * p_bSwitch, MTH_tdxReal * p_fUSpeed, MTH_tdxReal * p_fVSpeed)
{
    *p_fUSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0];
    *p_fVSpeed = hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1];
    if (hMaterial->a_stMultiMaterial[0].c_Flags & 6)
    {
        *p_bSwitch = 1;
    }
    else
    {
        if (hMaterial->a_stMultiMaterial[0].c_Flags & 0x10)
        {
            *p_bSwitch = 2;
        }
        else
        {
            *p_bSwitch = 0;
        }
    }
}

long __cdecl GLI_lGetMaterialNumberOfAnimatedTexture( ACP_tdxHandleOfMaterial hMaterial )
{
	return hMaterial->uwNumberOfDisplayNode;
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

void __cdecl GLI_vLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags |= 1;
}

void __cdecl GLI_vUnLockAnimatedTexture(ACP_tdxHandleOfMaterial _hMaterial)
{
	_hMaterial->uwFlags &= ~1;
}

void __cdecl FUN_00485df0(ACP_tdxHandleOfMaterial _hMaterial, long bSwitch)
{
	if (bSwitch)
		_hMaterial->uwFlags |= 2;
	else
		_hMaterial->uwFlags &= ~2;
}

unsigned long __cdecl FUN_00485e10(ACP_tdxHandleOfMaterial _hMaterial)
{
	return _hMaterial->uwFlags;
}

struct GLI_tdstTexture_ *__cdecl FUN_00486300(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].pst_Texture;
}

long __cdecl GLI_Material_fn_lSetTextureOp(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, long _lTextureOp)
{
	if (_lIndex >= 0 && _lIndex < 4)
	{
		_hVisualMat->a_stMultiMaterial[_lIndex].c_Operator = (unsigned char)_lTextureOp;
		return 1;
	}
	return 0;
}

long __cdecl FUN_00486340(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00485e10(_hMaterial) & 0xC) == 0xC)
		return 1;
	return 0;
}

long __cdecl FUN_00486370(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00485e10(_hMaterial) & 0x14) == 0x14)
		return 1;
	return 0;
}

long __cdecl FUN_004863a0(ACP_tdxHandleOfMaterial _hMaterial)
{
	if (_hMaterial && (FUN_00485e10(_hMaterial) & 4))
		return 1;
	return 0;
}
