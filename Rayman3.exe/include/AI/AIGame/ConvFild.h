#ifndef __AI_AIGAME_CONVFILD_H__
#define __AI_AIGAME_CONVFILD_H__

#include "AI/AIGame/EnumFild.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

unsigned char (*fn_p_fn_pGetFieldGetFunctionPtr(enum tdeFieldId_ eFieldId))(struct HIE_tdstSuperObject_*, struct tdstGetSetParam_*);
enum tdeFieldTypeId_ fn_eGetEngineFieldType(enum tdeFieldId_ eFieldId);
void (*fn_p_fn_pGetFieldTypeGetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*);

#endif
