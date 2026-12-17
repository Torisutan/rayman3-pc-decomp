#ifndef __VID_SPECIF_AUDIODEC_H__
#define __VID_SPECIF_AUDIODEC_H__

void SND_VID_fn_vDesinitVideoSound(void);
void SND_VID_fn_vResumeVideoSound(void);
void SND_VID_fn_vStopVideoSound(void);
int vagInit(float fVolume);
int vagStop(void);
int vagSynchroToWait(void);
int vagUpdateSound(void);

#endif
