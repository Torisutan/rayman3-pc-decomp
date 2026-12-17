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
