#include "Platform/Logging.hpp"
#include "Platform/AtomicLock.hpp"
#include "Windows/Interlocked.hpp"

namespace Platform {

// Civ6's default callback writes one file per channel. See Standins.cpp.
void LogToFile(const wchar_t* channel, const char* message, unsigned int length);

__attribute__((visibility("hidden"))) void (*g_Callback)(const wchar_t*, const char*, unsigned int) = LogToFile;

namespace {
volatile std::int64_t g_Options[2] = {1, 1};
volatile int g_Lock;
} // namespace

// Linux Civ6 VA 0x3c3cd50
void GetLoggingOptions(unsigned long& enabled, unsigned long& options) {
    _InterlockedExchange64(reinterpret_cast<std::int64_t*>(&enabled), g_Options[0]);
    _InterlockedExchange64(reinterpret_cast<std::int64_t*>(&options), g_Options[1]);
}

// Linux Civ6 VA 0x3c3cd70
void SetLoggingOptions(unsigned long enabled, unsigned long options) {
    _InterlockedExchange64(&g_Options[0], enabled);
    _InterlockedExchange64(&g_Options[1], options);
}

// Linux Civ6 VA 0x3c3d13b
void LogEvent(const wchar_t* channel, const char* message, unsigned int length) {
    void (*callback)(const wchar_t*, const char*, unsigned int);
    {
        AtomicLock::ScopedLock_Infinite<400> lock(g_Lock);
        callback = g_Callback;
    }
    callback(channel, message, length);
}

} // namespace Platform
