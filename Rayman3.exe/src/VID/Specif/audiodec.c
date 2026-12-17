#include "AI.h"
#include "VID.h"

static unsigned int g_s_TimerSnd;

static float g_s_fStartedSince;

static int g_s_CurrentFrame;

static int g_s_SoundIsPlaying;

int vagSynchroToWait(void)
{
    return 0;
}
