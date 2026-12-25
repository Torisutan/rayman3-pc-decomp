#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "ERM.h"
#include "GAM.h"
#include "IPT.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "HMU.h"
#include "AIMacros.h"

struct HIE_tdstSuperObject_* fn_p_stGetPersoInList(struct tdstList_* p_List, unsigned char ucPosition);

static __inline struct HIE_tdstSuperObject_* fn_p_stGetPersoInListInline(struct tdstList_* p_List, unsigned char ucPosition)
{
    struct HIE_tdstSuperObject_* pNull;

    if (p_List->ucNbElt == 0)
    {
        pNull = NULL;
        return pNull;
    }

    if ((ucPosition >= p_List->ucNbElt) && (ucPosition != 0xff))
        return NULL;

    if (ucPosition == 0xff)
        return p_List->p_hTabElt[p_List->ucNbElt - 1];
    else
        return p_List->p_hTabElt[ucPosition];
}

struct tdstNodeInterpret_* fn_p_stEvalSubRoutine(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue, struct tdstMacro_* p_stMacro)
{
    struct tdstNodeInterpret_* p_stTreeTmp;
    unsigned char ucIndTabAction;
    struct tdstNodeInterpret_* p_stTreeSave;
    unsigned char ucActionReturn;

    p_stTreeSave = g_p_stTreeMacro;
    g_p_stTreeMacro = p_stTree;
    g_ucIsInMacro++;

    ucIndTabAction = fn_ucIsRuleInActionTable(g_p_stIntelligence, g_ucNRule);
    if (ucIndTabAction >= g_p_stIntelligence->p_stActionTable->ucNbEntries)
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
    else if (fn_p_stGetTableAction(g_p_stIntelligence, ucIndTabAction) != g_p_stTreeMacro)
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;

    fn_p_stIntelligenceEvalTreeEngine(p_SuperObjPerso, p_stMacro->p_stCurrentTree->p_stNodeInterpret, p_stValue);
    ucActionReturn = p_stValue->uDummy.uParam.ucValue;
    g_ucIsInMacro--;

    if ((ucActionReturn & 0x10) == 0x10)
    {
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
        p_stValue->uDummy.uParam.lValue = 0;
        p_stValue->eType = 20;
        g_p_stTreeMacro = p_stTreeSave;
        return ++p_stTree;
    }

    if ((ucActionReturn & 8) == 8)
    {
        p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stMacro->p_stInitTree->p_stNodeInterpret;
        g_p_stTreeMacro = p_stTreeSave;
        return ++p_stTree;
    }

    ucIndTabAction = fn_ucIsRuleInActionTable(g_p_stIntelligence, g_ucNRule);
    if (ucIndTabAction < g_p_stIntelligence->p_stActionTable->ucNbEntries)
    {
        p_stTreeTmp = fn_p_stGetTableAction(g_p_stIntelligence, ucIndTabAction);
        if (p_stTreeTmp->eType != 41)
        {
            p_stMacro->p_stCurrentTree->p_stNodeInterpret = p_stTreeTmp;
            fn_vUnuseCurrentActionTableEntry(g_p_stIntelligence);
            fn_vUseCurrentActionTableEntry(g_p_stIntelligence, g_ucNRule, g_p_stTreeMacro);
        }
        g_p_stTreeMacro = p_stTreeSave;
    }
    return p_stTree;
}

void fn_vInsertPersoAtPositionInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso, unsigned char ucPosition)
{
    unsigned char ucI;

    ucPosition = (unsigned char)M_Min(p_List->ucNbElt + 1, ucPosition);

    if (p_List->ucNbElt < p_List->ucMaxSize)
    {
        for (ucI = p_List->ucNbElt; ucI > ucPosition; ucI--)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI - 1];
        p_List->p_hTabElt[ucPosition] = p_Perso;
        p_List->ucNbElt++;
    }
    else
        fn_vOnAIErm_M_UpdateLastError(14, NULL);
}

char fn_bFindPersoInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso)
{
    unsigned char ucPosition;

    if (p_List->ucNbElt == 0)
        return 0;

    for (ucPosition = 0; (ucPosition < p_List->ucNbElt) && (p_List->p_hTabElt[ucPosition] != p_Perso); ucPosition++) {};
    return (char)(ucPosition < p_List->ucNbElt);
}

char fn_bFindModelInList(struct tdstList_* p_List, struct AI_tdstAIModel_* _p_stModel)
{
    unsigned char ucPosition;

    if (p_List->ucNbElt == 0)
        return 0;

    for (ucPosition = 0; (ucPosition < p_List->ucNbElt) && (p_List->p_hTabElt[ucPosition]->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stAIModel != _p_stModel); ucPosition++) {};
    return (char)(ucPosition < p_List->ucNbElt);
}

