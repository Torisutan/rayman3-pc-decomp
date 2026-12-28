#include <stddef.h>
#include <string.h>
#include "AI.h"
#include "GAM.h"
#include "GMT.h"
#include "IPT.h"
#include "ago.h"
#include "AI/AIGame/Specif/AITools.h"

#include "SPO.h"

typedef unsigned char (*tdp_fn_ucGetDsgVarFunctionPtr)(void *,unsigned char,struct tdstGetSetParam_ *);

typedef unsigned char (*tdp_fn_ucSetDsgVarFunctionPtr)(void *,unsigned char,struct tdstGetSetParam_ *);

#define DSG_VAR_INFO_FIELD(mind, id, field, type) \
    (*(type*)((char*)&(*(mind)->p_stDsgMem->p_p_stDsgVar)->p_stDsgVarInfo->field + (id) * (int)sizeof(struct tdstDsgVarInfo_)))

unsigned char fn_ucGetDsgVarValue(void *pMyVarAddr, unsigned char ucIndex, enum tdeDsgVarTypeId_ eDsgVarTypeId, struct tdstGetSetParam_ *p_stGetSetParam);

unsigned char fn_ucGetDsgVarFloat(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    float xValue = *(float*)pMyVarAddr;

    p_stGetSetParam->uDummy.uParam.xValue = xValue;
    p_stGetSetParam->eType = E_vt_Float;
    return 1;
}

unsigned char fn_ucGetDsgVarPerso(void *pMyVarAddr,unsigned char ucIndex,struct tdstGetSetParam_ *p_stGetSetParam)
{
    struct HIE_tdstSuperObject_ *hSuperObjectPerso =*(struct HIE_tdstSuperObject_ **)pMyVarAddr;
    ucIndex=ucIndex;
	M_Full_GetSetParam_Perso(p_stGetSetParam,hSuperObjectPerso);
	if (hSuperObjectPerso==NULL)
		return(C_INVALID_GET);
	return(C_VALID_GET);
}

unsigned char fn_ucGetDsgVarInput(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct IPT_tdstEntryElement_* hEntryElement = *(struct IPT_tdstEntryElement_**)pMyVarAddr;

    *(struct IPT_tdstEntryElement_**)&p_stGetSetParam->uDummy.uParam = hEntryElement; p_stGetSetParam->eType = E_vt_Button;

    if (hEntryElement == NULL) return 0; return 1;
}

