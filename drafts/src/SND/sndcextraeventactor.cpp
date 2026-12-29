#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "SND/sndclink.hpp"
#include "SND/sndcprogramresobj.hpp"
#include "SND/sndcswitchresdata.hpp"
#include "SND/sndpostponedplay.hpp"

struct stMusicMarkerSlot
{
    char  szName[32];
    char *szBuffer;
    int   iBufferSize;
};

class CMusicMarkerNotifTarget : public CVarNotifTarget
{
public:
    virtual void fv_vVarChanged(CVar &roVar);
    virtual void fv_vVarDestroyed(CVar &roVar);
    virtual void fv_vVarAccessed(CVar &roVar);
};

class CMarkerNotifTarget : public CNotifTarget
{
public:
    virtual void fv_vNotify(void *pvParams, void *pvValue);
};

extern "C" void __stdcall SND_fn_vGetDefaultRollOff(RollOffParam *rolloff);
extern "C" char g_szMarker[2];
extern "C" unsigned char g_bUseMarkersForNextRequest;

int CExtraEventActor::ss32RefreshChannelCount[8];
int CExtraEventActor::ss32CurrentRefreshChannel;
CExtraEventActor CExtraEventActorPool::ms_oPosPool;
CExtraEventActor CExtraEventActorPool::ms_oNoPosPool;
CExtraEventActor::CResObjParams CExtraEventActor::CResObjParamsPool::ms_oPool;
CMusicMarkerNotifTarget g_oMusicMarkerNotifTarget;
CMarkerNotifTarget g_oMarkerNotifTarget;
stMusicMarkerSlot *SND_g_a_tdstMusicMarkerSlots;
int SND_g_iNbMusicMarkerSlots;
unsigned int g_uiLastSwitchValue = (unsigned int)-1;
unsigned int g_uiNextSwitchValue = (unsigned int)-1;

void CMusicMarkerNotifTarget::fv_vVarChanged(CVar &roVar)
{
    int i;
    sstring szMarker(((TTypedVar<sstring> &)roVar).f_oGetValue());

    if (SND_g_a_tdstMusicMarkerSlots)
    {
        for (i = 0; i < SND_g_iNbMusicMarkerSlots - 1; i++)
        {
            if (!_strnicmp(SND_g_a_tdstMusicMarkerSlots[i].szName, szMarker.c_str(), strlen(SND_g_a_tdstMusicMarkerSlots[i].szName)))
            {
                memset(SND_g_a_tdstMusicMarkerSlots[i].szBuffer, 0, SND_g_a_tdstMusicMarkerSlots[i].iBufferSize);
                strncpy(SND_g_a_tdstMusicMarkerSlots[i].szBuffer, szMarker.c_str(), SND_g_a_tdstMusicMarkerSlots[i].iBufferSize - 1);
            }
        }
        memset(SND_g_a_tdstMusicMarkerSlots[SND_g_iNbMusicMarkerSlots - 1].szBuffer, 0, SND_g_a_tdstMusicMarkerSlots[SND_g_iNbMusicMarkerSlots - 1].iBufferSize);
        strncpy(SND_g_a_tdstMusicMarkerSlots[SND_g_iNbMusicMarkerSlots - 1].szBuffer, szMarker.c_str(), SND_g_a_tdstMusicMarkerSlots[SND_g_iNbMusicMarkerSlots - 1].iBufferSize - 1);
    }
}

void CMusicMarkerNotifTarget::fv_vVarDestroyed(CVar &roVar)
{
}

void CMusicMarkerNotifTarget::fv_vVarAccessed(CVar &roVar)
{
}

extern "C" stMusicMarkerSlot *SND_fn_p_stGetMusicMarkerSlots(void)
{
    return SND_g_a_tdstMusicMarkerSlots;
}

extern "C" int SND_fn_iGetNbMusicMarkerSlots(void)
{
    return SND_g_iNbMusicMarkerSlots;
}

