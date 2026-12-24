#include "SND/sndpath.hpp"

#include <windows.h>
#include <shlwapi.h>
#include <string.h>

using namespace usnd;

int usnd::usnd_uiComputeRelativePath(const char *czFrom, const char *czTo, char *czResult, unsigned int uiSize)
{
    char cz_Path[MAX_PATH];

    if (!PathRelativePathTo(cz_Path, czFrom, FILE_ATTRIBUTE_NORMAL, czTo, FILE_ATTRIBUTE_NORMAL))
        return 0;
    strcpy(czResult, cz_Path);
    return 1;
}

int usnd::usnd_uiComputeAbsolutePath(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize)
{
    char cz_Path[MAX_PATH];
    char cz_Copy[MAX_PATH];

    strcpy(cz_Path, czFrom);
    if (!PathRemoveFileSpec(cz_Path))
        return 0;
    PathAddBackslash(cz_Path);
    if (!PathAppend(cz_Path, czRelative))
        return 0;
    strcpy(cz_Copy, cz_Path);
    if (!PathCanonicalize(cz_Path, cz_Copy))
        return 0;
    strcpy(czResult, cz_Path);
    return 1;
}
