#include "SND/sndvar.hpp"

using namespace usnd;

void usnd::CSrcFlowHelper::fs_vRead(CSrcFlow &ro_Flow, sstring &ro_String)
{
    unsigned int uiSize;
    char *szBuffer;

    ReadFromFlow(ro_Flow, uiSize);
    if (uiSize == 0)
        szBuffer = 0;
    else
    {
        szBuffer = (char *)usnd_malloc(uiSize + 1);
        ro_Flow.fv_uiRead(szBuffer, 1, uiSize);
        szBuffer[uiSize] = 0;
    }
    ro_String.AttachBuffer(szBuffer);
}
