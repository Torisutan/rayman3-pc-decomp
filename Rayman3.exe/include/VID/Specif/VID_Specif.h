#ifndef __VID_SPECIF_VID_SPECIF_H__
#define __VID_SPECIF_VID_SPECIF_H__

void VIDSPE_fn_vPlayVideoNow(char* p_szDirectFileName, unsigned char bStopSound, long lVolume);
void VIDSPE_fn_vSetVideoQuality(unsigned char ucBPP, unsigned char ucVideoQuality);
void VIDSPE_fn_vSetVideoSoundVolume(unsigned int ulVideoSoundVolume);

#endif
