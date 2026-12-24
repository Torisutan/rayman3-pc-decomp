#ifndef __GLD_GLD_PU1_H__
#define __GLD_GLD_PU1_H__

#define C_DefaultSynchro 0xFE
#define C_NoSynchro 0xFF
#define GLD_bFlipDevice(hDevice) GLD_bFlipDeviceWithSynchro(hDevice, C_NoSynchro)

#endif
