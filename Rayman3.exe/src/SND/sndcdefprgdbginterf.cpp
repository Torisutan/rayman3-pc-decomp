#include "SND/sndcprogramresobj.hpp"

using namespace usnd;

usnd::CDefPrgDbgInterf::CDefPrgDbgInterf(void)
{
}

usnd::CDefPrgDbgInterf::~CDefPrgDbgInterf()
{
}

void usnd::CDefPrgDbgInterf::fv_vHdlrCall(CProgExecContext &ro_Context, const char *sz_Name)
{
}

void usnd::CDefPrgDbgInterf::fv_vNewPrgObj(CResObj *po_ResObj)
{
}

void usnd::CDefPrgDbgInterf::fv_vSetPrgDbgMode(unsigned int uiMode)
{
}

void usnd::CDefPrgDbgInterf::fv_vOutput(CProgExecContext &ro_Context, const char *sz_Text)
{
}

CDefPrgDbgInterf &usnd::CDefPrgDbgInterf::fs_roGetInst(void)
{
    static CDefPrgDbgInterf o_Inst;

    return o_Inst;
}
