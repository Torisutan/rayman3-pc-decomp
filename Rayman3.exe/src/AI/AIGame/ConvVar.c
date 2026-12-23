#include "AI.h"
#include "GAM.h"
#include "SCT.h"

struct tdstSaveTypeEntry_ {
    unsigned short eFlags;
};

struct tdstInitTypeEntry_ {
    enum tdeObjectTreeInit_ eFlags;
};

struct tdstDsgVarTypeTableEntry_ {
    enum tdeVariableType_ eVariableType;
    unsigned char (*p_fn_ucGetDsgVarFunction)(void*, unsigned char, struct tdstGetSetParam_*);
    unsigned char (*p_fn_ucSetDsgVarFunction)(void*, unsigned char, struct tdstGetSetParam_*);
};

static struct tdstDsgVarTypeTableEntry_ a_stDsgVarTypeTable[35];

struct tdstSaveTypeEntry_ a_st_SaveTypeTable[3];

struct tdstInitTypeEntry_ a_st_InitTypeTable[4];

unsigned char (*fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId))(void*, unsigned char, struct tdstGetSetParam_*)
{
    return a_stDsgVarTypeTable[eDsgVarTypeId].p_fn_ucGetDsgVarFunction;
}

unsigned char (*fn_p_fn_pGetDsgVarSetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId))(void*, unsigned char, struct tdstGetSetParam_*)
{
    return a_stDsgVarTypeTable[eDsgVarTypeId].p_fn_ucSetDsgVarFunction;
}

enum tdeVariableType_ fn_GetDsgVarType(enum tdeDsgVarTypeId_ eDsgVarTypeId)
{
    return a_stDsgVarTypeTable[eDsgVarTypeId].eVariableType;
}
