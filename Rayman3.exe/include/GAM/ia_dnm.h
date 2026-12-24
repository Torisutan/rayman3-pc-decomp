#ifndef __GAM_IA_DNM_H__
#define __GAM_IA_DNM_H__

struct DNM_stDynamics;
struct DNM_stParsingDatas;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;

extern struct DNM_stDynamics* (*g_a_pfnDynamicFunction[2])(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float);

void fn_vGetScrollSpeedMatCollided(struct HIE_tdstSuperObject_* p_stSuperObj, struct MTH3D_tdstVector_* p_stVector, unsigned int ulObstacleType, int ulMTIndex);
void GAM_vClearCop0Register24Sync(void);
void InitArrayOfDynamicFunction(struct DNM_stDynamics* (**p_fnDynamicFunction)(struct DNM_stDynamics*, struct HIE_tdstSuperObject_*, struct DNM_stParsingDatas*, void*, float));
int fn_h_GetCurrentDNMIdCard(struct HIE_tdstSuperObject_* p_SuperObjPerso);
void fn_vMakeCharacterReact(struct HIE_tdstSuperObject_* p_stSuperObj);
void fn_vMakeCharacterThink(struct HIE_tdstSuperObject_* p_stSuperObj);
void fn_vTransferSpeedInformationPLA_DNM(struct HIE_tdstSuperObject_* p_SuperObjPerso, float xLastFrame);
struct HIE_tdstSuperObject_* fn_hSuperObjectGetLastCollidedCharacter(struct HIE_tdstSuperObject_* hCharacter);
void fn_vSuperObjectSetLastCollidedCharacter(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* _h_LastCollidedCharacter);

#endif
