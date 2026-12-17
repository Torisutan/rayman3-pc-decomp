#ifndef __GAM_ZEMEM_H__
#define __GAM_ZEMEM_H__

struct COL_tdstCollideObject_;
struct HIE_tdstSuperObject_;

void fn_vFreeLevelAllowedMemory(void);
struct COL_tdstCollideObject_* fn_hIsThisZoneActive(struct HIE_tdstSuperObject_* _hCharacter, unsigned char _ucZoneType, unsigned char _ucZoneNumber);
void fn_vFreeTransitionAllocatedMemory(void);

#endif
