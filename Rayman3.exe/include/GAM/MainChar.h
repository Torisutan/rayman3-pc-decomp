#ifndef __GAM_MAINCHAR_H__
#define __GAM_MAINCHAR_H__

struct HIE_tdstSuperObject_;
struct MTH3D_tdstVector_;
struct tdstFamilyList_;

struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn {
    struct tdstNodeMainCharacter_* hFirstElementDyn;
    struct tdstNodeMainCharacter_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstNodeMainCharacter_ {
    struct HIE_tdstSuperObject_* hNewCharacterForTheNextFrame;
    struct HIE_tdstSuperObject_* hCharacter;
    struct tdstNodeMainCharacter_* hNextBrotherDyn;
    struct tdstNodeMainCharacter_* hPrevBrotherDyn;
    struct LST2_tdstAnchorToMC_tdxHandleToMainCharacterNodeDyn* hFatherDyn;
};

struct HIE_tdstSuperObject_* MC_fn_hGetCharacterInMainCharacterNode(struct tdstNodeMainCharacter_* hMainCharNode);
struct tdstNodeMainCharacter_* MC_fn_hGetFirstMainCharNode(void);
struct HIE_tdstSuperObject_* MC_fn_hGetNewMainCharacter(struct tdstNodeMainCharacter_* hMainCharNode);
struct tdstNodeMainCharacter_* MC_fn_hGetNextMainCharNode(struct tdstNodeMainCharacter_* hMainCharNode);
void MC_fn_vSetCharacterInMainCharacterNode(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter);
void MC_fn_vSetNewMainCharacter(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter);
void SND_fn_vResetLastMarker(void);
int fn_bGetVectorFromPhonem(struct MTH3D_tdstVector_* p_stVector, char cPhonem, struct tdstFamilyList_* p_stFamily);
unsigned char MC_fn_ucIsCharacterInMainCharacterList(struct HIE_tdstSuperObject_* hCharacter);

#endif
