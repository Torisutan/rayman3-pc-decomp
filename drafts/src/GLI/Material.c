#include "GLI.h"
#include "GAM.h"

#include "GEO.h"
#include "ago.h"
#include "MTH.h"

char GLI_g_a50_szTextureName[50][255];
unsigned long GLI_g_ulNbTextureNames;

unsigned long gs_lActualRefreshNumberForScolledTextures;

void __cdecl FUN_00485df0(ACP_tdxHandleOfMaterial _hMaterial, long bSwitch);
void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat);

float gs_fCoefOfMultiplicationForAnimatedTexture = MTH_C_ZERO;
int g_AlphabetCharacterPointer = NULL;
float DAT_007e5ad8;
float DAT_007eaf54;

void FUN_00485870(ACP_tdxHandleOfMaterial hMaterial)
{
    hMaterial->a_stMultiMaterial[0].c_Operator = 11;
    hMaterial->a_stMultiMaterial[0].pst_Texture->ulTextureCaps &= ~0x40;
    hMaterial->ulMaterialType &= GLI_C_lIsWriteZBuffer;
}

void __cdecl GLI_xCreateMaterial( ACP_tdxHandleOfMaterial *hMaterial )
{
    GEO_M_CPAMalloc( *hMaterial, struct GLI_tdstMaterial_ *, sizeof(struct GLI_tdstMaterial_), E_uwGEONotEnoughtMemory );

    (*hMaterial)->stAmbient.xR = MTH_C_ZERO;
    (*hMaterial)->stAmbient.xG = 0.1f;
    (*hMaterial)->stAmbient.xB = 0.1f;
    (*hMaterial)->stDiffuse.xR = 0.8f;
    (*hMaterial)->stDiffuse.xG = 0.8f;
    (*hMaterial)->stDiffuse.xB = 0.8f;
    (*hMaterial)->ulMaterialType = 0xFFFFFFFF;
    (*hMaterial)->ulCoefChangeCounter = 0;
    (*hMaterial)->ulMultiTextureType = 0;
    (*hMaterial)->p_stFistAnimatedTExtureNode = NULL;
    (*hMaterial)->p_stActualAnimatedTExtureNode = NULL;
    (*hMaterial)->uwNumberOfDisplayNode = 0;
    (*hMaterial)->xActualDisplayTimeSinceStartOfLastTexture = gs_fCoefOfMultiplicationForAnimatedTexture;
    (*hMaterial)->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
    GLI_vUnLockAnimatedTexture(*hMaterial);
    FUN_00485df0(*hMaterial, 1);
    GLI_Material_fn_vInitMultiTexturePart(*hMaterial);
}

void __cdecl GLI_xDeleteMaterial( ACP_tdxHandleOfMaterial hMaterial )
{
    HMU_fn_vFree(&hMaterial, 0);
}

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

void __cdecl GLI_xSetMaterialTexture( ACP_tdxHandleOfMaterial hMaterial, struct GLI_tdstTexture_ *p_stTexture )
{
	hMaterial->a_stMultiMaterial[0].pst_Texture = p_stTexture;
	hMaterial->a_stMultiMaterial[0].c_UVSource = 0;
	hMaterial->a_stMultiMaterial[0].c_ColorOperator = 2;
	hMaterial->ulNbTextureStages = 1;
	if (p_stTexture)
	{
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x40)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 8;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x20)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 1;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x80)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 0;
			return;
		}
		if (hMaterial->a_stMultiMaterial[0].ulTextureProperties & 0x100)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 5;
			return;
		}
		if (p_stTexture->ulTextureCaps & 8)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 3;
			return;
		}
		if (p_stTexture->ulTextureCaps & 0x200)
		{
			hMaterial->a_stMultiMaterial[0].c_Operator = 3;
			return;
		}
	}
	hMaterial->a_stMultiMaterial[0].c_Operator = 2;
}

long FUN_00485bd0(void)
{
	return 1;
}

