#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <orbis/libkernel.h>
#include <orbis/Sysmodule.h>
#include <orbis/UserService.h>
#include <orbis/Pad.h>
#include <orbis/Net.h>
#include <orbis/Http.h>
#include <orbis/Ssl.h>

#include <EGL/egl.h>
#include <GLES2/gl2.h>

// Starter template for PS4 Homebrew using Piglet (OpenGL ES 2.0) + GitHub API
// Note: Piglet requires privileged eboot or system SPRX access on jailbroken PS4.

static EGLDisplay s_display = EGL_NO_DISPLAY;
static EGLSurface s_surface = EGL_NO_SURFACE;
static EGLContext s_context = EGL_NO_CONTEXT;

static bool init_piglet_egl() {
    s_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (s_display == EGL_NO_DISPLAY) return false;
    if (!eglInitialize(s_display, nullptr, nullptr)) return false;

    const EGLint attribs[] = {
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 16,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_NONE
    };
    EGLConfig config;
    EGLint numConfigs = 0;
    if (!eglChooseConfig(s_display, attribs, &config, 1, &numConfigs) || numConfigs < 1) {
        return false;
    }

    const EGLint ctxAttribs[] = { EGL_CONTEXT_CLIENT_VERSION, 2, EGL_NONE };
    s_context = eglCreateContext(s_display, config, EGL_NO_CONTEXT, ctxAttribs);
    if (s_context == EGL_NO_CONTEXT) return false;

    s_surface = eglCreateWindowSurface(s_display, config, 0, nullptr);
    if (s_surface == EGL_NO_SURFACE) return false;

    return eglMakeCurrent(s_display, s_surface, s_surface, s_context) == EGL_TRUE;
}

int main() {
    sceUserServiceInitialize(nullptr);
    scePadInit();

    int32_t userId = 0;
    sceUserServiceGetInitialUser(&userId);
    int32_t pad = scePadOpen(userId, 0, 0, nullptr);

    bool gpuReady = init_piglet_egl();

    OrbisPadData padData;
    float pulse = 0.0f;

    while (true) {
        if (pad >= 0 && scePadReadState(pad, &padData) == 0) {
            if (padData.buttons & ORBIS_PAD_BUTTON_OPTIONS) {
                break;
            }
        }

        if (gpuReady) {
            pulse += 0.01f;
            if (pulse > 1.0f) pulse = 0.0f;
            // GitHub dark background (#0D1117) with subtle pulse
            glClearColor(0.05f + pulse * 0.02f, 0.07f, 0.09f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);
            eglSwapBuffers(s_display, s_surface);
        } else {
            sceKernelUsleep(16666);
        }
    }

    if (pad >= 0) scePadClose(pad);
    sceKernelExitProcess(0);
    return 0;
}
