// HELLFALL :: core/Window.cpp
#include "core/Window.hpp"
#include "core/Log.hpp"

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

namespace hf {

bool Window::Create(const WindowDesc& desc) {
    m_width = desc.width;
    m_height = desc.height;

    // OpenGL 4.5 Core request (falls back gracefully on older drivers —
    // the renderer only uses 3.3+/4.x features that are universally present).
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    SDL_GL_SetAttribute(SDL_GL_STENCIL_SIZE, 8);

    SDL_WindowFlags flags = SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE;
    if (desc.fullscreen) flags |= SDL_WINDOW_FULLSCREEN;
    if (desc.hidden)     flags |= SDL_WINDOW_HIDDEN;

    m_window = SDL_CreateWindow(desc.title.c_str(), desc.width, desc.height, flags);
    if (!m_window) {
        HF_ERROR("SDL_CreateWindow failed: %s", SDL_GetError());
        return false;
    }

    m_glContext = SDL_GL_CreateContext((SDL_Window*)m_window);
    if (!m_glContext) {
        HF_ERROR("SDL_GL_CreateContext failed: %s", SDL_GetError());
        return false;
    }
    SDL_GL_MakeCurrent((SDL_Window*)m_window, (SDL_GLContext)m_glContext);
    SDL_GL_SetSwapInterval(1); // vsync

    int w = 0, h = 0;
    SDL_GetWindowSize((SDL_Window*)m_window, &w, &h);
    if (w > 0 && h > 0) { m_width = w; m_height = h; }

    HF_INFO("Window created %dx%d (SDL3, GL context active)", m_width, m_height);
    return true;
}

void Window::Destroy() {
    if (m_glContext) { SDL_GL_DestroyContext((SDL_GLContext)m_glContext); m_glContext = nullptr; }
    if (m_window)    { SDL_DestroyWindow((SDL_Window*)m_window);          m_window = nullptr; }
}

void Window::SetRelativeMouse(bool on) {
    if (m_window) SDL_SetWindowRelativeMouseMode((SDL_Window*)m_window, on);
}

void Window::SwapBuffers() {
    if (m_window) SDL_GL_SwapWindow((SDL_Window*)m_window);
}

void Window::PollResize() {
    if (!m_window) return;
    int w = 0, h = 0;
    SDL_GetWindowSize((SDL_Window*)m_window, &w, &h);
    if (w > 0 && h > 0 && (w != m_width || h != m_height)) {
        m_width = w; m_height = h;
    }
}

} // namespace hf
