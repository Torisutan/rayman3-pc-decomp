#ifndef __GAM_TYPECAM_H__
#define __GAM_TYPECAM_H__

enum e_ucCameraStates_ {
    CAM_e_State_GoToOptimal = 0,
    CAM_e_State_GoToComputedOptimal = 1,
    CAM_e_State_FailureVisibility = 2,
    CAM_e_State_FailureVisibilityWithoutCut = 3,
    CAM_e_TempState_GhostMode = 4,
    CAM_e_TempState_ApexMode = 5,
};

enum e_ucListViewport_ {
    CAM_e_NoViewport = -1,
};

#endif
