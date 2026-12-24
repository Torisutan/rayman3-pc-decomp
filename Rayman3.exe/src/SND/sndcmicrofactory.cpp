#include "SND/sndclink.hpp"

using namespace usnd;

usnd::CMicroFactory::~CMicroFactory()
{
    for (sset<CMicrophone *>::iterator it = m_oMicrophones.begin(); it != m_oMicrophones.end(); it++)
        delete *it;
}

CMicrophone *usnd::CMicroFactory::f_poCreateMicrophone(void)
{
    CMicrophone *po_Microphone = new CMicrophone;

    m_oMicrophones.insert(po_Microphone);
    {
    for (sset<CMicroFactoryNotifTarget *>::iterator it = m_oNotifTargets.begin(); it != m_oNotifTargets.end(); it++)
        (*it)->fv_vMicrophoneCreated(*po_Microphone);
    }
    return po_Microphone;
}

bool usnd::CMicroFactory::f_bDeleteMicrophone(CMicrophone *po_Microphone)
{
    if (!m_oMicrophones.f_bContains(po_Microphone))
        return false;
    m_oMicrophones.erase(po_Microphone);
    {
    for (sset<CMicroFactoryNotifTarget *>::iterator it = m_oNotifTargets.begin(); it != m_oNotifTargets.end(); it++)
        (*it)->fv_vMicrophoneDeleted(*po_Microphone);
    }
    delete po_Microphone;
    return true;
}
