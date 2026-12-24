#include "SND/sndclink.hpp"

CLinkActor CLinkActorPool::ms_oPool;

CLinkActor::CLinkActor(void) : mpoType(0), m_poNext(0), m_poPrevious(0)
{
}

CLinkActor::~CLinkActor()
{
    f_vDesInit();
}

void CLinkActor::f_vInit(CLinkTypeActor &ro_Type, int s32_ObjectId)
{
    mpoType = &ro_Type;
    ms32ACPObjectId = s32_ObjectId;
    mfn_poAddExtraEventActorInstance(-1, NULL);
}

void CLinkActor::f_vDesInit(void)
{
    CExtraEventActor *poEEActor;

    while ((poEEActor = m_oExtraActors.m_poNext) != NULL)
    {
        poEEActor->f_vIsolate();
        poEEActor->f_vDesInit();
        CExtraEventActorPool::f_vSalvageActor(poEEActor);
    }
    mpoType = NULL;
}

void CLinkActor::f_vIsolate(void)
{
    if (m_poPrevious)
        m_poPrevious->m_poNext = m_poNext;
    if (m_poNext)
        m_poNext->m_poPrevious = m_poPrevious;
    m_poNext = 0;
    m_poPrevious = 0;
}

void CLinkActor::f_vInsertAfter(CLinkActor *pParam)
{
    m_poNext = pParam->m_poNext;
    m_poPrevious = pParam;
    if (m_poNext)
        m_poNext->m_poPrevious = this;
    pParam->m_poNext = this;
}

CExtraEventActor *CLinkActor::mfn_poGetExtraEventActorInstance(int s32_ChannelId, const CEventResData *po_ResData)
{
    CExtraEventActor *poEEActor;
    tdeEventType e_Type;

    e_Type = po_ResData ? po_ResData->m_eEventType : EPLAYEVENT;
    for (poEEActor = m_oExtraActors.m_poNext; poEEActor != NULL; poEEActor = poEEActor->m_poNext)
    {
        if (poEEActor->meExtraCoeff == e_Type && poEEActor->ms32ACPChannelId == s32_ChannelId)
            return poEEActor;
    }
    return NULL;
}

CExtraEventActor *CLinkActor::mfn_poAddExtraEventActorInstance(int s32_ChannelId, const CEventResData *poResData)
{
    static int s32_InstanceId = 0;
    CExtraEventActor *poEventActor;

    poEventActor = mfn_poGetExtraEventActorInstance(s32_ChannelId, poResData);
    if (poEventActor)
        return poEventActor;
    poEventActor = CExtraEventActorPool::fs_poGetAnActor(ms32ACPObjectId);
    poEventActor->f_vInit(*mpoType, ms32ACPObjectId, s32_ChannelId, poResData);
    if (!poEventActor->mfn_bIsValid())
    {
        poEventActor->f_vDesInit();
        CExtraEventActorPool::f_vSalvageActor(poEventActor);
        return NULL;
    }
    poEventActor->f_vInsertAfter(&m_oExtraActors);
    s32_InstanceId++;
    return poEventActor;
}

unsigned char CLinkActor::mfn_bExecuteActorInstance(int s32_CmdId, int s32_ChannelId)
{
    unsigned char b_Answer;
    CExtraEventActor *poEEActor;

    b_Answer = 1;
    if (s32_ChannelId != -2)
    {
        for (poEEActor = m_oExtraActors.m_poNext; poEEActor != NULL; poEEActor = poEEActor->m_poNext)
        {
            if (poEEActor->ms32ACPChannelId == s32_ChannelId)
                b_Answer = poEEActor->mpoActorObj->f_bExecCmd(s32_CmdId, NULL) && b_Answer;
        }
    }
    else
    {
        for (poEEActor = m_oExtraActors.m_poNext; poEEActor != NULL; poEEActor = poEEActor->m_poNext)
        {
            b_Answer = poEEActor->mpoActorObj->f_bExecCmd(s32_CmdId, NULL) && b_Answer;
            if (!b_Answer)
                break;
        }
    }
    return b_Answer;
}

unsigned char CLinkActor::mfn_bSynchroniseActorInstance(void)
{
    unsigned char b_Answer;
    CExtraEventActor *poEEActor;

    b_Answer = 0;
    for (poEEActor = m_oExtraActors.m_poNext; poEEActor != NULL; poEEActor = poEEActor->m_poNext)
        b_Answer = poEEActor->mfn_bApplyAllParams(false) || b_Answer;
    return b_Answer;
}

CLinkActor *CLinkActorPool::fs_poGetAnActor(void)
{
    CLinkActor *poActor;

    poActor = ms_oPool.m_poNext;
    if (poActor)
        poActor->f_vIsolate();
    else
        poActor = new CLinkActor;
    return poActor;
}

void CLinkActorPool::f_vSalvageActor(CLinkActor *poActor)
{
    poActor->f_vInsertAfter(&ms_oPool);
}
