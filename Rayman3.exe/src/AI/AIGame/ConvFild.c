#include "AI.h"
#include "IPT.h"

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

struct tdstFieldEntry_ a_stFieldTable[20];

struct tdstFieldTypeEntry_ a_stFieldTypeTable[5];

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
