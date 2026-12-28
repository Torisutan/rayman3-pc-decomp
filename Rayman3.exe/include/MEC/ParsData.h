#ifndef __MEC_PARSDATA_H__
#define __MEC_PARSDATA_H__

#include "MTH/MTH3d.h"

struct DNM_stParsingDatas {
    struct MTH3D_tdstVector_ stPosition;
    float xOutAlpha;
    struct MTH3D_tdstVector_ stVector;
};

#define DNM_M_p_stCPDGetPosition(_p_stParsingDatas)			(&(_p_stParsingDatas)->stPosition)
#define DNM_M_p_stCPDGetTarget(_p_stParsingDatas)			(&(_p_stParsingDatas)->stVector)
#define DNM_M_xCPDGetLastAngleMoveCam(_p_stParsingDatas)	((_p_stParsingDatas)->xOutAlpha)

#endif
