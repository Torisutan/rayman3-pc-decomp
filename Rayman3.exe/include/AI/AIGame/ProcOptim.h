#ifndef __AI_AIGAME_PROCOPTIM_H__
#define __AI_AIGAME_PROCOPTIM_H__

struct GLI_tdstMaterial_;
struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstGetSetParam_;
struct tdstNodeInterpret_;

void ActivateCheapCharacter(unsigned int ulInd, unsigned int ulIndChar, unsigned char bActivate);
void AddCheapCharacter(unsigned int ulInd, struct MTH3D_tdstVector_* pPos);
void AddCheapCharacterListAura(unsigned int ulInd, struct GLI_tdstMaterial_* hVisualMaterial, struct MTH3D_tdstVector_* pSizeParam, float fTransparencyParam, float fTransparencyBlinkParam);
void HIE_fn_CleanAllListOfFakeInstanceToViewport(void);
void InitCheapCharacterList(unsigned int ulInd, unsigned int ulMax, struct HIE_tdstSuperObject_* pRefObj);
void InitListOfCheapCharacterList(void);
unsigned int TestPositionOfCheapCharacter(unsigned int ulIndList, struct HIE_tdstSuperObject_* hCharacter);
struct tdstNodeInterpret_* fn_p_stActivateCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stAddCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stCreateCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stGetCheapCharacter(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
struct tdstNodeInterpret_* fn_p_stResetCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterDistance(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterListAura(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterMode(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterOptions(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterPos(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterRefObj(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stSetCheapCharacterTimer(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree);
struct tdstNodeInterpret_* fn_p_stTestCheapCharacterList(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue);
int lCreateCheapCharacterList(unsigned int ulMax, struct HIE_tdstSuperObject_* pRefObj);

#endif
