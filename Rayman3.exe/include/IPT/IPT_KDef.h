#ifndef __IPT_IPT_KDEF_H__
#define __IPT_IPT_KDEF_H__

#include "AI/AIGame/EnumVar.h"

struct tdstGetSetParam_;

struct IPT_tdstConvertValue_ {
    short swAZERTYKeyValue;
    short swQWERTYKeyValue;
};

struct IPT_tdstScriptValue_ {
    int zsKeyName;
    short swKeyValue;
};

unsigned char (*fn_p_fn_pGetDsgVarGetFunctionPtr(enum tdeDsgVarTypeId_ eDsgVarTypeId))(void*, unsigned char, struct tdstGetSetParam_*);

#endif