char fn_bFindFamilyInList(struct tdstList_* p_List, struct tdstFamilyList_* hFamily)
{
    unsigned char ucPosition;

    if (p_List->ucNbElt == 0)
        return 0;

    for (ucPosition = 0; (ucPosition < p_List->ucNbElt) && (p_List->p_hTabElt[ucPosition]->hLinkedObject.p_stCharacter->h_3dData->h_Family != hFamily); ucPosition++) {};
    return (char)(ucPosition < p_List->ucNbElt);
}

char fn_bFindPersoAndDeleteInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso)
{
    unsigned char ucPosition;
    unsigned char ucI;

    for (ucPosition = 0; (ucPosition < p_List->ucNbElt) && (p_List->p_hTabElt[ucPosition] != p_Perso); ucPosition++)
        ;

    if (p_List->p_hTabElt[ucPosition] == p_Perso)
    {
        for (ucI = ucPosition; ucI <= p_List->ucNbElt - 2; ucI++)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI + 1];
        p_List->ucNbElt--;
        return 1;
    }
    return 0;
}

void fn_vDeletePersoAtPositionInList(struct tdstList_* p_List, unsigned char ucPosition)
{
    unsigned char ucI;

    if (ucPosition == 0xff)
        ucPosition = p_List->ucNbElt - 1;

    if (ucPosition <= p_List->ucNbElt - 1)
    {
        for (ucI = ucPosition; ucI <= p_List->ucNbElt - 2; ucI++)
            p_List->p_hTabElt[ucI] = p_List->p_hTabElt[ucI + 1];
        p_List->ucNbElt--;
    }
    else
        Erm_fn_v_UpdateLastError(67, g_ucAIModuleId, 0, 16, -1, 255, 255, NULL);
}

void fn_vSortListByFamily(struct tdstList_* p_List, struct tdstFamilyList_* hFamily)
{
    unsigned char ucI;
    unsigned char ucJ;
    struct HIE_tdstSuperObject_** p_hSupObjElt;
    struct HIE_tdstSuperObject_* hSupObjElt;

    ucJ = 0;
    p_hSupObjElt = (struct HIE_tdstSuperObject_**)HMU_fn_p_vMalloc(p_List->ucNbElt, 1);
    for (ucI = 0; ucI < p_List->ucNbElt; ucI++)
    {
        hSupObjElt = p_List->p_hTabElt[ucI];
        if (hSupObjElt->hLinkedObject.p_stCharacter->h_3dData->h_Family == hFamily)
            p_hSupObjElt[ucJ++] = hSupObjElt;
    }

    p_List->ucNbElt = 0;
    for (ucI = 0; ucI < ucJ; ucI++)
    {
        fn_vPutInList(p_List, p_hSupObjElt[ucI]);
    }

    HMU_fn_vFree((void**)&p_hSupObjElt, 1);
}

void fn_vSortListByModel(struct tdstList_* p_stList, struct AI_tdstAIModel_* _p_stModel)
{
    struct HIE_tdstSuperObject_* hPerso;
    unsigned char ucPos;
    struct HIE_tdstSuperObject_** p_hSupObjElt;
    unsigned char ucI;
    unsigned char ucJ;

    ucPos = 0;
    ucJ = 0;
    p_hSupObjElt = (struct HIE_tdstSuperObject_**)HMU_fn_p_vMalloc(p_stList->ucNbElt, 1);
    hPerso = fn_p_stGetPersoInList(p_stList, 0);
    while (hPerso != NULL)
    {
        if ((hPerso->hLinkedObject.p_stCharacter->h_Brain != NULL) && (hPerso->hLinkedObject.p_stCharacter->h_Brain->p_stMind->p_stAIModel == _p_stModel))
            p_hSupObjElt[ucJ++] = hPerso;
        ucPos++;
        hPerso = fn_p_stGetPersoInList(p_stList, ucPos);
    }

    p_stList->ucNbElt = 0;
    for (ucI = 0; ucI < ucJ; ucI++)
        fn_vPutInList(p_stList, p_hSupObjElt[ucI]);

    HMU_fn_vFree((void**)&p_hSupObjElt, 1);
}

void fn_vUnionList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC)
{
    unsigned char ucI, ucJ;
    struct HIE_tdstSuperObject_ *p_Perso;

    for (ucI = 0; ucI < p_ListB->ucNbElt; ucI++)
    {
        fn_vPutInList(p_ListA, p_ListB->p_hTabElt[ucI]);
    }

    for (ucI = 0; ucI < p_ListC->ucNbElt; ucI++){
        p_Perso = p_ListC->p_hTabElt[ucI];

        for (	ucJ=0;
        (ucJ< p_ListB->ucNbElt) && (p_ListB->p_hTabElt[ucJ] != p_Perso);
        ucJ++) {};
        if (p_ListB->p_hTabElt[ucJ] != p_Perso)
        {
            fn_vPutInList(p_ListA,p_Perso);
        }
    }
}

