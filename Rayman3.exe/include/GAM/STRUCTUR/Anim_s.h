#ifndef __GAM_STRUCTUR_ANIM_S_H__
#define __GAM_STRUCTUR_ANIM_S_H__

struct stMorphData {
    unsigned short uwChannelNumber;
    unsigned short uwFrameNumber;
    unsigned char ucNbTarget;
    unsigned char ucAlign[3];
    short a_xIndexTargetMT[10];
    unsigned char a_ucMorphingAmountMT[10];
};

struct tdstAnim3d_ {
    unsigned short uwNumberOfFrames;
    unsigned char ucFrameRate;
    unsigned char ucMaxNumberOfElements;
    struct tdstEvent_* d_stAnimEvent;
    struct stMorphData* d_stMorphDataArray;
    unsigned short uwNumOfA3dGENERAL;
    unsigned char ucNumberOfEvents;
    unsigned char ucFlagMergeAnim;
};

struct tdstEventInTable_ {
    int p_xEvent;
    unsigned char ucTypeOfEvent;
    unsigned char ucPriority;
    unsigned char ucFirstCall;
    unsigned char ucPeriod;
    unsigned int u32SemaphoreId;
};

struct tdstEvent_ {
    struct tdstEventInTable_* p_stfEventInTBL;
    unsigned short usEventNumberInTBL;
    unsigned short uwFrameNumber;
    unsigned short uwChannelNumber;
    unsigned short uwIsLocalized;
};

#endif
