#ifndef __MEC_H__
#define __MEC_H__

#include "MEC/DNMCame.h"
#include "MEC/DNMDynam.h"
#include "MEC/DNMMTH.h"
#include "MEC/DNMObsta.h"
#include "MEC/DNMRepor.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECBase.h"
#include "MEC/MECBhv.h"
#include "MEC/MECTools.h"
#include "MEC/MECCol.h"
#include "MEC/MECDef.h"
#include "MEC/MECOpt.h"
#include "MEC/MECPfm.h"
#include "MEC/hidcard.h"
#include "MEC/macdpid.h"

#include "MTH/MTH3d.h"

extern int MEC_g_lCountObstacleForWallManagementForCorners;
extern struct MTH3D_tdstVector_ MEC_g_stTmpMov;
extern float MEC_g_xRateForWallManagementForCorners;
extern int NoTest;
extern struct MTH3D_tdstVector_ g_stFirstMove;

#endif
