#ifndef __GAM_STRUCTUR_SPECIF_ELEM_3D_H__
#define __GAM_STRUCTUR_SPECIF_ELEM_3D_H__

struct tdstElement3d_ {
    unsigned short wElement : 15;
    unsigned short bf1ActiveStatus : 1;
    unsigned char ucChannelNumber;
    unsigned char eTypeOfElement;
    unsigned char ucTransparency;
    unsigned char ucAnimLevel;
};

#endif
