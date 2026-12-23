#ifndef __GAM_PLAYANIM_PLAYEVTS_H__
#define __GAM_PLAYANIM_PLAYEVTS_H__

struct HIE_tdstSuperObject_;
struct tdstAnim3d_;
struct tdstEvent_;
struct tdstState_;
struct tdstSubAnimInUse_;

extern unsigned short g_DEMO_AutoPlay;

void fn_vInitAllEvents(struct HIE_tdstSuperObject_* p_stSuperObject, unsigned short uwFirstFrame);
struct tdstEvent_* fn_p_GetEventsAddress(struct tdstAnim3d_* _p_stAnim3d);
unsigned char GAM_fn_ucGetFirstCallOfEvent(struct tdstEvent_* _p_stEvent);
unsigned char GAM_fn_ucGetTypeOfEvent(struct tdstEvent_* _p_stEvent);
unsigned char PLA_bCheckDistForMorph(struct HIE_tdstSuperObject_* p_stActorSO);
unsigned short fn_uwGetNbEngineFrameSinceLastMechEvent(struct HIE_tdstSuperObject_* p_stSuperObject);
void fn_vDesInitAllEvents(struct HIE_tdstSuperObject_* p_stSuperObject, struct tdstState_* hNextState, int bStopEvents);
void fn_vDesInitAllSubEvents(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vInitAllSubEvents(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vPlayEvent(struct tdstEvent_* p_stEvent, unsigned char iMode, struct HIE_tdstSuperObject_* p_stSuperObject);
void fn_vPlayEventsSinceLastOneNoLoop(struct HIE_tdstSuperObject_* p_stSuperObject);
void fn_vPlayLastEventsBeforeRestart(struct HIE_tdstSuperObject_* p_stSuperObject);
void fn_vPlayLastSubEventsBeforeRestart(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vPlaySubEventsSinceLastOneNoLoop(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);

#define C_ucNormal  0
#define C_ucReverse 1

#endif