extern "C" void SND_fn_p_stSetMusicMarkerSlots(stMusicMarkerSlot *p_stPointer)
{
    SND_g_a_tdstMusicMarkerSlots = p_stPointer;
}

extern "C" void SND_fn_iSetNbMusicMarkerSlots(int iNB)
{
    SND_g_iNbMusicMarkerSlots = iNB;
}

CExtraEventActor::CResObjParams::CResObjParams(void) : m_poNext(0), m_poPrevious(0), m_uiNbRefs(0), m_s32Handle(0), m_poResData(0), m_pfn_Proc(0)
{
}

void CExtraEventActor::CResObjParams::fv_vRelease(void)
{
    m_uiNbRefs--;
    if (m_uiNbRefs == 0)
    {
        if (m_pfn_Proc)
            m_pfn_Proc(m_s32Handle);
        f_vIsolate();
        CResObjParamsPool::f_vSalvage(this);
    }
}

void CExtraEventActor::CResObjParams::fv_vAddRef(void)
{
    m_uiNbRefs++;
}

void CExtraEventActor::CResObjParams::f_vIsolate(void)
{
    if (m_poPrevious)
        m_poPrevious->m_poNext = m_poNext;
    if (m_poNext)
        m_poNext->m_poPrevious = m_poPrevious;
    m_poNext = 0;
    m_poPrevious = 0;
}

void CExtraEventActor::CResObjParams::f_vInsertAfter(CResObjParams *poParams)
{
    m_poNext = poParams->m_poNext;
    m_poPrevious = poParams;
    if (m_poNext)
        m_poNext->m_poPrevious = this;
    poParams->m_poNext = this;
}

void CExtraEventActor::CResObjParams::f_vSet(int s32_Handle, CResData *po_ResData, void (__stdcall *pfn_Proc)(int))
{
    m_s32Handle = s32_Handle;
    m_poResData = po_ResData;
    m_pfn_Proc = pfn_Proc;
}

CExtraEventActor::CResObjParams *CExtraEventActor::CResObjParamsPool::fs_poGetParams(void)
{
    CResObjParams *poParams = ms_oPool.m_poNext;

    if (poParams)
        poParams->f_vIsolate();
    else
        poParams = new CResObjParams;
    poParams->fv_vAddRef();
    return poParams;
}

void CExtraEventActor::CResObjParamsPool::f_vSalvage(CResObjParams *poParams)
{
    poParams->f_vInsertAfter(&ms_oPool);
}

void CExtraEventActor::f_vIsolate(void)
{
    if (m_poPrevious)
        m_poPrevious->m_poNext = m_poNext;
    if (m_poNext)
        m_poNext->m_poPrevious = m_poPrevious;
    m_poNext = 0;
    m_poPrevious = 0;
}

void CExtraEventActor::f_vInsertAfter(CExtraEventActor *pParam)
{
    m_poNext = pParam->m_poNext;
    m_poPrevious = pParam;
    if (m_poNext)
        m_poNext->m_poPrevious = this;
    pParam->m_poNext = this;
}

CExtraEventActor::CExtraEventActor(void)
    : m_poNext(0), m_poPrevious(0), m_poIntSwitchVar(0), mpoActorObj(0), mpoVolumeModifier(0), mpoPitchModifier(0), mpoActorType(0)
{
}

CExtraEventActor::CExtraEventActor(int s32_ACPObjectId)
    : m_poNext(0), m_poPrevious(0), m_poIntSwitchVar(0), mpoActorObj(0), mpoVolumeModifier(0), mpoPitchModifier(0), mpoActorType(0)
{
    f_vInitActorObj(s32_ACPObjectId);
}

