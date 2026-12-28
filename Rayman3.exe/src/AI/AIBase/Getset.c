#include "AI.h"
#include "IPT.h"
#include "MTH.h"
#include "AI/AIGame/Specif/AITools.h"

typedef unsigned char (*tdp_fn_cGetFunctionPtr)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_ *);
typedef void (*tdp_fn_vGetTypeFunctionPtr)(struct tdstGetSetParam_ *);

void fn_vSetFieldTypeFloat(struct tdstGetSetParam_* p_stGetSetParam)
{
    if (p_stGetSetParam->eType != E_vt_Float) {
        p_stGetSetParam->uDummy.xValue = p_stGetSetParam->uDummy.lValue;
        p_stGetSetParam->eType = E_vt_Float;
    }
}

void fn_vSetFieldTypeVector(struct tdstGetSetParam_* p_stGetSetParam)
{
}

void fn_vSetFieldTypeComport(struct tdstGetSetParam_* p_stGetSetParam)
{
}

void fn_vSetFieldTypeInteger(struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
}

unsigned int fn_ulSizeOfDsgVar(enum tdeDsgVarTypeId_ eDsgVarTypeId, unsigned char ucNbElt)
{
    switch (eDsgVarTypeId) {
    case eDsgVarType_Caps: return 4;
    case eDsgVarType_Graph: return 4;
    case eDsgVarType_Boolean: return 1;
    case eDsgVarType__128To127: return 1;
    case eDsgVarType_0To255: return 1;
    case eDsgVarType__32768To32767: return 2;
    case eDsgVarType_0To65535: return 2;
    case eDsgVarType_Integer: return 4;
    case eDsgVarType_PositiveInteger: return 4;
    case eDsgVarType_Float: return 4;
    case eDsgVarType_WayPoint: return 4;
    case eDsgVarType_Perso: return 4;
    case eDsgVarType_Input: return 4;
    case eDsgVarType_SoundEvent: return 4;
    case eDsgVarType_Light: return 4;
    case eDsgVarType_SuperObject: return 4;
    case eDsgVarType_SOLinks: return 4;
    case eDsgVarType_Text: return 4;
    case eDsgVarType_List: return 8;
    case eDsgVarType_Vector: return 12;
    case eDsgVarType_Action: return 4;
    case eDsgVarType_Comport: return 4;
    case eDsgVarType_GameMaterial: return 4;
    case eDsgVarType_VisualMaterial: return 4;
    case eDsgVarType_VectorArray:
        return (unsigned int)ucNbElt * 12 + 8;
    case eDsgVarType_IntegerArray:
    case eDsgVarType_FloatArray:
    case eDsgVarType_PersoArray:
    case eDsgVarType_WayPointArray:
    case eDsgVarType_GraphArray:
    case eDsgVarType_TextArray:
    case eDsgVarType_SuperObjectArray:
    case eDsgVarType_SOLinksArray:
    case eDsgVarType_SoundEventArray:
    case eDsgVarType_VisualMatArray:
        return ((unsigned int)ucNbElt - 1) * 4 + 12;
    default:
        return 0;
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

void fn_vGetFieldTypeComport(struct tdstGetSetParam_* p_stGetSetParam)
{
}

void fn_vGetFieldTypeVector(struct tdstGetSetParam_* p_stGetSetParam)
{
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

unsigned char fn_ucGetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_ *hSuperObjPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
    enum tdeFieldTypeId_ eFieldType=fn_eGetEngineFieldType(eFieldId);
	tdp_fn_cGetFunctionPtr p_fn_cGetFieldFunction=fn_p_fn_pGetFieldGetFunctionPtr(eFieldId);
    tdp_fn_vGetTypeFunctionPtr p_fn_vGetFieldTypeFunction=fn_p_fn_pGetFieldTypeGetFunctionPtr(eFieldType);
    char                  ret                        = C_INVALID_SET;

    M_GetSetParam_Clear(p_stGetSetParam);

    ret = p_fn_cGetFieldFunction(hSuperObjPerso,p_stGetSetParam);

    if (ret == C_VALID_GET)
    {

        p_fn_vGetFieldTypeFunction(p_stGetSetParam);
    }
    return(ret);
}