void __cdecl GLI_xSetMaterialTextureScrollingCoef( ACP_tdxHandleOfMaterial hMaterial , long lNumberOfTexture , long bSwitch , MTH_tdxReal fUSpeed , MTH_tdxReal fVSpeed )
{
	if (fUSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].c_Flags |= 2;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = fUSpeed;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~2;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0] = fUSpeed;
	}
	if (fVSpeed != MTH_C_ZERO)
	{
		hMaterial->a_stMultiMaterial[0].c_Flags |= 4;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = fVSpeed;
	}
	else
	{
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~4;
		hMaterial->a_stMultiMaterial[0].c_Flags |= 0x10;
		hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1] = fVSpeed;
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

ACP_tdxBool GLI_xGetMultiTextureScrolling(ACP_tdxHandleOfMaterial hMaterial, long lNumberOfTexture, MTH_tdxReal *p_fUSpeed, MTH_tdxReal *p_fVSpeed)
{
	return 1;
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

void __cdecl GLI_xSetMaterialTextureScrollingOnOff( ACP_tdxHandleOfMaterial hMaterial,long bSwitch)
{
	if (bSwitch
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[0], MTH_C_ZERO)
	    && MTH_M_bEqual(hMaterial->a_stMultiMaterial[0].a2_fSpeedTrans[1], MTH_C_ZERO))
		return;
	switch (bSwitch)
	{
	case 0:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~0x16;
		break;
	case 1:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~0x10;
		break;
	case 2:
		hMaterial->a_stMultiMaterial[0].c_Flags &= ~6;
		break;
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

void __cdecl GLI_vSetCurrentAnimatedTextureNumber(ACP_tdxHandleOfMaterial hMaterial, long lTextureNumber)
{
    struct GLI_tdstAnimatedTextureNode_ *p_Node;
    long lNumber = 1;

    p_Node = hMaterial->p_stFistAnimatedTExtureNode;
    while (p_Node && lNumber != lTextureNumber)
    {
        lNumber++;
        p_Node = p_Node->p_stNextDisplayNode;
    }
    hMaterial->p_stActualAnimatedTExtureNode = p_Node ? p_Node : hMaterial->p_stFistAnimatedTExtureNode;
    GLI_xGetMaterialType(hMaterial, &lNumber);
    GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
    GLI_xSetMaterialType(hMaterial, lNumber);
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

void GLI_vRefreshAllCyclingTextures(float xValue)
{
    if (xValue < 167.0f)
        DAT_007eaf54 = xValue;
    else
        DAT_007eaf54 = 167.0f;
    gs_lActualRefreshNumberForScolledTextures++;
    gs_fCoefOfMultiplicationForAnimatedTexture += xValue;
}

void GLI_xRefreshAnimatedTexture(ACP_tdxHandleOfMaterial hMaterial)
{
    struct GLI_tdstMultiMaterial_ *p_stStage;
    unsigned long ulSavedMaterialType;
    unsigned long ulNbSteps;
    float xCos, xSin, xTmp;
    float xDisplayTime;
    float xElapsedTime;
    float xNbLoops;
    unsigned char c_Flags;

    if (hMaterial->dwActualRefreshNumber != gs_lActualRefreshNumberForScolledTextures)
    {
        p_stStage = hMaterial->a_stMultiMaterial - 1;
        do
        {
            c_Flags = (++p_stStage)->c_Flags;
            if (c_Flags & 2)
                p_stStage->a2_fDynamicTrans[0] += DAT_007eaf54 * p_stStage->a2_fSpeedTrans[0];
            if (c_Flags & 4)
                p_stStage->a2_fDynamicTrans[1] += DAT_007eaf54 * p_stStage->a2_fSpeedTrans[1];
            if (c_Flags & 8)
            {
                ulNbSteps = (long)(DAT_007eaf54 + 0.5f);
                switch (ulNbSteps)
                {
                    default:
                        xCos = 1.0f;
                        xSin = 0.0f;
                        while (ulNbSteps >= 2)
                        {
                            float xC = p_stStage->a2_fSpeedRot2[0];
                            float xS = p_stStage->a2_fSpeedRot2[1];

                            xTmp = xC * xCos - xS * xSin;
                            xSin = xC * xSin + xS * xCos;
                            xCos = xTmp;
                            ulNbSteps -= 2;
                        }
                        while (ulNbSteps >= 1)
                        {
                            float xC = p_stStage->a2_fSpeedRot[0];
                            float xS = p_stStage->a2_fSpeedRot[1];
                            float xT = xC * xCos - xS * xSin;
                            xSin = xC * xSin + xS * xCos;
                            xCos = xT;
                            ulNbSteps -= 1;
                        }
                        break;
                    case 2:
                        xCos = p_stStage->a2_fSpeedRot2[0];
                        xSin = p_stStage->a2_fSpeedRot2[1];
                        break;
                    case 1:
                        xCos = p_stStage->a2_fSpeedRot[0];
                        xSin = p_stStage->a2_fSpeedRot[1];
                        break;
                }
                xTmp = xCos * p_stStage->a2_fDynamicRot[0] - xSin * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[1] = xSin * p_stStage->a2_fDynamicRot[0] + xCos * p_stStage->a2_fDynamicRot[1];
                p_stStage->a2_fDynamicRot[0] = xTmp;
            }
        } while (c_Flags & 0x40);

        if (hMaterial->a_stMultiMaterial[0].pst_Texture && hMaterial->uwNumberOfDisplayNode > 1 && !(hMaterial->uwFlags & 1))
        {
            g_bHasTextureAnimationFinished = 0;
            if (g_bTakeCareOfAnimationCoordination)
            {
                hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * DAT_007e5ad8 * g_AGO_AnimTimeScale;
                xElapsedTime = gs_fCoefOfMultiplicationForAnimatedTexture - g_BaseTimeForParticleAnimation;
                if (xElapsedTime > hMaterial->uwNumberOfDisplayNode * xDisplayTime)
                {
                    xElapsedTime /= hMaterial->uwNumberOfDisplayNode * xDisplayTime;
                    xNbLoops = (float)floor(xElapsedTime);
                    g_BaseTimeForParticleAnimation += hMaterial->uwNumberOfDisplayNode * xNbLoops * xDisplayTime;
                }
                while (gs_fCoefOfMultiplicationForAnimatedTexture - g_BaseTimeForParticleAnimation > xDisplayTime)
                {
                    g_BaseTimeForParticleAnimation += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                    {
                        if (g_bOneShotAnim)
                        {
                            g_bHasTextureAnimationFinished = 1;
                            break;
                        }
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    }
                    xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * DAT_007e5ad8 * g_AGO_AnimTimeScale * 0.75f;
                }
            }
            else if (MTH_M_bGreaterZero(hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime))
            {
                xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * DAT_007e5ad8;
                xElapsedTime = gs_fCoefOfMultiplicationForAnimatedTexture - hMaterial->xActualDisplayTimeSinceStartOfLastTexture;
                if (xElapsedTime > hMaterial->uwNumberOfDisplayNode * xDisplayTime)
                {
                    xElapsedTime /= hMaterial->uwNumberOfDisplayNode * xDisplayTime;
                    xNbLoops = (float)floor(xElapsedTime);
                    hMaterial->xActualDisplayTimeSinceStartOfLastTexture += hMaterial->uwNumberOfDisplayNode * xNbLoops * xDisplayTime;
                }
                while (gs_fCoefOfMultiplicationForAnimatedTexture - hMaterial->xActualDisplayTimeSinceStartOfLastTexture > xDisplayTime)
                {
                    hMaterial->xActualDisplayTimeSinceStartOfLastTexture += xDisplayTime;
                    if (hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode)
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stActualAnimatedTExtureNode->p_stNextDisplayNode;
                    else
                        hMaterial->p_stActualAnimatedTExtureNode = hMaterial->p_stFistAnimatedTExtureNode;
                    xDisplayTime = hMaterial->p_stActualAnimatedTExtureNode->xDisplayTime * DAT_007e5ad8;
                }
            }

            GLI_xGetMaterialType(hMaterial, &ulSavedMaterialType);
            GLI_xSetMaterialTexture(hMaterial, hMaterial->p_stActualAnimatedTExtureNode->p_stTexture);
            GLI_xSetMaterialType(hMaterial, ulSavedMaterialType);
        }
    }
    if (!g_bTakeCareOfAnimationCoordination)
        hMaterial->dwActualRefreshNumber = gs_lActualRefreshNumberForScolledTextures;
}

void GLI_Material_fn_vInitMultiTexturePart(ACP_tdxHandleOfMaterial _hVisualMat)
{
	struct GLI_tdstMultiMaterial_ *pst_MTM;
	struct GLI_tdstMultiMaterial_ *pst_LastMTM;
	unsigned long ulIndex;

	memset(_hVisualMat->a_stMultiMaterial, 0, sizeof(_hVisualMat->a_stMultiMaterial));
	pst_MTM = _hVisualMat->a_stMultiMaterial;
	pst_LastMTM = pst_MTM + 4;
	for (ulIndex = 0; pst_MTM < pst_LastMTM; pst_MTM++, ulIndex++)
	{
		pst_MTM->c_Operator = 0xff;
		pst_MTM->fScaleV = 1.0f;
		pst_MTM->fScaleU = 1.0f;
		pst_MTM->a2_fDynamicRot[0] = 1.0f;
		pst_MTM->a2_fSpeedRot2[0] = 1.0f;
		pst_MTM->a2_fSpeedRot[0] = 1.0f;
		pst_MTM->ulSetMaterialFunction = ulIndex;
	}
}

long __cdecl FUN_00486270(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex, struct GLI_tdstTexture_ *_p_stTexture)
{
	long i;

	if (_lIndex >= 0 && _lIndex < 4)
	{
		if (_lIndex + 1 > (long)_hVisualMat->ulNbTextureStages)
		{
			_hVisualMat->ulNbTextureStages = _lIndex + 1;
			_hVisualMat->a_stMultiMaterial[_lIndex].c_Flags = 0;
			for (i = 0; i < _lIndex; i++)
				_hVisualMat->a_stMultiMaterial[i].c_Flags |= 0x40;
		}
		else if (_lIndex + 1 == (long)_hVisualMat->ulNbTextureStages && _p_stTexture == NULL)
		{
			_hVisualMat->ulNbTextureStages--;
			if (_lIndex > 0)
				_hVisualMat->a_stMultiMaterial[_lIndex - 1].c_Flags &= ~0x40;
		}
		_hVisualMat->a_stMultiMaterial[_lIndex].pst_Texture = _p_stTexture;
		return 1;
	}
	return 0;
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

unsigned long __cdecl FUN_004863c0(ACP_tdxHandleOfMaterial _hVisualMat, long _lIndex)
{
	return _hVisualMat->a_stMultiMaterial[_lIndex].c_Operator;
}

void FUN_004863e0(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    struct GLI_tdstMultiMaterial_ *p_stStage;
    MTH_tdxReal fUSpeed;
    MTH_tdxReal fVSpeed;
    MTH_tdxReal fAngle;
    MTH_tdxReal fSin;
    unsigned long ulU;
    unsigned long ulV;
    unsigned long ulR;

    p_stStage = p_stMaterial->a_stMultiMaterial;
    for (i = 0; i < 4; i++, p_stStage++)
    {
        fUSpeed = p_stStage->a2_fSpeedTrans[0];
        ulU = (unsigned long)p_stStage->a2_fDynamicTrans[0];
        fVSpeed = p_stStage->a2_fSpeedTrans[1];
        ulV = (unsigned long)p_stStage->a2_fDynamicTrans[1];
        ulR = (unsigned long)p_stStage->a2_fSpeedRot[0];
        fAngle = p_stStage->a2_fSpeedRot[1];
        p_stStage->a2_fSpeedTrans[0] = 0.0f;
        p_stStage->a2_fDynamicTrans[0] = 0.0f;
        p_stStage->a2_fSpeedTrans[1] = 0.0f;
        p_stStage->a2_fDynamicTrans[1] = 0.0f;
        p_stStage->a2_fSpeedRot[0] = 1.0f;
        p_stStage->a2_fSpeedRot[1] = 0.0f;
        if (fUSpeed != 0.0f)
        {
            if ((float)ulU != 0.0f)
            {
                fUSpeed = fUSpeed / DAT_007e5ad8 * 0.001f;
                p_stStage->c_Flags |= 2;
            }
            else
                p_stStage->c_Flags |= 0x10;
            p_stStage->a2_fSpeedTrans[0] = p_stStage->a2_fDynamicTrans[0] = fUSpeed;
        }
        if (fVSpeed != 0.0f)
        {
            if ((float)ulV != 0.0f)
            {
                fVSpeed = fVSpeed / DAT_007e5ad8 * 0.001f;
                p_stStage->c_Flags |= 4;
            }
            else
                p_stStage->c_Flags |= 0x10;
            p_stStage->a2_fSpeedTrans[1] = p_stStage->a2_fDynamicTrans[1] = fVSpeed;
        }
        if (fAngle != 0.0f)
        {
            fAngle *= MTH_C_Pi;
            p_stStage->a2_fSpeedRot[1] = fSin = (float)sin(fAngle);
            if (fSin != 0.0f)
            {
                if ((float)ulR != 0.0f)
                {
                    fAngle = fAngle / DAT_007e5ad8 * 0.001f;
                    p_stStage->a2_fDynamicRot[0] = 1.0f;
                    p_stStage->a2_fDynamicRot[1] = 0.0f;
                    p_stStage->c_Flags |= 8;
                    p_stStage->a2_fSpeedRot[0] = (float)cos(fAngle);
                    p_stStage->a2_fSpeedRot[1] = (float)sin(fAngle);
                    fAngle += fAngle;
                    p_stStage->a2_fSpeedRot2[0] = (float)cos(fAngle);
                    p_stStage->a2_fSpeedRot2[1] = (float)sin(fAngle);
                }
                else
                {
                    p_stStage->a2_fDynamicRot[0] = p_stStage->a2_fSpeedRot[0] = (float)cos(fAngle);
                    p_stStage->a2_fDynamicRot[1] = fSin;
                    p_stStage->c_Flags |= 0x10;
                }
            }
        }
        if (!(p_stStage->c_Flags & 0x40))
            break;
    }
}

void fn_RemoveTextureFromMaterial(struct GLI_tdstMaterial_ *p_stMaterial)
{
    long i;
    unsigned long j;
    long bFound;

    for (i = 0; i < 4; i++)
    {
        if (p_stMaterial->a_stMultiMaterial[i].pst_Texture && p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName[0] && GLI_g_ulNbTextureNames < 50)
        {
            for (j = 0, bFound = 0; j < GLI_g_ulNbTextureNames && !bFound; j++)
            {
                if (strcmp(GLI_g_a50_szTextureName[j], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName) == 0)
                    bFound = 1;
            }
            if (!bFound)
                strcpy(GLI_g_a50_szTextureName[GLI_g_ulNbTextureNames++], p_stMaterial->a_stMultiMaterial[i].pst_Texture->szFileName);
        }
    }
}
#include "GEO.h"
#include "PO.h"
#include "GLI/VisuSet.h"
void fn_vSetUnusedTextures(struct tdstEngineObject_ *hPerso)
{
    struct PO_tdstPhysicalObject_ *hPhysicalObject;
    ACP_tdxHandleOfObject hObject;
    MTH_tdxReal xThreshold;
    unsigned long j;

    hPhysicalObject = (struct PO_tdstPhysicalObject_ *)hPerso->h_3dData->h_CurrentObjectsTable->d_stObjectsTable[0].h_Target;
    if (hPhysicalObject != NULL)
    {
        GLI_vGetVisualSetLOD(hPhysicalObject->_hVisualSet, 0, &xThreshold, &hObject);
        for (j = 0; j < hObject->xNbElements; j++)
            fn_RemoveTextureFromMaterial(((struct GEO_tdstElementIndexedTriangles_ *)hObject->d_stListOfElements[j])->hVisualMaterial);
    }
}
