#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "FMN.h"
#include "GAM.h"
#include "IPT.h"
#include "ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"

float fn_xGetActionParamxValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    return p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].xValue;
}

void fn_vSetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, int lValue)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue = lValue;
}

int fn_lGetActionParamlValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstActionTable_* p_stActionTable;
    p_stActionTable = (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel ? p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence : p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex)->p_stActionTable;
    return p_stActionTable->p_stEntry[p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].lValue;
}

void fn_vSetActionParamStateValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstState_* hState)
{
    struct tdstIntelligence_* p_stIntelligence;

    if (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel)
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence;
    else
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex;
    p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].tdxstHandleToState = hState;
}

struct tdstState_* fn_xGetActionParamStateValue(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstIntelligence_* p_stIntelligence;

    if (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel)
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence;
    else
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex;
    return p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].tdxstHandleToState;
}

void fn_vSetActionParamp_stVertex(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso, struct MTH3D_tdstVector_* p_stVertex)
{
    struct tdstIntelligence_* p_stIntelligence;

    if (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel)
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence;
    else
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex;
    *(int*)&p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].stVectorValue.xX = *(int*)&p_stVertex->xX; *(int*)&p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].stVectorValue.xY = *(int*)&p_stVertex->xY; *(int*)&p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].stVectorValue.xZ = *(int*)&p_stVertex->xZ;
}

struct MTH3D_tdstVector_* fn_p_stGetActionParamp_stVertex(unsigned char ucN, struct HIE_tdstSuperObject_* p_SuperObjPerso)
{
    struct tdstIntelligence_* p_stIntelligence;

    if (p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->bDoingIntel)
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stIntelligence;
    else
        p_stIntelligence = p_SuperObjPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stReflex;
    return &p_stIntelligence->p_stActionTable->p_stEntry[p_stIntelligence->p_stActionTable->ucCurrentEntry].stActionParam.a_uParam[ucN].stVectorValue;
}
