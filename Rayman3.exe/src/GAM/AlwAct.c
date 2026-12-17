#include <stddef.h>
#include <stdio.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "IPT.h"
#include "SPO.h"
#include "SVG.h"
#include "ago.h"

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
