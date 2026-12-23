// HELLFALL :: core/Log.cpp
#include "core/Log.hpp"
#include <cstdio>
#include <cstdarg>

namespace hf {

void Log::Write(LogLevel level, const char* fmt, ...) {
    char buf[1024];
    va_list args;
    va_start(args, fmt);
    std::vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    const char* tag = level == LogLevel::Trace ? "TRACE" :
                      level == LogLevel::Info  ? "INFO " :
                      level == LogLevel::Warn  ? "WARN " : "ERROR";
    if (s_echo) std::fprintf(stderr, "[HELLFALL][%s] %s\n", tag, buf);
    s_recent.push_back(std::string(tag) + " " + buf);
    if (s_recent.size() > 64) s_recent.erase(s_recent.begin(), s_recent.begin() + 16);
}

} // namespace hf
