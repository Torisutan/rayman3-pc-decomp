#ifndef __GAM_INITENG_H__
#define __GAM_INITENG_H__

#include "GAM/GameMenu2D/SoundMenu2D.h"

struct HIE_tdstSuperObject_;

extern unsigned char g_bFrozenWhenStart;
extern struct HIE_tdstSuperObject_* g_a_hSOCurrentMainSector[4];
extern union _SND_tduRefEvt g_stBeginMapSoundEvent;
extern int gp_lBeginMapSoundEventID;
extern short hDevice;
extern unsigned char g_bBeginMapSoundEventFlag;
extern int g_hLoadedSuperObjectRoot;

int GLD_bClearViewportWithChoice(short hDev, short hVP, short sChoice);
void GLI_fn_vInitInstantFadeIn(unsigned int ulNumberOfFrame);
void fn_vDesInitLevelLoop(void);
void fn_vFirstInitEngine(void);
void fn_vInitLevelLoop(void);
unsigned char EngineIsFrozen(void);
int GLD_bSetBackgroundColorForDevice(short hDevice, unsigned int crRGB);
void InitListOfCheapCharacterList(void);
void fn_vDesInitDeadLoop(void);
void fn_vInitDeadLoop(void);
void fn_vInitGameLoop(void);
void fn_vReinitTheMap(void);
void fn_vReinitTheStaticHierarchie(struct HIE_tdstSuperObject_* hSuperObject);
void fn_vLastDesinitEngine(void);

#endif
