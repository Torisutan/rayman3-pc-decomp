#include "SND/sndcresobjstate.hpp"
#include "SND/sndrestype.hpp"

using namespace usnd;

usnd::CResObjState::CResObjState(void) : m_poResObj(0), m_bHasPosition(true), m_bAcceptsSet2DParamsCmd(true), m_bOwnerIsAProgram(false), m_bResident(false), m_pvUserData(0), m_iUserDataSize(0), m_poNext(0), m_poPrevious(0), m_uiLockCount(0)
{
}

usnd::CResObjState::~CResObjState()
{
    if (m_poResObj)
        delete m_poResObj;
}

void usnd::CResObjState::f_vInvalidate(void)
{
    if (m_poResObj)
    {
        delete m_poResObj;
        m_poResObj = 0;
        f_vSetUserData(0, 0, true);
    }
}

void usnd::CResObjState::f_vSetValue(CResObj &ro_Obj, void *pv_UserData, int i_UserDataSize, CResObj *po_Owner)
{
    m_uiLockCount = 0;
    m_poResObj = &ro_Obj;
    m_poOwner = po_Owner;
    m_uiInstance = ms_uiNextInstanceId;
    ms_uiNextInstanceId++;
    m_bResident = false;
    f_vSetUserData(pv_UserData, i_UserDataSize, false);
    f_vScanAvailableCommands();
}

void usnd::CResObjState::f_vIsolate(void)
{
    if (m_poPrevious)
        m_poPrevious->m_poNext = m_poNext;
    if (m_poNext)
        m_poNext->m_poPrevious = m_poPrevious;
    m_poNext = 0;
    m_poPrevious = 0;
}

void usnd::CResObjState::f_vSetUserData(void *pv_UserData, int i_UserDataSize, bool bAddRef)
{
    if (m_iUserDataSize == -1)
        ((CInterface *)m_pvUserData)->fv_vRelease();
    else if (m_iUserDataSize > 0)
        usnd_free(m_pvUserData);
    m_iUserDataSize = i_UserDataSize;
    if (m_iUserDataSize > 0)
    {
        m_pvUserData = usnd_malloc(i_UserDataSize);
        usnd_memcpy(m_pvUserData, pv_UserData, m_iUserDataSize);
    }
    else
    {
        m_pvUserData = pv_UserData;
        if (i_UserDataSize == -1 && bAddRef)
            ((CInterface *)m_pvUserData)->fv_vAddRef();
    }
}

void usnd::CResObjState::f_vSetValue(CResObj &ro_Obj, CResObjState &ro_Parent)
{
    m_poResObj = &ro_Obj;
    m_uiLockCount = 0;
    m_poOwner = ro_Parent.m_poResObj;
    m_uiInstance = ms_uiNextInstanceId;
    ms_uiNextInstanceId++;
    m_bResident = false;
    f_vSetUserData(ro_Parent.m_pvUserData, ro_Parent.m_iUserDataSize, true);
    f_vScanAvailableCommands();
}
