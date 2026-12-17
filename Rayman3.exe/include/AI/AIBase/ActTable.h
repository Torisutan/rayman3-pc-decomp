#ifndef __AI_AIBASE_ACTTABLE_H__
#define __AI_AIBASE_ACTTABLE_H__

#include "AI/AIBase/ActParam.h"

struct tdstNodeInterpret_;

struct tdstActionTableEntry_ {
    struct tdstActionParam_ stActionParam;
    struct tdstNodeInterpret_* p_stNode;
    unsigned char bUsed;
    unsigned char ucNumRule;
    unsigned char bUseDefaultActionReturn;
    unsigned char ucNewActionReturn;
};

#endif
