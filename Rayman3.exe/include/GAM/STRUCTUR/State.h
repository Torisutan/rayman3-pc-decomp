#ifndef __GAM_STRUCTUR_STATE_H__
#define __GAM_STRUCTUR_STATE_H__

struct tdstAnim3d_;

struct LST2_tdstAnchorTotdxHandleToProhibitOpt {
    struct tdstProhibit_* hFirstElementSLk;
    struct tdstProhibit_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct LST2_tdstAnchorTotdxHandleToTransitionOpt {
    struct tdstTransition_* hFirstElementSLk;
    struct tdstTransition_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct tdstProhibit_ {
    struct tdstProhibit_* hNextBrotherSLk;
    struct tdstState_* h_ProhibitedState;
};

struct tdstState_ {
    struct tdstState_* hNextBrotherSLk;
    struct tdstAnim3d_* p_stAnim;
    struct LST2_tdstAnchorTotdxHandleToTransitionOpt hForTransitionArray;
    struct LST2_tdstAnchorTotdxHandleToProhibitOpt hForProhibitArray;
    struct tdstState_* h_NextState;
    int h_LinkedMechanicsIdCard;
    int szLevelList;
    int szAnimationSectionName;
    unsigned char ucRepeatAnimation;
    signed char scSpeedAnim;
    unsigned char ucTransitionStatusFlag;
    unsigned char ucCustomBits;
};

struct tdstTransition_ {
    struct tdstTransition_* hNextBrotherSLk;
    struct tdstState_* h_TargetState;
    struct tdstState_* h_StateToGo;
    unsigned char ucLinkingType;
};

struct tdstState_* fn_hGetNextStateInState(struct tdstState_* h_State);
int fn_hGetStateMechanicsIdCard(struct tdstState_* h_State);
struct tdstState_* fn_hGetStateToGoInTransition(struct tdstTransition_* h_Transition);
int fn_hIfExistProhibitedState(struct tdstState_* h_State, struct tdstState_* h_TargetState);
struct tdstTransition_* fn_hIfExistTransitionalWithTargetState(struct tdstState_* h_State, struct tdstState_* h_TargetState);
signed char fn_scGetSpeedInState(struct tdstState_* h_State);
unsigned char fn_ucGetLinkingTypeInTransition(struct tdstTransition_* h_Transition);
unsigned char fn_ucGetStateCustomBits(struct tdstState_* h_State);
void fn_vSetAnimInState(struct tdstState_* h_State, struct tdstAnim3d_* p_stAnim);
void fn_vSetNextStateInState(struct tdstState_* h_State, struct tdstState_* h_NextState);
void fn_vSetRepeatAnimationInState(struct tdstState_* h_State, unsigned char ucRepeatAnimation);
void fn_vSetSpeedInState(struct tdstState_* h_State, signed char scSpeedAnim);
struct tdstAnim3d_* fn_p_stGetAnimInState(struct tdstState_* h_State);

#define C_ucProhibitedState   1

#endif
