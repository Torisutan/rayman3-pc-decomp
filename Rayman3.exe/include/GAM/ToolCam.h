#ifndef __GAM_TOOLCAM_H__
#define __GAM_TOOLCAM_H__

#include "acp_base.h"

struct GLI_tdstCamera_;
struct HIE_tdstSuperObject_;
struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn;

struct tdstNodeCamera_ {
    struct HIE_tdstSuperObject_* p_stSuperObjectCamera;
    struct tdstNodeCamera_* hNextBrotherDyn;
    struct tdstNodeCamera_* hPrevBrotherDyn;
    struct LST2_tdstAnchorTotdxHandleToNodeCameraDyn* hFatherDyn;
};

struct tdstViewportManagement_ {
    struct HIE_tdstSuperObject_* hCamera;
    struct HIE_tdstSuperObject_* hTempCamera;
    struct GLI_tdstCamera_* p_stCamera;
    unsigned char bValid;
};

void GLI_fn_vSetCameraMirrorMode(struct GLI_tdstCamera_* p_stCam, unsigned char _bMirrorMode);
ACP_tdxBool CAM_fn_bSuperObjectIsACamera(struct HIE_tdstSuperObject_* _h_SprObj);
void CAM_fn_vActualizeAViewport(int _lViewport);
void CAM_fn_vAssignCameraToAViewport(int _lViewportNumber, struct HIE_tdstSuperObject_* _hCamera);
void CAM_fn_vCameraManagement(void);
void CAM_fn_vInitCameras(void);
void CAM_fn_vInvalidateViewports(void);
void CAM_fn_vReInitCameras(void);
void CAM_vDisplayInfo(void);
struct HIE_tdstSuperObject_* fn_hGetDebugCamera(int index);
unsigned char fn_ucToTableElement(int _n);
struct HIE_tdstSuperObject_* CAM_fn_hGetActiveCamera(int _lViewportNumber);

#define CAM_Nb_Viewport	2

#endif
