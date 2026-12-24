#ifndef SND_SNDPATH_HPP
#define SND_SNDPATH_HPP

namespace usnd
{
int usnd_uiComputeRelativePath(const char *czFrom, const char *czTo, char *czResult, unsigned int uiSize);
int usnd_uiComputeAbsolutePath(const char *czFrom, const char *czRelative, char *czResult, unsigned int uiSize);
}

#endif
