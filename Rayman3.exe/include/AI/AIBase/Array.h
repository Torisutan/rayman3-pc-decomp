#ifndef __AI_AIBASE_ARRAY_H__
#define __AI_AIBASE_ARRAY_H__

#include "AI/AIBase/GSParam.h"
#include "AI/AIGame/EnumVar.h"

struct tdstArray_ {
    enum tdeDsgVarTypeId_ eType;
    unsigned char ucMaxSize;
    union tduGetSetParamForNode_ d_ArrayElement[255];
};

#endif
