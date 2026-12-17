#include "AI.h"
#include "IPO.h"
#include "IPT.h"
#include "SVG.h"

struct IPO_tdstPadMapping_ {
    int iPort;
    int iSlot;
    int iStatus;
};

struct HIE_tdstSuperObject_* fn_hGetPortalCamera(struct IPO_tdstInstanciatedPhysicalObject_* hIPO)
{
    return hIPO->hPortalCamera;
}
