// HELLFALL :: core/Log.hpp — debugging/logging utilities
#pragma once
#include <cstdio>
#include <cstdarg>
#include <string>
#include <vector>

namespace hf {

enum class LogLevel { Trace, Info, Warn, Error };

class Log {
public:
    // Capture ring so the in-game debug overlay can show recent messages.
    static void Write(LogLevel level, const char* fmt, ...);
    static const std::vector<std::string>& Recent() { return s_recent; }
    static void SetEcho(bool echo) { s_echo = echo; }

private:
    static inline std::vector<std::string> s_recent;
    static inline bool s_echo = true;
};

#define HF_TRACE(...) ::hf::Log::Write(::hf::LogLevel::Trace, __VA_ARGS__)
#define HF_INFO(...)  ::hf::Log::Write(::hf::LogLevel::Info,  __VA_ARGS__)
#define HF_WARN(...)  ::hf::Log::Write(::hf::LogLevel::Warn,  __VA_ARGS__)
#define HF_ERROR(...) ::hf::Log::Write(::hf::LogLevel::Error, __VA_ARGS__)

} // namespace hf
