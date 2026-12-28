#include "AI.h"
#include "SCT.h"

struct tdstFieldTypeEntry_ {
    enum tdeVariableType_ eType;
    void (*fn_p_fn_vGetTypeFunction)(struct tdstGetSetParam_*);
    void (*fn_p_fn_vSetTypeFunction)(struct tdstGetSetParam_*);
};

struct tdstFieldEntry_ {
    enum tdeFieldTypeId_ eType;
    unsigned char (*p_fn_cGetFieldFunction)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
    unsigned char (*p_fn_cSetFieldFunction)(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
};

struct tdstFieldEntry_ a_stFieldTable[eNbField] =
{
    { eFieldType_Vector, fn_ucGetFieldPosition, fn_ucSetFieldDefaultFunction },
    { eFieldType_Vector, fn_ucGetFieldOrientation, fn_ucSetFieldDefaultFunction },
    { eFieldType_Vector, fn_ucGetFieldSpeed, fn_ucSetFieldDefaultFunction },
    { eFieldType_Float, fn_ucGetFieldNormSpeed, fn_ucSetFieldDefaultFunction },
    { eFieldType_Vector, fn_ucGetFieldAbsoluteAxisX, fn_ucSetFieldDefaultFunction },
    { eFieldType_Vector, fn_ucGetFieldAbsoluteAxisY, fn_ucSetFieldDefaultFunction },
    { eFieldType_Vector, fn_ucGetFieldAbsoluteAxisZ, fn_ucSetFieldDefaultFunction },
    { eFieldType_Comport, fn_ucGetFieldPrevComportIntell, fn_ucSetFieldDefaultFunction },
    { eFieldType_Comport, fn_ucGetFieldPrevComportReflex, fn_ucSetFieldDefaultFunction },
    { eFieldType_Float, fn_ucGetFieldShadowScaleX, fn_ucSetFieldShadowScaleX },
    { eFieldType_Float, fn_ucGetFieldShadowScaleY, fn_ucSetFieldShadowScaleY },
    { eFieldType_Vector, fn_ucGetFieldPadGlobalVector, fn_ucSetFieldPadGlobalVector },
    { eFieldType_Integer, fn_ucGetFieldPadHorizontalAxis, fn_ucSetFieldPadHorizontalAxis },
    { eFieldType_Integer, fn_ucGetFieldPadVerticalAxis, fn_ucSetFieldPadVerticalAxis },
    { eFieldType_Float, fn_ucGetFieldPadAnalogForce, fn_ucSetFieldPadAnalogForce },
    { eFieldType_Float, fn_ucGetFieldPadTrueAnalogForce, fn_ucSetFieldPadTrueAnalogForce },
    { eFieldType_Float, fn_ucGetFieldPadRotationAngle, fn_ucSetFieldPadRotationAngle },
    { eFieldType_Integer, fn_ucGetFieldPadSector, fn_ucSetFieldPadSector },
    { eFieldType_Integer, fn_ucGetFieldSystemDate, fn_ucSetFieldSystemDate },
    { eFieldType_Integer, fn_ucGetFieldSystemTime, fn_ucSetFieldSystemTime },
};

struct tdstFieldTypeEntry_ a_stFieldTypeTable[eNbFieldType] =
{
    { E_vt_Integer, fn_vGetFieldTypeInteger, fn_vSetFieldTypeInteger },
    { E_vt_Float, fn_vGetFieldTypeFloat, fn_vSetFieldTypeFloat },
    { E_vt_Vector, fn_vGetFieldTypeVector, fn_vSetFieldTypeVector },
    { E_vt_Comport, fn_vGetFieldTypeComport, fn_vSetFieldTypeComport },
    { E_vt_0To255, fn_vGetFieldType0To255, fn_vSetFieldType0To255 },
};

void (*fn_p_fn_pGetFieldTypeGetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*)
{
    return a_stFieldTypeTable[eFieldTypeId].fn_p_fn_vGetTypeFunction;
}

void (*fn_p_fn_pGetFieldTypeSetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*)
{
    return a_stFieldTypeTable[eFieldTypeId].fn_p_fn_vSetTypeFunction;
}

enum tdeFieldTypeId_ fn_eGetEngineFieldType(enum tdeFieldId_ eFieldId)
{
    return a_stFieldTable[eFieldId].eType;
}

unsigned char (*fn_p_fn_pGetFieldGetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*)
{
    return a_stFieldTable[eFieldId].p_fn_cGetFieldFunction;
}

unsigned char (*fn_p_fn_pGetFieldSetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*)
{
    return a_stFieldTable[eFieldId].p_fn_cSetFieldFunction;
}
