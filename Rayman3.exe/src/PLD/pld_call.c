#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "AI.h"
#include "MTH.h"
#include "AI/AIBase/ActParam.h"
#include "MAT.h"
#include "GAM.h"
#include "COL.h"
#include "FIL.h"
#include "FMN.h"
#include "GEO.h"
#include "GMT.h"
#include "IPO.h"
#include "IPT.h"
#include "MEC.h"
#include "MOR.h"
#include "PO.h"
#include "SAI.h"
#include "SCT.h"
#include "LST.h"
#include "TMR.h"
#include "SPO.h"
#include "AI/AIBase/Specif/ActTable.h"
#include "GLI/Specif/cache.h"
#include "HMU.h"
#include "MNC.h"
#include "MMG.h"
#include "PLD.h"
#include "RND.h"
#include "SVG.h"
#include "TXT.h"
#include "VID.h"
#include "ago.h"
#include "LDR/Specif/u_memory.h"
#include "LDR/Specif/u_script.h"
#include "LDR/Specif/u_string.h"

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

struct anon_14 {
    unsigned char m_ucStatus;
};

struct stDevice {
    unsigned short m_uwType;
    short m_wPort;
    int m_p_stCaps;
    struct anon_14* m_p_stState;
    unsigned long m_ulLastTimeCount;
    short m_wHistoricSize;
    short m_wHistoricHead;
    short m_wRecordNumber;
    void* m_pvHistoric;
    short (*m_pfnRead)(struct stDevice*);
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

__inline struct tdstEngineObject_* PLD_fn_pstGetPerso(struct HIE_tdstSuperObject_* h)
{ struct tdstEngineObject_* p; if (h->ulTypeOfLinkedObject != 2) p = NULL; else p = h->hLinkedObject.p_stCharacter; return p; }

#define M_READ_STRUCTSP(dst, n) { if (dst) { unsigned int uN = p_stDef->u32ActualSize; memcpy((dst), pcCMBAddress, uN * (n)); } { unsigned int uS = p_stDef->u32ActualSize * (n); pcCMBAddress += uS; } }

#define M_READ_STRUCTS(dst, id, n) { volatile struct stStructDef_* p_stDef = &g_stStructArray[id]; if (dst) { unsigned int uN = p_stDef->u32ActualSize; memcpy((dst), pcCMBAddress, uN * (n)); } { unsigned int uS = p_stDef->u32ActualSize * (n); pcCMBAddress += uS; } }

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

void PLD_fn_vReinitPositionOfFixCharacters(void)
{
    unsigned long i;

    for (i = 0; i < g_NbPersoWithSettingsInFix; i++) {
        g_a_SettingsOfPerso[i].hCharacter->hLinkedObject.p_stCharacter->h_3dData->stGLIObjectMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
        *g_a_SettingsOfPerso[i].hCharacter->hGlobalMatrix = g_a_SettingsOfPerso[i].tdstMatrix;
    }
}
