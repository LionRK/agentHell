// HELLFALL :: core/Window.hpp — SDL3 window + OpenGL context management
#pragma once
#include <string>

namespace hf {

struct WindowDesc {
    std::string title = "HELLFALL";
    int width = 1280;
    int height = 720;
    bool fullscreen = false;
    bool hidden = false; // offscreen testing
};

class Window {
public:
    bool Create(const WindowDesc& desc);
    void Destroy();

    void* Handle() const { return m_window; }
    int Width() const { return m_width; }
    int Height() const { return m_height; }
    float Aspect() const { return m_height > 0 ? (float)m_width / (float)m_height : 1.f; }
    void SetRelativeMouse(bool on);
    void SwapBuffers();
    void PollResize(); // refresh cached size when user resizes/maximises

private:
    void* m_window = nullptr;   // SDL_Window*
    void* m_glContext = nullptr; // SDL_GLContext
    int m_width = 0, m_height = 0;
};

} // namespace hf
