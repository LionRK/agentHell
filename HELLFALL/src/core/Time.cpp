// HELLFALL :: core/Time.cpp
#include "core/Time.hpp"
#include <SDL3/SDL.h>
#include <algorithm>

namespace hf {

void Time::Init() {
    s_start = SDL_GetPerformanceCounter() / (double)SDL_GetPerformanceFrequency();
    s_last = s_start;
    s_elapsed = 0.0;
    s_accumulator = 0.0;
    s_frame = 0;
}

float Time::BeginFrame() {
    double now = SDL_GetPerformanceCounter() / (double)SDL_GetPerformanceFrequency();
    double dt = now - s_last;
    s_last = now;
    // Clamp huge spikes (window drag, breakpoints) so physics stays sane.
    s_dt = (float)std::min(dt, 0.25);
    s_elapsed += dt;
    s_accumulator += std::min(dt, 0.25);
    ++s_frame;
    return s_dt;
}

int Time::ConsumeFixedSteps() {
    const float fdt = FixedDt();
    int steps = 0;
    while (s_accumulator >= fdt && steps < 16) { // spiral-of-death guard
        s_accumulator -= fdt;
        ++steps;
    }
    return steps;
}

} // namespace hf
