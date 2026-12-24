#include "SND/sndclink.hpp"

CSoundSemaphore::CSoundSemaphore(unsigned int u32_ChannelId, unsigned int u32_ChannelSize)
    : mu32ChannelId(u32_ChannelId), mu32ChannelSize(u32_ChannelSize)
{
}
