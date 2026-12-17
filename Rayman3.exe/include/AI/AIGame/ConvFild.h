#ifndef __AI_AIGAME_CONVFILD_H__
#define __AI_AIGAME_CONVFILD_H__

#include "AI/AIGame/EnumFild.h"

struct tdstGetSetParam_;

enum tdeFieldTypeId_ fn_eGetEngineFieldType(enum tdeFieldId_ eFieldId);
void (*fn_p_fn_pGetFieldTypeGetFunctionPtr(enum tdeFieldTypeId_ eFieldTypeId))(struct tdstGetSetParam_*);

#endif