void CExtraEventActor::f_vInitActorObj(int s32_ACPObjectId)
{
    ms32ACPObjectId = s32_ACPObjectId;
    if (ms32ACPObjectId != -1)
        mpoActorObj = (CActorResObj *)CLinkTypeActorCont::mfn_roGetInstance().m_poStandardActorResData->fv_poCreateResObj();
    else
    {
        CVar *pMarkerVar;

        mpoActorObj = (CActorResObj *)CLinkTypeActorCont::mfn_roGetInstance().m_poMusicActorResData->fv_poCreateResObj();
        pMarkerVar = mpoActorObj->m_oProgramContext.m_poOwnerVarAcc->fv_poGetVar("sMarker");
        if (pMarkerVar)
            pMarkerVar->f_vAddNotifTarget(g_oMusicMarkerNotifTarget);
    }
}

void CExtraEventActor::f_vInit(const CLinkTypeActor &ro_ActorType, int s32_ACPObjectId, int s32_ACPChannelId, const CEventResData *poResData)
{
    int i;
    int min;

    min = 0;
    for (i = 0; i < 5 && ss32RefreshChannelCount[i] != 0; i++)
    {
        if (ss32RefreshChannelCount[min] > ss32RefreshChannelCount[i])
            min = i;
    }
    if (i < 5)
        ms32RefreshChannel = i;
    else
        ms32RefreshChannel = min;
    ss32RefreshChannelCount[ms32RefreshChannel]++;
    if (mpoActorType != &ro_ActorType)
    {
        if (mpoActorType)
            mpoActorObj->m_oVolModifier.fv_vRemoveModifier(mpoActorType->mroVolumeModifier);
        mpoActorType = (CLinkTypeActor *)&ro_ActorType;
        mpoActorObj->m_oVolModifier.fv_vAddModifier(mpoActorType->mroVolumeModifier, 1.0f);
    }
    ms32ACPObjectId = s32_ACPObjectId;
    ms32ACPChannelId = s32_ACPChannelId;
    mbWaitForKill = 0;
    mbAllSoundPaused = 0;
    if (poResData)
    {
        meExtraCoeff = poResData->m_eEventType;
        mfCoeffA = poResData->m_fCoeffA;
        mfCoeffB = poResData->m_fCoeffB;
        mfCoeffC = poResData->m_fCoeffC;
        mfCoeffD = poResData->m_fCoeffD;
    }
    else
    {
        meExtraCoeff = EPLAYEVENT;
        mfCoeffA = mfCoeffB = mfCoeffC = mfCoeffD = 0.0f;
    }
    if (meExtraCoeff)
    {
        CFloatVarType &roFloatVarType = CFloatVarType::fs_roGetInst();

        mpoVolumeModifier = (TTypedVar<float> *)roFloatVarType.fv_poCreateVar("Vol", 0);
        mpoPitchModifier = (TTypedVar<float> *)roFloatVarType.fv_poCreateVar("Pitch", 0);
        mpoActorObj->m_oVolModifier.fv_vAddModifier(*mpoVolumeModifier, 1.0f);
        mpoActorObj->m_oPitchModifier.fv_vAddModifier(*mpoPitchModifier, 1.0f);
    }
    if (ms32ACPObjectId != -1)
    {
        mpoActorType->mstIActor.pfnRollOff(ms32ACPObjectId, ms32ACPChannelId, &mstRollOff);
        mstRollOff.rDistSatur--;
        mstRollOff.rDistBackGround--;
        mfn_bApplyAllParams(true);
    }
    else
        SND_fn_vGetDefaultRollOff(&mstRollOff);
}

CExtraEventActor::~CExtraEventActor()
{
    if (mpoActorObj)
    {
        f_vDesInit();
        delete mpoActorObj;
        if (m_poIntSwitchVar)
            delete m_poIntSwitchVar;
    }
}

void CExtraEventActor::f_vDesInit(void)
{
    if (mpoVolumeModifier)
        delete mpoVolumeModifier;
    if (mpoPitchModifier)
        delete mpoPitchModifier;
    mpoVolumeModifier = mpoPitchModifier = 0;
    ss32RefreshChannelCount[ms32RefreshChannel]--;
}

