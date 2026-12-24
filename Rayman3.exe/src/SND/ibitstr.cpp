#include "SND/sndsampledata.hpp"
#include "SND/sndvar.hpp"

using namespace usnd;

Ibitstream::Ibitstream(CUnknownMpeg0 *po_Reader, unsigned int uiUnknown)
{
    m_poReader = po_Reader;
    m_uiUnknown4 = uiUnknown;
    wordpointer = buffer;
    bitindex = 0;
    current_frame_number = -1;
    copy = false;
}

bool Ibitstream::get_header(unsigned int *headerstring, e_syncmode syncmode)
{
    bool sync;
    unsigned int uiNbRead;

    if (!m_poReader || m_poReader->fv_uiRead(headerstring, 3) != 3)
        return false;
    while (true)
    {
        if (!read((unsigned char *)headerstring + 3, 1, &uiNbRead) || uiNbRead != 1)
            return false;
        if (syncmode == INITIAL_SYNC)
            sync = (*headerstring & 0xF0FF) == 0xF0FF;
        else
            sync = (*headerstring & 0xCF8FF) == syncword && ((*headerstring & 0xC0000000) == 0xC0000000) == single_ch_mode;
        if (sync)
            break;
        ((unsigned char *)headerstring)[0] = ((unsigned char *)headerstring)[1];
        ((unsigned char *)headerstring)[1] = ((unsigned char *)headerstring)[2];
        ((unsigned char *)headerstring)[2] = ((unsigned char *)headerstring)[3];
    }
    *headerstring = SwapUnsigned(*headerstring);
    current_frame_number++;
    return true;
}
