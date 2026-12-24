#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "MAT.h"
#include "COL.h"
#include "FIL.h"
#include "FMN.h"
#include "MMG.h"
#include "GAM.h"
#include "GEO.h"
#include "GMT.h"
#include "HMU.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PCS.h"
#include "PO.h"
#include "LST.h"
#include "AI/AIBase/ActParam.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/VisuS_st.h"
#include "GLI/Specif/cache.h"
#include "GLI/Specif/light_st.h"
#include "GLI/Specif/mater_st.h"
#include "SCT.h"
#include "GLD.h"
#include "GLI.h"
#include "TMR.h"
#include "INO.h"
#include "MNC.h"
#include "PLD.h"
#include "RND.h"
#include "SND.h"
#include "SPO.h"
#include "SVG.h"
#include "TEX.H"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "GAM/locale/fonfont.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"
#include "SAI/Sai_str.h"

extern char DAT_006152F8[];
extern char DAT_005AF33C[];
#define PLD_M_vReadBank(_a_lTable, _iStack) \
    if (g_tdstStackInfos[i][_iStack].ulMaxPos > 0) \
    { \
        _a_lTable[i] = *(long *)*_ppcCMBAddress; \
        *_ppcCMBAddress += 4; \
    }
void FUN_0051a900(GLD_tdhDevice hDevice);

struct LST2_tdstAnchorToDEMO_tdxHandleToDemoSOElementOpt {
    struct tdstDemoSOList_* hFirstElementSLk;
    struct tdstDemoSOList_* hLastElementSLk;
    int lNumberOfElementsSLk;
};

struct stStructDef_ {
    unsigned short u32ActualSize;
};

struct tdstDemoSOList_ {
    struct tdstDemoSOList_* hNextBrotherSLk;
    struct HIE_tdstSuperObject_* hCharacterSupObject;
    unsigned char ucReInit;
    unsigned char ucDeltaCounter;
    struct MTH3D_tdstVector_ _stTrs;
    struct tdstDemoCompressedTransform_ stCompressedTransform;
    short wStateNumber;
    unsigned short uwCurrentFrame;
    unsigned char ucActivate;
    unsigned char ucTransparence;
};

struct stCharSettings {
    struct HIE_tdstSuperObject_* hCharacter;
    struct MAT_tdstTransformation_ tdstMatrix;
    unsigned long ulFlags;
    unsigned char ucTransparency;
};

union _tduRefRes {
    unsigned int Id;
    struct _tdstBlockResourceMem* pstPtr;
};

struct _SND_tdstBlockEvent {
    unsigned int Id;
    int eType;
    union {
        struct {
            union _tduRefRes uResource;
            struct {
                int rDelta;
            } stDeTune;
        } stPlay;
        struct {
            union _SND_tduRefEvt uEvt;
        } stStop;
        struct {
            union _SND_tduRefEvt uEvtStop;
            union _SND_tduRefEvt uEvtGo;
        } stStopNGo;
        struct {
            union _SND_tduRefEvt uEvtStop;
            union _SND_tduRefEvt uEvtGo;
            int iTime;
        } stStopNGoFade;
        struct {
            union _tduRefRes uResource;
            int CoefA;
            int CoefB;
            struct {
                int rDelta;
            } stDeTune;
        } stExtraParam;
        struct {
            union _tduRefRes uResource;
            int rtCoefPitch;
            int rtCoefVol;
            int rtCoefPan;
        } stExtraAll;
        struct {
            int iIdEffect;
        } stEffect;
        struct {
            int bConcernWithObjectType;
            int lNewVolume;
        } stChangeVolume;
    } uParams;
    int bStopable : 1;
    int bDynamic : 1;
};

struct _stSPOLinks {
    struct HIE_tdstSuperObject_* hFirstElementDyn;
    struct HIE_tdstSuperObject_* hLastElementDyn;
    int lNumberOfElementsDyn;
    struct HIE_tdstSuperObject_* hNextBrotherDyn;
    struct HIE_tdstSuperObject_* hPrevBrotherDyn;
    struct HIE_tdstSuperObject_* hFatherDyn;
};

struct stStructDef_ g_stStructArray[228];

struct stCharSettings g_a_SettingsOfPerso[30];

#define M_READ(type) (*((type*)pcCMBAddress)++)

#define M_READ_AT(type, lv) { char* pcNew; char* pcSrc; type* pDst; type xV; pcSrc = pcCMBAddress; pcNew = pcSrc + sizeof(type); pDst = (type*)&(lv); pcCMBAddress = pcNew; xV = *(type*)pcSrc; *pDst = xV; }