CRolloffParam FUN_0040cd80(const RollOffParam &ro_RollOff)
{
    float f_Saturation = ro_RollOff.rDistSatur / 65536.0f;
    float f_Stabilisation = ro_RollOff.rDistBackGround / 65536.0f;
    float f_Volume = int2dB(ro_RollOff.ucBackgroundVol);

    return CRolloffParam(f_Saturation, f_Stabilisation, f_Volume);
}

unsigned char CExtraEventActor::mfn_bApplyRollOff(void)
{
    unsigned char bNoObject = ms32ACPObjectId == -1;
    RollOffParam stRollOff;

    if (!bNoObject && mpoActorType->mstIActor.pfnRollOff(ms32ACPObjectId, ms32ACPChannelId, &stRollOff))
    {
        if (stRollOff.rDistBackGround != mstRollOff.rDistBackGround || stRollOff.rDistSatur != mstRollOff.rDistSatur)
        {
            mpoActorObj->fv_vExecCmd(0x44C, &FUN_0040cd80(stRollOff));
            mstRollOff.rDistBackGround = stRollOff.rDistBackGround;
            mstRollOff.rDistSatur = stRollOff.rDistSatur;
            mstRollOff.ucBackgroundVol = stRollOff.ucBackgroundVol;
        }
        bNoObject = 1;
    }
    return bNoObject;
}

unsigned char CExtraEventActor::mfn_bApplySectorActivation(void)
{
    CLinkMicroCont::iterator it;
    unsigned char b_Answer = 1;

    if (ms32ACPObjectId != -1)
    {
        b_Answer = 0;
        for (it = CLinkMicroCont::mfn_roGetInstance().begin(); !b_Answer && it != CLinkMicroCont::mfn_roGetInstance().end(); it++)
        {
            int s32_MicroId = (*it).first;

            b_Answer |= mpoActorType->mstIActor.pfnMicroLink(ms32ACPObjectId, ms32ACPChannelId, s32_MicroId) != 0;
        }
        if (CLinkMicroCont::mfn_roGetInstance().begin() == CLinkMicroCont::mfn_roGetInstance().end())
            b_Answer = 1;
        if (!b_Answer && !mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(2, NULL);
            mbAllSoundPaused = 1;
        }
        else if (b_Answer && mbAllSoundPaused)
        {
            mpoActorObj->fv_vExecCmd(3, NULL);
            mbAllSoundPaused = 0;
        }
    }
    return b_Answer;
}

unsigned char CExtraEventActor::mfn_bApplyAllParams(bool bforce)
{
    unsigned char b_Answer;
    unsigned char bApply;
    CActorProgramContext &ro_Context = mpoActorObj->m_oProgramContext;

    if (ms32RefreshChannel != ss32CurrentRefreshChannel && !bforce)
        return 1;
    b_Answer = ms32ACPObjectId == -1;
    bApply = PostponedPlay::fs_bIsPending(this) || ro_Context.fv_bAreThereRunningObjs() || bforce;
    if (!b_Answer && bApply && !mbWaitForKill)
    {
        mbWaitForKill = !mfn_bApplyPositionAndVelocity();
        mbWaitForKill = !mfn_bApplyRollOff() && mbWaitForKill ? 1 : 0;
        if (mbWaitForKill)
            mpoActorObj->fv_vExecCmd(1, NULL);
        mfn_bApplySectorActivation();
        b_Answer = 1;
    }
    if (bApply && !mbAllSoundPaused)
        mpoActorObj->f_vRefresh();
    return b_Answer;
}

