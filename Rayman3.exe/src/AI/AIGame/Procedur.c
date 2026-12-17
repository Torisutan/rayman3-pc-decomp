#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "AI.h"
#include "MTH.h"
#include "GAM.h"
#include "COL.h"
#include "DPT.h"
#include "FIL.h"
#include "FMN.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "SCT.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "INO.h"
#include "SVG.h"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "AI/AIGame/Specif/AITools.h"
#include "GAM/TTrouble/Specif/DspFix.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_string.h"

struct AI_tdstBatchOrder_ {
    struct {
        struct HIE_tdstSuperObject_* hPersoToMove;
        struct HIE_tdstSuperObject_* hRefPerso;
        unsigned char ucRefChannel;
        struct MTH3D_tdstVector_ stShift;
    } SetPersoAtModPos;
    struct {
        struct HIE_tdstSuperObject_* hPerso;
        struct MTH3D_tdstVector_ stImposedAxis;
        struct MTH3D_tdstVector_ stProposedAxis;
        unsigned short uwMode;
        unsigned char bGlobalVectors;
    } SetPersoOrientation;
    unsigned char ucBatchOrderType;
};

struct _stMenuPause {
    int pauseEnabled;
    int lIAmInTheInventory;
    int NumeroVp;
    float xXXXTransparency;
    unsigned int ulTimer;
    int iVmsStringNumber;
    struct MTH3D_tdstVector_ stVmsPosition;
    float xVmsParameterInit;
    float xVmsParameter;
    int pszVmsString;
    char szVmsStringToDraw[256];
    long lVmsPad;
    int iPadStringNumber;
    struct MTH3D_tdstVector_ stPadPosition;
    float xPadParameterInit;
    float xPadParameter;
    char pszPadString[256];
    char szPadStringToDraw[256];
    int pszMultitapString;
    int iDemoStringNumber;
    struct MTH3D_tdstVector_ stDemoPosition;
    float xDemoParameterInit;
    float xDemoParameter;
    int pszDemoString;
    char szDemoStringToDraw[256];
};

static unsigned short AI_gs_uwNbrBatchOrder;

static struct AI_tdstBatchOrder_ AI_gs_a_stBatchSetPersoTab[20];

struct _stMenuPause myMenuPause;

__inline void fn_vResetCheapCharacterList(unsigned int ulInd)
{
    struct _tdstCheapCharacterList* pCheapList = &g_aListOfCheapCharacterList[ulInd];
    unsigned int i;

    pCheapList->NumberOfCheapCharacter = 0;
    pCheapList->pReferenceObject = NULL;
    pCheapList->ulOptionFlags = 0;
    for (i = 0; i < pCheapList->MaxNumberOfCheapCharacter; i++)
        pCheapList->List[i].cActivity = 0;
    pCheapList->hAuraVisualMaterial = NULL;
    pCheapList->bAurasNeedToBeDrawn = 0;
}

void fn_vFillListWithAllPersoOfAFamilly(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct tdstFamilyList_* _hFamily)
{
    struct HIE_tdstSuperObject_* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2 && _hFather->hLinkedObject.p_stCharacter->h_3dData->h_Family == _hFamily)
        fn_vPutInList(_p_stList, _hFather);
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAFamilly(_p_stList, hChild, _hFamily);
}

void fn_vFillListWithAllPersoOfAModel(struct tdstList_* _p_stList, struct HIE_tdstSuperObject_* _hFather, struct AI_tdstAIModel_* _p_stModel)
{
    struct tdstBrain_* hBrain;
    struct HIE_tdstSuperObject_* hChild;

    if (_p_stList->ucNbElt >= _p_stList->ucMaxSize)
        return;
    if (_hFather->ulTypeOfLinkedObject == 2)
    {
        hBrain = _hFather->hLinkedObject.p_stCharacter->h_Brain;
        if (hBrain && hBrain->p_stMind->p_stAIModel == _p_stModel)
            fn_vPutInList(_p_stList, _hFather);
    }
    for (hChild = _hFather->hFirstElementDyn; hChild; hChild = hChild->hNextBrotherDyn)
        fn_vFillListWithAllPersoOfAModel(_p_stList, hChild, _p_stModel);
}

void fn_vInternalChangeComportProcedure(struct tdstIntelligence_* p_stAimedPersoIntelligenceOrReflex, struct tdstComport_* p_stComport, unsigned char _bContinueExecution)
{
    if (p_stAimedPersoIntelligenceOrReflex->p_stCurrentComport != p_stComport)
    {
        if (fn_ucChangeComportIntell(p_stAimedPersoIntelligenceOrReflex, p_stComport))
        {
            if (!_bContinueExecution)
            {
                iNumLoop = 0;
                fn_vSetProcedureActionReturn(8);
            }
        }
    }
}

void fn_vUpdateCharacterSkinList(struct tdst3dData_* h_3dData, struct GLI_tdstMaterial_* hMaterial, short _xSkinIndex)
{
    unsigned int i;

    for (i = 0; i < h_3dData->NbSkinMaterials; i++)
    {
        if (h_3dData->hSkinMaterial[i] == (int)hMaterial)
        {
            h_3dData->xSkinIndex[i] = _xSkinIndex;
            return;
        }
    }
    if (i != 4)
    {
        h_3dData->hSkinMaterial[i] = (int)hMaterial;
        h_3dData->xSkinIndex[i] = _xSkinIndex;
        h_3dData->NbSkinMaterials++;
    }
}
