#include "SND/sndclink.hpp"

CSoundSemaphoreCont::CSoundSemaphoreCont()
{
}

void CSoundSemaphoreCont::mfn_vDelete(void)
{
    int i;

    for (i = 0; begin() != end() && i < 30000; i++)
    {
        delete (*begin()).second;
        erase(begin());
    }
}