unsigned char CExtraEventActor::mfn_bApplyPositionAndVelocity(void)
{
    struct _stVector stPos;
    struct _stVector stVelocity;

    if (ms32ACPObjectId == -1)
        return 1;
    if (!mpoActorType->mstIActor.pfnPosition(ms32ACPObjectId, ms32ACPChannelId, &stPos))
        return 0;

    C3DParam &ro_Params = mpoActorObj->f_roGet3DParams();
    V3Ds o_Pos;

    o_Pos.fX = (float)(stPos.f32x * 1.0);
    o_Pos.fY = (float)(stPos.f32y * 1.0);
    o_Pos.fZ = (float)(stPos.f32z * 1.0);
    if (o_Pos.fX != ro_Params.m_oPos.fX || o_Pos.fY != ro_Params.m_oPos.fY || o_Pos.fZ != ro_Params.m_oPos.fZ)
        mpoActorObj->fv_vSetPos(o_Pos.fX, o_Pos.fY, o_Pos.fZ);
    if (meExtraCoeff && mpoActorType->mstIActor.pfnVelocity(ms32ACPObjectId, ms32ACPChannelId, &stVelocity))
    {
        float f_X = (float)(stVelocity.f32x * 1.0);
        float f_Y = (float)(stVelocity.f32y * 1.0);
        float f_Z = (float)(stVelocity.f32z * 1.0);

        if (f_X != ro_Params.m_oSpeed.fX || f_Y != ro_Params.m_oSpeed.fY || f_Z != ro_Params.m_oSpeed.fZ)
        {
            float fDist = (float)sqrt(f_X * f_X + f_Y * f_Y + f_Z * f_Z);
            float f32_Value = fDist * mfCoeffA + mfCoeffB;

            switch (meExtraCoeff)
            {
            case EVOLUMEEVENT:
                mpoVolumeModifier->f_vSetValue(int2dB((int)f32_Value));
                break;
            case EPITCHEVENT:
                mpoPitchModifier->f_vSetValue(f32_Value);
                break;
            case EEXTRAEVENT:
                mpoVolumeModifier->f_vSetValue(f32_Value);
                mpoPitchModifier->f_vSetValue(fDist * mfCoeffC + mfCoeffD);
                break;
            }
        }
    }
    return 1;
}

unsigned char CExtraEventActor::fn_bIsResourcesAllowed(const CResData &ro_ResData)
{
    static CResObj *apObjects[100];

    ro_ResData.fv_roGetClassInfo();
    if (ms32ACPObjectId != -1)
        return 1;
    if (&((CResData &)ro_ResData).fv_roGetResType() != &CProgramResType::fs_roGetInst())
        return 1;

    CProgramHdr &ro_ProgHdr = ((CProgramResData &)ro_ResData).m_oHdr;

    if (ro_ProgHdr.f_uiGetHandlerId("OnIsTheme") != ro_ProgHdr.f_uiGetNbHandlers())
    {
        CResObjParams *pParams = m_oResObjParams.m_poNext;

        while (pParams && pParams->m_poResData != &ro_ResData)
            pParams = pParams->m_poNext;
        if (pParams)
        {
            unsigned int uiObjNum = mpoActorObj->m_oProgramContext.fv_uiGetRunningObjsWithUserData(pParams, -1, apObjects, 100);

            for (unsigned int uiResult = 0; uiResult < uiObjNum; uiResult++)
            {
                CBoolRefParam oBoolRef;

                apObjects[uiResult]->fv_vExecCmd(4, &oBoolRef);
                if (oBoolRef.f_bGetValue() == true)
                    return 0;
            }
        }
    }
    return 1;
}

unsigned int CExtraEventActor::FUN_0040d270(int s32_Handle, CResObj **ppo_Objs, unsigned int ui_Max)
{
    CResObjParams *pParams = m_oResObjParams.m_poNext;

    while (pParams && pParams->m_s32Handle != s32_Handle)
        pParams = pParams->m_poNext;
    if (!pParams)
        return 0;
    return mpoActorObj->m_oProgramContext.fv_uiGetRunningObjsWithUserData(pParams, -1, ppo_Objs, ui_Max);
}