void fn_vInterList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC)
{
    unsigned char ucB, ucC;
    struct HIE_tdstSuperObject_ *p_Perso;

    for (ucB=0; ucB<p_ListB->ucNbElt; ucB++)
    {
        p_Perso = p_ListB->p_hTabElt[ucB];

        for (ucC=0; ucC<p_ListC->ucNbElt; ucC++)
        {
            if (p_ListC->p_hTabElt[ucC] == p_Perso)
            {
                fn_vPutInList(p_ListA,p_Perso);
                break;
            }
        }
    }
}

void fn_vDiffList(struct tdstList_* p_ListA, struct tdstList_* p_ListB, struct tdstList_* p_ListC)
{
    unsigned char ucB, ucC;
    struct HIE_tdstSuperObject_ *p_Perso;

    for (ucB=0; ucB<p_ListB->ucNbElt; ucB++)
    {
        p_Perso = p_ListB->p_hTabElt[ucB];
        for (	ucC=0;
        (ucC< p_ListC->ucNbElt) && (p_ListC->p_hTabElt[ucC] != p_Perso);
        ucC++) {};
        if (p_ListC->p_hTabElt[ucC] != p_Perso)
        {
            fn_vPutInList(p_ListA,p_Perso);
        }
    }
}

void fn_vAddList (struct tdstList_ *p_ListA, struct tdstList_ *p_ListB)
{
    unsigned char ucA, ucB, ucSizeA;
    struct HIE_tdstSuperObject_* hPerso;

    ucSizeA = p_ListA->ucNbElt;
    for (ucB = 0; ucB < p_ListB->ucNbElt; ucB++)
    {
        hPerso = p_ListB->p_hTabElt[ucB];

        for (ucA = 0; (ucA<ucSizeA) && p_ListA->p_hTabElt[ucA] != hPerso; ucA++) {};

        if (p_ListA->p_hTabElt[ucA] != hPerso)
        {
            fn_vPutInList(p_ListA,hPerso);
        }
    }
}

void fn_vAffectZddInList(struct tdstList_ *p_List, struct HIE_tdstSuperObject_* p_stPerso,
						 unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vGetAllObjectsInZdd(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}

void fn_vAffectZdeInList(struct tdstList_ *p_List, struct HIE_tdstSuperObject_* p_stPerso,
						 unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, GMT_tdxMask xMask)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vGetAllCharactersInContactWithThisZde(p_stPerso, ucModulOrCharact, (unsigned char)xZoneId, g_a_hPersoInZone, &uwNbDetectedPerso, (unsigned short) xMask);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}

void fn_vAffectTypeZdeWithTypeZdeInList(struct tdstList_ *p_List, struct HIE_tdstSuperObject_* p_stPerso, GMT_tdxMask xPersoMask, GMT_tdxMask xOthersMask)
{
    unsigned short uwI, uwNbDetectedPerso;
    M_ClearList(p_List);

    uwNbDetectedPerso = M_ucGetMaxSizeOfList(p_List);
    fn_vThisTypeVsThisType(p_stPerso,xPersoMask,xOthersMask,g_a_hPersoInZone,&uwNbDetectedPerso);

    for (uwI=0; uwI < uwNbDetectedPerso; uwI++)
        fn_vPutInList(p_List, g_a_hPersoInZone[uwI]);
}

unsigned char fn_ucAtLeastOnePersoInZdd(struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId)
{
    unsigned short uwNbDetectedPerso;
    uwNbDetectedPerso = 1;
    fn_vGetAllObjectsInZdd(p_stPerso, ucModulOrCharact, xZoneId, (struct HIE_tdstSuperObject_**)g_a_hPersoInZone, &uwNbDetectedPerso);
    return (unsigned char)(uwNbDetectedPerso != 0);
}

unsigned char fn_ucAtLeastOnePersoInZde(struct HIE_tdstSuperObject_* p_stPerso, unsigned char ucModulOrCharact, ACP_tdxIndex xZoneId, unsigned short xMask)
{
    unsigned short uwNbDetectedPerso;
    uwNbDetectedPerso = 1;
    fn_vGetAllCharactersInContactWithThisZde(p_stPerso, ucModulOrCharact, xZoneId, (struct HIE_tdstSuperObject_**)g_a_hPersoInZone, &uwNbDetectedPerso, xMask);
    return (unsigned char)(uwNbDetectedPerso != 0);
}

struct HIE_tdstSuperObject_* fn_p_stGetPersoInList(struct tdstList_* p_List, unsigned char ucPosition)
{
    struct HIE_tdstSuperObject_* pNull;
    int lOffset;

