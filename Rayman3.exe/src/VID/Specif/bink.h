#ifndef __BINK_H__
#define __BINK_H__

typedef struct BINK_
{
	unsigned long Width;
	unsigned long Height;
	unsigned long Frames;
	unsigned long FrameNum;
} BINK, *HBINK;

typedef struct BINKREALTIME_
{
	unsigned long FrameNum;
	unsigned long FrameRate;
	unsigned long FrameRateDiv;
	unsigned long Frames;
	unsigned long FramesTime;
	unsigned long a_ulUnknown[9];
} BINKREALTIME;

typedef void *(__stdcall *BINKSNDSYSOPEN)(unsigned long);

#define BINKIMPORT __declspec(dllimport)

BINKIMPORT HBINK __stdcall BinkOpen(const char *szName, unsigned long ulFlags);
BINKIMPORT void __stdcall BinkClose(HBINK hBink);
BINKIMPORT long __stdcall BinkDoFrame(HBINK hBink);
BINKIMPORT void __stdcall BinkNextFrame(HBINK hBink);
BINKIMPORT long __stdcall BinkWait(HBINK hBink);
BINKIMPORT long __stdcall BinkCopyToBuffer(HBINK hBink, void *p_vDest, long lDestPitch, unsigned long ulDestHeight, unsigned long ulDestX, unsigned long ulDestY, unsigned long ulFlags);
BINKIMPORT void __stdcall BinkGoto(HBINK hBink, unsigned long ulFrame, long lFlags);
BINKIMPORT long __stdcall BinkSetSoundOnOff(HBINK hBink, long lOnOff);
BINKIMPORT void __stdcall BinkSetSoundTrack(unsigned long ulTrack);
BINKIMPORT void __stdcall BinkSetVolume(HBINK hBink, long lVolume);
BINKIMPORT void __stdcall BinkSetIOSize(unsigned long ulSize);
BINKIMPORT void __stdcall BinkService(HBINK hBink);
BINKIMPORT void __stdcall BinkGetRealtime(HBINK hBink, BINKREALTIME *p_stRealtime, unsigned long ulFrames);
BINKIMPORT long __stdcall BinkSetSoundSystem(BINKSNDSYSOPEN pfnOpen, unsigned long ulParam);
BINKIMPORT void *__stdcall BinkOpenDirectSound(unsigned long ulParam);

#define BINKSURFACE32		3
#define BINKSURFACE565		10
#define BINKCOPYALL		0x80000000L

#endif