unsigned char CExtraEventActor::fn_bIsSoundPlaying(CResData *po_ResData)
{
    static CResObj *apObjects[100];
    CResObjParams *pParams = m_oResObjParams.m_poNext;

    while (pParams && pParams->m_poResData != po_ResData)
        pParams = pParams->m_poNext;
    if (!pParams)
        return 0;

    unsigned int uiObjNum = mpoActorObj->m_oProgramContext.fv_uiGetRunningObjsWithUserData(pParams, -1, apObjects, 100);

    for (unsigned int uiResult = 0; uiResult < uiObjNum; uiResult++)
    {
        CBoolRefParam oBoolRef;

        apObjects[uiResult]->fv_vExecCmd(4, &oBoolRef);
        if (oBoolRef.f_bGetValue() == true)
            return 1;
    }
    return PostponedPlay::fs_bIsSoundPlaying(po_ResData, this);
}

unsigned char CExtraEventActor::fn_bIsSoundPlaying(int s32_Handle)
{
    static CResObj *apObjects[100];
    CResObjParams *pParams = m_oResObjParams.m_poNext;

    while (pParams && pParams->m_s32Handle != s32_Handle)
        pParams = pParams->m_poNext;
    if (pParams)
    {
        unsigned int uiObjNum = mpoActorObj->m_oProgramContext.fv_uiGetRunningObjsWithUserData(pParams, -1, apObjects, 100);

        for (unsigned int uiResult = 0; uiResult < uiObjNum; uiResult++)
        {
            CBoolRefParam oBoolRef;

            apObjects[uiResult]->fv_vExecCmd(4, &oBoolRef);
            if (oBoolRef.f_bGetValue() == true)
                return 1;
        }
    }
    return PostponedPlay::fs_bIsSoundPlaying(s32_Handle, this);
}

void CMarkerNotifTarget::fv_vNotify(void *pvParams, void *pvValue)
{
    if (g_szMarker[0] != '2')
        g_szMarker[0] = ***(char ***)pvValue;
}

extern "C" void SND_fn_vSetSwitchMaterial(int iNB)
{
    g_uiNextSwitchValue = iNB;
}

extern "C" int SND_fn_iGetSwitchMaterial(void)
{
    return g_uiLastSwitchValue;
}

