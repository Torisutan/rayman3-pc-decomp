#ifndef __GAM_STRUCTUR_ANIM_S_H__
#define __GAM_STRUCTUR_ANIM_S_H__

#include "GAM/PlayAnim/PlayAnim.h"

struct MTH3D_tdstMatrix_;
struct MTH3D_tdstVector_;
struct tdstElement3d_;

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

struct tdstCouple_ {
    unsigned short wChild;
    unsigned short wFather;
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

struct tdstPLA_Hierarchy_ {
    unsigned int ulNbOfCouples;
    struct tdstCouple_* d_stCouples;
};

struct tdstFrame3d_ {
    struct tdstElement3d_* p_stArrayOfElts3d;
    struct MTH3D_tdstMatrix_* p_stAngularSpeedMatrix;
    struct MTH3D_tdstVector_* p_stLinearSpeedVector;
    struct tdstPLA_Hierarchy_ stHierarchy;
    struct tdstPLA_Deformation_ stDeformation;
    struct tdstAnim3d_* p_stAnim;
    unsigned short uwFrameNumber;
    unsigned char ucMatrixUpdated;
    unsigned char ucCacheEntry;
};

#define C_ucEvent_User0		6
#define C_ucEvent_User7		13
#define C_ucGENERATE_EVENT		2
#define C_ucGENERIC_EVENT		3
#define C_ucNeverPlay     		255
#define C_ucSOUND_EVENT			0

#endif
