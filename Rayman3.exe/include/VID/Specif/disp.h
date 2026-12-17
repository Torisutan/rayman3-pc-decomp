#ifndef __VID_SPECIF_DISP_H__
#define __VID_SPECIF_DISP_H__

void FlushCache(int operation);
void GLI_fn_vTimerPS2Counter(unsigned int* pCount);
void DesinitGlDevice(void);
void GLI_DRV_vSetCommonGLRenderStates(void);
void GLI_vChangeVideoModeForVideos(void);
void GLI_vRestoreVideoModeAfterVideos(void);
void InitGlDevice(void);
void PS2MC_fn_vUpdateStatus(void);
void PS2auxSwapBuffers(void);
void PS2glBegin(unsigned int mode);
void PS2glBindTexture(unsigned int target, unsigned int texture);
void PS2glBlendFunc(unsigned int src, unsigned int dst);
void PS2glClear(unsigned int mask);
void PS2glClearColor(float red, float green, float blue, float alpha);
void PS2glColor3f(float red, float green, float blue);
void PS2glColor4f(float red, float green, float blue, float alpha);
void PS2glColorMask(int red, int green, int blue, int alpha);
void PS2glDeleteTextures(int n, int* textures);
void PS2glDepthMask(unsigned char flag);
void PS2glDisable(unsigned int cap);
void PS2glEnable(unsigned int target);
void PS2glEnd(void);
void PS2glFinish(void);
void PS2glFlush(void);
void PS2glGenTextures(int n, int* textures);
void PS2glHint(unsigned int target, unsigned int mode);
void PS2glLoadIdentity(void);
void PS2glMatrixMode(unsigned int mode);
void PS2glOrtho(float left, float right, float bottom, float top, float zNear, float zFar);
void PS2glTexCoord2f(float s, float t);
void PS2glTexImage2D(unsigned int target, int level, int components, int width, int height, int border, unsigned int format, unsigned int type, void* pixels);
void PS2glTexParameteri(unsigned int target, unsigned int pname, int param);
void PS2glVertex2f(float x, float y);
void* fn_pvMallocInBinaryPreservingTheCurrentMode(unsigned int size);
void fn_vConvertIpuToTex(char* dst, char* src, int width, int height, int width_to_copy, unsigned int x0);
void fn_vDisplayImage(void* _p_ImageBuffer, unsigned int _ulWidth, unsigned int _ulHeight);
void fn_vFeedTexToGl(unsigned char _ucTexNumber, void* _p_vTexture, unsigned int _ulWidth, unsigned int _ulHeight, int x0, int y0f, int x1, int y1f);
void fn_vFreeInBinaryPreservingTheCurrentMode(void* p);

#endif
