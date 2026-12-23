#ifndef __MEC_MECPFM_H__
#define __MEC_MECPFM_H__

#include "acp_base.h"

struct DNM_stDynamics;
struct HIE_tdstSuperObject_;
struct MAT_tdstTransformation_;

void MEC_fn_vDynamicComputeAbsoluteMatrix(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousMatrix, struct MAT_tdstTransformation_* hInvPreviousMatrix, struct MAT_tdstTransformation_* hCurrentMatrix);
void MEC_fn_vForcePlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct HIE_tdstSuperObject_* hFatherSupObj);
void MEC_fn_vFreePlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj);
void MEC_fn_vInertiaCoeff(struct DNM_stDynamics* p_stDynamic, float xDT, float xInertiaX, float xInertiaY, float xInertiaZ, struct MAT_tdstTransformation_* hMatrix, struct MAT_tdstTransformation_* hInvMatrix);
void MEC_fn_vSetPlatformLink(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct HIE_tdstSuperObject_* hFatherSupObj);
ACP_tdxBool MEC_fn_vBasePlatformManagement(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj);
void MEC_fn_vUpdatePlatform(struct DNM_stDynamics* p_stDynamic, struct HIE_tdstSuperObject_* hSupObj, struct MAT_tdstTransformation_* hPreviousReferenceMatrix, struct MAT_tdstTransformation_* hInvPreviousReferenceMatrix);

#endif
