#ifndef __IPO_IPO_RLI_H__
#define __IPO_IPO_RLI_H__

#include "ISI/ISI.h"

struct HIE_tdstSuperObject_;
struct PO_tdstPhysicalObject_;

struct IPO_tdstInstanciatedPhysicalObject_ {
    struct PO_tdstPhysicalObject_* _hPhysicalObject;
    void* _hCurrentRadiosity;
    void** a_hRadiosity;
    struct HIE_tdstSuperObject_* hPortalCamera;
    unsigned int ulLastTransitionID;
    float fLastRatioUsed;
};

extern char* IPO_g_a_szAdditionnalRLITables[10];
extern char IPO_g_cTransitionInProgress;
extern struct ISI_tdstColor_ IPO_g_tdstBlack;
extern char IPO_g_cBlockingTransitions;
extern char IPO_g_cChangeMode;
extern float IPO_g_fAddWantedRatio;
extern float IPO_g_fCurrentGlobalRatio;
extern float IPO_g_fCurrentIncrementRatio;
extern float IPO_g_fIncrementByMilliSecond;
extern float IPO_g_fPreviousGlobalRatio;
extern unsigned char IPO_g_ucCurrentRadiosityIndex;
extern unsigned char IPO_g_ucNextRadiosityIndex;
extern unsigned char IPO_g_ucNumberOfRLITables;
extern unsigned char IPO_g_ucRadiosityIndexToAdd;
extern unsigned char IPO_g_ucRadiosityIndexToReach;
extern unsigned int IPO_g_ulChangeDuration;
extern unsigned int IPO_g_ulCurrentTime;
extern unsigned int IPO_g_ulCurrentTransitionID;
extern struct HIE_tdstSuperObject_* gp_stActualWorld;

char IPO_fn_bRLITransitionInProgress(void);
struct PO_tdstPhysicalObject_* IPO_fn_hGetPhysicalObject(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject);
unsigned char IPO_fn_ucGetRLITableIndex(char* _szRLITableName);
void IPO_fn_vComputeRadiosity(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO);
void IPO_fn_vFrameEndForRLITables(void);
void IPO_fn_vFrameInitForRLITables(void);
__inline void IPO_fn_vInternalComputeRLI(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio);
void IPO_fn_vInternalComputeRLI_Add(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio, float _fPreviousRatio);
void IPO_fn_vInternalComputeRLI_Normal(struct IPO_tdstInstanciatedPhysicalObject_* _hIPO, float _fRatio);
void IPO_fn_vLevelReInitRLI(void);
void IPO_fn_vReInitIPO(struct HIE_tdstSuperObject_* _hSO);
void IPO_fn_vSetAddRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, float _fFinalRatio);
void IPO_fn_vSetChangeOfRLITable(char _cIndexToReach, unsigned int _ulChangeDuration, char _cIncrementOrJump);
void IPO_fn_vSetRLITransitionsBlocking(char _cBlocking);
void IPO_fn_vSetRadiosityFromIndex(struct IPO_tdstInstanciatedPhysicalObject_* _hInstanciatedPhysicalObject, char _cRadiosityIndex);
void IPO_fn_vUpdateAllIPOAfterTransition(struct HIE_tdstSuperObject_* _hSO);

#endif
