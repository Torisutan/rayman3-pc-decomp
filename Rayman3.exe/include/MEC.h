#ifndef __MEC_H__
#define __MEC_H__

#include "MEC/DNMMth.h"
#include "MEC/MecMatCa.h"
#include "MEC/DNMObsta.h"
#include "MEC/DNMRepor.h"
#include "MEC/DNMSurSt.h"
#include "MEC/MECCol.h"
#include "MEC/MECDef.h"
#include "MEC/MECOpt.h"
#include "MEC/MECPfm.h"
#include "MEC/MecBase.h"
#include "MEC/MecBhv.h"
#include "MEC/macdpid.h"
#include "MEC/dnmdynam.h"
#include "MEC/hIdCard.h"
#include "MEC/MECTools.h"
#include "MEC/ParsData.h"
#include "MEC/dnmcame.h"
#include "MEC/mbase.h"

#include "MTH/MTH3d.h"

extern int MEC_g_lCountObstacleForWallManagementForCorners;
extern struct MTH3D_tdstVector_ MEC_g_stTmpMov;
extern float MEC_g_xRateForWallManagementForCorners;
extern int NoTest;
extern struct MTH3D_tdstVector_ g_stFirstMove;

#endif
