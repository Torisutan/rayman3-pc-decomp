#include <stddef.h>
#include "AI.h"
#include "MTH.h"
#include "Mat.h"
#include "COL.h"
#include "GAM.h"
#include "GEO.h"
#include "IPT.h"
#include "MEC.h"
#include "AI/AIGame/Specif/AITools.h"

char* fn_szGetStringFromTextOrStringParam(struct tdstGetSetParam_* p_stValue)
{
    char* pszString;
    pszString = 0;
    if (p_stValue->eType == E_vt_String) {
        pszString = (char*)p_stValue->uDummy.uParam.szString;
    } else if (p_stValue->eType == E_vt_Text) {
        pszString = FON_fn_szGetTextPointerForHandle(p_stValue->uDummy.uParam.hText);
    }
    return pszString;
}

unsigned char fn_ucIsThereFloatIfYesConvertItToInteger(struct tdstGetSetParam_* p_stParam)
{
    int lValue;
    unsigned char ucIsThereFloat;
    ucIsThereFloat = (p_stParam->eType == E_vt_Float);
    if (ucIsThereFloat)
    {

        if ((p_stParam->uDummy.uParam.xValue < 2147483648.0f) && (p_stParam->uDummy.uParam.xValue > -2147483648.0f))

            lValue = MTH_M_xRealToLong(p_stParam->uDummy.uParam.xValue);
        else if (p_stParam->uDummy.uParam.xValue > 0.0f)
            lValue = 0x7FFFFFFF;

        else
            lValue = 0x80000001;

        p_stParam->uDummy.uParam.lValue = lValue;
        p_stParam->eType = E_vt_Integer;
    }

    return ucIsThereFloat;
}

unsigned char fn_ucAreThereFloatIfYesConvertThem(struct tdstGetSetParam_* p_stParam1, struct tdstGetSetParam_* p_stParam2)
{
    unsigned char ucIsThereFloat;

    ucIsThereFloat = (p_stParam1->eType == 8);
    if (ucIsThereFloat)
    {
        if (p_stParam2->eType != 8)
            p_stParam2->uDummy.uParam.xValue = (float)p_stParam2->uDummy.uParam.lValue;
    }
    else
    {
        ucIsThereFloat = (p_stParam2->eType == 8);
        if (ucIsThereFloat)
            p_stParam1->uDummy.uParam.xValue = (float)p_stParam1->uDummy.uParam.lValue;
    }
    return ucIsThereFloat;
}

void fn_vConvertParamToColor(struct tdstGetSetParam_* p_stParam, struct GEO_tdstColor_* p_stColor)
{
    float fValue;
    float lValue;
    float fScale = 0.01f;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Red;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xR = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Green;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xG = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Blue;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xB = fValue;
    lValue = (float)p_stParam->uDummy.uParam.ColorValue.Component.Alpha;
    if (lValue < 0.0f) {
        fValue = 0.0f;
    } else if (lValue > 100.0f) {
        fValue = 1.0f;
    } else {
        fValue = lValue * fScale;
    }
    p_stColor->xA = fValue;
}

void fn_vConvertColorToParam(struct GEO_tdstColor_* p_stColor, struct tdstGetSetParam_* p_stParam)
{
    p_stParam->uDummy.uParam.ColorValue.Component.Red = (unsigned int)(100.0f * p_stColor->xR);
    p_stParam->uDummy.uParam.ColorValue.Component.Green = (unsigned int)(100.0f * p_stColor->xG);
    p_stParam->uDummy.uParam.ColorValue.Component.Blue = (unsigned int)(100.0f * p_stColor->xB);
    p_stParam->uDummy.uParam.ColorValue.Component.Alpha = (unsigned int)(100.0f * p_stColor->xA);
    p_stParam->eType = E_vt_Color;
}
