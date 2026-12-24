#ifndef __PIC_PICK_ST_H__
#define __PIC_PICK_ST_H__

#include "COL.h"

enum PIC_tdeModePicking_ {
    PIC_C_ModePickingFace = 0,
    PIC_C_ModePickingEdge = 1,
    PIC_C_ModePickingPoint = 2,
};

struct PIC_tdstPickedObject_ {
    enum PIC_tdeModePicking_ xModePicking;
    short xNbElements;
    struct GLI_tdstDataOfElement_ aDEF_stDataOfElement[3];
};

#define GLI_tdstDataOfElement struct GLI_tdstDataOfElement_
#define GLI_tdstPickedObject struct PIC_tdstPickedObject_
#define PIC_C_DepthPickingElements 3

#endif
