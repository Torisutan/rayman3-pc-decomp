#ifndef __GAM_GAMEMAIN_H__
#define __GAM_GAMEMAIN_H__

struct HIE_tdstSuperObject_;

void GAM_vClearCop0Register24(void);
void DEMO_fn_vGetACompleteCharacterPosition(struct HIE_tdstSuperObject_* hSO);
void fn_vTreatCharactersInSector(struct HIE_tdstSuperObject_* hCharacter);

#endif
