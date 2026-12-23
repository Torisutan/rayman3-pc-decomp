#ifndef __GAM_MULTIVP_H__
#define __GAM_MULTIVP_H__

struct GLD_tdstViewportAttributes_;
struct GLI_tdstCamera_;
struct HIE_tdstSuperObject_;

unsigned char GAM_MultiVP_fn_ucGetMaxNumberOfPlayers(void);
unsigned char GAM_MultiVP_fn_ucGetNumberOfColumns(void);
void GAM_MultiVP_fn_vAdjustViewPortSizeAndPosition(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vAutoAssociateMainPlayersForViewPorts(void);
void GAM_MultiVP_fn_vChangeOneVPSizeAndPositionPercent(unsigned char ucVpNum, unsigned int* a2_ulSize, unsigned int* a2_ulPos);
unsigned char GAM_MultiVP_fn_vGetViewPortFromPlayer(struct HIE_tdstSuperObject_* hCameraTargetSO);
void GAM_MultiVP_fn_vInitMultiPlayerMode(void);
void GAM_MultiVP_fn_vInvertOneVP(unsigned char _ucWhat, unsigned char _ucIndex1, unsigned char _ucIndex2);
void GAM_MultiVP_fn_vInvertViewPorts(unsigned char _ucVPIndex1, unsigned char _ucVPIndex2);
void GAM_MultiVP_fn_vSetAspectRatio(unsigned char _ucRatio);
void GAM_MultiVP_fn_vSetNumberOfPlayers(unsigned char _ucNumberOfPlayers, unsigned char _ucNumberOfColumns);
void GAM_MultiVP_fn_vSetPlayerForViewPort(unsigned char _ucViewPortIndex, struct HIE_tdstSuperObject_* hCameraTargetSO);
int GLD_bDeleteViewport(short hDev, short hVP);
int GLD_bGetViewportAttributes(short hDev, short hVP, struct GLD_tdstViewportAttributes_* p_stAttrib);
int fn_s32RetObjectCoordinateNull(void);
void fn_vCreateGameViewPort(unsigned char _ucIndex);
void fn_vCreateViewPort(unsigned char _ucIndex);
void fn_vInitCameraMatrix(struct GLI_tdstCamera_* _p_tdstCamera);

#endif
