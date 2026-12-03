/*
 * Minimal orbisGl.h stub for OpenOrbis toolchain
 * Provides OpenGL ES 2.0 wrapper for PS4
 */

#ifndef ORBIS_GL_H
#define ORBIS_GL_H

#include <stddef.h>
#include <stdint.h>

// Include GLES2 headers
#include <GLES2/gl2.h>
#include <EGL/egl.h>

#ifdef __cplusplus
extern "C" {
#endif

// OrbisGl configuration
typedef struct {
    int width;
    int height;
    int samples;
    int double_buffer;
    EGLDisplay display;
    EGLSurface surface;
    EGLContext context;
} OrbisGlConfig;

// OrbisGl functions
int orbisGlInit(OrbisGlConfig* config);
void orbisGlFinish(void);
void orbisGlSwapBuffers(void);

// EGL helpers
EGLDisplay orbisGlGetDisplay(void);
EGLSurface orbisGlGetSurface(void);
EGLContext orbisGlGetContext(void);

#ifdef __cplusplus
}
#endif

#endif // ORBIS_GL_H