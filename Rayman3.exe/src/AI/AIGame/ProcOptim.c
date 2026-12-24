#include <stddef.h>
#include "ERM.h"
#include "MTH.h"
#include "AI.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GAM.h"
#include "MAT.h"
#include "SPO.h"
#include "ago.h"

void InitListOfCheapCharacterList(void)
{
    HIE_fn_CleanAllListOfFakeInstanceToViewport();
    g_lNbListOfCheapCharacterList = 0;
}

int lCreateCheapCharacterList(unsigned int ulMax, struct HIE_tdstSuperObject_* pRefObj)
{
    int lListIndex;

    if (g_lNbListOfCheapCharacterList < 10)
        lListIndex = g_lNbListOfCheapCharacterList++;
    else
        lListIndex = -1;
    if (lListIndex >= 0)
        InitCheapCharacterList(lListIndex, ulMax, pRefObj);
    return lListIndex;
}

struct tdstNodeInterpret_* fn_p_stSetCheapCharacterListAura(struct HIE_tdstSuperObject_* p_SuperObjPerso, struct tdstNodeInterpret_* p_stTree)
{
    float fTransparencyBlinkParam;
    float fTransparencyParam;
    unsigned int ulInd;
    struct GLI_tdstMaterial_* hVisualMaterial;
    struct MTH3D_tdstVector_ vSizeParam;
    struct tdstGetSetParam_ stParam;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    ulInd = stParam.uDummy.uParam.ulValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    hVisualMaterial = stParam.uDummy.uParam.hVisualMaterial;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    vSizeParam = stParam.uDummy.uParam.stVectorValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fTransparencyParam = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    p_stTree = fn_p_stEvalTree(p_SuperObjPerso, p_stTree, &stParam);
    fTransparencyBlinkParam = (stParam.eType == E_vt_Float) ? stParam.uDummy.uParam.xValue : (float)stParam.uDummy.uParam.lValue;
    AddCheapCharacterListAura(ulInd, hVisualMaterial, &vSizeParam, fTransparencyParam, fTransparencyBlinkParam);
    return p_stTree;
}
