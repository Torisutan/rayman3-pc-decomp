#include "AI.h"
#include "IPT.h"
#include "MTH.h"
#include "AI/AIGame/Specif/AITools.h"

void fn_vSetFieldTypeFloat(struct tdstGetSetParam_* p_stGetSetParam)
{
    if (p_stGetSetParam->eType != E_vt_Float) {
        p_stGetSetParam->uDummy.xValue = p_stGetSetParam->uDummy.lValue;
        p_stGetSetParam->eType = E_vt_Float;
    }
}

void fn_vSetFieldType0To255(struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
}

unsigned char fn_ucSetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam)
{
    void (*p_fn_vSetFieldTypeFunction)(struct tdstGetSetParam_*);
    unsigned char (*p_fn_cSetFieldFunction)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
    enum tdeFieldTypeId_ eFieldType;

    eFieldType = fn_eGetEngineFieldType(eFieldId);
    p_fn_cSetFieldFunction = fn_p_fn_pGetFieldSetFunctionPtr(eFieldId);
    p_fn_vSetFieldTypeFunction = fn_p_fn_pGetFieldTypeSetFunctionPtr(eFieldType);
    p_fn_vSetFieldTypeFunction(p_stGetSetParam);
    return p_fn_cSetFieldFunction(hSuperObjPerso, p_stGetSetParam);
}

void fn_vGetFieldTypeFloat(struct tdstGetSetParam_* p_stGetSetParam)
{
    if (p_stGetSetParam->eType != E_vt_Float) {
        p_stGetSetParam->uDummy.xValue = p_stGetSetParam->uDummy.lValue;
        p_stGetSetParam->eType = E_vt_Float;
    }
}

void fn_vGetFieldTypeInteger(struct tdstGetSetParam_* p_stGetSetParam)
{
    if (p_stGetSetParam->eType == E_vt_Float) {
        p_stGetSetParam->uDummy.lValue = MTH_M_xRealToLong(p_stGetSetParam->uDummy.xValue);
        p_stGetSetParam->eType = E_vt_Integer;
    }
}

void fn_vGetFieldType0To255(struct tdstGetSetParam_* p_stGetSetParam)
{
    if (p_stGetSetParam->eType == E_vt_Float) {
        p_stGetSetParam->uDummy.lValue = MTH_M_xRealToLong(p_stGetSetParam->uDummy.xValue); p_stGetSetParam->eType = E_vt_Integer;
    }
}
