#ifndef __GLI_H__
#define __GLI_H__

#include "GLI/GLI_Defn.h"
#include "GLI/camera.h"
#include "GLI/material.h"
#include "GLI/matstack.h"
#include "GLI/object.h"
#include "GLI/send.h"
#include "GLI/watrplan.h"

struct GLI_tdstAligned3DVector_ {
    float xX;
    float xY;
    float xZ;
    float ALIGN;
};

#define R3_GLI_H

#endif
