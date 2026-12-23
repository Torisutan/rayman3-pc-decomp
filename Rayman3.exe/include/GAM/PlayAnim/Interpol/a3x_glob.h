#ifndef __GAM_PLAYANIM_INTERPOL_A3X_GLOB_H__
#define __GAM_PLAYANIM_INTERPOL_A3X_GLOB_H__

struct tdstA3dGENERAL_ {
    unsigned short uwAnimationSpeed;
    unsigned short uwNumberOfVectors;
    unsigned short uwNumberOfQuaternions;
    unsigned short uwNumberOfHierarchies;
    unsigned short uwNumberOfNTTO;
    unsigned short uwNumberOfSavedFrames;
    unsigned short uwNumberOfDeformations;
    unsigned short uwNumberOfChannels;
    unsigned short uwNumberOfFrames;
    unsigned int ulNumberOfKeyFrames;
    unsigned short uwNumberOfEvents;
    unsigned short uwNumOfFirstPosition;
    unsigned short uwStartFrame;
    unsigned short uwEndFrame;
    unsigned short uwFakeAnimSpeed;
    unsigned short uwFlags;
    unsigned short uwNumOfAnimationTranslationOffset;
    unsigned short uwNumOfAnimationRotationOffset;
    unsigned short uwNumberOfMorphData;
    unsigned short uwNumOfFirstVector;
    unsigned short uwNumOfFirstQuaternion;
    unsigned short uwNumOfFirstHierarchy;
    unsigned short uwNumOfFirstNTTO;
    unsigned short uwNumOfFirstDeformation;
    unsigned short uwNumOfFirstOnlyFrame;
    unsigned short uwNumOfFirstChannel;
    unsigned short uwNumOfFirstEvent;
    unsigned short uwNumOfFirstMorphData;
};

struct tdstChannel_ {
    unsigned short uwNumberOfKeys;
    unsigned short uwChannelNumber;
    unsigned short uwNumOfLocalPivotPos;
    unsigned short uwNumOfFirstFrame;
    unsigned int ulNumOfFirstFrameKF;
    unsigned int ulNumOfFirstKeyFrame;
};

struct tdstHierarchy_ {
    unsigned short uwChild;
    unsigned short uwFather;
};

struct tdstKeyFrame_ {
    unsigned short uwFrameNumber;
    unsigned short uwMask;
    unsigned short uwNumOfQuatOri;
    unsigned short uwNumOfQuatSca;
    unsigned short uwNumOfScaleValues;
    unsigned short uwNumOfPosition;
    short swInterpolationParameter;
};

struct tdstNTTO_ {
    unsigned short uwTypeOfObject;
    unsigned short ucNumberInTable;
    unsigned char ucTransparency;
};

struct tdstOnlyFrame_ {
    unsigned short uwNumOfAngularSpeedQuat;
    unsigned short uwNumOfSpeedVector;
    unsigned short uwHierarchyNbCouples;
    unsigned short uwNumOfFirstHierarchyCouple;
    unsigned short uwDeformationNb;
    unsigned short uwNumOfFirstDeformation;
    unsigned short uwNumOfSavedFrame;
};

struct tdstStackInfos_ {
    unsigned int ulPosAlloc;
    unsigned int ulStackPos;
    unsigned int ulMaxPos;
    unsigned int ulResetPos;
    unsigned int ulFamilyPos;
};

#define SEB_Invalid	0xFFFF

#endif
