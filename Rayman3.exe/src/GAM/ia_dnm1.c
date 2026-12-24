#include <stddef.h>
#include "AI.h"
#include "GAM.h"
#include "MEC.h"
#include "SCT.h"

void fn_vSuperObjectSetLastCollidedCharacter(struct HIE_tdstSuperObject_* hCharacter, struct HIE_tdstSuperObject_* _h_LastCollidedCharacter)
{
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;
    struct DNM_stReport* p_stDynamReport;

    h_Dynam = hCharacter->hLinkedObject.p_stCharacter->h_Dynam;
    if (h_Dynam)
    {
        p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
        if (p_stDynamics)
        {
            p_stDynamReport = p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport;
            if (p_stDynamReport)
            {
                p_stDynamReport->m_stCharacter.mp_stSupObj = _h_LastCollidedCharacter;
                if (_h_LastCollidedCharacter == NULL)
                    p_stDynamReport->m_ulCurrSurfaceState &= ~0x00010000;
            }
        }
    }
}

struct HIE_tdstSuperObject_* fn_hSuperObjectGetLastCollidedCharacter(struct HIE_tdstSuperObject_* hCharacter)
{
    struct HIE_tdstSuperObject_* p_stObjectCollided;
    struct DNM_stDynamics* p_stDynamics;
    struct tdstDynam_* h_Dynam;
    struct DNM_stReport* p_stDynamReport;

    h_Dynam = hCharacter->hLinkedObject.p_stCharacter->h_Dynam;
    if (!h_Dynam)
        return NULL;
    p_stDynamics = fn_p_stDynamGetDynamics(h_Dynam);
    if (!p_stDynamics)
        return NULL;
    p_stDynamReport = p_stDynamics->m_tdstDynamicsBaseBlock.m_pstReport;
    if (!p_stDynamReport)
        return NULL;

    for (p_stObjectCollided = p_stDynamReport->m_stCharacter.mp_stSupObj;
         p_stObjectCollided && (p_stObjectCollided->ulTypeOfLinkedObject != 2);
         p_stObjectCollided = p_stObjectCollided->hFatherDyn)
        ;
    if (p_stObjectCollided && (p_stObjectCollided->hLinkedObject.p_stCharacter->h_StandardGame == NULL))
    {
        p_stDynamReport->m_stCharacter.mp_stSupObj = NULL;
        p_stObjectCollided = NULL;
    }
    return p_stObjectCollided;
}
