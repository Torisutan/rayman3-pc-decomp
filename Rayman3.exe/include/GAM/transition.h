#ifndef __GAM_TRANSITION_H__
#define __GAM_TRANSITION_H__

struct HIE_tdstSuperObject_;
struct tdstEngineObject_;
struct tdstGraphChainedListNode_;

enum GAM_eLoadingMode {
    GAM_eFixLoading = 0,
    GAM_eLevelLoading = 1,
    GAM_eTransitionLoading = 2,
};

extern unsigned char g_bLevelHasTransitionMemory;
extern unsigned char g_bLevelHadTransitionMemory;
extern unsigned char g_bDoTransition;
extern unsigned char g_bEngineCallOneTrameWhileLoading;
extern unsigned char g_bLoadInProgress;
extern unsigned char g_bLoadingIsFinished;
extern unsigned char g_bTransitionInProgress;
extern unsigned char g_bTransitionIsRunning;
extern int g_lTransitionBloc;
extern struct tdstGraphChainedListNode_* g_p_stCurrentGraphNode;
extern int g_xTransitionSector;
extern unsigned char ucCurrentNormalMemoryBlockBeforePlayingOneTrame;
extern unsigned char ucCurrentTempMemoryBlockBeforePlayingOneTrame;

extern void GLI_vCleanAllSpecificData(void);
extern void PS2_fn_vFlipThreadsPriority(void);
extern void PS2_fn_vTriggerTransitionOn(void);
unsigned char fn_bIsLoadInProgress(void);
unsigned char fn_bIsTransitionInProgress(void);
unsigned char fn_bLevelHadTransitionMemory(void);
unsigned char fn_bLevelHasTransitionMemory(void);
unsigned char fn_bScriptTransitionDeallocationCondition(void);
int fn_lGetTransitionBloc(void);
void fn_vBbInit(void);
void fn_vBeginTransition(void);
void fn_vEndTransition(void);
void fn_vInitTransitionHierarchy(void);
void fn_vPlugMicroOnSO(struct HIE_tdstSuperObject_* hSO);
void fn_vPushAllocModeAccordingToEngineObject(struct tdstEngineObject_* p_stObject);
void fn_vPushAllocModeAccordingToObject(void* _p_stSuperObject);
void fn_vSetDoTransition(unsigned char bValue);
void fn_vSetLevelHasTransitionMemory(unsigned char bValue);
void fn_vSetTransitionBloc(int lBloc);
void fn_vStopTransition(void);

#endif
