#ifndef __MEC_DNMOBSTA_H__
#define __MEC_DNMOBSTA_H__

#include "MEC/MecMatCa.h"
#include "MTH/MTH3d.h"

struct GMT_tdstGameMaterial_;
struct HIE_tdstSuperObject_;

struct DNM_stMecObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
    int m_eType;
    short m_xMyEntity;
    short m_xCollidedEntity;
    struct MTH3D_tdstVector_ m_stTranslation;
    struct MTH3D_tdstVector_ m_stZoneMove;
    struct MTH3D_tdstVector_ m_stZonePosition;
    float m_xZoneRadius;
    struct DNM_stMecMatCharacteristics m_stProperties;
    struct DNM_stMecMatCharacteristics m_stMyProperties;
};

struct DNM_stObstacle {
    float m_xRate;
    struct MTH3D_tdstVector_ m_stNorm;
    struct MTH3D_tdstVector_ m_stContact;
    struct GMT_tdstGameMaterial_* hMyMaterial;
    struct GMT_tdstGameMaterial_* hCollidedMaterial;
    struct HIE_tdstSuperObject_* mp_stSupObj;
};

#define DNM_M_MecObstacleCopyClone(_p_stDst,_p_stSrc) memcpy(_p_stDst,_p_stSrc,sizeof(struct DNM_stMecObstacle))
#define DNM_M_ObstacleSetContact(_p_stObstacle,_p_stVector) MTH3D_M_vCopyVector(DNM_M_p_stObstacleGetContact(_p_stObstacle),_p_stVector)
#define DNM_M_ObstacleSetNorm(_p_stObstacle,_p_stVector) MTH3D_M_vCopyVector(DNM_M_p_stObstacleGetNorm(_p_stObstacle),_p_stVector)
#define DNM_M_eObstacleGetType(_p_stObstacle) ((_p_stObstacle)->m_eType)
#define DNM_M_hObstacleGetCollidedMaterial(_p_stObstacle) ((_p_stObstacle)->hCollidedMaterial)
#define DNM_M_hObstacleGetMyMaterial(_p_stObstacle) ((_p_stObstacle)->hMyMaterial)
#define DNM_M_pObstacleGetZoneMove(_p_stObstacle) (& (_p_stObstacle)->m_stZoneMove)
#define DNM_M_pObstacleGetZonePosition(_p_stObstacle) (& (_p_stObstacle)->m_stZonePosition)
#define DNM_M_p_stObstacleGetContact(_p_stObstacle) (&(_p_stObstacle)->m_stContact)
#define DNM_M_p_stObstacleGetNorm(_p_stObstacle) (&(_p_stObstacle)->m_stNorm)
#define DNM_M_p_stObstacleGetObject(_p_stObstacle) ((_p_stObstacle)->mp_stSupObj)
#define DNM_M_p_stObstacleSetObject(_p_stObstacle,_p_stObject) (DNM_M_p_stObstacleGetObject(_p_stObstacle) = _p_stObject)
#define DNM_M_vObstacleSetCollidedMaterial(_p_stObstacle,_hMaterial) (DNM_M_hObstacleGetCollidedMaterial(_p_stObstacle) = _hMaterial)
#define DNM_M_vObstacleSetMyMaterial(_p_stObstacle,_hMaterial) (DNM_M_hObstacleGetMyMaterial(_p_stObstacle) = _hMaterial)
#define DNM_M_xObstacleGetCollidedEntity(_p_stObstacle) ((_p_stObstacle)->m_xCollidedEntity)
#define DNM_M_xObstacleGetRate(_p_stObstacle) ((_p_stObstacle)->m_xRate)
#define DNM_M_xObstacleGetTranslation(_p_stObstacle) (& (_p_stObstacle)->m_stTranslation)
#define DNM_M_xObstacleGetZoneRadius(_p_stObstacle) ((_p_stObstacle)->m_xZoneRadius)
#define DNM_M_xObstacleSetCollidedEntity(_p_stObstacle,_xValue) (DNM_M_xObstacleGetCollidedEntity(_p_stObstacle) = (_xValue))
#define DNM_M_xObstacleSetRate(_p_stObstacle,_xRate) ((_p_stObstacle)->m_xRate = _xRate)

#endif