#define M_READ_STRUCT(dst, id) { volatile struct stStructDef_* p_stDef = &g_stStructArray[id]; if (dst) memcpy((dst), pcCMBAddress, p_stDef->u32ActualSize); { unsigned int uS = p_stDef->u32ActualSize; pcCMBAddress += uS; } }

#define M_READ_STRUCTSP(dst, n) { if (dst) { unsigned int uN = p_stDef->u32ActualSize; memcpy((dst), pcCMBAddress, uN * (n)); } { unsigned int uS = p_stDef->u32ActualSize * (n); pcCMBAddress += uS; } }

#define M_READ_STRUCTS(dst, id, n) { volatile struct stStructDef_* p_stDef = &g_stStructArray[id]; if (dst) { unsigned int uN = p_stDef->u32ActualSize; memcpy((dst), pcCMBAddress, uN * (n)); } { unsigned int uS = p_stDef->u32ActualSize * (n); pcCMBAddress += uS; } }

__inline struct tdstEngineObject_* PLD_fn_pstGetPerso(struct HIE_tdstSuperObject_* h)
{ struct tdstEngineObject_* p; if (h->ulTypeOfLinkedObject != 2) p = NULL; else p = h->hLinkedObject.p_stCharacter; return p; }

unsigned char PLD_fn_bIsInFix(void* Ptr)
{
    unsigned int ulI;
    unsigned int ulNbObject;
    unsigned int ulOffset;

    ulNbObject = (ulNbObject = g_stFixInfo.ulNbObject);
    for (ulI = 0; ulI < ulNbObject; ulI++)
    {
        if (g_stFixInfo.a20_stObjects[ulI] == Ptr)
            return 1;
    }
    return 0;
}

void FUN_0049b980(unsigned long *p_ulValue, unsigned long ulAlign)
{
    if (*p_ulValue % ulAlign)
        *p_ulValue = *p_ulValue - *p_ulValue % ulAlign + ulAlign;
}

#pragma optimize("", off)
char* PLD_fn_pcLoadArea(enum _tdeAreaName _eAreaId, char* _szAreaName)
{
    char *szFile;

    szFile = PLD_szLocationFromAreaId(_eAreaId, _szAreaName);
    if (_eAreaId == E_FixArea)
        strcpy(szLastFixLoaded, szFile);
    else if (_eAreaId == E_TransitionArea)
        _eAreaId = fn_lGetTransitionBloc() == 2 ? E_TransitionAreaOdd : E_TransitionAreaEven;
    return MNC_fn_pcLoadArea(szFile, _eAreaId);
}
#pragma optimize("", on)

char *FUN_0049baa0(unsigned char ucId)
{
    sprintf(DAT_006152F8, "%d", ucId);
    return DAT_006152F8;
}

char *FUN_0049bad0(unsigned char ucId)
{
    sprintf(&DAT_005AF33C[1], "%d", ucId);
    return DAT_005AF33C;
}

void PLD_fn_vReadAnimationsBanks(char **_ppcCMBAddress, int iStartBank, int iNumberOfBanks)
{
    int i;

    FUN_0049b9a0(0xB9, iNumberOfBanks * 13, _ppcCMBAddress, g_tdstStackInfos[iStartBank]);
    for (i = iStartBank; i < iStartBank + iNumberOfBanks; i++)
    {
        PLD_M_vReadBank(g_ax_pA3dGENERAL, 0)
        PLD_M_vReadBank(g_ax_pVectors, 1)
        PLD_M_vReadBank(g_ax_pQuaternions, 2)
        PLD_M_vReadBank(g_ax_pHierarchies, 3)
        PLD_M_vReadBank(g_ax_pNTTO, 4)
        PLD_M_vReadBank(g_ax_pOnlyFrames, 5)
        PLD_M_vReadBank(g_ax_pChannels, 6)
        PLD_M_vReadBank(g_ax_pFramesNumOfNTTO, 7)
        PLD_M_vReadBank(g_ax_pFramesKFIndex, 8)
        PLD_M_vReadBank(g_ax_pKeyFrames, 9)
        PLD_M_vReadBank(g_ax_pEvents, 10)
        PLD_M_vReadBank(g_ax_pMorphData, 11)
        PLD_M_vReadBank(g_ax_pDeformations, 12)
    }
}

