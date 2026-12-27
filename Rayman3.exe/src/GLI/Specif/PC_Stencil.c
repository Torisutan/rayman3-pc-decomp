#include "GLI.h"
#include "GLI/Specif/d3d8.h"
#include "GLI/Specif/PC_Device.h"
#include "GLI/Specif/PC_DeviceState.h"
#include "GLI/Specif/PC_Stencil.h"

#define C_StencilStart 0x7F

void FUN_00496bf0(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->Clear(GLI_g_p_stD3DDevice, 0, NULL, D3DCLEAR_STENCIL, 0, 0.0f, C_StencilStart);
}

void FUN_00496c10(void)
{
    if (DAT_007eaf60.ulAlphaBlendEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, FALSE);
        DAT_007eaf60.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 0xA0);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_REPLACE);
}

void FUN_00496c90(void)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, FALSE);
}

void FUN_00496cb0(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, FALSE);
    if (DAT_007eaf60.ulZWriteEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, TRUE);
        DAT_007eaf60.ulZWriteEnable = TRUE;
    }
    if (DAT_007eaf60.ulAlphaBlendEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, FALSE);
        DAT_007eaf60.ulAlphaBlendEnable = FALSE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    if (DAT_007eaf60.xCullMode != (float)D3DCULL_CCW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CCW);
        DAT_007eaf60.xCullMode = (float)D3DCULL_CCW;
    }
}

void FUN_00496d50(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (DAT_007eaf60.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
        DAT_007eaf60.ulZWriteEnable = FALSE;
    }
    if (DAT_007eaf60.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, TRUE);
        DAT_007eaf60.ulAlphaBlendEnable = TRUE;
    }
    if (DAT_007eaf60.ulSrcBlend != D3DBLEND_ZERO)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SRCBLEND, D3DBLEND_ZERO);
        DAT_007eaf60.ulSrcBlend = D3DBLEND_ZERO;
    }
    if (DAT_007eaf60.ulDestBlend != D3DBLEND_ONE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DESTBLEND, D3DBLEND_ONE);
        DAT_007eaf60.ulDestBlend = D3DBLEND_ONE;
    }
    if (DAT_007eb020[0].p_stTexture != NULL)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetTexture(GLI_g_p_stD3DDevice, 0, NULL);
        DAT_007eb020[0].p_stTexture = NULL;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILENABLE, TRUE);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SHADEMODE, D3DSHADE_FLAT);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 1);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILMASK, 0xFFFFFFFF);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILWRITEMASK, 0xFFFFFFFF);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_INCR);
    if (DAT_007eaf60.xCullMode != (float)D3DCULL_CCW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CCW);
        DAT_007eaf60.xCullMode = (float)D3DCULL_CCW;
    }
}

void FUN_00496ee0(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_DECR);
    if (DAT_007eaf60.xCullMode != (float)D3DCULL_CW)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_CULLMODE, D3DCULL_CW);
        DAT_007eaf60.xCullMode = (float)D3DCULL_CW;
    }
}

void FUN_00496f30(struct GLD_tdstViewportAttributes_ *p_stVpt)
{
    if (DAT_007eaf60.ulZWriteEnable != FALSE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ZWRITEENABLE, FALSE);
        DAT_007eaf60.ulZWriteEnable = FALSE;
    }
    if (DAT_007eaf60.ulAlphaBlendEnable != TRUE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_ALPHABLENDENABLE, TRUE);
        DAT_007eaf60.ulAlphaBlendEnable = TRUE;
    }
    if (DAT_007eaf60.ulSrcBlend != D3DBLEND_ZERO)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_SRCBLEND, D3DBLEND_ZERO);
        DAT_007eaf60.ulSrcBlend = D3DBLEND_ZERO;
    }
    if (DAT_007eaf60.ulDestBlend != D3DBLEND_ONE)
    {
        GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_DESTBLEND, D3DBLEND_ONE);
        DAT_007eaf60.ulDestBlend = D3DBLEND_ONE;
    }
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILREF, 0x7E);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILFUNC, D3DCMP_GREATEREQUAL);
    GLI_g_p_stD3DDevice->lpVtbl->SetRenderState(GLI_g_p_stD3DDevice, D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
}
