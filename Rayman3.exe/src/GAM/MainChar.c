#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "IPT.h"
#include "MEC.h"
#include "SCT.h"

void MC_fn_vSetCharacterInMainCharacterNode(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter)
{
    hMainCharNode->hCharacter = hCharacter;
}

struct HIE_tdstSuperObject_* MC_fn_hGetCharacterInMainCharacterNode(struct tdstNodeMainCharacter_* hMainCharNode)
{
    return hMainCharNode->hCharacter;
}

struct tdstNodeMainCharacter_* MC_fn_hGetFirstMainCharNode(void)
{
    return g_stEngineStructure.hMainCharacterList.hFirstElementDyn;
}

struct tdstNodeMainCharacter_* MC_fn_hGetNextMainCharNode(struct tdstNodeMainCharacter_* hMainCharNode)
{
    return hMainCharNode->hNextBrotherDyn;
}

void MC_fn_vSetNewMainCharacter(struct tdstNodeMainCharacter_* hMainCharNode, struct HIE_tdstSuperObject_* hCharacter)
{
    hMainCharNode->hNewCharacterForTheNextFrame = hCharacter;
}

struct HIE_tdstSuperObject_* MC_fn_hGetNewMainCharacter(struct tdstNodeMainCharacter_* hMainCharNode)
{
    return hMainCharNode->hNewCharacterForTheNextFrame;
}

int fn_bGetVectorFromPhonem(struct MTH3D_tdstVector_* p_stVector, char cPhonem, struct tdstFamilyList_* p_stFamily)
{
    unsigned int i;
    char* pc;
    int iIndex;

    for (i = 0; i < p_stFamily->ulNumberLipSynchValues; i++)
    {
        if (p_stFamily->ax_stLipsSynchValues[i].cCode == cPhonem)
        {
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 4;
            p_stVector->xX = ((float*)pc)[iIndex = i * 4];
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 8;
            p_stVector->xY = ((float*)pc)[iIndex = i * 4];
            pc = (char*)p_stFamily->ax_stLipsSynchValues;
            pc = pc + 12;
            p_stVector->xZ = ((float*)pc)[iIndex = i * 4];
            return 1;
        }
    }

    p_stVector->xX = 1.0f;
    p_stVector->xY = 1.0f;
    p_stVector->xZ = 1.0f;

    if (cPhonem == 0x32)
    {
        SND_fn_vResetLastMarker();
        return 0;
    }

    return 1;
}