    if (p_List->ucNbElt == 0)
    {
        pNull = NULL;
        return pNull;
    }

    if ((ucPosition >= p_List->ucNbElt) && (ucPosition != 0xff))
        return NULL;

    if (ucPosition == 0xff)
        return *(struct HIE_tdstSuperObject_**)((int)p_List->p_hTabElt - 4 + (lOffset = p_List->ucNbElt * 4));
    else
        return p_List->p_hTabElt[ucPosition];
}

struct tdstNodeInterpret_ * fn_p_stListSelect(struct tdstList_ * p_List, char b_cInverse, struct tdstNodeInterpret_ *p_stTree)
{
    struct HIE_tdstSuperObject_* *p_p_stPerso;
    struct tdstList_ stWorkList;
    char b_cCondResult;
    struct tdstNodeInterpret_ * p_stTreeSv = p_stTree;
    struct tdstGetSetParam_ stParam;

    p_p_stPerso = p_List->p_hTabElt;
    stWorkList.ucNbElt = 0;
    while (p_p_stPerso < p_List->p_hTabElt + p_List->ucNbElt){

        p_stTree = fn_p_stEvalTree(*p_p_stPerso, p_stTreeSv, &stParam);
        b_cCondResult = (char) stParam.uDummy.uParam.lValue;

        if (b_cCondResult ^ b_cInverse)
            fn_vPutInList (&stWorkList, *p_p_stPerso);

        p_p_stPerso++;
    }

    memcpy (p_List, &stWorkList, sizeof (struct tdstList_) + stWorkList.ucNbElt * sizeof(struct HIE_tdstSuperObject_*));
    return (p_stTree);
}

struct tdstNodeInterpret_* fn_p_stListSort(struct tdstList_* p_List, unsigned char ucWantedNbElt, char b_cIncrease, struct tdstNodeInterpret_* p_stTree)
{
    struct HIE_tdstSuperObject_** p_p_stPerso;
    struct HIE_tdstSuperObject_* p_stPerso;
    unsigned char ucI;
    unsigned char ucJ;
    float* a_xCriteraResult;
    float* p_xCriteraResult;
    float xValue;
    unsigned char ucId;
    struct tdstNodeInterpret_* p_stTreeSv;
    struct tdstGetSetParam_ stParam;

    ucId = 0;
    p_stTreeSv = p_stTree;
    p_p_stPerso = p_List->p_hTabElt;
    a_xCriteraResult = (float*)HMU_fn_p_vMalloc(p_List->ucNbElt, 1);
    for (p_xCriteraResult = a_xCriteraResult; p_p_stPerso < p_List->p_hTabElt + p_List->ucNbElt; p_p_stPerso++, p_xCriteraResult++)
    {
        p_stTree = fn_p_stEvalTree(*p_p_stPerso, p_stTreeSv, &stParam);
        *p_xCriteraResult = (stParam.eType == 8) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    }

    if (b_cIncrease == 0)
    {
        xValue = -3.402822e38f;
        for (ucI = 0; (ucI < p_List->ucNbElt - 1) && (ucI < ucWantedNbElt); ucI++)
        {
            for (ucJ = ucI; ucJ < p_List->ucNbElt; ucJ++)
            {
                if (a_xCriteraResult[ucJ] > xValue)
                {
                    xValue = a_xCriteraResult[ucJ];
                    ucId = ucJ;
                }
            }
            a_xCriteraResult[ucId] = a_xCriteraResult[ucI];
            p_stPerso = p_List->p_hTabElt[ucId];
            p_List->p_hTabElt[ucId] = p_List->p_hTabElt[ucI];
            p_List->p_hTabElt[ucI] = p_stPerso;
        }
    }
    else
    {
        xValue = 3.402822e38f;
        for (ucI = 0; (ucI < p_List->ucNbElt - 1) && (ucI < ucWantedNbElt); ucI++)
        {
            for (ucJ = ucI; ucJ < p_List->ucNbElt; ucJ++)
            {
                if (a_xCriteraResult[ucJ] < xValue)
                {
                    xValue = a_xCriteraResult[ucJ];
                    ucId = ucJ;
                }
            }
            a_xCriteraResult[ucId] = a_xCriteraResult[ucI];
            p_stPerso = p_List->p_hTabElt[ucId];
            p_List->p_hTabElt[ucId] = p_List->p_hTabElt[ucI];
            p_List->p_hTabElt[ucI] = p_stPerso;
        }
    }

    p_List->ucNbElt = (p_List->ucNbElt > ucWantedNbElt) ? ucWantedNbElt : p_List->ucNbElt;
    HMU_fn_vFree((void**)&a_xCriteraResult, 1);
    return p_stTree;
}
