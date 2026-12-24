#ifndef __SND_SNDTYPE_H__
#define __SND_SNDTYPE_H__

#define SND_CALL __stdcall

typedef long SndReal;
typedef long SndBool;
typedef unsigned long tdxId;

typedef struct _SND_tdstBlockEvent SND_tdstBlockEvent;
typedef struct _SndVector SndVector;
typedef struct _RollOffParam RollOffParam;
typedef union _SND_tduRefEvt SND_tduRefEvt;
typedef struct _tdstAllRetObjectSound tdstAllRetObjectSound;
typedef struct _tdstAllRetMicroSound tdstAllRetMicroSound;

union _SND_tduRefEvt
{
    tdxId Id;
    SND_tdstBlockEvent *pstPtr;
};

struct _SndVector
{
    SndReal x;
    SndReal y;
    SndReal z;
};

struct _RollOffParam
{
    SndReal rDistSatur;
    SndReal rDistBackGround;
    unsigned char ucBackgroundVol;
};

typedef void (SND_CALL *SND_td_pfn_vSoundCallback)(long par);

typedef SndReal (*td_pfn_rRetSoundCoord)(long obj);
typedef unsigned char (*td_pfn_ucRetSoundMidi)(long obj);
typedef void (*td_pfn_vRetSoundExtraCoef)(long obj, SND_tduRefEvt evt, SndReal *pitch, SndReal *pan, SndReal *vol);
typedef long (*td_pfn_lRetSoundLong)(long obj);
typedef long (*td_pfn_lRetSoundSwitch)(long obj, long type_switch);
typedef SndBool (*td_pfn_bRetSoundLink)(long obj, long micro);

struct _tdstAllRetObjectSound
{
    td_pfn_rRetSoundCoord X, Y, Z, VX, VY, VZ;
    td_pfn_ucRetSoundMidi REVERB;
    td_pfn_vRetSoundExtraCoef ExtraCoef;
    td_pfn_lRetSoundSwitch Switch;
    td_pfn_bRetSoundLink MicroLink;
    int (*pfnPosition)(int, int, struct _stVector *);
    int (*pfnVelocity)(int, int, struct _stVector *);
    int (*pfnMicroLink)(int, int, int);
    int (*pfnRollOff)(int, int, struct _RollOffParam *);
    int (*pfnInfo)(int, int, char *, int);
};

struct _tdstAllRetMicroSound
{
    td_pfn_rRetSoundCoord X, Y, Z, VX, VY, VZ;
    td_pfn_rRetSoundCoord DNX, DNY, DNZ, DTX, DTY, DTZ;
    td_pfn_lRetSoundLong Filtre;
    int (*pfnPosition)(int, struct _stVector *);
    int (*pfnVelocity)(int, struct _stVector *);
    int (*pfnNormal)(int, struct _stVector *);
    int (*pfnTangent)(int, struct _stVector *);
};

#endif
