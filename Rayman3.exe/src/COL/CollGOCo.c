#include <string.h>
#include "AI.h"
#include "MTH.h"
#include "acp_base.h"
#include "COL.h"
#include "MAT.h"
#include "GEO.h"
#include "GMT.h"
#include "IPT.h"
#include "GMT/GmtMacro.h"
#include "LDR/Specif/u_string.h"

struct COL_tdstCollisionCase_ {
    float xCollisionTime;
    struct MTH3D_tdstVector_ stCollisionNormal;
    struct MTH3D_tdstVector_ stCollisionPoint;
    struct GMT_tdstGameMaterial_* hDynamicMaterial;
    struct GMT_tdstGameMaterial_* hStaticMaterial;
    int p_vParameter1;
    int sParameter2;
    short xDynamicGeomEntity;
    short xStaticGeomEntity;
    struct MTH3D_tdstVector_ stTranslation;
    struct MTH3D_tdstVector_ stMovement;
    struct MTH3D_tdstVector_ stEndPosition;
    float xSphereRadius;
    float m_xSlide1;
    float m_xRebound1;
    float m_xSlide2;
    float m_xRebound2;
};

struct COL_tdstCollisionCase_ COL_g_stCollisionCase[75];

void COL_fn_vResetNbCollidedEdges(void)
{
    g_NbCollidedEdges = 0;
}

int COL_fn_iNbCollidedEdges(void)
{
    return g_NbCollidedEdges;
}

void COL_fn_vGetCollidedEgde(int Ind, struct MTH3D_tdstVector_* _pV1, struct MTH3D_tdstVector_* _pV2, int* i)
{
{
    MTH3D_M_vCopyVector(_pV1, &g_aCollidedEdges[Ind].A);
    MTH3D_M_vCopyVector(_pV2, &g_aCollidedEdges[Ind].B);
    *i = g_aCollidedEdges[Ind].Ind;
}
}
