#include "SND/sndclink.hpp"

CLinkTypeActor::CLinkTypeActor(TTypedVar<float> &ro_VolumeModifier, int s32_TypeId, int s32_LineId, const tdstAllRetObjectSound *pst_IActor)
    : mroVolumeModifier(ro_VolumeModifier), ms32TypeId(s32_TypeId), ms32LineId(s32_LineId)
{
    mstIActor.X = pst_IActor->X;
    mstIActor.Y = pst_IActor->Y;
    mstIActor.Z = pst_IActor->Z;
    mstIActor.VX = pst_IActor->VX;
    mstIActor.VY = pst_IActor->VY;
    mstIActor.VZ = pst_IActor->VZ;
    mstIActor.REVERB = pst_IActor->REVERB;
    mstIActor.ExtraCoef = pst_IActor->ExtraCoef;
    mstIActor.Switch = pst_IActor->Switch;
    mstIActor.MicroLink = pst_IActor->MicroLink;
    mstIActor.pfnPosition = pst_IActor->pfnPosition;
    mstIActor.pfnVelocity = pst_IActor->pfnVelocity;
    mstIActor.pfnMicroLink = pst_IActor->pfnMicroLink;
    mstIActor.pfnRollOff = pst_IActor->pfnRollOff;
    mstIActor.pfnInfo = pst_IActor->pfnInfo;
    mfn_poAddActorInTypeActorInstance(-1, -1);
}

CLinkTypeActor::~CLinkTypeActor()
{
}

CLinkActor *CLinkTypeActor::mfn_poGetActorFromIdInTypeActorInstance(int s32_ActorId)
{
    CLinkActor *poActor;

    for (poActor = m_oActors.m_poNext; poActor != NULL; poActor = poActor->m_poNext)
    {
        if (poActor->ms32ACPObjectId == s32_ActorId)
            return poActor;
    }
    return NULL;
}

CLinkActor *CLinkTypeActor::mfn_poAddActorInTypeActorInstance(int s32_ObjectId, int s32_Unused)
{
    CLinkActor *poActor;

    poActor = mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);
    if (poActor)
        return poActor;
    poActor = CLinkActorPool::fs_poGetAnActor();
    poActor->f_vInit(*this, s32_ObjectId);
    poActor->f_vInsertAfter(&m_oActors);
    return poActor;
}

void CLinkTypeActor::mfn_vSynchronizeActorInTypeActorInstance(void)
{
    CLinkActor *poActor;
    CLinkActor *poTempActor;

    poActor = m_oActors.m_poNext;
    while (poActor)
    {
        if (!poActor->mfn_bSynchroniseActorInstance())
        {
            poTempActor = poActor;
            poActor = poActor->m_poNext;
            poTempActor->f_vIsolate();
            poTempActor->f_vDesInit();
            CLinkActorPool::f_vSalvageActor(poTempActor);
        }
        else
            poActor = poActor->m_poNext;
    }
}

unsigned char CLinkTypeActor::mfn_bExecuteActorInTypeActorInstance(int s32_CmdId, int s32_ObjectId)
{
    CLinkActor *poActor;
    unsigned char bAnswer;

    bAnswer = 0;
    if (s32_ObjectId != -2)
    {
        poActor = mfn_poGetActorFromIdInTypeActorInstance(s32_ObjectId);
        if (poActor)
            bAnswer = poActor->mfn_bExecuteActorInstance(s32_CmdId, -2);
    }
    else
    {
        for (poActor = m_oActors.m_poNext; poActor; poActor = poActor->m_poNext)
        {
            bAnswer = poActor->mfn_bExecuteActorInstance(s32_CmdId, -2);
            if (!bAnswer)
                break;
        }
    }
    return bAnswer;
}

unsigned char CLinkTypeActor::mfn_bSoundPlaying(void)
{
    CExtraEventActor *pExtraActor;
    CLinkActor *poActor;
    unsigned char bRet;

    bRet = 0;
    for (poActor = m_oActors.m_poNext; poActor && poActor->ms32ACPObjectId != -1 && bRet == 0; poActor = poActor->m_poNext)
    {
        for (pExtraActor = poActor->m_oExtraActors.m_poNext; pExtraActor && bRet == 0; pExtraActor = pExtraActor->m_poNext)
        {
            CActorProgramContext &ro_Context = pExtraActor->mpoActorObj->m_oProgramContext;

            bRet = ro_Context.fv_bAreThereRunningObjs();
        }
    }
    if (bRet == 0 && poActor && (pExtraActor = poActor->m_oExtraActors.m_poNext))
    {
        CActorProgramContext &ro_Context = pExtraActor->mpoActorObj->m_oProgramContext;

        bRet = ro_Context.fv_uiGetAllRunningObjs(NULL, 0) > 1;
    }
    return bRet;
}
