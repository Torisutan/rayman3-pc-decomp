#ifndef __GAM_GAMFUTIL_H__
#define __GAM_GAMFUTIL_H__

#define FUT_M_xMaxValue3( A, B, C ) (\
                                      ( ( (A) > (B) ) && ( (A) > (C) ) ) ?\
                                      (A) :\
                                      ( ( (B) > (C) ) ? (B) : (C) )\
                                    )
#define FUT_M_xMinValue3( A, B, C ) (\
                                      ( ( (A) < (B) ) && ( (A) < (C) ) ) ?\
                                      (A) :\
                                      ( ( (B) < (C) ) ? (B) : (C) )\
                                    )

#endif
