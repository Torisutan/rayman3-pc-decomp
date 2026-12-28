#include "SND/sndclink.hpp"

tdstAllRetMicroSound CLinkMicroCont::mstIMicro;

CLinkMicroCont::CLinkMicroCont()
{
    mstIMicro.X = NULL;
    mstIMicro.Y = NULL;
    mstIMicro.Z = NULL;
    mstIMicro.VX = NULL;
    mstIMicro.VY = NULL;
    mstIMicro.VZ = NULL;
    mstIMicro.DNX = NULL;
    mstIMicro.DNY = NULL;
    mstIMicro.DNZ = NULL;
    mstIMicro.DTX = NULL;
    mstIMicro.DTY = NULL;
    mstIMicro.DTZ = NULL;
    mstIMicro.Filtre = NULL;
    mstIMicro.pfnPosition = NULL;
    mstIMicro.pfnVelocity = NULL;
    mstIMicro.pfnNormal = NULL;
    mstIMicro.pfnTangent = NULL;
}

int CLinkMicroCont::mfn_s32AddMicroInstance(void)
{
    int s32_Answer = -1;
    CMicrophone *po_Microphone;

    po_Microphone = CMicroManager::fs_roGetInst().m_oMicrophones.f_poCreateMicrophone();
    if (po_Microphone)
    {
        static int s32_MicroId = 1;
        CLinkMicro *po_LinkMicro = new CLinkMicro(&mstIMicro, ++s32_MicroId, po_Microphone);

        if (po_LinkMicro)
        {
            usnd::spair<const int, CLinkMicro *> o_Pair(s32_MicroId, po_LinkMicro);

            insert(o_Pair);
            s32_Answer = s32_MicroId;
        }
        else
            CMicroManager::fs_roGetInst().m_oMicrophones.f_bDeleteMicrophone(po_Microphone);
    }
    return s32_Answer;
}

unsigned char CLinkMicroCont::mfn_bRemoveMicroInstance(int s32_MicroId)
{
    unsigned char b_Answer = 0;
    CLinkMicro *pMicro = mfn_poGetLinkMicro(s32_MicroId);

    if (pMicro)
    {
        erase(find(s32_MicroId));
        CMicroManager::fs_roGetInst().m_oMicrophones.f_bDeleteMicrophone(pMicro->mroMicro);
        delete pMicro;
        b_Answer = 1;
    }
    return b_Answer;
}

unsigned char CLinkMicroCont::mfn_bSetMicroInterface(const tdstAllRetMicroSound *pst_IMicro)
{
    unsigned char b_Answer = 0;

    if (pst_IMicro)
    {
        mstIMicro.X = pst_IMicro->X;
        mstIMicro.Y = pst_IMicro->Y;
        mstIMicro.Z = pst_IMicro->Z;
        mstIMicro.VX = pst_IMicro->VX;
        mstIMicro.VY = pst_IMicro->VY;
        mstIMicro.VZ = pst_IMicro->VZ;
        mstIMicro.DNX = pst_IMicro->DNX;
        mstIMicro.DNY = pst_IMicro->DNY;
        mstIMicro.DNZ = pst_IMicro->DNZ;
        mstIMicro.DTX = pst_IMicro->DTX;
        mstIMicro.DTY = pst_IMicro->DTY;
        mstIMicro.DTZ = pst_IMicro->DTZ;
        mstIMicro.pfnPosition = pst_IMicro->pfnPosition;
        mstIMicro.pfnVelocity = pst_IMicro->pfnVelocity;
        mstIMicro.pfnNormal = pst_IMicro->pfnNormal;
        mstIMicro.pfnTangent = pst_IMicro->pfnTangent;
        b_Answer = 1;
    }
    return b_Answer;
}

unsigned char CLinkMicroCont::mfn_bSynchroMicroInstance(void)
{
    iterator it;
    unsigned char b_Answer = 1;

    for (it = begin(); it != end(); it++)
        b_Answer = (*it).second->mfn_bApplyPositionAndVelocity() && b_Answer;
    return b_Answer;
}

CLinkMicroCont &CLinkMicroCont::mfn_roGetInstance(void)
{
    static CLinkMicroCont o_LinkMicroCont;

    return o_LinkMicroCont;
}

CLinkMicroCont::~CLinkMicroCont()
{
}
