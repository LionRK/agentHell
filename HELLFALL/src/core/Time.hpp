// HELLFALL :: core/Time.hpp — time & fixed-timestep clock
#pragma once

namespace hf {

// Global frame clock. Updated once per rendered frame by GameLoop.
class Time {
public:
    static void Init();
    // Call at the start of each rendered frame. Returns wall dt (seconds).
    static float BeginFrame();
    static float DeltaTime()      { return s_dt; }        // render dt (variable)
    static double  Elapsed()      { return s_elapsed; }   // total seconds since init
    static unsigned long long FrameCount() { return s_frame; }

    // Fixed physics step (128 Hz like Quake-derived arena shooters: smooth
    // bunny-hop/strafe chains, deterministic-ish simulation).
    static constexpr float FixedDt() { return 1.0f / 128.0f; }
    // Accumulate render dt and pull whole fixed steps for physics.
    static int ConsumeFixedSteps();

private:
    static inline double s_start = 0.0;
    static inline double s_last = 0.0;
    static inline double s_elapsed = 0.0;
    static inline float  s_dt = 0.f;
    static inline double s_accumulator = 0.0;
    static inline unsigned long long s_frame = 0;
};

} // namespace hf