void PLD_fn_vClearAnimationsBanks(int iStartBank, int iNumberOfBanks)
{
    int iEndBank;
    int i;

    iEndBank = iStartBank + iNumberOfBanks;
    for (i = iStartBank; i < iEndBank; i++)
    {
        g_tdstStackInfos[i][0].ulMaxPos = 0;
        g_ax_pA3dGENERAL[i] = 0;
        g_tdstStackInfos[i][1].ulMaxPos = 0;
        g_ax_pVectors[i] = 0;
        g_tdstStackInfos[i][2].ulMaxPos = 0;
        g_ax_pQuaternions[i] = 0;
        g_tdstStackInfos[i][3].ulMaxPos = 0;
        g_ax_pHierarchies[i] = 0;
        g_tdstStackInfos[i][4].ulMaxPos = 0;
        g_ax_pNTTO[i] = 0;
        g_tdstStackInfos[i][5].ulMaxPos = 0;
        g_ax_pOnlyFrames[i] = 0;
        g_tdstStackInfos[i][6].ulMaxPos = 0;
        g_ax_pChannels[i] = 0;
        g_tdstStackInfos[i][7].ulMaxPos = 0;
        g_ax_pFramesNumOfNTTO[i] = 0;
        g_tdstStackInfos[i][8].ulMaxPos = 0;
        g_ax_pFramesKFIndex[i] = 0;
        g_tdstStackInfos[i][9].ulMaxPos = 0;
        g_ax_pKeyFrames[i] = 0;
        g_tdstStackInfos[i][10].ulMaxPos = 0;
        g_ax_pEvents[i] = 0;
        g_tdstStackInfos[i][11].ulMaxPos = 0;
        g_ax_pMorphData[i] = 0;
        g_tdstStackInfos[i][12].ulMaxPos = 0;
        g_ax_pDeformations[i] = 0;
    }
}

void FUN_0049c370(char *szName, unsigned char ucId)
{
    char *pcFamilyAnimCMBAddress;

    pcFamilyAnimCMBAddress = PLD_fn_pcLoadArea(E_FirstAnimationsArea + ucId - 5, szName);
    if (pcFamilyAnimCMBAddress)
    {
        g_pcAnimationsTimeStamp = (int)pcFamilyAnimCMBAddress;
        pcFamilyAnimCMBAddress += 40;
        pcFamilyAnimCMBAddress += 4;
        PLD_fn_vReadAnimationsBanks(&pcFamilyAnimCMBAddress, ucId, 1);
    }
}

void FUN_0049c3b0(unsigned char ucId)
{
    PLD_fn_vClearAnimationsBanks(ucId, 1);
    MNC_fn_pcUnLoadArea(E_FirstAnimationsArea + ucId - 5);
}

void FUN_0049d1a0(void)
{
    struct HIE_tdstSuperObject_ *hSprObj;
    unsigned char ucId;

    for (hSprObj = gp_stDynamicWorld->hFirstElementDyn; hSprObj; hSprObj = hSprObj->hNextBrotherDyn)
    {
        if (hSprObj->ulTypeOfLinkedObject == 2 && (hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->ucOptional & 2))
        {
            ucId = fn_ucFindPersonalIdOfPersonalType(hSprObj->hLinkedObject.p_stCharacter->h_StandardGame->otObjectPersonalType);
            if (GAM_fn_bIsActorToLoad(ucId))
                SND_fn_bUnloadBank(FUN_0049bad0(ucId));
        }
    }
}

void PLD_fn_vUnLoadLevelFamilies(void)
{
    struct tdstFamilyList_* p_stThisFamily;

    FUN_0049d1a0();
    for (p_stThisFamily = g_stEngineStructure.hFamilyList.hFirstElementDyn; p_stThisFamily; p_stThisFamily = p_stThisFamily->hNextBrotherDyn)
    {
        if (fn_bGetFamilyProperty(p_stThisFamily, 1) && g_ax_pA3dGENERAL[p_stThisFamily->ucStorageBank])
            FUN_0049c3b0(p_stThisFamily->ucStorageBank);
    }
}

void PLD_fn_vUnLoadFix(void)
{
    MNC_fn_pcUnLoadArea(0);
    FUN_0051a900(g_stEngineStructure.hGLDDevice);
    SND_fn_bUnloadBank("fixe");
    strcpy(g_stEngineStructure.szLevelName, g_stEngineStructure.szNextLevelName);
    if (g_a_LinksOfSuperObjectInFix)
        HMU_fn_vFree(&g_a_LinksOfSuperObjectInFix, 1);
}

void PLD_fn_vReinitPositionOfFixCharacters(void)
{
    unsigned long i;

    for (i = 0; i < g_NbPersoWithSettingsInFix; i++) {
        g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
        *g_a_SettingsOfPerso[i].hCharacter->hGlobalMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
    }
}
