#ifndef __IPT_IPT_KDEF_H__
#define __IPT_IPT_KDEF_H__

#include "AI/AIGame/EnumFild.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

struct IPT_tdstConvertValue_ {
    short swAZERTYKeyValue;
    short swQWERTYKeyValue;
};

struct IPT_tdstScriptValue_ {
    int zsKeyName;
    short swKeyValue;
};

unsigned char (*fn_p_fn_pGetFieldGetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);

#endif
