#include <stddef.h>
#include "AI.h"
#include "IPT.h"
#include "AIMacros.h"
#include "AI/AIBase/Specif/ActTable.h"

unsigned char g_ucAIModuleId = C_ucModuleNotInitialized;

void __cdecl fn_vReinitComport(struct tdstIntelligence_ *p_stIntelligence)
{
    (void) fn_ucChangeComportIntell(p_stIntelligence, (struct tdstComport_ *)M_GetNoComportInit(p_stIntelligence));
    M_GetPrevComport(p_stIntelligence) = M_GetCurrentComport(p_stIntelligence);
}

unsigned char fn_ucChangeComportIntell(struct tdstIntelligence_* p_stIntelligence, struct tdstComport_* p_stComport)
{
    p_stIntelligence->p_stPrevComport = p_stIntelligence->p_stCurrentComport;
    p_stIntelligence->p_stCurrentComport = p_stComport;
    fn_vInitActionTable(p_stIntelligence);
    if (p_stComport->p_stSchedule == NULL)
        p_stIntelligence->p_stCurrentSchedule = NULL;
    else
        p_stIntelligence->p_stCurrentSchedule = p_stComport->p_stSchedule->p_stNodeInterpret;
    return 1;
}

unsigned char fn_ucGetTreeNbParam(struct tdstNodeInterpret_* p_stTree)
{
    unsigned char ucDepth;
    unsigned char ucNbParam;

    ucNbParam = 0;
    ucDepth = (p_stTree - 1)->ucDepth;
    while ((p_stTree->ucDepth > ucDepth) && (p_stTree->eType != E_ti_EndTree))
    {
        if (p_stTree->ucDepth == ucDepth + 1)
            ucNbParam++;
        p_stTree++;
    }
    return ucNbParam;
}

void fn_vPutInList(struct tdstList_* p_List, struct HIE_tdstSuperObject_* p_Perso)
{

    if (p_List->ucNbElt < p_List->ucMaxSize)
    {
        p_List->p_hTabElt[p_List->ucNbElt++] = p_Perso;
    }

    else
        fn_vOnAIErm_M_UpdateLastError(14, NULL);
}