unsigned char fn_ucGetDsgVarSoundEvent(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct _SND_tdstBlockEvent* hEntryElement;
    int eType;
    hEntryElement = *(struct _SND_tdstBlockEvent**)pMyVarAddr;
    eType = E_vt_SoundEvent;
    p_stGetSetParam->uDummy.uParam.pSoundEvent = hEntryElement;
    p_stGetSetParam->eType = eType;
    if (hEntryElement == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucGetDsgVarLight(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GLI_tdstLight_* hEntryElement;
    int eType;
    hEntryElement = *(struct GLI_tdstLight_**)pMyVarAddr;
    eType = E_vt_Light;
    p_stGetSetParam->uDummy.uParam.p_stLight = hEntryElement;
    p_stGetSetParam->eType = eType;
    if (hEntryElement == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucGetDsgVarSuperObject(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct HIE_tdstSuperObject_* hSuperObject;
    int eType;
    hSuperObject = *(struct HIE_tdstSuperObject_**)pMyVarAddr;
    eType = E_vt_SuperObject;
    p_stGetSetParam->uDummy.uParam.hSuperObject = hSuperObject;
    p_stGetSetParam->eType = eType;
    if (hSuperObject == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucGetDsgVarSOLinks(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstSuperObjectLinks_* hSOL;
    int eType;
    hSOL = *(struct tdstSuperObjectLinks_**)pMyVarAddr;
    eType = E_vt_SOLinks;
    p_stGetSetParam->uDummy.uParam.hSOLinks = hSOL;
    p_stGetSetParam->eType = eType;
    if (hSOL == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucGetDsgVarVector(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    unsigned int* pSrc = (unsigned int*)pMyVarAddr;
    unsigned int* pDst = (unsigned int*)&p_stGetSetParam->uDummy.uParam.stVectorValue;
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    p_stGetSetParam->eType = E_vt_Vector;
    return 1;
}

unsigned char fn_ucGetDsgVarCaps(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.ulValue = *(unsigned int*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Caps;
    return 1;
}

unsigned char fn_ucGetDsgVarGraph(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.hGraph = *(struct WP_tdstGraph_**)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Graph;
    return 1;
}

unsigned char fn_ucGetDsgVarWayPoint(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.m_hWayPoint = *(struct WP_tdstWayPoint_**)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_WayPoint;
    return 1;
}

unsigned char fn_ucGetDsgVarAction(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstState_* hAction = *(struct tdstState_**)pMyVarAddr;
    p_stGetSetParam->uDummy.uParam.tdxstHandleToState = hAction; p_stGetSetParam->eType = E_vt_Action;

    if (hAction == NULL) return 0; return 1;
}

unsigned char fn_ucGetDsgVarComport(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstComport_* p_stComport;
    int eType;
    p_stComport = *(struct tdstComport_**)pMyVarAddr;
    eType = E_vt_Comport;
    p_stGetSetParam->uDummy.uParam.pComport = p_stComport;
    p_stGetSetParam->eType = eType;
    if (p_stComport == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucGetDsgVarText(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    int hText = *(int*)pMyVarAddr;

    p_stGetSetParam->uDummy.uParam.hText = hText; p_stGetSetParam->eType = E_vt_Text;

    if (hText == -1) return 0; return 1;
}

unsigned char fn_ucGetDsgVarList(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.p_stEngObjValue = pMyVarAddr;
    p_stGetSetParam->eType = E_vt_List;
    return 1;
}

unsigned char fn_ucGetDsgVarBoolean(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    char value = *(char*)pMyVarAddr;
    p_stGetSetParam->uDummy.uParam.lValue = value;

    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVar_128To127(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = *(char*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVar0To255(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.ulValue = *(unsigned char*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVar_32768To32767(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = *(short*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVar0To65535(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.ulValue = *(unsigned short*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVarInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.lValue = *(int*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVarPositiveInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    p_stGetSetParam->uDummy.uParam.ulValue = *(unsigned int*)pMyVarAddr;
    p_stGetSetParam->eType = E_vt_Integer;
    return 1;
}

unsigned char fn_ucGetDsgVarGameMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GMT_tdstGameMaterial_* hGameMaterial;
    hGameMaterial = *(struct GMT_tdstGameMaterial_**)pMyVarAddr;
    *(struct GMT_tdstGameMaterial_**)p_stGetSetParam = hGameMaterial;
    *(&p_stGetSetParam->eType) = E_vt_GameMaterial;
    return (unsigned char)(GMT_fn_b_ulIsValid(hGameMaterial) != 0);
}

unsigned char fn_ucGetDsgVarVisualMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GLI_tdstMaterial_* hVisualMaterial;
    hVisualMaterial = *(struct GLI_tdstMaterial_**)pMyVarAddr;
    p_stGetSetParam->uDummy.uParam.hVisualMaterial = hVisualMaterial;
    p_stGetSetParam->eType = E_vt_VisualMaterial;
    return (unsigned char)(hVisualMaterial != NULL);
}

unsigned char fn_ucGetDsgVarArray(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    unsigned char (*p_fn_ucGetDsgVar)(void*, unsigned char, struct tdstGetSetParam_*);
    struct tdstArray_* p_stArray;
    unsigned char ret;
    p_stArray = (struct tdstArray_*)pMyVarAddr;
    p_fn_ucGetDsgVar = fn_p_fn_pGetDsgVarGetFunctionPtr(p_stArray->eType);
    ret = p_fn_ucGetDsgVar(&p_stArray->d_ArrayElement[p_stArray->eType == eDsgVarType_Vector ? ucIndex * 3 : ucIndex], 0, p_stGetSetParam);
    return ret;
}

unsigned char __cdecl fn_ucGetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     struct AI_tdstMind_ *p_stMind, struct tdstGetSetParam_ *p_stGetSetParam)
{
    return (fn_ucGetDsgVarValue((void *)M_GetDsgVarAddr(p_stMind, ucId), ucIndex,
                                M_GetDsgVarType(p_stMind, ucId), p_stGetSetParam));
}

unsigned char fn_ucGetDsgVarValue(void *pMyVarAddr, unsigned char ucIndex, enum tdeDsgVarTypeId_ eDsgVarTypeId, struct tdstGetSetParam_ *p_stGetSetParam)
{
    tdp_fn_ucGetDsgVarFunctionPtr p_fn_ucGetDsgVar = fn_p_fn_pGetDsgVarGetFunctionPtr(eDsgVarTypeId);

    return p_fn_ucGetDsgVar(pMyVarAddr, ucIndex, p_stGetSetParam);
}

unsigned char fn_ucSetDsgVarFloat(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    *(float*)pMyVarAddr = p_stGetSetParam->eType == E_vt_Float ? p_stGetSetParam->uDummy.uParam.xValue : (float)p_stGetSetParam->uDummy.uParam.lValue;
    return 1;
}

unsigned char fn_ucSetDsgVarPerso(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstEngineObject_* p_stObject;
    p_stObject = p_stGetSetParam->uDummy.uParam.p_stEngObjValue;
    if (p_stObject &&
        p_stObject->h_StandardGame) {
        *(struct HIE_tdstSuperObject_**)pMyVarAddr = fn_h_StandardGameGetSuperObject(p_stObject->h_StandardGame);
        return 1;
    }
    *(struct HIE_tdstSuperObject_**)pMyVarAddr = 0;
    return 1;
}

unsigned char fn_ucSetDsgVarSuperObject(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct HIE_tdstSuperObject_* p_stObject;
    p_stObject = p_stGetSetParam->uDummy.uParam.hSuperObject;

    if (p_stObject != NULL)
        *(struct HIE_tdstSuperObject_**)pMyVarAddr = p_stObject;
    else
        *(struct HIE_tdstSuperObject_**)pMyVarAddr = NULL;

    return 1;
}

unsigned char fn_ucSetDsgVarSOLinks(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstSuperObjectLinks_* p_stSOL;
    p_stSOL = p_stGetSetParam->uDummy.uParam.hSOLinks;

    if (p_stSOL != NULL)
        *(struct tdstSuperObjectLinks_**)pMyVarAddr = p_stSOL;
    else
        *(struct tdstSuperObjectLinks_**)pMyVarAddr = NULL;

    return 1;
}

unsigned char fn_ucSetDsgVarInput(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct IPT_tdstEntryElement_* hEntryElement;
    hEntryElement = *(struct IPT_tdstEntryElement_**)p_stGetSetParam;
    *(struct IPT_tdstEntryElement_**)pMyVarAddr = hEntryElement;
    return 1;
}

unsigned char fn_ucSetDsgVarSoundEvent(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct _SND_tdstBlockEvent* pSoundEvent;
    pSoundEvent = p_stGetSetParam->uDummy.uParam.pSoundEvent;
    *(struct _SND_tdstBlockEvent**)pMyVarAddr = pSoundEvent;
    return 1;
}

unsigned char fn_ucSetDsgVarLight(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GLI_tdstLight_* p_stLight;
    p_stLight = p_stGetSetParam->uDummy.uParam.p_stLight;
    *(struct GLI_tdstLight_**)pMyVarAddr = p_stLight;
    return 1;
}

unsigned char fn_ucSetDsgVarAction(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstState_* hAction;
    hAction = p_stGetSetParam->uDummy.uParam.tdxstHandleToState;
    *(struct tdstState_**)pMyVarAddr = hAction;
    return 1;
}

unsigned char fn_ucSetDsgVarVector(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    unsigned int* p_stVertex;
    p_stVertex = (unsigned int*)p_stGetSetParam;
    ((unsigned int*)pMyVarAddr)[0] = p_stVertex[0];
    ((unsigned int*)pMyVarAddr)[1] = p_stVertex[1];
    ((unsigned int*)pMyVarAddr)[2] = p_stVertex[2];
    return 1;
}

unsigned char fn_ucSetDsgVarComport(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstComport_* p_stComport = p_stGetSetParam->uDummy.uParam.pComport;

    *(struct tdstComport_**)pMyVarAddr = p_stComport;
    if (p_stComport == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucSetDsgVarText(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    int hText;
    hText = p_stGetSetParam->uDummy.uParam.hText;
    *(int*)pMyVarAddr = hText;
    return 1;
}

unsigned char fn_ucSetDsgVarCaps(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    unsigned int xMask;
    xMask = *(unsigned int*)p_stGetSetParam;
    *(unsigned int*)pMyVarAddr = xMask;
    return 1;
}

unsigned char fn_ucSetDsgVarGraph(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct WP_tdstGraph_* hGraph;
    hGraph = p_stGetSetParam->uDummy.uParam.hGraph;
    *(struct WP_tdstGraph_**)pMyVarAddr = hGraph;
    return 1;
}

unsigned char fn_ucSetDsgVarWayPoint(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct WP_tdstWayPoint_* m_hWayPoint;
    m_hWayPoint = p_stGetSetParam->uDummy.uParam.m_hWayPoint;
    *(struct WP_tdstWayPoint_**)pMyVarAddr = m_hWayPoint;
    return 1;
}

unsigned char fn_ucSetDsgVarList(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct tdstList_* p_SrcList = *(struct tdstList_**)&p_stGetSetParam->uDummy.uParam;
    struct tdstList_* p_TgtList = (struct tdstList_*)pMyVarAddr;

    p_TgtList->ucNbElt = (unsigned char)M_Min(p_SrcList->ucNbElt, p_TgtList->ucMaxSize);
    memcpy(p_TgtList->p_hTabElt, p_SrcList->p_hTabElt, p_TgtList->ucNbElt * sizeof(struct HIE_tdstSuperObject_*));
    return 1;
}

unsigned char fn_ucSetDsgVarBoolean(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(char*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.cValue;
    return 1;
}

unsigned char fn_ucSetDsgVar_128To127(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(char*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.cValue;
    return 1;
}

unsigned char fn_ucSetDsgVar0To255(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(unsigned char*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.ucValue;
    return 1;
}

unsigned char fn_ucSetDsgVar_32768To32767(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(short*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.wValue;
    return 1;
}

unsigned char fn_ucSetDsgVar0To65535(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(unsigned short*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.wValue;
    return 1;
}

unsigned char fn_ucSetDsgVarInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(int*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.lValue;
    return 1;
}

unsigned char fn_ucSetDsgVarPositiveInteger(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    fn_ucIsThereFloatIfYesConvertItToInteger(p_stGetSetParam);
    *(unsigned int*)pMyVarAddr = p_stGetSetParam->uDummy.uParam.ulValue;
    return 1;
}

unsigned char fn_ucSetDsgVarGameMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GMT_tdstGameMaterial_* hGameMaterial = p_stGetSetParam->uDummy.uParam.hGameMaterial;

    *(struct GMT_tdstGameMaterial_**)pMyVarAddr = hGameMaterial;
    if (hGameMaterial == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucSetDsgVarVisualMaterial(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    struct GLI_tdstMaterial_* hVisualMaterial = p_stGetSetParam->uDummy.uParam.hVisualMaterial;

    *(struct GLI_tdstMaterial_**)pMyVarAddr = hVisualMaterial;
    if (hVisualMaterial == NULL)
        return 0;
    return 1;
}

unsigned char fn_ucSetDsgVarArray(void* pMyVarAddr, unsigned char ucIndex, struct tdstGetSetParam_* p_stGetSetParam)
{
    unsigned char (*p_fn_ucSetDsgVar)(void*, unsigned char, struct tdstGetSetParam_*);
    struct tdstArray_* p_stArray;
    unsigned char ret;
    p_stArray = (struct tdstArray_*)pMyVarAddr;
    p_fn_ucSetDsgVar = fn_p_fn_pGetDsgVarSetFunctionPtr(p_stArray->eType);
    ret = p_fn_ucSetDsgVar(&p_stArray->d_ArrayElement[p_stArray->eType == eDsgVarType_Vector ? ucIndex * 3 : ucIndex], 0, p_stGetSetParam);
    return ret;
}

void fn_vTestUnusedComport(void)
{
}

unsigned char __cdecl fn_ucSetDsgVar(unsigned char ucId, unsigned char ucIndex,
                                     struct AI_tdstMind_ *p_stPerso, struct tdstGetSetParam_ *p_stGetSetParam)
{
	enum tdeDsgVarTypeId_ eDsgVarTypeId=M_GetDsgVarType(p_stPerso,ucId);
	tdp_fn_ucSetDsgVarFunctionPtr p_fn_ucSetDsgVar=fn_p_fn_pGetDsgVarSetFunctionPtr(eDsgVarTypeId);
    void *pMyVarAddr=(void*) M_GetDsgVarAddr(p_stPerso,ucId);

	return(p_fn_ucSetDsgVar(pMyVarAddr,ucIndex,p_stGetSetParam));
}
