#ifndef __GAM_PLAYANIM_PLAYEVTS_H__
#define __GAM_PLAYANIM_PLAYEVTS_H__

struct HIE_tdstSuperObject_;
struct tdstSubAnimInUse_;

extern unsigned short g_DEMO_AutoPlay;

unsigned char PLA_bCheckDistForMorph(struct HIE_tdstSuperObject_* p_stActorSO);
void fn_vDesInitAllSubEvents(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vInitAllSubEvents(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vPlayLastSubEventsBeforeRestart(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);
void fn_vPlaySubEventsSinceLastOneNoLoop(struct HIE_tdstSuperObject_* _hCharacter, struct tdstSubAnimInUse_* hNewSubAnimInUse);

#endif
