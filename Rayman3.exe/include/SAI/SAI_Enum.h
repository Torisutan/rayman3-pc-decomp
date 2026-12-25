#ifndef __SAI_SAI_ENUM_H__
#define __SAI_SAI_ENUM_H__

#define C_TypesFlags                        (unsigned short) 0xFC00
#define C_UserFlags                         (unsigned short) 0x03FF
#define SAI_eInitWhenLevelGameSavedLoaded   (unsigned short) 0x0008
#define SAI_eInitWhenMapLoaded              (unsigned short) 0x0002
#define SAI_eInitWhenPlayerDead             (unsigned short) 0x0020
#define SAI_eInitWhenPlayerGameSavedLoaded  (unsigned short) 0x0004
#define SAI_eInitWhenReinitTheMap           (unsigned short) 0x0010
#define SAI_eLevelSaveCurrentValue          (unsigned short) 0x0200
#define SAI_eLevelSaveTableValue            (unsigned short) 0x0100
#define SAI_ePlayerSaveCurrentValue         (unsigned short) 0x0080
#define SAI_ePlayerSaveTableValue           (unsigned short) 0x0040
#define SAI_eType1                          (unsigned short) 0x8000
#define SAI_eType16                         (unsigned short) 0x2000
#define SAI_eType32                         (unsigned short) 0x3000
#define SAI_eType64                         (unsigned short) 0x4000
#define SAI_eType8                          (unsigned short) 0x1000
#define SAI_eTypePointer                    (unsigned short) 0x7000
#define SAI_eTypeXX                         (unsigned short) 0x5000
#define SAI_tdeFlags                        unsigned short

#endif
