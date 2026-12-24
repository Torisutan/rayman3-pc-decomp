#include "SND/sndsampledata.hpp"

Obuffer::Obuffer(unsigned int uiNbChannels, MPEG_Args *maplay_args)
{
    m_uiNbChannels = uiNbChannels;
    m_uiSize = m_uiNbChannels * 4608;
    if (maplay_args->MPEGheader->version() == MPEG2_LSF)
        m_uiSize /= 2;
    if (maplay_args->MPEGheader->layer() == 1)
        m_uiSize /= 3;
    m_p_fBuffer = new float[m_uiSize * 3];
    for (unsigned int i = 0; i < m_uiNbChannels; i++)
        m_a2_uiPos[i] = i << 2;
}

float *Obuffer::FUN_0043a5b0(unsigned int *p_uiSize)
{
    *p_uiSize = m_a2_uiPos[m_uiNbChannels - 1] - ((m_uiNbChannels - 1) << 2);
    for (unsigned int i = 0; i < m_uiNbChannels; i++)
        m_a2_uiPos[i] = i << 2;
    return m_p_fBuffer;
}

Obuffer::~Obuffer()
{
    delete m_p_fBuffer;
}

Obuffer *create_obuffer(MPEG_Args *maplay_args)
{
    e_mode iMode = maplay_args->MPEGheader->mode();
    e_channels iChannels = maplay_args->which_c;

    if (iMode == single_channel || iChannels != both)
        return new Obuffer(1, maplay_args);
    else
        return new Obuffer(2, maplay_args);
}
