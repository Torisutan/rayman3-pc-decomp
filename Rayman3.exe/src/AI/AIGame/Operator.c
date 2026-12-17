#include <stddef.h>
#include <math.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "MOR.h"
#include "PO.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "MEC.h"
#include "AI/AIBase/AIMacros.h"
#include "AI/AIGame/Specif/AITools.h"

__inline float MTH_xAbsInPlace(float xValue)
{
    xValue = (float)fabs((double)(xValue));
    return xValue;
}

struct tdstNodeInterpret_* fn_p_stOperatorGetPerso(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct HIE_tdstSuperObject_** hSuperObjPersoFound)
{
    struct { struct tdstEngineObject_* p_stEngObjValue; unsigned char pad[12]; } stValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, (struct tdstGetSetParam_ *)&stValue);
    *hSuperObjPersoFound = fn_h_StandardGameGetSuperObject(stValue.p_stEngObjValue->h_StandardGame);
    return p_stTree;
}

void fn_vSetVectorComponentForAffectOperator(unsigned char ucXYZflag, struct MTH3D_tdstVector_* p_stVector, float xReal)
{
    switch (ucXYZflag)
    {
    case 1:
        p_stVector->xX = xReal;
        break;
    case 2:
        p_stVector->xY = xReal;
        break;
    case 3:
        p_stVector->xZ = xReal;
        break;
    default:
        break;
    }
}

void fn_vSetUltraOperatorPerso(struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_* hNewCurrentSuperObjPerso)
{
    if (hCurrentSuperObjPerso == hNewCurrentSuperObjPerso)
        g_hCurrentSuperObjPerso = 0;
    else
        g_hCurrentSuperObjPerso = hNewCurrentSuperObjPerso;
}

void fn_vGetUltraOperatorPerso(unsigned char bYouHaveRightToUseThisFunction, struct HIE_tdstSuperObject_* hCurrentSuperObjPerso, struct HIE_tdstSuperObject_** hNewSuperObjPerso)
{
    if (g_hCurrentSuperObjPerso != 0)
    {
        if (bYouHaveRightToUseThisFunction != 0)
        {
            *hNewSuperObjPerso = g_hCurrentSuperObjPerso;
            g_hCurrentSuperObjPerso = 0;
        }
    }
    else
        *hNewSuperObjPerso = hCurrentSuperObjPerso;
}

struct tdstNodeInterpret_* fn_p_stModelCastOperator(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree, struct tdstGetSetParam_* p_stValue)
{
    struct HIE_tdstSuperObject_* hSuperObjPersoToCast;

    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, p_stValue);
    p_stTree = fn_p_stOperatorGetPerso(p_SuperObjPerso, p_stTree, &hSuperObjPersoToCast);

    p_stValue->uDummy.uParam.p_stEngObjValue = hSuperObjPersoToCast == 0 ? 0 : (hSuperObjPersoToCast->ulTypeOfLinkedObject != 2 ? 0 : hSuperObjPersoToCast->hLinkedObject.p_stCharacter); p_stValue->eType = E_vt_Perso;
    return p_stTree;
}