unsigned char CExtraEventActor::mfn_bPlay(const CEventResData &ro_EventResData, int s32_EventId, void (__stdcall *pfn_Proc)(int))
{
    CResObj *po_ResObj;
    CResData *po_ResData;

    if (mbAllSoundPaused)
        return 0;
    po_ResData = ro_EventResData.m_oTargetRes;
    if (!po_ResData)
        return 0;

    CActorProgramContext &ro_Context = mpoActorObj->m_oProgramContext;

    if (!fn_bIsResourcesAllowed(*po_ResData))
        return 0;
    if (&po_ResData->fv_roGetResType() == &CSwitchResType::fs_roGetInst())
    {
        CSwitchResData *pSwitchResData = (CSwitchResData *)po_ResData;
        unsigned int uiInfoType = pSwitchResData->m_uiUnknown1C;

        if (g_uiNextSwitchValue == (unsigned int)-1)
            g_uiLastSwitchValue = mpoActorType->mstIActor.Switch(ms32ACPObjectId, uiInfoType);
        else
            g_uiLastSwitchValue = g_uiNextSwitchValue;
        po_ResObj = pSwitchResData->f_poCreateResObjForValue(g_uiLastSwitchValue);
    }
    else
    {
        po_ResObj = po_ResData->fv_poCreateResObj();
        g_uiLastSwitchValue = (unsigned int)-1;
    }
    if (!po_ResObj)
        return 0;
    if (&po_ResObj->f_roGetResData().fv_roGetResType() == &CWavResType::fs_roGetInst())
    {
        switch (g_bUseMarkersForNextRequest)
        {
        case 1:
            {
                CNotifTarget *a1_Params[1];

                a1_Params[0] = &g_oMarkerNotifTarget;
                po_ResObj->fv_vExecCmd(0x3F5, a1_Params);
            }
            break;
        }
    }

    CResObjParams *poParams = CResObjParamsPool::fs_poGetParams();

    poParams->f_vSet(s32_EventId, po_ResData, pfn_Proc);
    poParams->f_vInsertAfter(&m_oResObjParams);
    ro_Context.fv_vAddRunningObj(*po_ResObj, poParams, -1, false, 0);
    if (ro_EventResData.m_eEventType != ESTOPANDGO)
    {
        if (ro_EventResData.m_fCoeffA != 0.0)
        {
            float fNewPitch = (2 * rand() - RAND_MAX) * ro_EventResData.m_fCoeffA * (1.0f / RAND_MAX) + 1.0f;

            if (fNewPitch <= 0.0f)
                fNewPitch = 1e-7f;
            po_ResObj->fv_vExecCmd(12, &fNewPitch);
        }
        po_ResObj->fv_vExecCmd(0, NULL);
        return 1;
    }
    else
    {
        int s32_StopLowWord = 0;
        int s32_StopHighWord = 0;
        int s32_PlayLowWord = 0;
        int s32_PlayHighWord = 0;
        stMiniStackDesc st_Stack[4] = {
            {1, &s32_StopLowWord},
            {1, &s32_StopHighWord},
            {1, &s32_PlayLowWord},
            {1, &s32_PlayHighWord},
        };
        CEventResData *po_EventResData;
        unsigned char b_Answer;

        mpoActorObj->fv_vCallHandler("OnGetStopNGoIds", st_Stack);
        ro_Context.fv_vRemoveRunningObj(*po_ResObj);

        CUUID o_StopId(s32_StopHighWord, s32_StopLowWord);
        CUUID o_PlayId(s32_PlayHighWord, s32_PlayLowWord);

        CIdObjPtrMgr &ro_Mgr = CIdObjPtrMgr::fs_roGetInst();
        po_EventResData = (CEventResData *)ro_Mgr.f_poGetIdObj(o_PlayId);
        b_Answer = mfn_bExecute(1, o_StopId);
        return po_EventResData && mfn_bPlay(*po_EventResData, s32_EventId, pfn_Proc) && b_Answer;
    }
}

unsigned char CExtraEventActor::mfn_bExecute(int s32_CmdId, const CUUID &roId)
{
    CResObjParams *pParams = m_oResObjParams.m_poNext;
    unsigned char bAnswer = 0;

    while (pParams)
    {
        if (pParams->m_poResData->m_oId == roId)
        {
            mpoActorObj->m_oProgramContext.f_vExecCmdOnObjsWithUserData(s32_CmdId, pParams, -1);
            bAnswer = 1;
        }
        pParams = pParams->m_poNext;
    }
    bAnswer |= PostponedPlay::fs_bExecute(s32_CmdId, roId, this);
    return bAnswer;
}

CExtraEventActor *CExtraEventActorPool::fs_poGetAnActor(int s32_ACPObjectId)
{
    CExtraEventActor *poEventActor;

    if (s32_ACPObjectId == -1)
        poEventActor = ms_oNoPosPool.m_poNext;
    else
        poEventActor = ms_oPosPool.m_poNext;
    if (poEventActor)
        poEventActor->f_vIsolate();
    else
        poEventActor = new CExtraEventActor(s32_ACPObjectId);
    return poEventActor;
}

void CExtraEventActorPool::f_vSalvageActor(CExtraEventActor *poEventActor)
{
    if (poEventActor->ms32ACPObjectId != -1)
        poEventActor->f_vInsertAfter(&ms_oPosPool);
}
