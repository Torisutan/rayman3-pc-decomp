#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "MAT.h"
#include "COL.h"
#include "ERM.h"
#include "FIL.h"
#include "GEO.h"
#include "TMR.h"
#include "GMT.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "PLD.h"
#include "SVG.h"
#include "ago.h"

struct tdstAlwaysActiveCharacter_* fn_hGetFirstAlwaysActiveCharNode(void);
struct tdstAlwaysActiveCharacter_* fn_hGetNextAlwaysActiveCharNode(struct tdstAlwaysActiveCharacter_* hCharNode, unsigned char bTestDynamicAlwaysActive);


static __inline unsigned char fn_bStandardGameIsAlwaysActive(struct tdstStandardGame_* h_StdGame)
{
    return (unsigned char)(h_StdGame->ucMiscFlags & GAM_C_AlwaysActive ? 1 : 0);
}

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterList(struct HIE_tdstSuperObject_* hCharacter)
{
    return fn_bStandardGameIsAlwaysActive(hCharacter->hLinkedObject.p_stCharacter->h_StandardGame);
}

ACP_tdxBool fn_bGetIfCharacterIsInAlwaysActiveCharacterListAndDynamicallyActived(struct HIE_tdstSuperObject_* hCharacter)
{
    struct tdstAlwaysActiveCharacter_ *hCharNode;
    ACP_tdxBool bReturn;

    bReturn = FALSE;
    if (fn_bStandardGameIsAlwaysActive(M_GetMSHandle(hCharacter,StandardGame)))
    {
        for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        {
            if (hCharNode->hAlwActSuperObject == hCharacter && hCharNode->bDynamicAlwaysActive == 1)
                bReturn = TRUE;
        }
    }
    return bReturn;
}

struct tdstAlwaysActiveCharacter_* fn_hGetFirstAlwaysActiveCharNode(void)
{
    return g_stEngineStructure.hAlwaysActiveCharactersList.hFirstElementDyn;
}

struct tdstAlwaysActiveCharacter_* fn_hGetNextAlwaysActiveCharNode(struct tdstAlwaysActiveCharacter_* hCharNode, unsigned char bTestDynamicAlwaysActive)
{
    struct tdstAlwaysActiveCharacter_* hNextCharNode;

    hNextCharNode = hCharNode->hNextBrotherDyn;
    if (bTestDynamicAlwaysActive)
        while (hNextCharNode && !hNextCharNode->bDynamicAlwaysActive)
            hNextCharNode = hNextCharNode->hNextBrotherDyn;
    return hNextCharNode;
}

void fn_vChangeDynamicAlwaysActiveState(struct HIE_tdstSuperObject_* hCharacter, unsigned char bNewState)
{
    struct tdstAlwaysActiveCharacter_ *hCharNode;
    unsigned char bFound;

    bFound = 0;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
    {
        if (hCharNode->hAlwActSuperObject == hCharacter)
        {
            bFound = 1;
            hCharNode->bDynamicAlwaysActive = bNewState;
        }
    }
    if (!bFound)
        M_GameInformationError(E_uwGameScriptCallBackDescriptionUnknownAction);
}

void fn_vReInitAllDynamicAlwaysActiveState(void)
{
    struct tdstAlwaysActiveCharacter_* hCharNode;

    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->bDynamicAlwaysActive = 1;
}

void fn_vReInitAllMiscFlagForAlwaysActiveState(void)
{
    struct tdstAlwaysActiveCharacter_* hCharNode;
    for (hCharNode = fn_hGetFirstAlwaysActiveCharNode(); hCharNode; hCharNode = fn_hGetNextAlwaysActiveCharNode(hCharNode, 0))
        hCharNode->hAlwActSuperObject->hLinkedObject.p_stCharacter->h_StandardGame->ucMiscFlags |= 0x40;
}
