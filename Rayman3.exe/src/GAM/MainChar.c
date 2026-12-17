#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "IPT.h"

void MC_fn_vSetCharacterInMainCharacterNode(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter)
{
    hMainCharNode->hCharacter = hCharacter;
}

struct tdstNodeMainCharacter_* MC_fn_hGetNextMainCharNode(struct tdstNodeMainCharacter_* hMainCharNode)
{
    return hMainCharNode->hNextBrotherDyn;
}

void MC_fn_vSetNewMainCharacter(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter)
{
    hMainCharNode->hNewCharacterForTheNextFrame = hCharacter;
}
