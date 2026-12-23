#ifndef __AI_AIBASE_ARRAY_H__
#define __AI_AIBASE_ARRAY_H__

#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumVar.h"

struct tdstArray_ {
    enum tdeDsgVarTypeId_ eType;
    unsigned char ucMaxSize;
    union tduGetSetParamForNode_ d_ArrayElement[255];
};

#define ARRAY_FACTOR 3
#define M_ARRAY_ELEMENT(array,n)	(&((array)->d_ArrayElement[(M_ARRAY_TYPE(array)==eDsgVarType_Vector)?ARRAY_FACTOR*n:n]))
#define M_ARRAY_SIZE(array)			((array)->ucMaxSize)
#define M_ARRAY_TYPE(array)			((array)->eType)

#endif
