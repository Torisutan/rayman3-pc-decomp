#ifndef __GAM_TTROUBLE_SPECIF_DSPFIX_H__
#define __GAM_TTROUBLE_SPECIF_DSPFIX_H__

struct tdstDisplayVignetteDuringPlaying_ {
    unsigned char bAskToDisplayVignette;
    char szName[256];
};

extern struct tdstDisplayVignetteDuringPlaying_ g_stDisplayVignetteDuringPlaying;

void fn_vDisplayFix(unsigned char ucIndex);
void fn_vAskToDisplayVignette(void);

#endif
