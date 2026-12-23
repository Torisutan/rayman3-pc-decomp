#ifndef __HDL_H__
#define __HDL_H__

#include "HDL/GmtHandl.h"

#include "acp_base.h"

struct GEO_tdstFaceMapDescriptor_;
struct GEO_tdstGeometricObject_;
struct GEO_tdstSprite_;
struct GLD_tdstViewportAttributes_;
struct GLI_tdstLight_;
struct GLI_tdstMaterial_;
struct GLI_tdstTexture_;

typedef ACP_tdxIndex ACP_tdxHandleOfElement;
typedef struct GEO_tdstFaceMapDescriptor_* ACP_tdxHandleOfFMD;
typedef struct GLI_tdstMaterial_* ACP_tdxHandleOfMaterial;
typedef struct GEO_tdstGeometricObject_* ACP_tdxHandleOfObject;
typedef struct GEO_tdstSprite_* ACP_tdxHandleOfSprite;
typedef struct GLI_tdstTexture_* ACP_tdxHandleOfTexture;
typedef void* ACP_tdxHandleToRadiosity;
typedef void* DNM_tdxHandleToMecIdentityCard;
typedef struct GLD_tdstViewportAttributes_* GLD_tdxHandleToViewportAttributes;
typedef struct GLI_tdstLight_* GLI_tdxHandleToLight;
typedef void* HIE_tdxHandleToVoid;

#define GEO_tdxHandleToMatrix struct MAT_tdstTransformation_*

#endif
