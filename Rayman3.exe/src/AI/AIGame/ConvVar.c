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

static struct tdstDsgVarTypeTableEntry_ a_stDsgVarTypeTable[eNbDsgVarType] =
{
    { E_vt_Boolean, fn_ucGetDsgVarBoolean, fn_ucSetDsgVarBoolean },
    { E_vt__128To127, fn_ucGetDsgVar_128To127, fn_ucSetDsgVar_128To127 },
    { E_vt_0To255, fn_ucGetDsgVar0To255, fn_ucSetDsgVar0To255 },
    { E_vt__32768To32767, fn_ucGetDsgVar_32768To32767, fn_ucSetDsgVar_32768To32767 },
    { E_vt_0To65535, fn_ucGetDsgVar0To65535, fn_ucSetDsgVar0To65535 },
    { E_vt_Integer, fn_ucGetDsgVarInteger, fn_ucSetDsgVarInteger },
    { E_vt_PositiveInteger, fn_ucGetDsgVarPositiveInteger, fn_ucSetDsgVarPositiveInteger },
    { E_vt_Float, fn_ucGetDsgVarFloat, fn_ucSetDsgVarFloat },
    { E_vt_Vector, fn_ucGetDsgVarVector, fn_ucSetDsgVarVector },
    { E_vt_List, fn_ucGetDsgVarList, fn_ucSetDsgVarList },
    { E_vt_Comport, fn_ucGetDsgVarComport, fn_ucSetDsgVarComport },
    { E_vt_Action, fn_ucGetDsgVarAction, fn_ucSetDsgVarAction },
    { E_vt_Caps, fn_ucGetDsgVarCaps, fn_ucSetDsgVarCaps },
    { E_vt_Button, fn_ucGetDsgVarInput, fn_ucSetDsgVarInput },
    { E_vt_SoundEvent, fn_ucGetDsgVarSoundEvent, fn_ucSetDsgVarSoundEvent },
    { E_vt_Light, fn_ucGetDsgVarLight, fn_ucSetDsgVarLight },
    { E_vt_GameMaterial, fn_ucGetDsgVarGameMaterial, fn_ucSetDsgVarGameMaterial },
    { E_vt_VisualMaterial, fn_ucGetDsgVarVisualMaterial, fn_ucSetDsgVarVisualMaterial },
    { E_vt_Perso, fn_ucGetDsgVarPerso, fn_ucSetDsgVarPerso },
    { E_vt_WayPoint, fn_ucGetDsgVarWayPoint, fn_ucSetDsgVarWayPoint },
    { E_vt_Graph, fn_ucGetDsgVarGraph, fn_ucSetDsgVarGraph },
    { E_vt_Text, fn_ucGetDsgVarText, fn_ucSetDsgVarText },
    { E_vt_SuperObject, fn_ucGetDsgVarSuperObject, fn_ucSetDsgVarSuperObject },
    { E_vt_SOLinks, fn_ucGetDsgVarSOLinks, fn_ucSetDsgVarSOLinks },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
    { E_vt_Array, fn_ucGetDsgVarArray, fn_ucSetDsgVarArray },
};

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
