#ifndef __AI_AIBASE_GETSET_H__
#define __AI_AIBASE_GETSET_H__

#include "AI/AIGame/EnumFild.h"

struct HIE_tdstSuperObject_;
struct tdstGetSetParam_;

unsigned char fn_ucGetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
unsigned char fn_ucSetFieldValue(enum tdeFieldId_ eFieldId, struct HIE_tdstSuperObject_* hSuperObjPerso, struct tdstGetSetParam_* p_stGetSetParam);
void fn_vGetFieldType0To255(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vGetFieldTypeFloat(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vGetFieldTypeInteger(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vSetFieldType0To255(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vSetFieldTypeFloat(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vSetFieldTypeInteger(struct tdstGetSetParam_* p_stGetSetParam);
void fn_vSetFieldTypeVector(struct tdstGetSetParam_* p_stGetSetParam);

#endif
