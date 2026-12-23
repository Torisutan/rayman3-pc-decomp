#ifndef __RND_RND_MAIN_H__
#define __RND_RND_MAIN_H__

extern unsigned int RND_BaseSeed;

void RDN_fn_vSetRandomSeed(unsigned int _lIndexNumber, int _lNewSeed);
unsigned int RND_fn_hReserveANewHandleIndex(void);
int RND_fn_lGetLongRandomValue(unsigned int _lIndexNumber, int _lMin, int _lMax);
unsigned int RND_fn_ulGetUnsignedLongRandomValue(unsigned int _lIndexNumber, unsigned int _ulMin, unsigned int _ulMax);
float RND_fn_xGetRealRandomValue(unsigned int _lIndexNumber, float _xMin, float _xMax);
void RND_fn_vFirstInitRandom(void);

#endif
