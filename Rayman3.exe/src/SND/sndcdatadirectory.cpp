#include "SND/snddatadirectory.hpp"

using namespace usnd;

bool FUN_00419430(const CUnknownDirectory *po_Directory, const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path)
{
    return *po_Directory == ro_Name;
}

bool FUN_004194a0(const CUnknownDirectory *po_Directory, const CUnknownDirectory &ro_Name, CUnknownDirectory &ro_Path)
{
    return po_Directory->FUN_00410d40(ro_Name, ro_Path);
}

CUnknownDirectories::CUnknownDirectories(void) : m_oCurrent("")
{
    f_vAddCurrentDirectory();
}

bool CUnknownDirectories::FUN_00419670(CUnknownDirectory &ro_Path, const CUnknownDirectory &ro_Name, tdpfnTest pfn_Test)
{
    bool bFound = false;

    for (tdoList::iterator it = m_o_poDirectories.begin(); it != m_o_poDirectories.end(); it++)
        if (pfn_Test(*it, ro_Name, ro_Path))
        {
            bFound = true;
            break;
        }
    return bFound;
}

bool CUnknownDirectories::FUN_004196c0(CUnknownDirectory &ro_Name)
{
    CUnknownDirectory o_Path("");
    bool              bReturn = false;
    char              cLast = ro_Name.c_str()[ro_Name.length() - 1];

    if (cLast != '.')
    {
        if (cLast != '\\')
            ro_Name += "\\";
        ro_Name += ".";
    }
    if (f_bFindFile(ro_Name, o_Path))
    {
        o_Path.m_pcData[o_Path.length() - 1] = 0;
        if (!f_bIsDirectory(o_Path))
            m_o_poDirectories.push_back(new CUnknownDirectory(o_Path));
        bReturn = true;
    }
    return bReturn;
}

void CUnknownDirectories::FUN_004199a0(void)
{
    for (tdoList::iterator it = m_o_poDirectories.begin(); it != m_o_poDirectories.end(); it++)
        delete *it;
    m_o_poDirectories.clear();
}

bool CUnknownDirectories::FUN_00419a10(CUnknownDirectory &ro_Name)
{
    CUnknownDirectory o_Path("");
    bool              bReturn = false;

    if (f_bFindFile(ro_Name, o_Path))
    {
        for (tdoList::iterator it = m_o_poDirectories.begin(); it != m_o_poDirectories.end(); it++)
        {
            if (**it == o_Path)
            {
                delete *it;
                m_o_poDirectories.erase(it);
                bReturn = true;
            }
        }
    }
    return bReturn;
}
