#ifndef __RND_RND_MAIN_H__
#define __RND_RND_MAIN_H__

struct _stCriticalSection {
    int Sid;
    int OwnerThreadId;
    int ReentrancyCount;
};

extern unsigned int RND_BaseSeed;

void PS2_fn_vCreateCriticalSection(struct _stCriticalSection* p_stCS);
void RDN_fn_vSetRandomSeed(unsigned int _lIndexNumber, int _lNewSeed);
unsigned int RND_fn_hReserveANewHandleIndex(void);
int RND_fn_lGetLongRandomValue(unsigned int _lIndexNumber, int _lMin, int _lMax);
unsigned int RND_fn_ulGetUnsignedLongRandomValue(unsigned int _lIndexNumber, unsigned int _ulMin, unsigned int _ulMax);
float RND_fn_xGetRealRandomValue(unsigned int _lIndexNumber, float _xMin, float _xMax);

#endif
