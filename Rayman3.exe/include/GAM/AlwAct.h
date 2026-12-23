#ifndef __GAM_ALWACT_H__
#define __GAM_ALWACT_H__

#include "acp_base.h"

struct HIE_tdstSuperObject_;

struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn {
    struct tdstAlwaysActiveCharacter_* hFirstElementDyn;
    struct tdstAlwaysActiveCharacter_* hLastElementDyn;
    int lNumberOfElementsDyn;
};

struct tdstAlwaysActiveCharacter_ {
    struct tdstAlwaysActiveCharacter_* hNextBrotherDyn;
    struct tdstAlwaysActiveCharacter_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToAlwaysActiveCharacterNodeDyn* hFatherDyn;
    struct HIE_tdstSuperObject_* hAlwActSuperObject;
    unsigned char bDynamicAlwaysActive;
};

extern int GROS_ANTIBUG_DE_LA_MORT_QUI_TUE;

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(struct HIE_tdstSuperObject_* hCharacter);
unsigned char fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(struct HIE_tdstSuperObject_* hCharacter);
struct tdstAlwaysActiveCharacter_* fn_hGetFirstAlwaysActiveCharNode(void);
struct tdstAlwaysActiveCharacter_* fn_hGetNextAlwaysActiveCharNode(struct tdstAlwaysActiveCharacter_* hCharNode, unsigned char bTestDynamicAlwaysActive);
void fn_vChangeDynamicAlwaysActiveState(struct HIE_tdstSuperObject_* hCharacter, unsigned char bNewState);
void fn_vReInitAllDynamicAlwaysActiveState(void);
void fn_vReInitAllMiscFlagForAlwaysActiveState(void);
struct HIE_tdstSuperObject_* fn_hGetCharacterInAlwaysActiveCharacterNode(struct tdstAlwaysActiveCharacter_* hCharNode);

#endif
